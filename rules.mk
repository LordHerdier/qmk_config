############################
# QMK FIRMWARE CONFIG
############################

# === CUSTOM FEATURES AND SOURCE FILES ===
# Add custom C files to be compiled
SRC += features/sentence_case.c      # Sentence case implementation
SRC += features/rgb_indicators.c     # RGB lighting status indicators

# === CORE QMK FEATURES ===
# CAPS_WORD_ENABLE: Type words in all caps by tapping shift+shift
# This also automatically shifts - to _ so you can type things like EXAMPLE_TEXT easily
# See https://docs.qmk.fm/features/caps_word
CAPS_WORD_ENABLE = yes
#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD # Enable this to make both shift keys activate caps word

# SENTENCE_CASE_ENABLE: Automatically capitalize first letter of sentences
SENTENCE_CASE_ENABLE = yes

# DYNAMIC_TAPPING_TERM_ENABLE: Adjust tapping term at runtime with DT_PRNT, DT_UP, and DT_DOWN (see keymaps.c for usage)
DYNAMIC_TAPPING_TERM_ENABLE = yes

# DEFERRED_EXEC_ENABLE: Allow functions to be executed after a delay
DEFERRED_EXEC_ENABLE = yes

# MOUSEKEY_ENABLE: Enable to allow keyboard to send mouse movements (See Nav Layer)
MOUSEKEY_ENABLE = yes

# DYNAMIC_MACRO_ENABLE: Enable macro recording feature
DYNAMIC_MACRO_ENABLE = yes

# KEY_LOCK_ENABLE: Enable to allow the QM_LOCK key to hold down another key
KEY_LOCK_ENABLE = yes

# === RGB LIGHTING ===
# RGB_MATRIX_ENABLE: Control per-key RGB LEDs
RGB_MATRIX_ENABLE = yes

# === DEBUGGING AND UTILITY ===
# CONSOLE_ENABLE: Debug console for QMK
CONSOLE_ENABLE = no

# COMMAND_ENABLE: Enable command processing
COMMAND_ENABLE = no

