/*
 * Start state of the z030 family's effect (the 16-point three-ring part and the 16-orb ring, with the single band): loads four
 * textures (the result is 5 when one is missing, else 0), copies the controller's source point and direction and fills
 * the tables (the point progress runs from 0 down to a full turn in sixteenths, the phases start at 0).
 */
#ifndef FX_Z30_INIT_A_WORK_DEFINED
#define FX_Z30_INIT_A_WORK_DEFINED
typedef struct FxZ30InitAWork {
    /* 0x0000 */ GameTexBuf* tex[4];
    /* 0x0010 */ u8 pad10[0x1C];
    /* 0x002C */ Vec dir;
    /* 0x0038 */ Vec src;
    /* 0x0044 */ s32 flags;
    /* 0x0048 */ s32 frame;
    /* 0x004C */ s32 stage;
    /* 0x0050 */ u8 pad50[0xC];
    /* 0x005C */ s32 size;
    /* 0x0060 */ s32 size_rate;
    /* 0x0064 */ s32 prog_b;
    /* 0x0068 */ s32 rate_b;
    /* 0x006C */ s32 mode;
    /* 0x0070 */ f32 r0;
    /* 0x0074 */ f32 r1;
    /* 0x0078 */ f32 k78;
    /* 0x007C */ f32 k7c;
    /* 0x0080 */ u8 col_b[10];
    /* 0x008A */ u8 pad8a[0x2];
    /* 0x008C */ s32 off_b;
    /* 0x0090 */ f32 amp_b;
    /* 0x0094 */ u8 pad94[0xC0];
    /* 0x0154 */ s32 prog[16];
    /* 0x0194 */ s32 phase[16];
    /* 0x01D4 */ s32 rate_r;
    /* 0x01D8 */ f32 amp_r0;
    /* 0x01DC */ f32 base_r0;
    /* 0x01E0 */ f32 spin_r0;
    /* 0x01E4 */ f32 amp2_r0;
    /* 0x01E8 */ f32 base2_r0;
    /* 0x01EC */ u8 col_r0[4];
    /* 0x01F0 */ s32 rate_r1;
    /* 0x01F4 */ f32 amp_r1;
    /* 0x01F8 */ f32 base_r1;
    /* 0x01FC */ f32 spin_r1;
    /* 0x0200 */ f32 amp2_r1;
    /* 0x0204 */ f32 base2_r1;
    /* 0x0208 */ u8 col_r1[4];
    /* 0x020C */ s32 rate_r2;
    /* 0x0210 */ f32 amp_r2;
    /* 0x0214 */ f32 base_r2;
    /* 0x0218 */ f32 spin_r2;
    /* 0x021C */ f32 amp2_r2;
    /* 0x0220 */ f32 base2_r2;
    /* 0x0224 */ u8 col_r2[4];
    /* 0x0228 */ u8 pad228[0xC4];
    /* 0x02EC */ s32 prog2[16];
    /* 0x032C */ u8 pad32c[0x20];
    /* 0x034C */ f32 flick;
    /* 0x0350 */ s32 rate_o;
    /* 0x0354 */ s32 k354;
    /* 0x0358 */ s32 spin;
    /* 0x035C */ f32 ra;
    /* 0x0360 */ f32 rb;
    /* 0x0364 */ f32 rc;
    /* 0x0368 */ f32 rd;
    /* 0x036C */ f32 re;
    /* 0x0370 */ u8 col[4];
    /* 0x0374 */ s32 ncell;
    /* 0x0378 */ f32 tw;
    /* 0x037C */ f32 th;
    /* 0x0380 */ s16 cells[16];
    /* 0x03A0 */ u8 pad3a0[0xC];
    /* 0x03AC */ s32 prog_c;
    /* 0x03B0 */ s32 rate_c;
    /* 0x03B4 */ f32 radius_c;
    /* 0x03B8 */ f32 gap_c;
    /* 0x03BC */ f32 gap2_c;
    /* 0x03C0 */ u8 col_c[10];
    /* 0x03CA */ u8 pad3ca[0x2];
    /* 0x03CC */ s32 off_c;
    /* 0x03D0 */ f32 amp_c;
    /* 0x03D4 */ s32 light_mode;
    /* 0x03D8 */ s32 light_lv;
    /* 0x03DC */ s32 light_slot;
    /* 0x03E0 */ s32 light_flags;
    /* 0x03E4 */ u8 light_rgb[3];
} FxZ30InitAWork;
#endif


