#include QMK_KEYBOARD_H

#ifdef CHORDAL_HOLD
char chordal_hold_handedness(keypos_t key) {
	return key.row < MATRIX_ROWS / 2 ? 'L' : 'R';
}

static bool is_a_mod_tap(uint16_t keycode) {
	return IS_QK_MOD_TAP(keycode) && QK_MOD_TAP_GET_TAP_KEYCODE(keycode) == KC_A;
}

bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record, uint16_t other_keycode, keyrecord_t *other_record) {
	if (IS_QK_LAYER_TAP(tap_hold_keycode) || IS_QK_LAYER_TAP(other_keycode) || is_a_mod_tap(tap_hold_keycode)) {
		return true;
	}
	return get_chordal_hold_default(tap_hold_record, other_record);
}
#endif
