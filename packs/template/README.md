# Pack template

Copy this folder to `VoxelCraft/packs/my_pack/` on the device, rename it, edit
manifest.json, and enable it in the game under Packs & add-ons. Enabled packs
are applied top to bottom; a later pack wins a conflict.

- `portals.json` - portal links: which portal block leads between which
  dimensions and the coordinate scale. The game ships the Nether (1:8) and the
  Crimson Void (1:1) links; your pack can change them, add its own with a mod
  block (`"namespace:id"`), or switch one off with `"enabled": false`.
- `dimensions/overworld.json` - terrain settings. A key replaces the same key
  from earlier packs. The special `add_ores` list APPENDS ores instead of
  replacing the whole `ores` list.
- `biomes/*.json` - one biome per file, merged by `id`;
  `"enabled": false` removes a biome from earlier packs.
- `recipes/*.json` - crafting, smelting and fuels.

Anything wrong (an unknown block, an unknown dimension, a key the game does
not know) shows as a warning in the pack list. Every world keeps the settings
it was created with, so editing a pack never breaks an old save - changes
apply to worlds created after the edit.

See docs/packs.md in the repository for the full reference.
