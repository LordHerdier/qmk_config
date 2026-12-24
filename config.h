// --- config.h ---
#pragma once

#undef TAPPING_TERM

#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD

#define TAPPING_TERM 200 // adjust this if you get accidental home row mod activations
#define MANUFACTURER "Glorious"
#define MAX_DEFERRED_EXECUTORS 10

// Lets get_hold_on_other_key_press() in keymap.c apply to the caps extend key only
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Mod-taps pressed within this many ms of the previous key press resolve as taps (stops rolls misfiring)
#define FLOW_TAP_TERM 120
