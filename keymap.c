#include QMK_KEYBOARD_H
#include "keymaps.h"
#include "custom_keycodes.h"

#include "quantum.h"
#include "action_layer.h"
#include "print.h"
#include <string.h>

#include "features/sentence_case.h"
#include "features/rgb_indicators.h"

/* The following files are meant to be included directly in keymap.c 
*  We do this to trick the compiler into treating them as if they were defined in this file, as the
*  parent modules will complain if they're defined elsewhere.
*/
#include "features/sentence_case_press_impl.h" // Include the sentence case press implementation

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  return process_record_sentence_case(keycode, record);
}

// Caps extend key resolves as a hold as soon as another key is pressed, like
// kmonad's tap-hold-next, so the next keystroke isn't stalled by the tapping term.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
  return keycode == CAPS_EXT;
}

#ifdef RGB_MATRIX_ENABLE
// Main RGB function that QMK will look for - calls our implementation
bool rgb_matrix_indicators_user(void) {
    return rgb_indicators_implementation();
}
#endif

void keyboard_post_init_user(void) {
    debug_enable   = false;   // master debug switch
    debug_matrix   = false;  // raw switch-matrix events
    debug_keyboard = false;   // uncomment if you want keycode-by-keycode logs
}
