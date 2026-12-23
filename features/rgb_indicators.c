/**
 * @file rgb_indicators.c
 * @brief Implementation of RGB indicator functionality for visual keyboard status
 * 
 * This module configures RGB LEDs to provide visual feedback about:
 * - Current active layer
 * - Caps Lock state
 * 
 * The RGB indicators provide a quick visual reference for the current keyboard state,
 * making it easier to identify which layer is active and key system states.
 */

#include "quantum.h"
#include "layers.h"
#include "config.h"

#ifdef RGB_MATRIX_ENABLE
/**
 * @brief Main implementation for RGB indicator functionality
 * 
 * This function is called by rgb_matrix_indicators_user() in keymap.c to
 * configure RGB LEDs based on current keyboard state.
 * 
 * @return bool Returns false to allow RGB matrix effects to continue processing
 */
bool rgb_indicators_implementation(void) {
  // ------------- Layer state indicators -------------
  // Get the current active layer
  layer_state_t st = layer_state;
  uint8_t layer = biton32(st); // Find the highest active layer

  // 1) Clear grave key and number row (keys 18-28) and Caps key (54)
  // This ensures we start with a clean slate for our indicators
  for (uint8_t i = 18; i <= 28; i++) {
      rgb_matrix_set_color(i, 0, 0, 0);
  }
  rgb_matrix_set_color(54, 0, 0, 0);

  // 2) Caps Lock indicator handling
  // Check host LED state and indicate Caps Lock status with the Caps key LED
  if (host_keyboard_led_state().caps_lock) {
      // Pure white at full brightness when Caps Lock is on
      HSV hsv_caps = { .h = 0, .s = 0, .v = 255 };
      RGB rgb_caps = hsv_to_rgb(hsv_caps);
      rgb_matrix_set_color(54, rgb_caps.r, rgb_caps.g, rgb_caps.b);
  }

  // 3) Function layer (layer 10) indicator on grave key (index 18)
  if (layer == _FL) {
      // White indicator for function layer on the grave key
      HSV hsv = { .h = 0, .s = 0, .v = 255 };
      RGB rgb = hsv_to_rgb(hsv);
      rgb_matrix_set_color(18, rgb.r, rgb.g, rgb.b);
      return false;
  }

  // 4) Layers 0-4 indicators
  // Display the active layer using a key in the number row
  // Each layer gets a different color with hue based on layer number
  if (layer <= 4) {
      uint8_t idx = 19 + layer; // Calculate which key to light (1-5 keys)
      HSV hsv = { .h = layer * 50, .s = 255, .v = 120 }; // Different hue for each layer
      RGB rgb = hsv_to_rgb(hsv);
      rgb_matrix_set_color(idx, rgb.r, rgb.g, rgb.b);
  }

  return false; // Allow other RGB effects to continue processing
}
#endif 
