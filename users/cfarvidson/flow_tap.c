#include QMK_KEYBOARD_H
#include "flow_tap.h"
#include "keymap_swedish_pro_mac_iso.h"

bool is_flow_tap_key(uint16_t keycode) {
	if ((get_mods() & (MOD_MASK_CG | MOD_BIT(KC_LEFT_ALT))) != 0) {
		return false;
	}
	switch (get_tap_keycode(keycode)) {
		case KC_SPC:
		case KC_A ... KC_Z:
		case KC_DOT:
		case KC_COMM:
		case SE_ODIA:
		case SE_ARNG:
		case SE_ADIA:
		case SE_MINS:
			return true;
	}
	return false;
}

static bool is_space_thumb(uint16_t keycode) {
	return IS_QK_LAYER_TAP(keycode) && QK_LAYER_TAP_GET_TAP_KEYCODE(keycode) == KC_SPC;
}

static bool is_shift_mod_tap(uint16_t keycode) {
	return IS_QK_MOD_TAP(keycode) && (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT);
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
	if (is_space_thumb(keycode)) {
		return 0;
	}
	/* Let F/J shift the first letter of a word typed right after a space */
	if (is_shift_mod_tap(keycode) && get_tap_keycode(prev_keycode) == KC_SPC) {
		return 0;
	}
	if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
		return FLOW_TAP_TERM;
	}
	return 0;
}
