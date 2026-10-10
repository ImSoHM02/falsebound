/* Retargeted from fx_grid_init_p6 (same code at other offsets and constants). */
/* Patched from fx_grid_init: same layout, other start values. */
/*
 * Start state of the b012 family's grid effect (fx_grid_step and the 24-column grid): loads three textures (the
 * result is 5 when one is missing, else 0), copies the controller's two end points and its direction into the
 * work area, fills the 64 mote slots with the end points and their start progress (-i * 0x4000 / 64), then the 24
 * columns of 16 cells (progress 0 and -k * 0x4000 / 16 below the column's own start), and sets the effect's
 * constants (sizes, colours, rates).
 */
typedef struct FxGridInitWork_fxgridinitp6n1 {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex1;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 padC[0x18];
    /* 0x024 */ Vec dir;
    /* 0x030 */ Vec src;
    /* 0x03C */ s32 flags;
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 mode;
    /* 0x048 */ s32 stage;
    /* 0x04C */ s32 w4c;
    /* 0x050 */ s32 n;
    /* 0x054 */ Vec a[64];
    /* 0x354 */ u8 pad354[0x300];
    /* 0x654 */ Vec b[64];
    /* 0x954 */ u8 pad954[0x300];
    /* 0xC54 */ s32 prog[64];
    /* 0xD54 */ u8 padD54[0x100];
    /* 0xE54 */ s32 mote_rate;
    /* 0xE58 */ f32 f758;
    /* 0xE5C */ f32 f75c;
    /* 0xE60 */ f32 f760;
    /* 0xE64 */ s16 h764;
    /* 0xE66 */ s16 h766;
    /* 0xE68 */ s16 h768;
    /* 0xE6A */ s16 h76a;
    /* 0xE6C */ s16 h76c;
    /* 0xE6E */ s16 h76e;
    /* 0xE70 */ u8 c770;
    /* 0xE71 */ u8 c771;
    /* 0xE72 */ u8 c772;
    /* 0xE73 */ u8 c773;
    /* 0xE74 */ u8 c774;
    /* 0xE75 */ u8 c775;
    /* 0xE76 */ u8 c776;
    /* 0xE77 */ u8 c777;
    /* 0xE78 */ f32 f778;
    /* 0xE7C */ s32 start[24];
    /* 0xEDC */ s32 row_rate;
    /* 0xEE0 */ f32 f7e0;
    /* 0xEE4 */ f32 f7e4;
    /* 0xEE8 */ f32 f7e8;
    /* 0xEEC */ f32 f7ec;
    /* 0xEF0 */ u8 c7f0[4];
    /* 0xEF4 */ s32 lap[24][16];
    /* 0x14F4 */ s32 cell[24][16];
    /* 0x1AF4 */ s32 grid_rate;
    /* 0x1AF8 */ f32 f13f8;
    /* 0x1AFC */ f32 f13fc;
    /* 0x1B00 */ u8 c1400[4];
} FxGridInitWork_fxgridinitp6n1;

static s32 fx_grid_init_p6_n1(FxWaveCtl* ctl, s32 unused, FxGridInitWork_fxgridinitp6n1* w)
{
    u32 u;
    u32 k;
    s32 g;
    s32 ret;

    w->tex0 = (GameTexBuf*)fn_8008FC84(4, 0, 0x29);
    w->tex1 = (GameTexBuf*)fn_8008FC84(4, 0, 0x29);
    w->tex2 = (GameTexBuf*)fn_8008FC84(4, 0, 1);
    if (w->tex0 != NULL && w->tex1 != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = 5;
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
    for (u = 0; u < 64; u++) {
        w->prog[u] = ((s32)(u * -0x4000)) / 64;
        w->a[u] = ctl->src;
        w->b[u] = ctl->p2;
    }
    w->w4c = 0;
    w->mote_rate = 0x379;
    w->f75c = 16.0f;
    w->f760 = 2.0f;
    w->f758 = 16.0f;
    w->h764 = 0x80;
    w->h766 = 0x40;
    w->h768 = 0;
    w->h76a = 0;
    w->h76c = 0x20;
    w->h76e = 0x40;
    w->c770 = 0x50;
    w->c771 = 0x60;
    w->c772 = 0x80;
    w->c773 = 0x20;
    w->c774 = 0x20;
    w->c775 = 0x18;
    w->c776 = 8;
    w->c777 = 0x60;
    w->f778 = 16.0f;
    for (g = 0; g < 24; g++) {
        w->start[g] = (g * -0x4000) / 24;
        for (k = 0; k < 16; k++) {
            w->lap[g][k] = 0;
            w->cell[g][k] = w->start[g] - ((s32)(k << 14)) / 16;
        }
    }
    w->row_rate = 0x180;
    w->grid_rate = 0x200;
    w->f7e0 = 48.0f;
    w->f7e4 = 32.0f;
    w->f7e8 = 16.0f;
    w->f7ec = 10.0f;
    w->c7f0[0] = 0x50;
    w->c7f0[1] = 0x60;
    w->c7f0[2] = 0x80;
    w->c7f0[3] = 0x10;
    w->f13f8 = 12.0f;
    w->f13fc = 4.0f;
    w->c1400[0] = 0x50;
    w->c1400[1] = 0x60;
    w->c1400[2] = 0x80;
    w->c1400[3] = 0x20;
    return ret;
}
