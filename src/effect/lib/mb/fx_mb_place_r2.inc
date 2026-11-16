/* Same code as fx_mb_place_r1, with other field offsets and constants. */
#include <effect/lib/fxmb2.h>

/*
 * Places the shell of b009's motes burst (see fx_mb_place): the radii are the two shell radii times
 * (1 + radius_grow * grow / 16384), the wobble is a fixed 16384 times the sine of a phase that starts at spin * frame
 * and advances 0x2453 per ring, and the alpha ramp falls from the fade (+0x60). The origin sits in the work area.
 */
typedef struct FxMbWork_r1_fxmbplacer2 {
    /* 0x000 */ u8 pad0[0x8C];
    /* 0x08C */ s32 frame;
    /* 0x090 */ u8 pad90[0xA0];
    /* 0x130 */ s32 fade;
    /* 0x134 */ u8 pad134[0x4];
    /* 0x138 */ f32 ta[16][33];
    /* 0x978 */ f32 tb[16][33];
    /* 0x11B8 */ f32 tc[16][33];
    /* 0x19F8 */ f32 td[16][33];
    /* 0x2238 */ s32 spin;
    /* 0x223C */ f32 shell_ra;
    /* 0x2240 */ f32 shell_rb;
    /* 0x2244 */ f32 radius_grow;
    /* 0x2248 */ s32 grow;
    /* 0x224C */ u8 pad224C[0x4];
    /* 0x2250 */ u8 shell_col[4];
    /* 0x2254 */ u8 ramp[17];
} FxMbWork_r1_fxmbplacer2;

static void fx_mb_place_r2(void* unused, FxMbWork_r1_fxmbplacer2* w, void* s)
{
    f32 poly_max;
    f32 tex_max;
    f32 poly_r;
    f32 tex_r;
    s32 k;
    u32 phase;
    s32 angle;
    s32 j;
    s32 i;
    s32 tex_angle;
    u8 shell_a;
    s32 tmpph;

    tmpph = w->spin * w->frame;
    poly_max = w->shell_ra * (1.0f + (w->radius_grow * (f32)w->grow) / 16384.0f);
    tex_max = w->shell_rb * (1.0f + (w->radius_grow * (f32)w->grow) / 16384.0f);
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = (w->shell_col[3] * w->fade) / 16384;
        } else {
            shell_a = w->shell_col[3];
            w->ramp[k] = (w->fade * (shell_a - (shell_a * (k - 8)) / 8)) / 16384;
        }
    }
    phase = tmpph;

    for (j = 0; j < 16; j++) {
        poly_r = (poly_max * (f32)(j + 1)) / 16.0f;
        tex_r = (tex_max * (f32)(j + 1)) / 16.0f;
        for (i = 0; i <= 32; i++) {
            angle = (i << 16) / 32;
            tex_angle = (s32)((f32)angle + 16384.0f * math_sin(phase));
            w->ta[j][i] = poly_r * math_sin(angle + 0x4000);
            w->tb[j][i] = poly_r * math_sin(angle);
            w->tc[j][i] = tex_r * math_sin(tex_angle + 0x4000);
            w->td[j][i] = tex_r * math_sin(tex_angle);
        }
        phase += 0x2453;
    }
}
