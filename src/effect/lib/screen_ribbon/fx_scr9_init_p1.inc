#include <effect/lib/fxscreen_ribbon.h>

/*
 * Start state of b079's screen-ribbon effect (fx_scr9_init with other start values: the shell radii 30 and 20, the
 * model shells move at 0x200): loads five textures (the result is 5 when one is missing, else 0), sets the sizes, rates
 * and colours of the shell, the eight model shells, the ribbon and the 128 trail motes, fills the shell's alpha ramp,
 * the two rings of 25 points (radius 128 and 160) of the model shells and the progress tables (eight shells staggered
 * by 0x800, 128 motes by 128 each), and starts the light (slot 3, flags 4).
 */
static s32 fx_scr9_init_p1(void* unused0, s32 unused1, FxScr9Work* w)
{
    s32 ret;
    s32 k;
    s32 j;
    u32 i;
    f32 ring_r;
    u8 shell_a;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2A);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->n38 = 0;
    w->frame = 0;
    w->stage = 0;
    w->n50 = 0x150;
    w->n54 = 0x800;
    w->f58 = 24.0f;
    w->f5c = 16.0f;
    w->spin_m = 0x200;
    w->shell_ra = 30.0f;
    w->shell_rb = 20.0f;
    w->radius_grow = 2.0f;
    w->grow = 0;
    w->rate_g = 0x200;
    w->shell_col[0] = 0xFF;
    w->shell_col[1] = 0x60;
    w->shell_col[2] = 0x10;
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
        ring_r = 128.0f + 32.0f * (f32)k;
        for (j = 0; j <= 24; j++) {
            s32 a = (j << 16) / 24;
            w->outer[k][j].x = ring_r * math_sin(a);
            w->outer[k][j].y = 0.0f;
            w->outer[k][j].z = ring_r * math_sin(a + 0x4000);
        }
    }
    w->prog8[0] = 0;
    w->prog8[1] = -0x800;
    w->prog8[2] = -0x1000;
    w->prog8[3] = -0x1800;
    w->prog8[4] = -0x2000;
    w->prog8[5] = -0x2800;
    w->prog8[6] = -0x3000;
    w->prog8[7] = -0x3800;
    w->rate8 = 0x200;
    w->mcol[0][0] = 0xFF;
    w->mcol[1][0] = 0x80;
    w->mcol[2][0] = 0x80;
    w->mamax[0] = 0x30;
    w->mcol[0][1] = 0xFF;
    w->mcol[1][1] = 0x90;
    w->mcol[2][1] = 0x60;
    w->mamax[1] = 0x80;
    w->spin1 = 0xD58;
    w->spin2 = 0xA65;
    w->fade = 0;
    w->rate_f = 0x400;
    w->col_a[0] = 0xB0;
    w->col_a[1] = 0x50;
    w->col_a[2] = 0;
    w->amax_a = 0x50;
    w->col_b[0] = 0xFF;
    w->col_b[1] = 0x40;
    w->col_b[2] = 0x20;
    w->amax_b = 0xFF;
    for (i = 0; i < 128; i++) {
        w->prog128[i] = ((s32)(i * -16384)) / 128;
        w->lap128[i] = 0;
    }
    w->flicker = 0.0f;
    w->col[0] = 0xFF;
    w->col[1] = 0x80;
    w->col[2] = 0x20;
    w->col[3] = 0xFF;
    w->rate_a = 0x387;
    w->rate_b = 0;
    w->n2f20 = 0x152;
    w->spin = 0;
    w->radius = 32.0f;
    w->size_base = 4.0f;
    w->size_swing = 12.0f;
    w->size_wobble = 2.0f;
    w->f2f3c = 128.0f;
    w->f2f40 = 64.0f;
    w->h2f44[0] = 0x10;
    w->h2f44[1] = 0;
    w->h2f44[2] = 0x10;
    w->h2f44[3] = 0x10;
    w->light_mode = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0xFF;
    w->lg = 0x20;
    w->lb = 0;
    return ret;
}