static s32 fx_z30_init_a(FxWaveCtl* ctl, s32 cmd, FxZ30InitAWork* w)
{
    s32 ret;
    u32 i;
    u32 j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->frame = 0;
    w->src = ctl->src;
    w->dir = ctl->dir;
    w->size = 0;
    w->size_rate = 0x400;
    w->prog_b = 0;
    w->rate_b = 0x400;
    w->r0 = 2.0f;
    w->r1 = 6.0f;
    w->mode = 0;
    w->k78 = 10.0f;
    w->k7c = 24.0f;
    w->col_b[0] = 0xFF;
    w->col_b[1] = 0xEF;
    w->col_b[2] = 0xDF;
    w->col_b[4] = 0xFF;
    w->col_b[3] = w->col_b[4];
    w->col_b[5] = 0x80;
    w->col_b[6] = 0x20;
    w->col_b[7] = 0;
    w->col_b[9] = 0x80;
    w->col_b[8] = w->col_b[9];
    w->off_b = 0x800;
    w->amp_b = 1.2f;
    for (i = 0; i < 16; i++) {
        w->prog[i] = ((s32)(i * -16384)) / 16;
        w->phase[i] = 0;
    }
    w->rate_r = w->rate_b * 4;
    w->amp_r0 = 3.0f;
    w->base_r0 = 3.0f;
    w->spin_r0 = 16.0f;
    w->amp2_r0 = 10.0f;
    w->base2_r0 = 5.0f;
    w->col_r0[0] = 0x80;
    w->col_r0[1] = 0x40;
    w->col_r0[2] = 0x20;
    w->col_r0[3] = 0x30;
    w->rate_r1 = w->rate_b * 3;
    w->amp_r1 = 2.0f;
    w->base_r1 = 1.0f;
    w->spin_r1 = 16.0f;
    w->amp2_r1 = 8.0f;
    w->base2_r1 = 2.0f;
    w->col_r1[0] = 0x80;
    w->col_r1[1] = 0x40;
    w->col_r1[2] = 0x20;
    w->col_r1[3] = 0x40;
    w->rate_r2 = w->rate_b * 2;
    w->amp_r2 = 5.0f;
    w->base_r2 = 3.0f;
    w->spin_r2 = 0.0f;
    w->amp2_r2 = 8.0f;
    w->base2_r2 = 2.0f;
    w->col_r2[0] = 0x20;
    w->col_r2[1] = 0x20;
    w->col_r2[2] = 0x20;
    w->col_r2[3] = 0x80;
    for (j = 0; j < 16; j++) {
        w->prog2[j] = ((s32)(j * -16384)) / 16;
    }
    w->flick = 0.0f;
    w->col[0] = 0xFF;
    w->col[1] = 0x60;
    w->col[2] = 0x20;
    w->col[3] = 0x80;
    w->rate_o = 0x487;
    w->k354 = 0x152;
    w->spin = 0x100;
    w->ra = 8.0f;
    w->rb = 8.0f;
    w->rc = 8.0f;
    w->rd = 8.0f;
    w->re = 4.0f;
    w->ncell = 1;
    w->tw = 64.0f;
    w->th = 64.0f;
    w->cells[0] = 0;
    w->cells[4] = 0;
    w->cells[8] = 0x40;
    w->cells[12] = 0x40;
    w->cells[1] = 0x20;
    w->cells[5] = 0x20;
    w->cells[9] = 0x20;
    w->cells[13] = 0x20;
    w->cells[2] = 0x40;
    w->cells[6] = 0;
    w->cells[10] = 0x20;
    w->cells[14] = 0x20;
    w->cells[3] = 0;
    w->cells[7] = 0x20;
    w->cells[11] = 0x20;
    w->cells[15] = 0x20;
    w->prog_c = 0;
    w->rate_c = 0x300;
    w->radius_c = 64.0f;
    w->gap_c = 4.0f;
    w->gap2_c = 3.0f;
    w->col_c[0] = 0xFF;
    w->col_c[1] = 0x60;
    w->col_c[2] = 0x60;
    w->col_c[4] = 0x80;
    w->col_c[3] = w->col_c[4];
    w->col_c[5] = 0xFF;
    w->col_c[6] = 0x20;
    w->col_c[7] = 0;
    w->col_c[9] = 0;
    w->col_c[8] = w->col_c[9];
    w->off_c = 0x800;
    w->amp_c = 1.2f;
    w->light_mode = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_rgb[0] = 0xFF;
    w->light_rgb[1] = 0x20;
    w->light_rgb[2] = 0;
    return ret;
}
