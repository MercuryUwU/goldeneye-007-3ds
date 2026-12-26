// What the console gives the game's controls beyond the N64 pad.
#pragma once
struct GeLook {
    float stick_x = 0, stick_y = 0;     // the C-Stick, -1..1, up positive
    float slide_x = 0, slide_y = 0;     // the finger's slide since the last call, pixels, down positive
    bool tap = false;                   // the finger tapped the pad
};
GeLook ge_take_look();
void ge_press_a();                      // a tap in a menu: A, for a moment
