/*
 * Start state of b023's effect (fn_73_400; fx_scrmesh_init with b023's parts): five textures, the disc tables' spin and
 * progress limits, 48 orbiting streams, 96 rising sparks (two size/texture sets), the two rings of 25 points for the
 * eight discs (radius 96 and 128, the second ring at 1.3 and 0.7 of it), the discs' progress spread over a lap, the
 * three-ring part of fx_scr9_place_r1 and 128 motes.
 */
#ifndef FX_SCR23_RSTEP
#define FX_SCR23_RSTEP 32.0f
#endif
static s32 fx_scr23_init(void* unused0, s32 unused1, FxScr23Top* w)
{
    u32 slot;
    u32 k;
    s32 i;
    s32 j;
    s32 ret;
    f32 ring_r;
    f32 zero;
    s32 ang;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w3c = 0;
    w->tick = 0;
    w->stage = 0;
    w->k54 = 0x150;
    w->k58 = 0x800;
    w->k5c = 24.0f;
    w->k60 = 16.0f;
    w->k64 = 0;
    w->fc = 0;
    w->rfc = 0x300;
    w->fade = 0;
    w->rfade = 0x200;
    w->k21a8 = 0x400;
    w->k21ac = 18.0f;
    w->k21b0 = 16.0f;
    w->disc_prog = 0;
    w->lim1 = 0x2000;
    w->r1 = 0x80;
    w->lim2 = 0x4000;
    w->r2 = 0x100;
    w->lim3 = 0x8000;
    w->r3 = 0x1000;
    w->rgb[0] = 0x60;
    w->rgb[1] = 0x40;
    w->rgb[2] = 0x70;
    w->rgb[3] = 0x80;
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            w->alpha[i] = w->rgb[3];
        } else {
            u8 base_a = w->rgb[3];

            w->alpha[i] = base_a - (s32)(base_a * (i - 8)) / 8;
        }
    }
    w->rate = 0x300;
    for (slot = 0; slot < 48; slot++) {
        w->pb[slot] = ((s32)(slot * -0x4000)) / 48;
        w->lapb[slot] = 0;
    }
    w->rate_b = 0x480;
    w->shell_radius = 48.0f;
    w->width = 0.3f;
    w->col_b[0] = 0x80;
    w->col_b[1] = 0x80;
    w->col_b[2] = 0x80;
    w->col_b[3] = 0x60;
    for (k = 0; k < 96; k++) {
        w->pa[k] = ((s32)(k * -0x4000)) / 96;
        w->lapa[k] = 0;
    }
    w->col_a[0] = 0x80;
    w->col_a[1] = 0x80;
    w->col_a[2] = 0x80;
    w->col_a[3] = 0xFF;
    w->rate_a = 0x100;
    w->rate_af = 0x14;
    w->k2430 = 0x152;
    w->spin_a = 0x200;
    w->rad_a = 16.0f;
    zero = 0.0f;
    w->size_a0 = 0.1f;
    w->wob_a = 0.5f;
    w->size_a1 = 1.0f;
    w->tex_w = 128.0f;
    w->tex_h = 64.0f;
    w->cell[0] = 0;
    w->cell[1] = 0x20;
    w->cell[2] = 0x20;
    w->cell[3] = 0x20;
    w->rad_b = 48.0f;
    w->size_b0 = 0.5f;
    w->wob_b = 1.0f;
    w->size_b1 = 1.0f;
    w->tex_wb = 128.0f;
    w->tex_hb = 64.0f;
    w->cellb[0] = 0;
    w->cellb[1] = 0x20;
    w->cellb[2] = 0x20;
    w->cellb[3] = 0x20;
    for (i = 0; i < 2; i++) {
        ring_r = 96.0f + FX_SCR23_RSTEP * (f32)i;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->tb1[i][j].x = ring_r * math_sin(ang);
            w->tb1[i][j].y = zero;
            w->tb1[i][j].z = ring_r * math_sin(ang + 0x4000);
            if (i == 0) {
                w->tb2[i][j].x = 1.3f * (ring_r * math_sin(ang));
                w->tb2[i][j].y = 0.0f;
                w->tb2[i][j].z = 1.3f * (ring_r * math_sin(ang + 0x4000));
            } else {
                w->tb2[i][j].x = 0.7f * (ring_r * math_sin(ang));
                w->tb2[i][j].y = 0.0f;
                w->tb2[i][j].z = 0.7f * (ring_r * math_sin(ang + 0x4000));
            }
        }
    }
    w->pd[0] = 0;
    w->pd[1] = -0x800;
    w->pd[2] = -0x1000;
    w->pd[3] = -0x1800;
    w->pd[4] = -0x2000;
    w->pd[5] = -0x2800;
    w->pd[6] = -0x3000;
    w->pd[7] = -0x3800;
    w->rate_d = 0x200;
    w->flag = 0;
    w->cd[0] = 0x60;
    w->cd[2] = 0x60;
    w->cd[4] = 0x60;
    w->cd[6] = 0x80;
    w->cd[1] = 0xFF;
    w->cd[3] = 0x80;
    w->cd[5] = 0xD0;
    w->cd[7] = 0xFF;
    w->spin1 = 0xD58;
    w->spin2 = 0xA65;
    w->fade_e = 0;
    w->rfade_e = 0x400;
    w->ce[0] = 0xB0;
    w->ce[1] = 0x50;
    w->ce[2] = 0;
    w->ce[3] = 0x50;
    w->ce[4] = 0xFF;
    w->ce[5] = 0x40;
    w->ce[6] = 0x20;
    w->ce[7] = 0xFF;
    for (slot = 0; slot < 128; slot++) {
        w->pm[slot] = ((s32)(slot * -0x4000)) / 128;
        w->lapm[slot] = 0;
    }
    w->pulse = 0.0f;
    w->flag_m = 0;
    w->col_m[0] = 0x80;
    w->col_m[1] = 0x80;
    w->col_m[2] = 0x80;
    w->col_m[3] = 0x80;
    w->rate_m = 0x387;
    w->rate_mf = 0;
    w->k3610 = 0x152;
    w->spin_m = 0;
    w->rad_m = 5.0f;
    w->size_m0 = 0.5f;
    w->size_m1 = 1.0f;
    w->wob_m = 1.0f;
    w->tex_wm = 128.0f;
    w->tex_hm = 64.0f;
    w->cellm[0] = 0x60;
    w->cellm[1] = 0x20;
    w->cellm[2] = 0x20;
    w->cellm[3] = 0x20;
    w->light_state = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0xFF;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0;
    return ret;
}
