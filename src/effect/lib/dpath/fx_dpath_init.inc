/*
 * Start state of the double path (z111): loads three textures (the result is 5 when one is missing, else 0), takes the
 * target's start point and direction, and fills the three rings: the progress of mote i is -i * 0x4000 / 256 (ring A),
 * / 128 (ring B) and / 256 (ring C), they follow each other. The rest are the effect's own constants.
 */
static s32 fx_dpath_init(FxOrb64Ctl* ctl, s32 cmd, FxDPathWork* w)
{
    s32 ret;
    u32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x14);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2C);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x14);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags = w->flags | 0x10;
    w->stage = 0;
    w->wcc = 0;
    w->frame = 0;
    w->v90 = ctl->src;
    w->v84 = ctl->dir;
    w->v90 = ctl->src;
    w->v84 = ctl->dir;
    w->nseg_a = 0;
    w->tail_a = 0;
    w->t_a = 0;
    w->moving_a = 0;
    w->rate_pa = 0x400;
    w->seg_a = 0;
    w->nseg_b = 0;
    w->tail_b = 0;
    w->t_b = 0;
    w->moving_b = 0;
    w->rate_pb = 0x400;
    w->seg_b = 0;
    w->count = 0x100;
    if (w->count > 0x100) {
        w->count = 0x100;
    }
    for (i = 0; i < 256; i++) {
        w->prog[i] = ((s32)(i * -16384)) / 256;
        w->start[i] = ctl->src;
    }
    w->mode = 1;
    w->rate = 0x197;
    w->kS = 2.0f;
    w->kT = 2.0f;
    w->kU = 3.0f;
    w->kR = 12.0f;
    w->atlas[0] = 0x80;
    w->atlas[1] = 0x40;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x40;
    w->col[0] = 0x40;
    w->col[1] = 0x70;
    w->col[2] = 0x80;
    w->col[3] = 0x80;
    w->col2[0] = 0x40;
    w->col2[1] = 0x70;
    w->col2[2] = 0x80;
    w->col2[3] = 0x80;
    w->f1d00 = 16.0f;
    for (i = 0; i < 128; i++) {
        w->prog_b[i] = ((s32)(i * -16384)) / 128;
        w->live_b[i] = 0;
    }
    w->flicker = 0.0f;
    w->col_b[0] = 0x80;
    w->col_b[1] = 0x80;
    w->col_b[2] = 0x80;
    w->col_b[3] = 0x80;
    w->rate_b = 0x313;
    w->step_b = 0;
    w->w2610 = 0x152;
    w->orbs256_spin = 0x200;
    w->radius = 32.0f;
    w->size_base = 4.0f;
    w->size_swing = 8.0f;
    w->size_wobble = 2.0f;
    w->orbs256_tex_w = 128.0f;
    w->orbs256_tex_h = 32.0f;
    w->atlas_b[0] = 0x40;
    w->atlas_b[1] = 0;
    w->atlas_b[2] = 0x20;
    w->atlas_b[3] = 0x20;
    for (i = 0; i < 256; i++) {
        w->prog_c[i] = ((s32)(i * -16384)) / 256;
        w->live_c[i] = 0;
    }
    w->col_c[0] = 0x40;
    w->col_c[1] = 0x70;
    w->col_c[2] = 0x80;
    w->col_c[3] = 0x80;
    w->rate_c = 0x283;
    w->step_c = 0;
    w->w3844 = 0x152;
    w->orbs_spin = 0;
    w->c0 = 32.0f;
    w->c1 = 2.0f;
    w->c2 = 2.0f;
    w->c3 = 2.0f;
    return ret;
}
