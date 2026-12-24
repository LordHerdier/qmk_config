/**
 * @file keymaps.h
 * @brief Keyboard keymap and layer definitions
 *
 * This file defines the complete keyboard mapping structure, including:
 * - Layer definitions and their organization
 * - Key assignments for each layer
 * - Special key behaviors like tap dance
 *
 * The keyboard uses multiple layers to extend functionality beyond what's physically available,
 * with the base layer using Colemak layout for improved ergonomics.
 */

#pragma once

#include QMK_KEYBOARD_H
#include "custom_keycodes.h"
#include "layers.h"

// Left-hand home row mod keys
#define HOME_A LGUI_T(KC_A)
#define HOME_R LALT_T(KC_R)
#define HOME_S LSFT_T(KC_S)
#define HOME_T LCTL_T(KC_T)
#define HOME_D LT(_NAV, KC_D)

// Right-hand home row mod keys
#define HOME_H LT(_NAV, KC_H)
#define HOME_N RCTL_T(KC_N)
#define HOME_E RSFT_T(KC_E)
#define HOME_I LALT_T(KC_I)
#define HOME_O RGUI_T(KC_O)

// Caps Lock: tap for Caps Lock, hold for the extend layer (ported from kmonad)
#define CAPS_EXT LT(_EXT, KC_CAPS)

/**
 * @brief Complete keymap definition across all layers
 *
 * Each layer provides a complete mapping of the keyboard matrix.
 * Layers are accessed through layer switching keycodes or layer-tap keys.
 */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  /**
   * Base Layer: Colemak Layout (_BL)
   *
   * Primary typing layer with Colemak layout for improved ergonomics
   * Also includes function keys, navigation controls, and numpad access
   *
   * Notable keys:
   * - CYC_S: Cycle sequence: semicolon (;) -> colon (:) -> hash (#) -> semicolon (;) -> ...
   * - CAPS_EXT: Tap for Caps Lock, hold for the extend layer
   * - HOME_A, HOME_R, HOME_S, HOME_T, HOME_D: Home row modifier keys for left hand
   * - HOME_H, HOME_N, HOME_E, HOME_I, HOME_O: Home row modifier keys for right hand
   * - RGB controls: Adjusts RGB lighting
   */
[_BL] = LAYOUT(
  KC_ESC,     KC_F1,    KC_F2,    KC_F3,   KC_F4,   KC_F5,  KC_F6,  KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_PSCR,  KC_DEL,   KC_INS,   KC_PGUP,  KC_PGDN,
  KC_GRV,     KC_1,     KC_2,     KC_3,    KC_4,    KC_5,   KC_6,   KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS,
  KC_TAB,     KC_Q,     KC_W,     KC_F,    KC_P,    KC_G,   KC_J,   KC_L,     KC_U,     KC_Y,     KC_SCLN,  KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS,
  CAPS_EXT,   HOME_A,    HOME_R,    HOME_S,   HOME_T,   HOME_D,  HOME_H,  HOME_N,    HOME_E,    HOME_I,    HOME_O,    KC_QUOT,  KC_ENT,             KC_P4,    KC_P5,    KC_P6,
  KC_LSFT,    KC_Z,     KC_X,     KC_C,    KC_V,    KC_B,   KC_K,   KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    KC_P1,    KC_P2,    KC_P3,    KC_PENT,
  KC_LCTL,    KC_LGUI,  KC_LALT,           KC_SPC,                            KC_RWIN,  MO(_FL),  KC_APP,  KC_LEFT,  KC_DOWN,  KC_RGHT,                      KC_P0,    KC_PDOT),

  /**
   * QWERTY Layer (_QW)
   *
   * Standard QWERTY layout for compatibility or when needed
   * Shares most modifier and special keys with the base layer
   */
[_QW] = LAYOUT(
  KC_ESC, KC_F1,   KC_F2,   KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_PSCR,  KC_DEL,   KC_INS,   KC_PGUP,  KC_PGDN,
  KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS,
  KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS,
  KC_LCAP,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,   KC_P4,    KC_P5,    KC_P6,
  KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    KC_P1,    KC_P2,    KC_P3,    KC_PENT,
  KC_LCTL,  KC_LGUI,  KC_LALT,                      KC_SPC,                                 KC_RALT,  MO(_FL),  KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,    KC_PDOT),

  /**
   * Function Layer (_FL)
   *
   * Provides access to system controls, media keys, and special functions
   * Accessible from most other layers as a momentary toggle
   *
   * Notable keys:
   * - QK_BOOT: Resets the keyboard for flashing new firmware
   * - TO/TG layer keys: Switches to or toggles specified layers
   * - RGB controls: Adjusts RGB lighting behavior
   * - SENTENCE_CASE_TOGGLE: Toggles automatic capitalization after periods
   */
[_FL] = LAYOUT(
  QK_BOOT,  KC_MYCM,  KC_WHOM,  KC_CALC,  KC_MSEL,  KC_MPRV,  KC_MRWD,  KC_MPLY,  KC_MSTP,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,   QK_LOCK,  _______,   _______,   _______, DT_PRNT,
  _______,  TO(_BL),  TO(_QW),  TO(_RG),  TG(_NM),  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,  _______,   DT_UP,
  _______,  _______,  _______,  _______,  DM_PLY1,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,  _______,  DT_DOWN,
  KC_CAPS,  DM_REC1,  DM_RSTP,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,             _______,  _______,  _______,
  SENTENCE_CASE_TOGGLE,  RM_HUEU,  RM_HUED,  RM_SPDD,  RM_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  RM_VALU,             _______,  _______,  _______,  _______,
  _______,  UC_WIN,   _______,                      _______,                                _______,  _______,  _______,  RM_PREV,   RM_VALD,  _______,  _______,  _______),

  /**
   * RGB Control Layer (_RG)
   *
   * Dedicated layer for controlling RGB lighting effects
   * Provides comprehensive access to all RGB adjustment features
   *
   * Key functions:
   * - RM_TOGG: Toggles RGB lighting on/off
   * - RM_HUEU/HUD: Increases/decreases hue
   * - RM_SATU/SAD: Increases/decreases saturation
   * - RM_VALU/VAD: Increases/decreases brightness
   * - RGB_M_*: Switches between different RGB animation modes
   */
