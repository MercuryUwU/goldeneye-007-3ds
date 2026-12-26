// Play controls for GoldenEye 007 (USA): move with the stick, look with the
// second stick or by sliding on the touch screen, one button for each action.
//
// The game's own function (0x7F081974) reads the pad through one of its eight
// button styles and fills a list of wishes on its stack: how far to walk,
// side-step, turn and look up, whether to fire, use, change weapon and so on.
// ge_play_controls is called between that and the part that acts on the list,
// and writes the wishes for this layout. Everything after, speeds, collisions,
// the tank, the weapons, is the game's own.
#include <cstdint>
#include <cstring>

#include "recomp.h"
#include "controls.h"

namespace {

enum : uint32_t {   // N64 buttons, as main_3ds.cpp maps them
    BtnUse = 0x8000 | 0x0800,           // A, D-pad up
    BtnReload = 0x0002,                 // C-Left (Y): the game's use button reloads when there is nothing to use
    BtnNext = 0x0008 | 0x0100,          // C-Up (X), D-pad right
    BtnPrevious = 0x4000 | 0x0200,      // B, D-pad left
    BtnCrouch = 0x0400,                 // D-pad down
    BtnFire = 0x2000, BtnAim = 0x0010,  // Z, R
};

// The list's places on the function's stack.
enum : int32_t {
    kButtons = 0x1C8, kLastButtons = 0x1CC,
    kFire = 0x1B4, kUse = 0x1B0,
    kWalkByStick = 0x1AC, kSideByStick = 0x1A8, kTurnByStick = 0x1A4, kLookByStick = 0x1A0,
    kWalkButtons = 0x19C, kBackButtons = 0x198, kSideLeft = 0x194, kSideRight = 0x190,
    kAimEdges = 0x178,                  // eight floats: scrolling by the sight at the edge of the picture, the tank's turn
    kPreviousWeapon = 0x174, kNextWeapon = 0x170,
    kSight = 0x16C,                     // draw the sight
    kCrouch = 0x15C, kStand = 0x158, kLeanLeft = 0x154, kLeanRight = 0x150, kDetonate = 0x14C,
    kPitchNormal = 0x144, kLooking = 0x140,
    kSightX = 0x134, kSightY = 0x130, kTurn = 0x12C, kLook = 0x128, kSide = 0x124, kWalk = 0x120,
};

constexpr int32_t kPlayer = (int32_t)0x8007A0B0;        // pointer to the current player
constexpr int32_t kPads = (int32_t)0x800268C4;          // whose pad readings the game takes
constexpr int32_t kLivePads = (int32_t)0x80064F30;      // the real pads; a demo plays its own
constexpr int32_t kCamera = (int32_t)0x80036494;        // 0 or 4: the player's own eyes; else the mission's opening and ending
constexpr int32_t kTank = (int32_t)0x80036448;          // 1 while driving it
constexpr int32_t kFov = (int32_t)0x800232A8;           // pointer; +8 the vertical field of view, 60 without zoom
constexpr int32_t kPointerX = (int32_t)0x8002A908, kPointerY = (int32_t)0x8002A90C;
// In the player.
constexpr int32_t kCrouchPos = 0x9C, kAiming = 0x124, kYaw = 0x148, kPitch = 0x158, kCentring = 0x104;

constexpr float kDegreesPerPixel = 0.6f;
constexpr float kAimSlow = 0.5f;        // finer with the sight up
constexpr int kStickFull = 70;          // what the game takes as all the way

float get_f(uint8_t* rdram, int32_t a) { uint32_t w = (uint32_t)MEM_W(0, a); float f; std::memcpy(&f, &w, 4); return f; }
void put_f(uint8_t* rdram, int32_t a, float f) { uint32_t w; std::memcpy(&w, &f, 4); MEM_W(0, a) = (int32_t)w; }
float clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

}   // namespace

