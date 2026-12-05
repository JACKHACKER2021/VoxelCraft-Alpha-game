#pragma once
// Portal view: the far side of a portal is made ready on a worker thread, long before the player arrives.
//
// Making a chunk (about 10-60 ms on a phone) and building its mesh (60-150 ms on a weak phone) used to run on the
// frame thread, one or two per frame, and every one of them was a visible hitch. Now the worker does both in its own
// private copy of the far world (same seed, dimension and settings, so the same land); the frame thread only
// copies a chunk in or out (a memcpy of 98 KB) and uploads a finished mesh (about 1 ms). Nothing the worker
// touches is shared with the frame thread: jobs and results are moved through two small queues under a lock.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <cstdint>
#include <deque>
#include <memory>
#include <mutex>
#include <thread>
#include <unordered_set>
#include <vector>

#include "Mesher.h"
#include "Portal.h"
#include "World.h"

namespace vc {

class FarWarm {
public:
    struct MeshOut {
        int cx = 0, cz = 0;
        bool ok = false;
        ChunkMesh mesh;
    };

    FarWarm() = default;
    FarWarm(const FarWarm&) = delete;
    FarWarm& operator=(const FarWarm&) = delete;
    ~FarWarm() {
        {
            std::lock_guard<std::mutex> lock(mu_);
            quit_ = true;
        }
        cv_.notify_all();
        if (thread_.joinable()) thread_.join();
    }

    // Starts over for another far world (or the same one after too much memory is held): drops queued work and
    // makes the worker use a fresh private copy of that world. Quick: nothing waits for the worker.
    void reset(const World& far) {
        auto fresh = std::make_unique<World>(far.seed(), far.dimension(), far.config());
        fresh->setStorageDir(far.storageDir());
        std::lock_guard<std::mutex> lock(mu_);
        ++epoch_;
        jobs_.clear();
        gens_.clear();
        meshes_.clear();
        Job j;
        j.kind = Job::Reset;
        j.world = std::move(fresh);
        j.epoch = epoch_;
        jobs_.push_back(std::move(j));
        pendingGen_.clear();
        pendingMesh_.clear();
        synced_.clear();
        failed_.clear();
        portalOuts_.clear();
        portalPending_ = portalHave_ = false;
        pendingGenCount_ = pendingMeshCount_ = 0;
        farWorld_ = &far;
        startLocked();
        cv_.notify_one();
    }

    const World* world() const { return farWorld_; }
    // Chunks that the last drain() replaced because the far portal was built in them: their old meshes are out of date.
    const std::vector<std::pair<int, int>>& changedChunks() const { return changed_; }
    int pendingGen() const { return pendingGenCount_; }
    int pendingMesh() const { return pendingMeshCount_; }
    int heldChunks() const { return (int)synced_.size(); }
    float lastGenMs() const { return lastGenMs_; }
    float lastMeshMs() const { return lastMeshMs_; }
    int doneGen() const { return doneGen_; }
    int doneMesh() const { return doneMesh_; }

    // Finds the portal that the trip would arrive at (or builds one) in the worker's copy, then brings the chunks the
    // build changed over into the far world. The land around (tx, tz) must have been asked for already (request()).
    // Returns true once the answer is in `pos`; ask again each frame until then.
    bool portal(int tx, int tz, Vec3& pos, bool voidPortal = false) {
        std::lock_guard<std::mutex> lock(mu_);
        if (portalHave_ && portalVoidFlag_ == voidPortal && portalTx_ == tx && portalTz_ == tz) {
            pos = portalPos_;
            return true;
        }
        if (portalPending_ && portalVoidFlag_ == voidPortal && portalTx_ == tx && portalTz_ == tz) return false;
        for (int dx = -2; dx <= 2; ++dx)
            for (int dz = -2; dz <= 2; ++dz)
                if (!synced_.count(key((tx >> 4) + dx, (tz >> 4) + dz))) return false;  // floor shift: tx >> 4 is the chunk
        Job j;
        j.kind = Job::Portal;
        j.cx = tx, j.cz = tz;
        j.voidPortal = voidPortal;
        j.epoch = epoch_;
        portalTx_ = tx, portalTz_ = tz;
        portalVoidFlag_ = voidPortal;
        portalPending_ = true, portalHave_ = false;
        jobs_.push_back(std::move(j));
        cv_.notify_one();
        return false;
    }

    // Sends the worker a copy of a chunk that the frame thread changed (the far portal was built in it) or already
    // had before the warm-up started.
    void sync(World& far, int cx, int cz) {
        Chunk* c = far.getChunk(cx, cz);
        if (!c) return;
        Job j;
        j.kind = Job::Put;
        j.chunk = std::make_unique<Chunk>(*c);
        std::lock_guard<std::mutex> lock(mu_);
        j.epoch = epoch_;
        synced_.insert(key(cx, cz));
        jobs_.push_back(std::move(j));
        cv_.notify_one();
    }

