/*
 * Start state of the Slifer effects (z163, z181; fn_35_708 / fn_38_708): loads four textures (the result is 5 when
 * one is missing, else 0), sets the scale of the controller and fills the sets: the progress of item i of a set of
 * n is i * -(lag * 0x4000 / n + 0x4000) / n for the orbiting sprites, streams and strands (each set starts spread
 * over more than one turn) and -i * 0x4000 / 10 for the discs. The lap counters are 0, and the rest are the effect's
 * own constants (rates, sizes, colours, texture windows) and the light (off, slot 3, type 4). z181 differs only in
 * the sizes below.
 */
#ifndef SLF_O_WIDTH
#define SLF_O_WIDTH 1.0f /* z181: 2 */
#endif
#ifndef SLF_D_R
#define SLF_D_R 20.0f /* z181: 200 */
#endif
#ifndef SLF_I_K
#define SLF_I_K 64.0f /* z181: 200 */
#endif
#ifndef SLF_I_WIDTH
#define SLF_I_WIDTH 10.0f /* z181: 20 */
#endif
#ifndef SLF_H_R
#define SLF_H_R 400.0f /* z181: 800 */
#endif
#ifndef SLF_H_W
#define SLF_H_W 10.0f /* z181: 20 */
#endif

/*
 * Resets the effect's burst phase (level, flag and fade-out counter 0) and sets its size: the base size, or the
 * base size times the controller-wide factor at 0x2C when the phase is on.
 */
static inline void fx_slf_burst_reset(FxSlfWork* w)
{
    s32 zero = 0;

    w->burst_prog = zero;
    w->burst_full = zero;
    w->burst_fade = zero;
    if (zero == 0) {
        w->burst_size = w->burst_base_size;
    } else {
        w->burst_size = w->burst_base_size * w->size;
    }
}

static s32 fx_slf_init(FxSlfCtl* ctl, s32 cmd, FxSlfWork* w)
{
    s32 ret;
    u32 i;
    u32 j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x41);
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
    w->w38 = 0;
    w->size = 2.5f;
    w->fade = 0;
    w->rate_end = 0x300;
    w->lag_o = 0x487;
    for (i = 0; i < 64; i++) {
        w->prog_o[i] = (s32)(i * -(w->lag_o * 64 + 0x4000)) / 64;
        w->laps_o[i] = 0;
    }
    w->rate_o = 0x680;
    w->k_o = 80.0f;
    w->width_o = SLF_O_WIDTH;
    w->col_o[0] = 0x80;
    w->col_o[1] = 0x80;
    w->col_o[2] = 0x80;
    w->col_o[3] = 0x60;
    w->lag_s = 0x487;
    for (i = 0; i < 48; i++) {
        w->prog_s[i] = (s32)(i * -(w->lag_s * 6 + 0x4000)) / 48;
        w->laps_s[i] = 0;
    }
    w->rate_s = 0x680;
    w->k_s = 150.0f;
    w->width_s = 2.0f;
    w->col_s[0] = 0x80;
    w->col_s[1] = 0x80;
    w->col_s[2] = 0x80;
    w->col_s[3] = 0x60;
    w->grow_r1 = 0;
    w->grow_r2 = 0;
    w->rate_r = 0x200;
    w->radius = 15.0f;
    w->w688 = 30.0f;
    w->outer_scale = 2.0f;
    w->col_ra[0] = 0xFF;
    w->col_ra[1] = 0xEF;
    w->col_ra[2] = 0xDF;
    w->col_ra[3] = 0x80;
    w->col_rb[0] = 0xFF;
    w->col_rb[1] = 0x20;
    w->col_rb[2] = 0;
    w->col_rb[3] = 0x80;
    w->odd_base = 0x800;
    w->odd_mul = 1.05f;
    for (j = 0; j < 10; j++) {
        w->prog_d[j] = ((s32)(j * -0x4000)) / 10;
        w->r_d[j] = SLF_D_R;
        w->laps_d[j] = 0;
    }
    w->rate_d = 0x600;
    w->k_d = 2.0f;
    w->col_da[0] = 0xFF;
    w->col_da[1] = 0xEF;
    w->col_da[2] = 0xDF;
    w->col_da[3] = 0x80;
    w->col_db[0] = 0xFF;
    w->col_db[1] = 0x20;
    w->col_db[2] = 0;
    w->col_db[3] = 0x80;
    w->ph_d = 0xAAA;
    w->amp_d = 1.05f;
    w->lag_i = 0x380;
    for (i = 0; i < 40; i++) {
        w->prog_i[i] = (s32)(i * -(w->lag_i * 40 + 0x8000)) / 40;
        w->laps_i[i] = 0;
    }
    w->rate_i = 0x580;
    w->k_i = SLF_I_K;
    w->width_i = SLF_I_WIDTH;
    w->col_i[0] = 0x80;
    w->col_i[1] = 0x80;
    w->col_i[2] = 0x80;
    w->col_i[3] = 0x60;
    w->burst_base_size = SLF_H_R;
    w->width_a = SLF_H_W;
    w->width_b = 20.0f;
    fx_slf_burst_reset(w);
    w->col_a[0] = 0x80;
    w->col_a[1] = 0x78;
    w->col_a[2] = 0x70;
    w->col_a[3] = 0xFF;
    w->w9ec[0] = 0x40;
    w->w9ec[1] = 0x10;
    w->w9ec[3] = 0xFF;
    w->w9ec[2] = w->w9ec[3];
    w->burst_rate = 0x1000;
    w->helix_spin = 0x200;
    w->w9dc[0] = 0x80;
    w->w9dc[1] = 0x80;
    w->w9dc[2] = 0;
    w->w9dc[3] = 0;
    w->w9dc[4] = 0x20;
    w->w9dc[5] = 0x20;
    w->stage3_prog = 0;
    w->w9f8[0] = 0x80;
    w->w9f8[1] = 0x70;
    w->w9f8[2] = 0x60;
    w->w9f8[3] = 0x80;
    w->w9fc[0] = 0x40;
    w->w9fc[1] = 0;
    w->w9fc[2] = 0x80;
    w->w9f0 = 800.0f;
    w->w9f4 = 80.0f;
    w->phase2 = 0x400;
    w->stage3_rate = 0x200;
    w->light_level = 0;
    w->light_t = 0;
    w->light_slot = 3;
    w->light_type = 4;
    w->light_rgb[0] = 0x20;
    w->light_rgb[1] = 0x40;
    w->light_rgb[2] = 0xFF;
    return ret;
}
