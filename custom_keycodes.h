/**
 * @file custom_keycodes.h
 * @brief Custom keycodes definitions for keyboard firmware
 * 
 * This file defines all custom keycodes used in the firmware beyond what QMK provides.
 * These include shortcuts, macros, and special functions implemented through custom handlers.
 */

#pragma once

/**
 * @enum custom_keycodes
 * @brief Enumeration of all custom keycodes for the keyboard
 * 
 * These keycodes extend the basic QMK functionality with custom behaviors
 * handled in process_record_user() and other processing functions.
 */
enum custom_keycodes {
    // Other custom keycodes
    SENTENCE_CASE_TOGGLE = SAFE_RANGE, /**< Toggles sentence case feature on/off */

    // SMTD keycodes
    SMTD_KEYCODES_BEGIN,         /**< Marker for start of SMTD keycodes */
    CKC_A,                       /**< Home row mod for 'A' key */
    CKC_R,                       /**< Home row mod for 'R' key */
    CKC_S,                       /**< Home row mod for 'S' key */
    CKC_T,                       /**< Home row mod for 'T' key */
    CKC_D,                       /**< Home row mod for 'D' key */
    CKC_H,                       /**< Home row mod for 'H' key */
    CKC_N,                       /**< Home row mod for 'N' key */
    CKC_E,                       /**< Home row mod for 'E' key */
    CKC_I,                       /**< Home row mod for 'I' key */
    CKC_O,                       /**< Home row mod for 'O' key */
    CYC_S,                       /**< Cycle through variations of  */
    SMTD_KEYCODES_END,           /**< Marker for end of SMTD keycodes */
    
    // Custom safe range for other modules
    NEW_SAFE_RANGE               /**< Starting point for other modules to define their keycodes */
};