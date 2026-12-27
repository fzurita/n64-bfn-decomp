/* Merged Pure-C TU: overlay/fx/frame_timer (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

typedef struct {
    f32 step;
    f32 dt;
    u8 pad8[0x30];
} FrameTimeInfo;

extern void sample_frame_time_ratios(FrameTimeInfo *);
extern f32 float_fmod_wrap(f32, f32);

f32 frame_timer_step_dt(void) {
    FrameTimeInfo info;
    f32 rem;
    f32 dt;

    sample_frame_time_ratios(&info);
    dt = info.dt;
    rem = float_fmod_wrap(dt, info.step);
    if (rem > 0.0f) {
        if ((rem / info.step) < 0.5f) {
            dt -= rem;
        } else {
            dt = (dt + info.step) - rem;
        }
    }
    if (dt <= 0.0f) {
        dt = 0.016666668f;
    }
    if (dt > 0.16666667f) {
        dt = 0.16666667f;
    }
    return dt;
}

f32 math_ease_in_out_quad(f32 t) {
    f32 inv_t;
    f32 res;

    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    if (t <= 0.5f) {
        res = 2.0f * t * t;
    } else {
        inv_t = 1.0f - t;
        res = 1.0f - (2.0f * inv_t * inv_t);
    }
    return res;
}