    // Asks for what is missing around (fcx, fcz): chunks to make within genR (a circle), meshes within meshR (a
    // square), nearest first. Never queues more than a few jobs, so the nearest work always goes first.
    template <class HasMesh>
    void request(World& far, int fcx, int fcz, int genR, int meshR, HasMesh hasMesh) {
        if (&far != farWorld_) return;
        std::vector<std::pair<int, std::pair<int, int>>> want;
        for (int dx = -genR; dx <= genR; ++dx)
            for (int dz = -genR; dz <= genR; ++dz)
                if (dx * dx + dz * dz <= genR * genR) want.push_back({dx * dx + dz * dz, {fcx + dx, fcz + dz}});
        std::sort(want.begin(), want.end());
        std::lock_guard<std::mutex> lock(mu_);
        int syncs = 0;
        for (auto& w : want) {
            const int cx = w.second.first, cz = w.second.second;
            const int64_t k = key(cx, cz);
            if (synced_.count(k)) continue;
            Chunk* have = far.getChunk(cx, cz);
            if (have) {
                if (syncs >= 6) continue;
                ++syncs;
                Job j;
                j.kind = Job::Put;
                j.chunk = std::make_unique<Chunk>(*have);
                j.epoch = epoch_;
                synced_.insert(k);
                jobs_.push_back(std::move(j));
            } else if (pendingGenCount_ < 2 && !pendingGen_.count(k)) {
                Job j;
                j.kind = Job::Gen;
                j.cx = cx, j.cz = cz;
                j.epoch = epoch_;
                pendingGen_.insert(k);
                ++pendingGenCount_;
                synced_.insert(k);
                jobs_.push_back(std::move(j));
            }
        }
        for (auto& w : want) {
            if (pendingMeshCount_ >= 2) break;
            const int cx = w.second.first, cz = w.second.second;
            if (std::max(std::abs(cx - fcx), std::abs(cz - fcz)) > meshR) continue;
            const int64_t k = key(cx, cz);
            if (pendingMesh_.count(k) || failed_.count(k) || hasMesh(cx, cz)) continue;
            bool ok = true;
            for (int dx = -1; dx <= 1 && ok; ++dx)
                for (int dz = -1; dz <= 1 && ok; ++dz) {
                    const int64_t nk = key(cx + dx, cz + dz);
                    // All eight neighbours must be in the worker's copy and already made (not just asked for):
                    // the mesher reads corner light from the diagonals too.
                    if (!synced_.count(nk) || pendingGen_.count(nk)) ok = false;
                }
            if (!ok) continue;
            Job j;
            j.kind = Job::Mesh;
            j.cx = cx, j.cz = cz;
            j.epoch = epoch_;
            pendingMesh_.insert(k);
            ++pendingMeshCount_;
            jobs_.push_back(std::move(j));
        }
        cv_.notify_one();
    }

    // Moves made chunks into the far world and hands back up to maxMeshes finished meshes.
    void drain(World& far, std::vector<MeshOut>& meshes, int maxMeshes) {
        changed_.clear();
        std::vector<std::unique_ptr<Chunk>> gens;
        std::vector<PortalOut> portals;
        {
            std::lock_guard<std::mutex> lock(mu_);
            gens.swap(gens_);
            portals.swap(portalOuts_);
            while (!meshes_.empty() && (int)meshes.size() < maxMeshes) {
                meshes.push_back(std::move(meshes_.front()));
                meshes_.pop_front();
            }
        }
        for (auto& c : gens) {
            const int64_t k = key(c->cx, c->cz);
            far.adoptChunk(std::move(c));
            std::lock_guard<std::mutex> lock(mu_);
            if (pendingGen_.erase(k)) --pendingGenCount_;
        }
        for (auto& p : portals) {
            for (auto& c : p.changed) {
                changed_.push_back({c->cx, c->cz});
                c->dirty = true;
                far.putChunk(std::move(c));
            }
            std::lock_guard<std::mutex> lock(mu_);
            if (portalPending_ && p.tx == portalTx_ && p.tz == portalTz_) {
                portalPending_ = false, portalHave_ = true;
                portalPos_ = p.pos;
            }
        }
        std::lock_guard<std::mutex> lock(mu_);
        for (auto& m : meshes) {
            const int64_t k = key(m.cx, m.cz);
            if (pendingMesh_.erase(k)) --pendingMeshCount_;
            if (!m.ok) failed_.insert(k);
        }
    }

private:
    struct Job {
        enum Kind { Reset, Gen, Put, Mesh, Portal } kind = Gen;
        int cx = 0, cz = 0;
        bool voidPortal = false;
        uint64_t epoch = 0;
        std::unique_ptr<World> world;
        std::unique_ptr<Chunk> chunk;
    };
    struct PortalOut {
        int tx = 0, tz = 0;
        Vec3 pos;
        std::vector<std::unique_ptr<Chunk>> changed;
    };
    static int64_t key(int cx, int cz) { return (int64_t)(((uint64_t)(uint32_t)cx << 32) | (uint32_t)cz); }

