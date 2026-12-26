// GoldenEye 007 (USA), recompiled from scratch: Nintendo 3DS entry point (rt64-3ds).
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <dirent.h>
#include <strings.h>

#include <3ds.h>

#include "recomp3ds.h"
#include "aspmain_hle.h"
#include "librecomp/rsp.hpp"
#include "librecomp/game.hpp"
#include "librecomp/overlays.hpp"
#include "ultramodern/ultra64.h"
#include "../common/controls.h"

extern "C" void ge_entrypoint(uint8_t* rdram, recomp_context* ctx);
extern RspUcodeFunc ge_audio_ucode;
void ge_register_overlays();
void ge_on_init(uint8_t* rdram, recomp_context* ctx);

namespace {

using namespace recomp3ds;
// The layout is in platform/common/controls.cpp; these are the N64 buttons it
// and the game's menus read. L, R and ZR fire, ZL aims.
const ButtonMap kButtons[] = {
    { KEY_A, N64_A }, { KEY_B, N64_B }, { KEY_START, N64_START },
    { KEY_L | KEY_R | KEY_ZR, N64_Z }, { KEY_ZL, N64_R },
    { KEY_X, N64_CUP }, { KEY_Y, N64_CLEFT },
    { KEY_DUP, N64_DUP }, { KEY_DDOWN, N64_DDOWN }, { KEY_DLEFT, N64_DLEFT }, { KEY_DRIGHT, N64_DRIGHT },
};

const MenuDefault kDefaults[] = {
    { "separation", 0 },          // 3D off until the player raises the slider row
    { "stick_deadzone", 12 },
    { "cstick_deadzone", 20 },
    { "frame_cap", 0 },           // the game already draws at 60
    { "screen_size", 1 },         // 4:3, as the game was made; the panel button goes on to Full
};

RspUcodeFunc* get_rsp_microcode(const OSTask* task) {
    switch (task->t.type) {
        case M_AUDTASK: return ge_audio_ucode;
        default:
            fprintf(stderr, "Unknown task: %" PRIu32 "\n", task->t.type);
            return nullptr;
    }
}

std::string get_game_thread_name(const OSThread* t) {
    return "[Game] " + std::to_string(t->id);
}

using rt64_3ds::ProjKind;
using rt64_3ds::StereoClass;
// Every perspective draw is the world; orthographic draws are the HUD.
const rt64_3ds::StereoRule kRules[] = {
    { 0, 0, ProjKind::Perspective, StereoClass::World },
    { 0xFFFFFFFF, 0xFFFFFFFF, ProjKind::Perspective, StereoClass::World },
};

// ---- ROM finder: any GoldenEye 007 (USA) dump (z64/v64/n64, any name) in
// the usual folders is copied to sdmc:/3ds/GoldenEye007/goldeneye.n64.us.z64 in
// big-endian order.
const char* kDir = "sdmc:/3ds/GoldenEye007";
const char* kTarget = "sdmc:/3ds/GoldenEye007/goldeneye.n64.us.z64";

int rom_order(const uint8_t* h) {
    if (h[0] == 0x80 && h[1] == 0x37 && h[2] == 0x12 && h[3] == 0x40) return 0;   // z64
    if (h[0] == 0x37 && h[1] == 0x80 && h[2] == 0x40 && h[3] == 0x12) return 1;   // v64
    if (h[0] == 0x40 && h[1] == 0x12 && h[2] == 0x37 && h[3] == 0x80) return 2;   // n64
    return -1;
}
void to_z64(uint8_t* b, size_t n, int order) {
    if (order == 1) for (size_t i = 0; i + 1 < n; i += 2) std::swap(b[i], b[i + 1]);
    else if (order == 2) for (size_t i = 0; i + 3 < n; i += 4) { std::swap(b[i], b[i + 3]); std::swap(b[i + 1], b[i + 2]); }
}
// Game code NGEE (GoldenEye 007, USA), revision 0, 12 MB.
bool is_game(const char* path, int* order_out) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    uint8_t h[0x40];
    bool ok = fread(h, 1, sizeof(h), f) == sizeof(h);
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fclose(f);
    if (!ok || size != 0xC00000) return false;
    int o = rom_order(h);
    if (o < 0) return false;
    to_z64(h, sizeof(h), o);
    if (memcmp(h + 0x3B, "NGEE", 4) != 0 || h[0x3F] != 0) return false;
    *order_out = o;
    return true;
}
bool copy_rom(const char* src, int order) {
    FILE* in = fopen(src, "rb");
    if (!in) return false;
    FILE* out = fopen(kTarget, "wb");
    if (!out) { fclose(in); return false; }
    static uint8_t buf[0x10000];
    size_t n;
    bool ok = true;
    while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
        to_z64(buf, n, order);
        if (fwrite(buf, 1, n, out) != n) { ok = false; break; }
    }
    fclose(in); fclose(out);
    if (!ok) remove(kTarget);
    return ok;
}
void find_rom() {
    mkdir("sdmc:/3ds", 0777);
    mkdir(kDir, 0777);
    mkdir("sdmc:/3ds/GoldenEye007/saves", 0777);
    int order;
    if (is_game(kTarget, &order) && order == 0) return;
    const char* dirs[] = { "sdmc:/3ds/GoldenEye007", "sdmc:/3ds/goldeneye", "sdmc:/roms/n64", "sdmc:/roms/N64", "sdmc:/roms",
                           "sdmc:/n64", "sdmc:/N64", "sdmc:/3ds", "sdmc:/" };
    for (const char* d : dirs) {
        DIR* dir = opendir(d);
        if (!dir) continue;
        while (struct dirent* e = readdir(dir)) {
            const char* dot = strrchr(e->d_name, '.');
            if (!dot || (strcasecmp(dot, ".z64") && strcasecmp(dot, ".n64") && strcasecmp(dot, ".v64") && strcasecmp(dot, ".rom") && strcasecmp(dot, ".bin")))
                continue;
            std::string p = std::string(d) + (d[strlen(d) - 1] == '/' ? "" : "/") + e->d_name;
            if (p == kTarget) continue;
            if (is_game(p.c_str(), &order)) {
                closedir(dir);
                if (order == 0 && strcmp(d, kDir) == 0) { rename(p.c_str(), kTarget); return; }
                copy_rom(p.c_str(), order);
                return;
            }
        }
        closedir(dir);
    }
}

