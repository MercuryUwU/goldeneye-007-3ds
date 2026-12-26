#!/bin/bash
# Recompiles the game's code: tools/*.txt -> config/ge.syms.toml -> build/RecompiledFuncs
cd "$(dirname "$0")"; python3 tools/gen_syms.py && rm -f build/RecompiledFuncs/*; mkdir -p build/RecompiledFuncs; cd config
JTBL_VRAM=0x80020D90 JTBL_ROM=0xC00000 ../lib/N64ModernRuntime/N64Recomp/build/N64Recomp ge.toml 2>&1
bash ../tools/preempt_checks.sh ../build/RecompiledFuncs