    void startLocked() {
        if (thread_.joinable()) return;
        thread_ = std::thread([this] { run(); });
    }

    static double nowMs() {
        return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    // A weak phone shares its heat and memory bus between this worker and the game thread, so a worker
    // running flat out costs the game frames even on another core. Rest a little after each job: about
    // 70% of one core at most, and the scheduler always gets a chance to run the render thread first.
    static void throttle(double jobMs) {
        if (jobMs <= 0) return;
        std::this_thread::sleep_for(std::chrono::microseconds((int)(std::min(jobMs, 250.0) * 1000.0 * restFrac_.load())));
    }

public:
    // 0.4 means: after a job, rest 40% of its length (about 70% of one core). Tests may set 0 to measure the worst case.
    static void setRestFraction(double f) { restFrac_ = f; }

private:
    static std::atomic<double> restFrac_;

    void run() {
        std::unique_ptr<World> priv;
        for (;;) {
            Job j;
            {
                std::unique_lock<std::mutex> lock(mu_);
                cv_.wait(lock, [this] { return quit_ || !jobs_.empty(); });
                if (quit_) return;
                j = std::move(jobs_.front());
                jobs_.pop_front();
            }
            if (j.kind == Job::Reset) {
                priv = std::move(j.world);
                continue;
            }
            if (!priv) continue;
            const double t0 = nowMs();
            if (j.kind == Job::Put) {
                priv->putChunk(std::move(j.chunk));
            } else if (j.kind == Job::Gen) {
                Chunk* c = priv->getChunk(j.cx, j.cz);
                if (!c) c = priv->generateChunk(j.cx, j.cz);
                auto copy = std::make_unique<Chunk>(*c);
                copy->dirty = true;
                lastGenMs_ = (float)(nowMs() - t0);
                ++doneGen_;
                std::lock_guard<std::mutex> lock(mu_);
                if (j.epoch == epoch_) gens_.push_back(std::move(copy));
            } else if (j.kind == Job::Portal) {
                PortalOut out;
                out.tx = j.cx, out.tz = j.cz;
                out.pos = findOrBuildPortal(*priv, j.cx, j.cz, j.voidPortal);
                for (const auto& kv : priv->chunks())
                    if (kv.second->modified && std::abs(kv.second->cx - (j.cx >> 4)) <= 3 && std::abs(kv.second->cz - (j.cz >> 4)) <= 3) {
                        auto copy = std::make_unique<Chunk>(*kv.second);
                        out.changed.push_back(std::move(copy));
                    }
                lastGenMs_ = (float)(nowMs() - t0);
                std::lock_guard<std::mutex> lock(mu_);
                if (j.epoch == epoch_) portalOuts_.push_back(std::move(out));
            } else if (j.kind == Job::Mesh) {
                MeshOut out;
                out.cx = j.cx, out.cz = j.cz;
                Chunk* c = priv->getChunk(j.cx, j.cz);
                if (c && canMesh(*priv, j.cx, j.cz)) {
                    buildChunkMesh(*priv, *c, out.mesh);
                    out.ok = true;
                }
                lastMeshMs_ = (float)(nowMs() - t0);
                ++doneMesh_;
                std::lock_guard<std::mutex> lock(mu_);
                if (j.epoch == epoch_) meshes_.push_back(std::move(out));
            }
            throttle(nowMs() - t0);
        }
    }

    std::mutex mu_;
    std::condition_variable cv_;
    std::thread thread_;
    bool quit_ = false;
    uint64_t epoch_ = 0;
    std::deque<Job> jobs_;
    std::vector<std::unique_ptr<Chunk>> gens_;
    std::deque<MeshOut> meshes_;
    std::vector<PortalOut> portalOuts_;
    std::vector<std::pair<int, int>> changed_;
    bool portalPending_ = false, portalHave_ = false;
    bool portalVoidFlag_ = false;  // 3.0.3: which portal block the pending/ready answer belongs to
    int portalTx_ = 0, portalTz_ = 0;
    Vec3 portalPos_;
    // Frame thread only (the lock is only for the sake of reset/drain calling in any order):
    std::unordered_set<int64_t> pendingGen_, pendingMesh_, synced_, failed_;
    int pendingGenCount_ = 0, pendingMeshCount_ = 0;
    const World* farWorld_ = nullptr;
    std::atomic<float> lastGenMs_{0}, lastMeshMs_{0};
    std::atomic<int> doneGen_{0}, doneMesh_{0};
};

inline std::atomic<double> FarWarm::restFrac_{0.4};

}  // namespace vc
