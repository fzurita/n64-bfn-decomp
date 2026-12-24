/* Merged Pure-C TU: overlay/ui/pad_input (7 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "n64_pad.h"

#define PAD_MAX_CONTROLLERS         4U
#define PAD_STATUS_CONNECTED        1
#define PAD_STICK_DIGITAL_THRESHOLD 0.45f

typedef struct BfPadSlotRec {
    /* 0x00 */ u16 btns;
    /* 0x02 */ s8 stick_x;
    /* 0x03 */ s8 stick_y;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 pad_05;
} BfPadSlotRec;

extern u8 g_game_paused;
extern s32 g_pad_prev_buttons;
extern s32 g_pad_pressed_buttons;
extern u16 g_pad_slots;

extern s32 pad_records_pump(void);
s32 pad_read_buttons(u32 pad_idx);
u32 pad_buttons_and_sticks_read(u8 pad_idx);
f32 pad_stick_x_normalized(u8 pad_idx);
f32 pad_stick_y_normalized(u8 pad_idx);

void pad_button_states_update(void) {
    s32 *prev_buttons;
    s32 *pressed_buttons;
    s32 cur_buttons;
    s32 prev_mask;
    u32 pad_idx;

    if (g_game_paused == 0) {
        pad_idx = 0;
        prev_buttons = &g_pad_prev_buttons;
        pressed_buttons = &g_pad_pressed_buttons;
        do {
            cur_buttons = pad_read_buttons(pad_idx & 0xFF);
            prev_mask = *prev_buttons;
            *prev_buttons = cur_buttons;
            prev_buttons += 1;
            pad_idx += 1;
            *pressed_buttons = cur_buttons & ~prev_mask;
            pressed_buttons += 1;
        } while (pad_idx < PAD_MAX_CONTROLLERS);
    }
}

void pad_button_states_reset(void) {
    u8 pad_idx;

    for (pad_idx = 0; pad_idx < PAD_MAX_CONTROLLERS; pad_idx++) {
        (&g_pad_pressed_buttons)[pad_idx] = 0;
        (&g_pad_prev_buttons)[pad_idx] = 0;
    }
}

s32 pad_is_connected(u8 pad_idx) {
    return ((BfPadSlotRec *)&g_pad_slots)[pad_idx].status == PAD_STATUS_CONNECTED;
}

s32 input_pressed_buttons(u8 pad_idx) {
    return (&g_pad_pressed_buttons)[pad_idx];
}

s32 pad_read_buttons(u32 pad_idx) {
    return pad_buttons_and_sticks_read(pad_idx & 0xFF);
}

void pad_button_states_clear(u32 pad_idx, u32 clear_mask, u8 clear_prev) {
    s32 slot_idx;
    u32 keep_mask;

    slot_idx = pad_idx & 0xFF;
    keep_mask = ~clear_mask;
    (&g_pad_pressed_buttons)[slot_idx] &= keep_mask;
    if (clear_prev != 0) {
        (&g_pad_prev_buttons)[slot_idx] &= keep_mask;
    }
}

void pad_wait_all_released(u8 pad_idx) {
    u16 buttons;
    while (buttons = pad_buttons_and_sticks_read(pad_idx), buttons != 0) {
        pad_records_pump();
    }
}

f32 pad_stick_x_read(u8 pad_idx) {
    return pad_stick_x_normalized(pad_idx);
}

f32 pad_stick_y_read(u8 pad_idx) {
    return pad_stick_y_normalized((u32)pad_idx);
}

u32 pad_buttons_and_sticks_read(u8 pad_idx) {
    u32 buttons = 0;

    if (((BfPadSlotRec *)(&g_pad_slots))[pad_idx].status == PAD_STATUS_CONNECTED) {
        buttons = ((BfPadSlotRec *)(&g_pad_slots))[pad_idx].btns;
    }
    if (pad_stick_x_normalized(pad_idx) < -PAD_STICK_DIGITAL_THRESHOLD) {
        buttons |= F5_STICK_LEFT;
    }
    if (pad_stick_x_normalized(pad_idx) > PAD_STICK_DIGITAL_THRESHOLD) {
        buttons |= F5_STICK_RIGHT;
    }
    if (pad_stick_y_normalized(pad_idx) < -PAD_STICK_DIGITAL_THRESHOLD) {
        buttons |= F5_STICK_DOWN;
    }
    if (pad_stick_y_normalized(pad_idx) > PAD_STICK_DIGITAL_THRESHOLD) {
        buttons |= F5_STICK_UP;
    }
    return buttons;
}

f32 pad_stick_x_normalized(u8 pad_idx) {
    return (f32) (s32) ((BfPadSlotRec *)&g_pad_slots)[pad_idx].stick_x * FX_INV_128;
}

f32 pad_stick_y_normalized(u8 pad_idx) {
    return (f32) (s32) ((BfPadSlotRec *)&g_pad_slots)[pad_idx].stick_y * FX_INV_128;
}