#ifdef GE_TEST
// ge_test.txt beside the ROM: "stage <number>" starts in that mission.
extern "C" int ge_test_stage;
void read_test_file() {
    FILE* f = fopen("sdmc:/3ds/GoldenEye007/ge_test.txt", "r");
    if (!f) return;
    char key[16];
    int v;
    while (fscanf(f, "%15s %i", key, &v) == 2) if (!strcmp(key, "stage")) ge_test_stage = v;
    fclose(f);
}
#endif

}   // namespace

// controls.cpp asks from the game's thread.
GeLook ge_take_look() {
    static u64 last = 0;
    GeLook l;
    const recomp3ds::TouchAim t = recomp3ds::touch_aim_take();
    const u64 now = svcGetSystemTick();
    // The first look after a pause or a cutscene drops what was slid meanwhile.
    if (now - last < SYSCLOCK_ARM11 / 4) { l.slide_x = t.dx; l.slide_y = t.dy; l.tap = t.tap; }
    last = now;
    recomp3ds::input_get_right_stick(&l.stick_x, &l.stick_y);
    if (recomp3ds::look_flipped()) l.stick_y = -l.stick_y;
    return l;
}
void ge_press_a() { recomp3ds::input_press(N64_A, 100); }

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    find_rom();
#ifdef GE_TEST
    read_test_file();
#endif
    recomp3ds::input_set_cstick_buttons(false);         // it looks around

    recomp3ds::GameDesc desc{};
    desc.game_id = u8"goldeneye.n64.us";
    desc.sd_dir = "GoldenEye007";
    desc.rom_hint = "Put your GoldenEye 007 (USA) ROM\n(.z64/.v64/.n64, any name) in sdmc:/3ds/GoldenEye007/\nor sdmc:/roms/n64/.";
    recomp::Version::from_string("1.0.0", desc.project_version);
    desc.mods_folder = false;
    desc.entry = recomp::GameEntry{
        .rom_hash = 0x639ece0bc88c6e4aULL,
        .internal_name = "GOLDENEYE",
        .display_name = "GoldenEye 007",
        .game_id = u8"goldeneye.n64.us",
        .mod_game_id = "goldeneye",
        .save_type = recomp::SaveType::AllowAll,
        .thumbnail_bytes = {},
        .is_enabled = false,
        .decompression_routine = nullptr,
        .has_compressed_code = false,
        .entrypoint_address = (gpr)(int32_t)0x80000400,
        .entrypoint = ge_entrypoint,
        .on_init_callback = ge_on_init,
    };
    desc.rsp.get_rsp_microcode = get_rsp_microcode;
    desc.register_overlays = ge_register_overlays;
    desc.get_game_thread_name = get_game_thread_name;
    desc.rom_room_mb = 12;

    desc.render.game_name = "GoldenEye 007 v1.0";
    desc.panel_color = 0x2A2118;
    desc.panel_hint = "slide to aim";
    desc.panel_aim = true;
    desc.render.gbi = rt64_3ds::Gbi::F3DGolden;
    desc.render.vi_width = 320;
    desc.render.vi_height = 240;
    desc.render.follow_vi = true;               // 320x240 in play, 440x330 menus
    desc.render.follow_vi_height = true;
    desc.render.rules = kRules;
    desc.render.rule_count = sizeof(kRules) / sizeof(kRules[0]);
    desc.render.unclassified_persp = StereoClass::World;
    desc.render.unclassified_ortho = StereoClass::Hud;
    desc.render.crosshair_row = false;
    desc.render.early_drawn = true;
    desc.render.rect_exact_point = false;
    desc.render.fill_clear_texels = true;
    desc.render.rect_whole_pixels = true;
    desc.no_wide_size = true;
    desc.render.edge_trim = 1;
    desc.render.smooth_small_rects = true;

    // The audio task is an early build of libaudio's aspMain: the CPU
    // interpreter matches the recompiled microcode bit for bit on captured
    // tasks (tools/naudio_test, HLE_GOLDENEYE=1).
    recomp3ds::aspmain_hle_set_goldeneye(true);
    desc.audio_hle = true;
    desc.audio_hle_family = recomp3ds::AudioHle::Aspmain;
    desc.audio_margin_frames = 4;

    desc.button_map = kButtons;
    desc.button_map_count = sizeof(kButtons) / sizeof(kButtons[0]);
    desc.menu_defaults = kDefaults;
    desc.menu_default_count = sizeof(kDefaults) / sizeof(kDefaults[0]);
    return recomp3ds::run(desc);
}
