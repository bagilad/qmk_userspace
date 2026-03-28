// Corne keymap ported from ZMK layout by Chaitanya Shahare
// https://blog.chaitanyashahare.com/posts/designing-corne-layout/
//
// LAYERS:
//   0 BASE  — default QWERTY
//   1 NAV   — hold ESC
//   2 NUM   — hold SPC
//   3 FUNC  — hold ENT
//   4 MOUSE — combo: press J+K+L simultaneously to enter
//             exit:  press top-left key (where TAB normally is)
//
// COMBOS:
//   J + K + L        → enter Mouse layer
//   SPC + ENT        → Right ⌥

#include QMK_KEYBOARD_H

enum layers {
    _BASE,
    _NAV,
    _NUM,
    _FUNC,
    _MOUSE,
};

// Tap-hold keys
#define ESC_NAV  LT(_NAV, KC_ESC)
#define SPC_NUM  LT(_NUM, KC_SPC)
#define ENT_FUN  LT(_FUNC, KC_ENT)

// macOS clipboard shortcuts (change to KC_LCTL for Linux/Windows)
#define MY_UNDO  LGUI(KC_Z)
#define MY_CUT   LGUI(KC_X)
#define MY_COPY  LGUI(KC_C)
#define MY_PASTE LGUI(KC_V)
#define MY_REDO  SGUI(KC_Z)

// Combos: J+K+L to enter mouse layer, same combo to exit
enum combos {
    JKL_MOUSE,
    JKL_BASE,
    SPC_ENT_RALT,
};

const uint16_t PROGMEM jkl_combo[]     = {KC_J, KC_K, KC_L, COMBO_END};
const uint16_t PROGMEM jkl_mouse_combo[] = {MS_BTN1, MS_BTN2, MS_BTN3, COMBO_END};
// Space+Enter thumb combo for RAlt (on base layer, these are the tap-hold keys)
const uint16_t PROGMEM spc_ent_combo[] = {SPC_NUM, ENT_FUN, COMBO_END};

