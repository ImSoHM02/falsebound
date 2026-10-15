#include <effect/lib/fxmb2.h>

/*
 * Places the shell of b009's motes burst (see fx_mb_place): the radii are the two shell radii times
 * (1 + k2174 * grow / 16384), the wobble is a fixed 16384 times the sine of a phase that starts at spin * frame and
 * advances 0x2453 per ring, and the alpha ramp falls from the fade (+0x60). The origin sits in the work area.
 */
static void fx_mb_place_r1(void* unused, FxMbWork_r1* w, void* s)
{
    f32 r1;
    f32 r0;
    f32 ra;
    f32 rb;
    f32 sc;
    s32 k;
    s32 ph;
    s32 ang;
    s32 j;
    s32 i;
    s32 ang2;
    u8 c;
    s32 tmpph;

    tmpph = w->spin * w->frame;
    r0 = w->k216c * (1.0f + (w->k2174 * (f32)w->grow) / 16384.0f);
    r1 = w->k2170 * (1.0f + (w->k2174 * (f32)w->grow) / 16384.0f);
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = (w->shell_col[3] * w->fade) / 16384;
        } else {
            c = w->shell_col[3];
            w->ramp[k] = (w->fade * (c - (c * (k - 8)) / 8)) / 16384;
        }
    }
    sc = 0.0625f;
    ph = tmpph;

    for (j = 0; j < 16; j++) {
        ra = r0 * (f32)(j + 1) * sc;
        rb = r1 * (f32)(j + 1) * sc;
        for (i = 0; i <= 32; i++) {
            ang = (i << 16) / 32;
            ang2 = (s32)((f32)ang + 16384.0f * fn_800A99F4(ph));
            w->ta[j][i] = ra * fn_800A99F4(ang + 0x4000);
            w->tb[j][i] = ra * fn_800A99F4(ang);
            w->tc[j][i] = rb * fn_800A99F4(ang2 + 0x4000);
            w->td[j][i] = rb * fn_800A99F4(ang2);
        }
        ph += 0x2453;
    }
}