[_RG] = LAYOUT(
  KC_ESC, RM_TOGG, RM_HUEU,  RM_HUED,  RM_SATU,  RM_SATD,  RM_VALU,  RM_VALD,  RGB_M_P,  RGB_M_B,  RGB_M_SW, RGB_M_SN, _______,   _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,             _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,  _______,
  _______,  UC_WIN,   _______,                      _______,                                _______,  MO(_FL),  _______,  _______,   _______,  _______,  _______,  _______),

  /**
   * No Mod Layer (_NM)
   *
   * Similar to the base Colemak layer but with standard keys instead of custom ones
   * Useful for applications that behave differently with modifiers or custom keys
   *
   * This layer uses standard key definitions without the custom behavior of CKC_* keys
   */
[_NM] = LAYOUT(
  KC_ESC, KC_F1,    KC_F2,    KC_F3,   KC_F4,   KC_F5,  KC_F6,  KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_PSCR,  KC_DEL,   KC_INS,   KC_PGUP,  KC_PGDN,
  KC_GRV,     KC_1,     KC_2,     KC_3,    KC_4,    KC_5,   KC_6,   KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_NUM,   KC_PSLS,  KC_PAST,  KC_PMNS,
  KC_TAB,     KC_Q,     KC_W,     KC_F,    KC_P,    KC_G,   KC_J,   KC_L,     KC_U,     KC_Y,     KC_SCLN,  KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_P7,    KC_P8,    KC_P9,    KC_PPLS,
  CAPS_EXT,   KC_A,     KC_R,     KC_S,    KC_T,    KC_D,   KC_H,   KC_N,     KC_E,     KC_I,     KC_O,     KC_QUOT,  KC_ENT,   KC_P4,    KC_P5,    KC_P6,
  KC_LSFT,    KC_Z,     KC_X,     KC_C,    KC_V,    KC_B,   KC_K,   KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    KC_P1,    KC_P2,    KC_P3,    KC_PENT,
  KC_LCTL,    KC_LGUI,  KC_LALT,           KC_SPC,                            KC_RALT,  MO(_FL),  TO(_BL),  KC_LEFT,  KC_DOWN,  KC_RGHT,                      KC_P0,    KC_PDOT),

/**
 * Navigation Layer (_NAV)
 *
 * Provides enhanced text navigation and selection capabilities
 * Primarily used for cursor movement and text selection
 *
 * Notable keys:
 * - SELECT_WORD: Selects the current word under cursor
 * - SELECT_LINE: Selects the entire current line
 * - SELECT_WORD_BACK: Selects the previous word
 * - Cursor movement keys in both home row and arrow key positions
 */
[_NAV] = LAYOUT(
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,          KC_TRNS,  KC_TRNS,  KC_TRNS,  MS_ACL2,
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,          KC_TRNS,  KC_TRNS,  KC_TRNS,  MS_ACL1,
  KC_TRNS,  KC_TRNS,  SELECT_WORD,  KC_UP,  KC_TRNS, KC_TRNS,  KC_TRNS,  SELECT_LINE,  KC_UP,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,      MS_BTN1,  MS_UP,    MS_BTN2,  MS_ACL0,
  KC_TRNS,  KC_UP,    KC_LEFT,    KC_DOWN,  KC_RGHT, KC_TRNS,  KC_TRNS,  KC_LEFT,  KC_DOWN,  KC_RIGHT,    KC_UP,  KC_TRNS,                            KC_TRNS,  MS_LEFT,  MS_DOWN,  MS_RGHT,
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, SELECT_WORD_BACK,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,           MS_BTN3,  KC_TRNS,  KC_TRNS,
  KC_TRNS,  KC_TRNS,  KC_TRNS,                     KC_TRNS,                                KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,  KC_TRNS,       KC_TRNS,  KC_TRNS),

/**
 * Extend Layer (_EXT)
 *
 * Ported from the kmonad "extend" layer: hold Caps Lock for a nav/editing
 * cluster under the right hand. Same inverted-T as the nav layer. The left
 * hand is transparent, so home-row mods still apply (Caps+T for Ctrl,
 * Caps+S for Shift) for word-wise motion and selection.
 *
 *   top row:    Ins   Home  Up    End    Del
 *   home row:   Esc   Left  Down  Right  Bksp
 *   bottom row: Enter PgUp  PgDn  Tab    Shift+Tab
 */
[_EXT] = LAYOUT(
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, KC_TRNS,  KC_INS,   KC_HOME,  KC_UP,    KC_END,   KC_DEL,   KC_TRNS,  KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, KC_TRNS,  KC_ESC,   KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_BSPC,  KC_TRNS,  KC_TRNS,             KC_TRNS,  KC_TRNS,  KC_TRNS,
  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS, KC_TRNS,  KC_ENT,   KC_PGUP,  KC_PGDN,  KC_TAB,   S(KC_TAB),KC_TRNS,  KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
  KC_TRNS,  KC_TRNS,  KC_TRNS,                     KC_TRNS,                                KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,   KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS)
};
