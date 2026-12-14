#include "shift_once.h"
#include "keymap_swedish_pro_mac_iso.h"

#define SWALLOW_SLOTS 4

static uint8_t  shift_holds   = 0;
static bool     shift_spent   = false;
static bool     shift_kept    = false;
static uint16_t pending_code  = KC_NO;
static keypos_t pending_key;
static keypos_t swallowed[SWALLOW_SLOTS];
static uint8_t  swallowed_count = 0;

static bool is_tap_hold(uint16_t keycode) {
    return IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode);
}

static bool is_shift_hold(uint16_t keycode, keyrecord_t *record) {
    return IS_QK_MOD_TAP(keycode) && (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT) && record->tap.count == 0;
}

static bool is_shift_once_key(uint16_t keycode) {
    switch (keycode) {
        case KC_A ... KC_Z:
        case SE_ARNG:
        case SE_ADIA:
        case SE_ODIA:
        case SE_MINS:
            return true;
    }
    return false;
}

static bool same_key(keypos_t a, keypos_t b) {
    return a.row == b.row && a.col == b.col;
}

static bool take_swallowed(keypos_t key) {
    for (uint8_t i = 0; i < swallowed_count; i++) {
        if (same_key(swallowed[i], key)) {
            swallowed[i] = swallowed[--swallowed_count];
            return true;
        }
    }
    return false;
}

static void send_pending(bool shifted) {
    if (shifted) {
        tap_code(pending_code);
    } else {
        uint8_t mods = get_mods();
        del_mods(MOD_MASK_SHIFT);
        tap_code(pending_code);
        set_mods(mods);
    }
    pending_code = KC_NO;
}

static void send_pending_until_release(bool shifted) {
    if (swallowed_count < SWALLOW_SLOTS) {
        swallowed[swallowed_count++] = pending_key;
    }
    send_pending(shifted);
}

bool process_shift_once(uint16_t keycode, keyrecord_t *record) {
    keypos_t key = record->event.key;

    if (!record->event.pressed && take_swallowed(key)) {
        return false;
    }

    if (pending_code != KC_NO) {
        if (!record->event.pressed && same_key(key, pending_key)) {
            send_pending(true);
            shift_kept = true;
            return false;
        }
        if (record->event.pressed) {
            send_pending_until_release(true);
            shift_kept = true;
        }
    }

    if (is_shift_hold(keycode, record)) {
        if (record->event.pressed) {
            shift_holds++;
            shift_spent = false;
            shift_kept  = false;
        } else {
            if (pending_code != KC_NO) {
                send_pending_until_release(false);
            }
            if (shift_holds > 0) {
                shift_holds--;
            }
        }
        return true;
    }
    if (!record->event.pressed || shift_holds == 0) {
        return true;
    }
    if (is_tap_hold(keycode) && record->tap.count == 0) {
        return true;
    }
    if (!is_shift_once_key(get_tap_keycode(keycode))) {
        return true;
    }
    if (!shift_spent) {
        shift_spent = true;
        return true;
    }
    if (shift_kept) {
        return true;
    }
    pending_code = get_tap_keycode(keycode);
    pending_key  = key;
    return false;
}
