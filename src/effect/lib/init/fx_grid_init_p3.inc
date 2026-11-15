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
    /* 0x04C */ s32 w4c;
    /* 0x050 */ s32 n;
    /* 0x054 */ Vec a[64];
    /* 0x354 */ Vec b[64];
    /* 0x654 */ s32 prog[64];
    /* 0x754 */ s32 mote_rate;
    /* 0x758 */ f32 f758;
    /* 0x75C */ f32 f75c;
    /* 0x760 */ f32 f760;
    /* 0x764 */ s16 h764;
    /* 0x766 */ s16 h766;
    /* 0x768 */ s16 h768;
    /* 0x76A */ s16 h76a;
    /* 0x76C */ s16 h76c;
    /* 0x76E */ s16 h76e;
    /* 0x770 */ u8 c770;
    /* 0x771 */ u8 c771;
    /* 0x772 */ u8 c772;
    /* 0x773 */ u8 c773;
    /* 0x774 */ u8 c774;
    /* 0x775 */ u8 c775;
    /* 0x776 */ u8 c776;
    /* 0x777 */ u8 c777;
    /* 0x778 */ f32 f778;
    /* 0x77C */ s32 start[24];
    /* 0x7DC */ s32 row_rate;
    /* 0x7E0 */ f32 f7e0;
    /* 0x7E4 */ f32 f7e4;
    /* 0x7E8 */ f32 f7e8;
    /* 0x7EC */ f32 f7ec;
    /* 0x7F0 */ u8 c7f0[4];
    /* 0x7F4 */ s32 lap[24][16];
    /* 0xDF4 */ s32 cell[24][16];
    /* 0x13F4 */ s32 grid_rate;
    /* 0x13F8 */ f32 f13f8;
    /* 0x13FC */ f32 f13fc;
    /* 0x1400 */ u8 c1400[4];
} FxGridInitWork;
#endif

static s32 fx_grid_init_p3(FxWaveCtl* ctl, s32 unused, FxGridInitWork* w)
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
    w->w4c = 1;
    w->mote_rate = 0x272;
    w->f75c = 10.0f;
    w->f760 = 8.0f;
    w->f758 = 12.0f;
    w->h764 = 0x80;
    w->h766 = 0x40;
    w->h768 = 0;
    w->h76a = 0;
    w->h76c = 0x20;
    w->h76e = 0x40;
    w->c770 = 0x80;
    w->c771 = 0x40;
    w->c772 = 0x20;
    w->c773 = 0x20;
    w->c774 = 0x20;
    w->c775 = 0x18;
    w->c776 = 8;
    w->c777 = 0x60;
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
    w->f7e0 = 55.0f;
    w->f7e4 = 32.0f;
    w->f7e8 = 16.0f;
    w->f7ec = 16.0f;
    w->c7f0[0] = 0x80;
    w->c7f0[1] = 0x40;
    w->c7f0[2] = 0x20;
    w->c7f0[3] = 0x30;
    w->f13f8 = 12.0f;
    w->f13fc = 6.0f;
    w->c1400[0] = 0x80;
    w->c1400[1] = 0x40;
    w->c1400[2] = 0x20;
    w->c1400[3] = 0x30;
    return ret;
}
