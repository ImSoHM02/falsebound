#include "effect/lib/funnel/fx_beam_burst_reset.inc"

/* Patched from fx_beam_init: same layout, other start values. */
/*
 * Start state of the b008 family's beam effect: loads four textures (the result is 5 when one is missing, else 0),
 * resets the controller's scale and fills the work area: every part's progress follows the part before it (part
 * k of n starts at -k * 0x4000 / n), laps are 0, and the rates, sizes, colours and light of the parts are the
 * effect's own constants.
 */
static s32 fx_beam_init_p1(FxWaveCtl* ctl, s32 unused, FxBeamTop* w)
{
    u32 idx;
    s32 ret;
    u32 idx16;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->w28 = -1;
    w->w34 = 0;
    w->size = 2.5f;
    w->w30 = 0;
    w->w23c = 0x300;
    for (idx = 0; idx < 64; idx++) {
        w->prog3[idx] = ((s32)(idx * -0x4000)) / 64;
        w->lap3[idx] = 0;
    }
    w->rate3 = 0x480;
    w->shell3_r = 80.0f;
    w->f244 = 1.0f;
    w->c248[0] = 0x80;
    w->c248[1] = 0x80;
    w->c248[2] = 0x80;
    w->c248[3] = 0x60;
    w->w45c = 0x350;
    for (idx = 0; idx < 64; idx++) {
        w->prog1[idx] = ((s32)(idx * -0x4000)) / 64;
        w->lap1[idx] = 0;
    }
    w->rate1 = 0x480;
    w->shell1_r = 40.0f;
    w->f464 = 0.800000012f;
    w->c468[0] = 0x80;
    w->c468[1] = 0x80;
    w->c468[2] = 0x80;
    w->c468[3] = 0x60;
    w->band1_prog = 0;
    w->band2_prog = 0;
    w->band_rate = 0x400;
    w->band1_r = 6.0f;
    w->band2_r = 12.0f;
    w->band_outer_scale = 2.0f;
    w->band_col[0] = 0xDF;
    w->band_col[1] = 0xEF;
    w->band_col[2] = 0xFF;
    w->band_col[3] = 0x80;
    w->band_col[4] = 0;
    w->band_col[5] = 0x20;
    w->band_col[6] = 0xFF;
    w->band_col[7] = 0x80;
    w->band_phase = 0x800;
    w->band_amp = 1.05f;
    for (idx16 = 0; idx16 < 16; idx16++) {
        w->prog4[idx16] = ((s32)(idx16 * -0x4000)) / 16;
        w->disc_r[idx16] = 16.0f;
        w->lap4[idx16] = 0;
    }
    w->rate4 = 0x500;
    w->disc_outer_scale = 2.0f;
    w->disc_col[0] = 0xDF;
    w->disc_col[1] = 0xEF;
    w->disc_col[2] = 0xFF;
    w->disc_col[3] = 0x80;
    w->disc_col[4] = 0;
    w->disc_col[5] = 0x20;
    w->disc_col[6] = 0xFF;
    w->disc_col[7] = 0x80;
    w->disc_phase = 0x800;
    w->disc_amp = 1.05f;
    w->w794 = 0x400;
    for (idx = 0; idx < 32; idx++) {
        w->prog2[idx] = ((s32)(idx * -0x4000)) / 32;
        w->lap2[idx] = 0;
    }
    w->rate2 = 0x420;
    w->strand_wobble_r = 32.0f;
    w->f79c = 6.0f;
    w->c7a0[0] = 0x80;
    w->c7a0[1] = 0x80;
    w->c7a0[2] = 0x80;
    w->c7a0[3] = 0x60;
    w->burst_base_size = 30.0f;
    w->f7bc = 2.0f;
    w->f7c0 = 2.0f;
    fx_beam_burst_reset(w);
    w->c7d4[0] = 0x70;
    w->c7d4[1] = 0x78;
    w->c7d4[2] = 0x80;
    w->c7d4[3] = 0x10;
    w->c7d4[4] = 0x40;
    w->c7d4[5] = 0xFF;
    w->c7d4[7] = 0xFF;
    w->c7d4[6] = w->c7d4[7];
    w->burst_rate = 0x1000;
    w->helix_spin = 0x200;
    w->h7c8[0] = 0x80;
    w->h7c8[1] = 0x80;
    w->h7c8[2] = 0;
    w->h7c8[3] = 0;
    w->h7c8[4] = 0x20;
    w->h7c8[5] = 0x20;
    w->halo_prog = 0;
    w->c7e4[0] = 0x60;
    w->c7e4[1] = 0x70;
    w->c7e4[2] = 0x80;
    w->c7e4[3] = 0x10;
    w->c7e4[4] = 0x40;
    w->c7e4[5] = 0x80;
    w->c7e4[6] = 0x80;
    w->f7dc = 80.0f;
    w->f7e0 = 10.0f;
    w->w7ec = 0x400;
    w->halo_rate = 0x200;
    w->light_lv = 0;
    w->light_prog = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0x20;
    w->lg = 0x40;
    w->lb = 0xFF;
    return ret;
}
