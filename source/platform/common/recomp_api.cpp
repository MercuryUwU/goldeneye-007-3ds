// Library functions the recompiler leaves to the host that the shared runtime
// does not have, for GoldenEye 007 (USA).
#include <cstdint>
#include <cstring>

#include "recomp.h"

extern "C" void recomp_syscall_handler(uint8_t*, recomp_context*, int32_t) {}

// The game looks for a developer's command line in the last page of a 16 MB
// cartridge, but only on development hardware: a retail cartridge has none.
extern "C" void osPiReadIo_recomp(uint8_t* rdram, recomp_context* ctx) {
    MEM_W(0, ctx->r5) = 0;
    ctx->r2 = 0;
}
extern "C" { int ge_test_stage = -1; }

// Code pages are not mapped here: nothing to unmap, no TLB to read.
extern "C" void osUnmapTLB_recomp(uint8_t*, recomp_context*) {}
extern "C" void __osGetTLBHi_recomp(uint8_t*, recomp_context* ctx) { ctx->r2 = 0; }

// The RDP's clock counters (the profiler reads them).
extern "C" void osDpGetCounters_recomp(uint8_t* rdram, recomp_context* ctx) {
    for (int i = 0; i < 4; i++) MEM_W(i * 4, ctx->r4) = 0;
}

extern "C" void __ll_to_d_recomp(uint8_t*, recomp_context* ctx) {
    const int64_t v = (int64_t)(((uint64_t)(uint32_t)ctx->r4 << 32) | (uint32_t)ctx->r5);
    ctx->f0.d = (double)v;
}
extern "C" void __osContAddressCrc_recomp(uint8_t*, recomp_context* ctx) { ctx->r2 = 0; }
