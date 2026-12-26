#!/bin/bash
export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}; export DEVKITARM=$DEVKITPRO/devkitARM; cd "$(dirname "$0")"; B=$DEVKITPRO/tools/bin
[ -d build-3ds ] || cmake -S platform/3ds -B build-3ds -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=$PWD/lib/rt64-3ds/cmake/devkitARM-3ds.cmake -DPICASSO_EXE=$B/picasso -DBIN2S_EXE=$B/bin2s -DSMDHTOOL_EXE=$B/smdhtool -DTDSXTOOL_EXE=$B/3dsxtool -DBANNERTOOL_EXE=$(command -v bannertool || echo /tmp/bannertool) -DMAKEROM_EXE=$(command -v makerom || echo /tmp/makerom) > /tmp/cm3.log 2>&1 || tail -20 /tmp/cm3.log
cmake --build build-3ds "$@" 2>&1 | grep -E "error|undefined|FAILED|ninja:|multiple def|overflow" | head -40; ls -la build-3ds/*.3dsx build-3ds/*.cia 2>/dev/null
