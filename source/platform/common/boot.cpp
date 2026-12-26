// GoldenEye 007 (USA): what the ROM's own start-up code does before the game's
// first thread, done here instead. The original maps its code at 0x70000000 and
// 0x7F000000 through the TLB and unpacks its data segment with code it moves
// into place first; the recompiled code needs only the unpacked data.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <vector>

#include "recomp.h"
#include "funcs.h"
#include "librecomp/overlays.hpp"
#include "recomp_overlays.inl"
#include "miniz/miniz_tinfl.h"

namespace {
constexpr uint32_t kDataVram = 0x80020D90;      // the packed data in the first 1 MB copied from the ROM
constexpr uint32_t kDataSize = 0x3C550;         // unpacked: .data and .rodata
constexpr uint32_t kPackedSize = 0x33590 - 0x21990;
constexpr uint32_t kClearEnd = 0x80200000;
}

void ge_register_overlays() {
    recomp::overlays::register_overlays({section_table, num_sections, num_sections},
                                        {overlay_sections_by_index, std::size(overlay_sections_by_index)});
}

void ge_on_init(uint8_t*, recomp_context*) {
    for (size_t s = 0; s < num_sections; s++)
        for (size_t f = 0; f < section_table[s].num_funcs; f++)
            recomp::overlays::add_loaded_function((int32_t)(section_table[s].ram_addr + section_table[s].funcs[f].offset),
                                                  section_table[s].funcs[f].func);
}

extern "C" void ge_entrypoint(uint8_t* rdram, recomp_context* ctx) {
    std::vector<uint8_t> packed(kPackedSize), data(kDataSize);
    for (uint32_t i = 0; i < kPackedSize; i++) packed[i] = MEM_BU(i, (gpr)(int32_t)kDataVram);
    // Rare's 0x1172 header, then a raw deflate stream.
    const size_t got = tinfl_decompress_mem_to_mem(data.data(), data.size(), packed.data() + 2, packed.size() - 2, 0);
    if (packed[0] != 0x11 || packed[1] != 0x72 || got != kDataSize) {
        fprintf(stderr, "The ROM's data did not unpack (%zu bytes)\n", got);
        std::exit(EXIT_FAILURE);
    }
    for (uint32_t i = 0; i < kDataSize; i++) MEM_B(i, (gpr)(int32_t)kDataVram) = data[i];
    for (uint32_t a = kDataVram + kDataSize; a < kClearEnd; a += 4) MEM_W(0, (gpr)(int32_t)a) = 0;

    osInitialize_recomp(rdram, ctx);
    // The first thread, with the original's stack and priority.
    ctx->r29 = (gpr)(int32_t)0x803AB3D0;
    ctx->r4 = (gpr)(int32_t)0x8005D640;
    ctx->r5 = 3;
    ctx->r6 = (gpr)(int32_t)0x7000089C;
    ctx->r7 = 0;
    MEM_W(0x10, ctx->r29) = (int32_t)(0x803AB950u + 0x8000u - 8u);
    MEM_W(0x14, ctx->r29) = 10;
    osCreateThread_recomp(rdram, ctx);
    ctx->r4 = (gpr)(int32_t)0x8005D640;
    osStartThread_recomp(rdram, ctx);
}
