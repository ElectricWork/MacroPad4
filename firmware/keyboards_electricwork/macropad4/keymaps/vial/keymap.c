// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

/*
 * Windows / Mac auto switching
 *   The connected OS is detected over USB:
 *     Windows (and Linux / unknown) -> layer 0 is used
 *     macOS / iPadOS                -> layer 1 is used
 *   Each layer can be customised separately in the Vial app.
 *
 *   Layer 0 (Windows): Ctrl+Z  Ctrl+Y        Ctrl+C  Ctrl+V   knob push: mute
 *   Layer 1 (Mac)    : Cmd+Z   Cmd+Shift+Z   Cmd+C   Cmd+V    knob push: mute
 *   Knob turn: volume down / up
 *   Layers 2 and 3 are free for the user (transparent by default).
 *
 * Hold K1 while plugging in USB: reset settings and enter the bootloader.
 */
enum layers { L_WIN, L_MAC, L_FREE1, L_FREE2 };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [L_WIN]   = LAYOUT(C(KC_Z), C(KC_Y),    C(KC_C), C(KC_V), KC_MUTE),
    [L_MAC]   = LAYOUT(G(KC_Z), G(S(KC_Z)), G(KC_C), G(KC_V), KC_MUTE),
    [L_FREE1] = LAYOUT(KC_TRNS, KC_TRNS,    KC_TRNS, KC_TRNS, KC_TRNS),
    [L_FREE2] = LAYOUT(KC_TRNS, KC_TRNS,    KC_TRNS, KC_TRNS, KC_TRNS)
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [L_WIN]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [L_MAC]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [L_FREE1] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [L_FREE2] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS) }
};
#endif

bool process_detected_host_os_user(os_variant_t detected_os) {
    switch (detected_os) {
        case OS_MACOS:
        case OS_IOS:
            default_layer_set(1UL << L_MAC);
            break;
        default:
            default_layer_set(1UL << L_WIN);
            break;
    }
    return true;
}
