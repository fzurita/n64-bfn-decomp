#ifndef BFN_N64_PAD_H
#define BFN_N64_PAD_H

/*
 * Standard N64 libultra controller button masks (OSContPad.button)
 * and Factor 5 extended analog-stick virtual button masks (pad_buttons_and_sticks_read).
 */

/* Standard N64 controller buttons (16-bit OSContPad.button) */
#define R_CBUTTONS    0x0001
#define L_CBUTTONS    0x0002
#define D_CBUTTONS    0x0004
#define U_CBUTTONS    0x0008
#define R_TRIG        0x0010
#define L_TRIG        0x0020
#define R_JPAD        0x0100
#define L_JPAD        0x0200
#define D_JPAD        0x0400
#define U_JPAD        0x0800
#define START_BUTTON  0x1000
#define Z_TRIG        0x2000
#define B_BUTTON      0x4000
#define A_BUTTON      0x8000

/* Factor 5 virtual analog-stick directional bits (pad_buttons_and_sticks_read) */
#define F5_STICK_DOWN   0x00100000
#define F5_STICK_UP     0x00200000
#define F5_STICK_RIGHT  0x00400000
#define F5_STICK_LEFT   0x00800000

/* Factor 5 analog-stick axis selector IDs in CtrlCfg */
#define F5_PAD_AXIS_X   0x00010000
#define F5_PAD_AXIS_Y   0x00020000

/* Combined D-pad + analog-stick directional & UI navigation masks */
#define F5_PAD_UP_ANY     (F5_STICK_UP | U_JPAD)                     /* 0x00200800 */
#define F5_PAD_DOWN_ANY   (F5_STICK_DOWN | D_JPAD)                   /* 0x00100400 */
#define F5_PAD_LEFT_ANY   (F5_STICK_LEFT | L_JPAD)                   /* 0x00800200 */
#define F5_PAD_RIGHT_ANY  (F5_STICK_RIGHT | R_JPAD)                  /* 0x00400100 */
#define F5_PAD_HORIZ_ANY  (F5_PAD_LEFT_ANY | F5_PAD_RIGHT_ANY)       /* 0x00C00300 */
#define F5_PAD_NEXT_ANY   (F5_PAD_RIGHT_ANY | F5_PAD_DOWN_ANY)       /* 0x00500500 */
#define F5_PAD_PREV_ANY   (F5_PAD_LEFT_ANY | F5_PAD_UP_ANY)          /* 0x00A00A00 */

#define F5_PAD_CONFIRM    (A_BUTTON | START_BUTTON)                  /* 0x00009000 */
#define F5_PAD_ACCEPT_ANY (A_BUTTON | B_BUTTON | START_BUTTON)       /* 0x0000D000 */

#endif /* BFN_N64_PAD_H */
