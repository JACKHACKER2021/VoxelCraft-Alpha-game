#!/bin/sh
# Regenerates the readable contents files in every language for both editions.
# Run from the repository root after building the host objects (build/obj, build/objp).
set -e
for E in p n; do
  if [ $E = p ]; then O=$(ls build/objp/*.o | grep -v -E "test_|main\.o"); D="-DVC_PREVIEW"; OUT=app/src/preview/assets
  else O=$(ls build/obj/*.o | grep -v -E "test_|main\.o"); D=""; OUT=app/src/normal/assets; fi
  g++ -std=c++17 -O1 $D -Iapp/src/main/cpp -Itests -isystem build/tests/include tests/tools/gen_contents.cpp tests/renderer_stub.cpp $O -o build/tests/gen_$E -lz -lpthread
  mkdir -p $OUT
  ./build/tests/gen_$E $OUT/CTI_ME_OBSAH_HRY.txt tests/tools/contents_head_cs.txt 1
  for l in "en 0" "es 2" "ru 3" "de 4"; do set -- $l
    ./build/tests/gen_$E $OUT/READ_ME_GAME_CONTENTS_$1.txt tests/tools/contents_head_$1.txt $2
  done
done
