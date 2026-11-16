/* Patched from fx_grid_init: same layout, other start values. */
/*
 * Start state of the b012 family's grid effect (fx_grid_step and the 24-column grid): loads three textures (the
 * result is 5 when one is missing, else 0), copies the controller's two end points and its direction into the
 * work area, fills the 64 mote slots with the end points and their start progress (-i * 0x4000 / 64), then the 24
 * columns of 16 cells (progress 0 and -k * 0x4000 / 16 below the column's own start), and sets the effect's
 * constants (sizes, colours, rates).
 */
#ifndef FX_GRID_INIT_WORK_DEFINED
#define FX_GRID_INIT_WORK_DEFINED
typedef struct FxGridInitWork {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex1;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 pad0c[0x24 - 0xC];
    /* 0x024 */ Vec dir;
    /* 0x030 */ Vec src;
    /* 0x03C */ s32 flags;
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 mode;
    /* 0x048 */ s32 stage;
    /* 0x04C */ s32 mote_mode;
    /* 0x050 */ s32 n;
    /* 0x054 */ Vec a[64];
    /* 0x354 */ Vec b[64];
    /* 0x654 */ s32 prog[64];
    /* 0x754 */ s32 mote_rate;
    /* 0x758 */ f32 mote_wobble;
    /* 0x75C */ f32 mote_grow;
    /* 0x760 */ f32 mote_size;
    /* 0x764 */ s16 h764;
    /* 0x766 */ s16 h766;
    /* 0x768 */ s16 h768;
    /* 0x76A */ s16 h76a;
    /* 0x76C */ s16 h76c;
    /* 0x76E */ s16 h76e;
    /* 0x770 */ u8 mote_r;
    /* 0x771 */ u8 mote_g;
    /* 0x772 */ u8 mote_b;
    /* 0x773 */ u8 mote_amax1;
    /* 0x774 */ u8 c774;
    /* 0x775 */ u8 c775;
    /* 0x776 */ u8 c776;
    /* 0x777 */ u8 mote_amax2;
    /* 0x778 */ f32 f778;
    /* 0x77C */ s32 start[24];
    /* 0x7DC */ s32 row_rate;
    /* 0x7E0 */ f32 row_k;
    /* 0x7E4 */ f32 row_m;
    /* 0x7E8 */ f32 row_y;
    /* 0x7EC */ f32 row_dy;
    /* 0x7F0 */ u8 row_col[4];
    /* 0x7F4 */ s32 lap[24][16];
    /* 0xDF4 */ s32 cell[24][16];
    /* 0x13F4 */ s32 grid_rate;
    /* 0x13F8 */ f32 g_r;
    /* 0x13FC */ f32 g_y;
    /* 0x1400 */ u8 g_col[4];
} FxGridInitWork;
#endif

static s32 fx_grid_init_p4(FxWaveCtl* ctl, s32 unused, FxGridInitWork* w)
{
    u32 mote;
    u32 k;
    s32 column;
    s32 ret;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex0 != NULL && w->tex1 != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->mode = 0;
    w->stage = 0;
    w->frame = 0;
    w->src = ctl->src;
    w->dir = ctl->dir;
    w->n = 0x40;
    if (w->n > 0x40) {
        w->n = 0x40;
    }
    for (mote = 0; mote < 64; mote++) {
        w->prog[mote] = ((s32)(mote * -0x4000)) / 64;
        w->a[mote] = ctl->src;
        w->b[mote] = ctl->p2;
    }
    w->mote_mode = 1;
    w->mote_rate = 0x272;
    w->mote_grow = 12.0f;
    w->mote_size = 5.0f;
    w->mote_wobble = 12.0f;
    w->h764 = 0x80;
    w->h766 = 0x40;
    w->h768 = 0;
    w->h76a = 0;
    w->h76c = 0x20;
    w->h76e = 0x40;
    w->mote_r = 0x40;
    w->mote_g = 0x80;
    w->mote_b = 0x30;
    w->mote_amax1 = 0x20;
    w->c774 = 0x20;
    w->c775 = 0x18;
    w->c776 = 8;
    w->mote_amax2 = 0x60;
    w->f778 = 16.0f;
    for (column = 0; column < 24; column++) {
        w->start[column] = (column * -0x4000) / 24;
        for (k = 0; k < 16; k++) {
            w->lap[column][k] = 0;
            w->cell[column][k] = w->start[column] - ((s32)(k << 14)) / 16;
        }
    }
    w->row_rate = 0x180;
    w->grid_rate = 0x200;
    w->row_k = 45.0f;
    w->row_m = 32.0f;
    w->row_y = 16.0f;
    w->row_dy = 16.0f;
    w->row_col[0] = 0x40;
    w->row_col[1] = 0x80;
    w->row_col[2] = 0x30;
    w->row_col[3] = 0x10;
    w->g_r = 10.0f;
    w->g_y = 4.0f;
    w->g_col[0] = 0x40;
    w->g_col[1] = 0x80;
    w->g_col[2] = 0x30;
    w->g_col[3] = 0x20;
    return ret;
}