combo_t key_combos[] = {
    [JKL_MOUSE]    = COMBO(jkl_combo, TO(_MOUSE)),
    [JKL_BASE]     = COMBO(jkl_mouse_combo, TO(_BASE)),
    [SPC_ENT_RALT] = COMBO(spc_ent_combo, KC_RALT),
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    // ┌──────────────────────────────────────────────────────────────────────────────┐
    // │ BASE (QWERTY)                                                                │
    // ├──────┬──────┬──────┬──────┬──────┬──────┐  ┌──────┬──────┬──────┬──────┬──────┬──────┤
    // │ TAB  │  Q   │  W   │  E   │  R   │  T   │  │  Y   │  U   │  I   │  O   │  P   │ BSPC │
    // │ESC/L1│  A   │  S   │  D   │  F   │  G   │  │  H   │  J   │  K   │  L   │  ;   │  '   │
    // │ LSFT │  Z   │  X   │  C   │  V   │  B   │  │  N   │  M   │  ,   │  .   │  /   │  -   │
    // └──────┴──────┴──────┼──────┼──────┼──────┤  ├──────┼──────┼──────┼──────┴──────┴──────┘
    //                      │ LCTL │ LALT │ LGUI │  │ENT/L3│SPC/L2│ RSFT │
    //                      └──────┴──────┴──────┘  └──────┴──────┴──────┘
    [_BASE] = LAYOUT_split_3x6_3(
         KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P, KC_BSPC,
        ESC_NAV,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,        KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN, KC_QUOT,
        KC_LSFT,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,        KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH, KC_MINS,
                                    KC_LCTL, KC_LALT, KC_LGUI,     ENT_FUN, SPC_NUM, KC_RSFT
    ),

    // ┌──────────────────────────────────────────────────────────────────────────────┐
    // │ NAV (Layer 1) — held via ESC key                                             │
    // ├──────┬──────┬──────┬──────┬──────┬──────┐  ┌──────┬──────┬──────┬──────┬──────┬──────┤
    // │      │      │      │      │      │      │  │ REDO │PASTE │ COPY │ CUT  │ UNDO │ BSPC │
    // │      │ LGUI │ LALT │ LCTL │ LSFT │      │  │ LEFT │ DOWN │  UP  │RIGHT │CAPSWD│ DEL  │
    // │ LSFT │      │      │      │      │      │  │ INS  │ HOME │ PGDN │ PGUP │ END  │      │
    // └──────┴──────┴──────┼──────┼──────┼──────┤  ├──────┼──────┼──────┼──────┴──────┴──────┘
    //                      │ LCTL │ LALT │ LGUI │  │ ENT  │ SPC  │ RSFT │
    //                      └──────┴──────┴──────┘  └──────┴──────┴──────┘
    [_NAV] = LAYOUT_split_3x6_3(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,     MY_REDO, MY_PASTE, MY_COPY, MY_CUT, MY_UNDO, KC_BSPC,
        _______, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,     KC_LEFT, KC_DOWN,   KC_UP, KC_RGHT, CW_TOGG,  KC_DEL,
        KC_LSFT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_INS, KC_HOME, KC_PGDN, KC_PGUP,  KC_END, XXXXXXX,
                                    KC_LCTL, KC_LALT, KC_LGUI,      KC_ENT,  KC_SPC, KC_RSFT
    ),

    // ┌──────────────────────────────────────────────────────────────────────────────┐
    // │ NUM (Layer 2) — held via Space key                                           │
    // ├──────┬──────┬──────┬──────┬──────┬──────┐  ┌──────┬──────┬──────┬──────┬──────┬──────┤
    // │  `   │  1   │  2   │  3   │  4   │  5   │  │  6   │  7   │  8   │  9   │  0   │ BSPC │
    // │  ~   │  !   │  @   │  #   │  $   │  %   │  │  ^   │  &   │  *   │  (   │  )   │      │
    // │ LSFT │  [   │  ]   │  {   │  }   │  \   │  │  |   │  -   │  =   │  _   │  +   │  .   │
    // └──────┴──────┴──────┼──────┼──────┼──────┤  ├──────┼──────┼──────┼──────┴──────┴──────┘
    //                      │ LCTL │ LALT │ LGUI │  │      │      │ RSFT │
    //                      └──────┴──────┴──────┘  └──────┴──────┴──────┘
    [_NUM] = LAYOUT_split_3x6_3(
         KC_GRV,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,        KC_6,    KC_7,    KC_8,    KC_9,    KC_0, KC_BSPC,
        KC_TILD, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,     KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, XXXXXXX,
        KC_LSFT, KC_LBRC, KC_RBRC, KC_LCBR, KC_RCBR, KC_BSLS,     KC_PIPE, KC_MINS,  KC_EQL, KC_UNDS, KC_PLUS,  KC_DOT,
                                    KC_LCTL, KC_LALT, KC_LGUI,     XXXXXXX, _______, KC_RSFT
    ),

    // ┌──────────────────────────────────────────────────────────────────────────────┐
    // │ FUNC (Layer 3) — held via Enter key                                          │
    // ├──────┬──────┬──────┬──────┬──────┬──────┐  ┌──────┬──────┬──────┬──────┬──────┬──────┤
    // │      │ F12  │  F7  │  F8  │  F9  │      │  │RM_HUD│RM_HUI│RM_SAD│RM_SAI│RM_NXT│RM_TOG│
    // │      │ F11  │  F4  │  F5  │  F6  │      │  │RM_VAU│ PREV │ PLAY │ NEXT │BRI_UP│      │
    // │ LSFT │ F10  │  F1  │  F2  │  F3  │      │  │RM_VAD│VOL_DN│ MUTE │VOL_UP│BRI_DN│QKBOOT│
    // └──────┴──────┴──────┼──────┼──────┼──────┤  ├──────┼──────┼──────┼──────┴──────┴──────┘
    //                      │ LCTL │ LALT │ LGUI │  │      │      │ RSFT │
    //                      └──────┴──────┴──────┘  └──────┴──────┴──────┘
    [_FUNC] = LAYOUT_split_3x6_3(
        XXXXXXX,  KC_F12,   KC_F7,   KC_F8,   KC_F9, XXXXXXX,     RM_HUED, RM_HUEU, RM_SATD, RM_SATU, RM_NEXT, RM_TOGG,
        XXXXXXX,  KC_F11,   KC_F4,   KC_F5,   KC_F6, XXXXXXX,     RM_VALU, KC_MPRV, KC_MPLY, KC_MNXT, KC_BRIU, XXXXXXX,
        KC_LSFT,  KC_F10,   KC_F1,   KC_F2,   KC_F3, XXXXXXX,     RM_VALD, KC_VOLD, KC_MUTE, KC_VOLU, KC_BRID, QK_BOOT,
                                    KC_LCTL, KC_LALT, KC_LGUI,     _______, XXXXXXX, KC_RSFT
    ),

    // ┌──────────────────────────────────────────────────────────────────────────────┐
    // │ MOUSE (Layer 4) — activated by J+K+L combo                                   │
    // ├──────┬──────┬──────┬──────┬──────┬──────┐  ┌──────┬──────┬──────┬──────┬──────┬──────┤
    // │ TAB  │      │      │ MS_U │      │      │  │ REDO │ COPY │ MS_U │PASTE │ UNDO │ BSPC │
    // │      │ LGUI │ MS_L │ MS_D │ MS_R │      │  │ MS_L │ MS_D │ MS_U │ MS_R │      │      │
    // │ LSFT │      │      │      │      │      │  │ WH_R │ WH_U │ WH_D │ WH_L │      │      │
    // └──────┴──────┴──────┼──────┼──────┼──────┤  ├──────┼──────┼──────┼──────┴──────┴──────┘
    //                      │ LCTL │ LALT │ LGUI │  │ BTN2 │ BTN1 │ BTN3 │
    //                      └──────┴──────┴──────┘  └──────┴──────┴──────┘
    [_MOUSE] = LAYOUT_split_3x6_3(
        TO(_BASE), XXXXXXX, XXXXXXX, MS_UP, XXXXXXX, XXXXXXX,     MY_REDO, MY_COPY,   MS_UP, MY_PASTE, MY_UNDO, KC_BSPC,
        XXXXXXX, KC_LGUI, MS_LEFT, MS_DOWN, MS_RGHT, XXXXXXX,     MS_LEFT, MS_DOWN,   MS_UP, MS_RGHT, XXXXXXX, XXXXXXX,
        KC_LSFT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,     MS_WHLR, MS_WHLU, MS_WHLD, MS_WHLL, XXXXXXX, XXXXXXX,
                                    KC_LCTL, KC_LALT, KC_LGUI,     MS_BTN2, MS_BTN1, MS_BTN3
    ),
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_NAV]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_NUM]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_FUNC]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_MOUSE] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
};
#endif
