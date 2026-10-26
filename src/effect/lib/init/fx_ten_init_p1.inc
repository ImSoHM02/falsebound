/* Patched from fx_ten_init: same layout, other start values. */
/*
 * Start state of the z069 family's ten-part effect: loads one texture (the result is 5 when it is missing, else 0)
 * and sets the ten parts: part n starts at (n + 1) * 0x3800 / 10 and has the speed 10 (the first part -10), plus the
 * effect's size constants and its colour.
 */
#include <effect/lib/fxten.h>

static s32 fx_ten_init_p1(void* unused0, s32 unused1, FxTenWork* w)
{
    s32 n;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    w->w3c = 0;
    w->w38 = 0;
    w->k68 = 18.0f;
    w->k6c = 18.0f;
    w->w70 = 0x200;
    w->ka4 = 0.05f;
    w->ka8 = 0.05f;
    w->wac = 0;
    w->w30 = 0x382;
    for (n = 0; n < 10; n++) {
        w->start[n] = ((n + 1) * 0x3800) / 10;
        w->speed[n] = 10.0f;
        if (n < 1) {
            w->speed[n] = -10.0f;
        }
    }
    w->k74 = 4.0f;
    w->k78 = 4.0f;
    w->wb8 = 0;
    w->col[0] = 0x80;
    w->col[1] = 0x40;
    w->col[2] = 0xFF;
    w->alpha = 0xFF;
    w->alpha_lo = 0;
    w->w1c = 4;
    w->w20 = 1;
    return fx_tex_status(w->tex);
}