extern "C" void ge_play_controls(uint8_t* rdram, recomp_context* ctx) {
    if (MEM_W(0, kPads) != kLivePads) return;           // a demo: the recorded pad, the style it was recorded with
    const int32_t sp = (int32_t)ctx->r29, me = MEM_W(0, kPlayer);
    const uint32_t now = MEM_W(kButtons, sp) & 0xFFFF, fresh = now & ~(uint32_t)MEM_W(kLastButtons, sp);
    const bool aiming = MEM_W(kAiming, me) != 0, tank = MEM_W(0, kTank) == 1;
    GeLook look = ge_take_look();
    if (const int32_t camera = MEM_W(0, kCamera); camera != 0 && camera != 4) look = {};

    MEM_W(kWalkByStick, sp) = MEM_W(kSideByStick, sp) = MEM_W(kTurnByStick, sp) = MEM_W(kLookByStick, sp) = 1;
    MEM_W(kWalkButtons, sp) = MEM_W(kBackButtons, sp) = MEM_W(kSideLeft, sp) = MEM_W(kSideRight, sp) = 0;
    MEM_W(kLeanLeft, sp) = MEM_W(kLeanRight, sp) = 0;
    for (int i = 0; i < 6; i++) MEM_W(kAimEdges + i * 4, sp) = 0;
    MEM_W(kTurn, sp) = (int32_t)(look.stick_x * kStickFull);
    MEM_W(kLook, sp) = (int32_t)(look.stick_y * kStickFull) * (MEM_W(kPitchNormal, sp) != 0 ? -1 : 1);     // the game's own choice of up is undone: up looks up
    MEM_W(kSightX, sp) = MEM_W(kSightY, sp) = 0;        // the sight stays in the middle, the view moves
    MEM_W(kLooking, sp) = 1;
    MEM_W(kSight, sp) = 1;                              // always, not only while aiming: it shows where a slide points

    MEM_W(kFire, sp) = (now & BtnFire) != 0;
    if (MEM_W(kDetonate, sp) == 0) {
        MEM_W(kUse, sp) = (fresh & (BtnUse | BtnReload)) != 0;
        MEM_W(kNextWeapon, sp) = (fresh & BtnNext) != 0;
        MEM_W(kPreviousWeapon, sp) = (fresh & BtnPrevious) != 0;
    }
    const bool crouch = (fresh & BtnCrouch) != 0, low = MEM_W(kCrouchPos, me) != 2;
    MEM_W(kCrouch, sp) = crouch && !low;
    MEM_W(kStand, sp) = crouch && low;

    if (look.slide_x == 0 && look.slide_y == 0) return;
    // The slide turns the view by its length, less with a zoomed picture.
    const float zoom = clamp(get_f(rdram, MEM_W(0, kFov) + 8) / 60.0f, 0.05f, 1.0f);
    const float k = kDegreesPerPixel * zoom * (aiming ? kAimSlow : 1.0f);
    float yaw = get_f(rdram, me + kYaw) + look.slide_x * k;
    if (yaw < 0) yaw += 360.0f;
    if (yaw >= 360.0f) yaw -= 360.0f;
    put_f(rdram, me + kYaw, yaw);
    put_f(rdram, me + kPitch, clamp(get_f(rdram, me + kPitch) - look.slide_y * k, tank ? -20.0f : -89.0f, 89.0f));
    MEM_W(kCentring, me) = 0;
}

// The menus: the slide moves the pointer, a tap chooses. The picture is
// 440x330 there, the touch screen 320x240.
extern "C" void ge_menu_pointer(uint8_t* rdram) {
    if (MEM_W(0, kPads) != kLivePads) return;
    const GeLook look = ge_take_look();
    put_f(rdram, kPointerX, get_f(rdram, kPointerX) + look.slide_x * 1.6f);
    put_f(rdram, kPointerY, get_f(rdram, kPointerY) + look.slide_y * 1.6f);
    if (look.tap) ge_press_a();
}
