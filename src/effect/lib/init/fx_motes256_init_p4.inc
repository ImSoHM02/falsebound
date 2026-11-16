/* Patched from fx_motes256_init_p3: same layout, other start values. */
/* Patched from fx_motes256_init_p1: same layout, other start values. */
/* Patched from fx_motes256_init: same layout, other start values. */
/*
 * Start state of the 256-mote group that the grid modules b036 and b038 carry after the grid effect's work area:
 * loads one texture (the result is 5 when it is missing, else 0), resets the controller's scale and gives every
 * mote its start progress (-i * 0x4000 / 256: the motes follow each other), lap counter 0 and alpha 0, then sets
 * the group's constants (rates, sizes, colour).
 */
#include "effect/lib/init/fx_motes256_work.inc"

static s32 fx_motes256_init_p4(FxWaveCtl* ctl, s32 unused, FxMotes256Work* w)
{
    int i;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0);
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->mode = 0;
    w->flag = 0;
    w->tick = 0;
    w->w121c = 0x100;
    w->rate = 0x300;
    w->tick_step = 0x5;
    for (i = 0; i < 256; i++) {
        w->prog[i] = ((s32)(i * -0x4000)) / 256;
        w->laps[i] = 0;
        w->alpha[i] = 0;
    }
    w->col[0] = 0x60;
    w->col[1] = 0x80;
    w->col[2] = 0xA0;
    w->col[3] = 0x80;
    w->spiral_r = 24.0f;
    w->glow_size = 2.0f;
    w->glow_amp = 10.0f;
    w->rise_amp = 0.0f;
    w->bob_amp = 30.0f;
    w->spin_rate = 0x158;
    w->spin = 0x653;
    return fx_tex_status(w->tex);
}
