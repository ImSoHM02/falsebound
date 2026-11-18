/* Start state of z267 (after fx_scr9_init_p1, with the rings, the helix and twelve model shells). */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * Start state of z267's effect: loads five textures (the result is 5 when one is missing, else 0), sets the sizes,
 * rates and colours of the two ring groups, the helix, the shell, the twelve model shells, the ribbon and the 64
 * sparks, fills the shell's alpha ramp, the two rings of 25 points (radius 150 and 182) of the model shells and the
 * progress tables (twelve shells and 64 sparks, staggered evenly over one period), and starts the light (slot 3,
 * flags 4).
 */
static s32 fx_z267_init(void* unused0, s32 unused1, FxZ267Work* w)
{
    s32 ret;
    s32 k;
    s32 j;
    u32 i;
    f32 ring_r;
    u8 shell_a;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->n88 = 0;
    w->frame = 0;
    w->stage = 0;
    w->nA0 = 0x150;
    w->nA4 = 0x800;
    w->fA8 = 24.0f;
    w->fAC = 16.0f;
    w->nB0 = 0;
    w->nB4 = 0x400;
    w->kb[0] = 0;
    w->kb[1] = 0;
    w->rate_k = 0x400;
    w->ka[0] = 5.0f;
    w->ka[1] = 10.0f;
    w->ring2_scale = 2.0f;
    w->ring_ca[0] = 0x60;
    w->ring_ca[1] = 0x55;
    w->ring_ca[2] = 0x50;
    w->ring_ca[3] = 0x80;
    w->ring_cb[0] = 0x60;
    w->ring_cb[1] = 0x40;
    w->ring_cb[2] = 0;
    w->ring_cb[3] = 0x40;
    w->odd_base = 0x800;
    w->odd_mul = 1.05f;
    w->hx_len = 200.0f;
    w->hx_k110 = 4.0f;
    w->hx_k114 = 4.0f;
    w->hx_prog = 0;
    w->hx_full = 0;
    w->hx_fade = 0;
    w->hx_r = w->hx_len;
    w->hx_ca[0] = 0x70;
    w->hx_ca[1] = 0x65;
    w->hx_ca[2] = 0x60;
    w->hx_ca[3] = 0x60;
    w->hx_cb[0] = 0x70;
    w->hx_cb[1] = 0x60;
    w->hx_cb[2] = 0x30;
    w->hx_cb[3] = 0x60;
    w->hx_rate = 0x1000;
    w->hx_spin = 0x200;
    w->hx_cell[0] = 0x20;
    w->hx_cell[1] = 0x20;
    w->hx_cell[2] = 0;
    w->hx_cell[3] = 0;
    w->hx_cell[4] = 0x20;
    w->hx_cell[5] = 0x20;
    w->spin_m = 0x200;
    w->shell_ra = 10.0f;
    w->shell_rb = 10.0f;
    w->radius_grow = 2.0f;
    w->grow = 0;
    w->rate_g = 0x200;
    w->shell_col[0] = 0x80;
    w->shell_col[1] = 0x68;
    w->shell_col[2] = 0x20;
    w->shell_col[3] = 0x60;
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = w->shell_col[3];
        } else {
            shell_a = w->shell_col[3];
            w->ramp[k] = shell_a - (shell_a * (k - 8)) / 8;
        }
    }
    w->fade_c = 0;
    w->rate_c = 0x400;
    for (k = 0; k < 2; k++) {
        ring_r = 150.0f + 32.0f * (f32)k;
        for (j = 0; j <= 24; j++) {
            s32 a = (j << 16) / 24;
            w->outer[k][j].x = ring_r * math_sin(a);
            w->outer[k][j].y = 0.0f;
            w->outer[k][j].z = ring_r * math_sin(a + 0x4000);
        }
    }
    for (i = 0; i < 12; i++) {
        w->prog12[i] = ((s32)(i * -16384)) / 12;
    }
    w->rate12 = 0x300;
    w->mcol[0][0] = 0x80;
    w->mcol[1][0] = 0x80;
    w->mcol[2][0] = 0x60;
    w->mamax[0] = 0;
    w->mcol[0][1] = 0x90;
    w->mcol[1][1] = 0x90;
    w->mcol[2][1] = 0x80;
    w->mamax[1] = 0x80;
    w->spin1 = 0xD58;
    w->spin2 = 0xA65;
    w->fade = 0;
    w->rate_f = 0x400;
    w->col_a[0] = 0xA0;
    w->col_a[1] = 0x90;
    w->col_a[2] = 0x80;
    w->amax_a = 0x40;
    w->col_b[0] = 0xA0;
    w->col_b[1] = 0x90;
    w->col_b[2] = 0x80;
    w->amax_b = 0x40;
    for (i = 0; i < 64; i++) {
        w->prog64[i] = ((s32)(i * -16384)) / 64;
        w->lap64[i] = 0;
    }
    w->flicker = 0.0f;
    w->col64[0] = 0x70;
    w->col64[1] = 0x60;
    w->col64[2] = 0x50;
    w->col64[3] = 0x40;
    w->rate_a = 0x387;
    w->rate_b = 0;
    w->n2d90 = 0x152;
    w->spin = 0;
    w->radius = 32.0f;
    w->size_base = 4.0f;
    w->size_swing = 12.0f;
    w->size_wobble = 4.0f;
    w->f2dac = 128.0f;
    w->f2db0 = 64.0f;
    w->h2db4[0] = 0x10;
    w->h2db4[1] = 0;
    w->h2db4[2] = 0x10;
    w->h2db4[3] = 0x10;
    w->light_mode = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0xA0;
    w->lg = 0xA0;
    w->lb = 0x80;
    return ret;
}
