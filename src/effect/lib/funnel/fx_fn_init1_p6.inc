/* Patched from fx_fn_init1: same layout, other start values. */
/*
 * Start state of the first part of the funnel effect (b000, b172, b173; the part fx_fn_update runs): loads three
 * textures (the result is 5 when one is missing, else 0), resets the effect scale, and sets the constants of the
 * five parts (rings, line, mesh, helices, lattice): sizes, rates, colours and texture cells, with the two ring
 * records (+0xFC / +0x108 and the paired floats and colour bytes) filled in a loop.
 */
#ifndef FX_FN_INIT1_WORK
#define FX_FN_INIT1_WORK
typedef struct FxFnInit1Work {
    /* 0x0000 */ GameTexBuf* tex[3];
    /* 0x000C */ u8 padc[0x44];
    /* 0x0050 */ s32 k50;
    /* 0x0054 */ s32 k54;
    /* 0x0058 */ s32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ u8 pad60[0x18];
    /* 0x0078 */ f32 k78;
    /* 0x007C */ s32 k7c;
    /* 0x0080 */ s32 k80;
    /* 0x0084 */ s32 k84;
    /* 0x0088 */ s32 k88;
    /* 0x008C */ s32 k8c;
    /* 0x0090 */ s32 k90;
    /* 0x0094 */ s32 k94;
    /* 0x0098 */ f32 k98;
    /* 0x009C */ f32 k9c;
    /* 0x00A0 */ f32 ka0;
    /* 0x00A4 */ f32 ka4;
    /* 0x00A8 */ u8 ca8[8];
    /* 0x00B0 */ s32 kb0;
    /* 0x00B4 */ s32 kb4;
    /* 0x00B8 */ s32 kb8;
    /* 0x00BC */ f32 kbc;
    /* 0x00C0 */ f32 kc0;
    /* 0x00C4 */ f32 kc4;
    /* 0x00C8 */ s16 hc8[6];
    /* 0x00D4 */ u8 cd4[8];
    /* 0x00DC */ f32 kdc;
    /* 0x00E0 */ f32 ke0;
    /* 0x00E4 */ f32 ke4;
    /* 0x00E8 */ s16 he8[6];
    /* 0x00F4 */ u8 cf4[8];
    /* 0x00FC */ s32 tfc[2];
    /* 0x0104 */ s32 k104;
    /* 0x0108 */ s32 t108[2];
    /* 0x0110 */ s32 k110;
    /* 0x0114 */ s32 k114;
    /* 0x0118 */ f32 k118;
    /* 0x011C */ f32 k11c;
    /* 0x0120 */ f32 k120;
    /* 0x0124 */ f32 f124[2];
    /* 0x012C */ f32 f12c[2];
    /* 0x0134 */ f32 f134[2];
    /* 0x013C */ u8 c13c[2];
    /* 0x013E */ u8 c13e[2];
    /* 0x0140 */ u8 c140[2];
    /* 0x0142 */ u8 c142[2];
    /* 0x0144 */ u8 c144[2];
    /* 0x0146 */ u8 c146[2];
    /* 0x0148 */ u8 k148;
    /* 0x0149 */ u8 k149;
    /* 0x014A */ s16 h14a[6];
    /* 0x0156 */ u8 pad156[0x2];
    /* 0x0158 */ f32 k158;
    /* 0x015C */ f32 k15c;
    /* 0x0160 */ u8 c160[35];
    /* 0x0183 */ u8 pad183[0x1];
    /* 0x0184 */ s32 k184;
    /* 0x0188 */ s32 k188;
    /* 0x018C */ s32 k18c;
    /* 0x0190 */ s32 k190;
    /* 0x0194 */ s32 k194;
    /* 0x0198 */ s32 k198;
    /* 0x019C */ s32 k19c;
    /* 0x01A0 */ s32 k1a0;
    /* 0x01A4 */ s32 k1a4;
    /* 0x01A8 */ s32 k1a8;
    /* 0x01AC */ u8 c1ac[3];
} FxFnInit1Work;
#endif

static s32 fx_fn_init1_p6(FxWaveCtl* ctl, s32 unused1, FxFnInit1Work* w)
{
    s32 i;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->k50 = 0;
    w->k54 = 0;
    w->k58 = -1;
    w->k78 = 1.5f;
    w->k7c = 0;
    w->k80 = 0x800;
    w->k84 = 0;
    w->k88 = 0x800;
    w->k5c = 1.10000002f;
    w->k8c = 0;
    w->k90 = 0;
    w->k98 = 60.0f;
    w->k9c = 120.0f;
    w->ka0 = 60.0f;
    w->ka4 = 120.0f;
    w->k94 = 0x300;
    w->kb0 = 0x4000;
    w->kb4 = 0x400;
    w->ca8[0] = 0xFF;
    w->ca8[1] = 0xA0;
    w->ca8[2] = 0xA0;
    w->ca8[3] = 0xFF;
    w->ca8[4] = 0xFF;
    w->ca8[5] = 0x40;
    w->ca8[6] = 0x0;
    w->ca8[7] = 0x80;
    w->kb8 = 0x80;
    w->kbc = 128.0f;
    w->kc0 = 12.0f;
    w->kc4 = w->kc0;
    w->hc8[0] = 1;
    w->hc8[1] = 0x10;
    w->hc8[2] = 0x40;
    w->hc8[3] = 0x40;
    w->hc8[4] = (s16) ((w->hc8[2] / 8) * 2);
    w->hc8[5] = (s16) ((w->hc8[3] / 8) * 2);
    w->cd4[0] = 0x80;
    w->cd4[1] = 0x40;
    w->cd4[2] = 0x0;
    w->cd4[3] = 0x80;
    w->cd4[4] = 0x80;
    w->cd4[5] = 0x40;
    w->cd4[6] = 0x0;
    w->cd4[7] = 0x80;
    w->kdc = 5.0f;
    w->ke0 = w->kdc;
    w->ke4 = 3.0f;
    w->he8[0] = 1;
    w->he8[1] = 0x10;
    w->he8[2] = 0x80;
    w->he8[3] = 0x80;
    w->he8[4] = 0;
    w->he8[5] = 0;
    w->cf4[0] = 0x60;
    w->cf4[1] = 0x50;
    w->cf4[2] = 0x50;
    w->cf4[3] = 0x80;
    w->cf4[4] = 0xFF;
    w->cf4[5] = 0x40;
    w->cf4[6] = 0x0;
    w->cf4[7] = 0x80;
    w->k118 = 400.0f;
    w->k11c = 20.0f;
    w->k120 = 20.0f;
    for (i = 0; i < 2; i++) {
        w->t108[i] = 0x4000;
        w->tfc[i] = 0;
        if (i == 0) {
            w->f124[i] = w->k118;
            w->f12c[i] = w->k11c;
            w->f134[i] = w->k120;
        } else {
            w->f124[i] = w->k118 * w->k78;
            w->f12c[i] = w->k11c * w->k78;
            w->f134[i] = w->k120 * w->k78;
        }
        w->c13c[i] = 0x80;
        w->c13e[i] = 0x70;
        w->c140[i] = 0x70;
        w->c142[i] = 0xFF;
        w->c144[i] = 0x60;
        w->c146[i] = 0x10;
    }
    w->k149 = 0x80;
    w->k148 = w->k149;
    w->k104 = 0x1000;
    w->k110 = 0x400;
    w->k114 = 0x200;
    w->h14a[0] = 0x80;
    w->h14a[1] = 0x80;
    w->h14a[2] = 0;
    w->h14a[3] = 0;
    w->h14a[4] = 0x20;
    w->h14a[5] = 0x20;
    w->k188 = 0;
    w->c160[0] = 0x80;
    w->c160[5] = 0x40;
    w->c160[10] = 0x30;
    w->c160[15] = 0xFF;
    w->c160[20] = 0x60;
    w->c160[25] = 0x10;
    w->c160[30] = 0x80;
    w->k18c = 0;
    w->c160[1] = 0x80;
    w->c160[6] = 0x40;
    w->c160[11] = 0x30;
    w->c160[16] = 0xFF;
    w->c160[21] = 0x60;
    w->c160[26] = 0x10;
    w->c160[31] = 0x80;
    w->k190 = 0;
    w->c160[2] = 0x80;
    w->c160[7] = 0x40;
    w->c160[12] = 0x30;
    w->c160[17] = 0xFF;
    w->c160[22] = 0x60;
    w->c160[27] = 0x10;
    w->c160[32] = 0x80;
    w->k194 = 0;
    w->c160[3] = 0x80;
    w->c160[8] = 0x40;
    w->c160[13] = 0x30;
    w->c160[18] = 0xFF;
    w->c160[23] = 0x60;
    w->c160[28] = 0x10;
    w->c160[33] = 0x80;
    w->k198 = 0;
    w->c160[4] = 0x80;
    w->c160[9] = 0x40;
    w->c160[14] = 0x30;
    w->c160[19] = 0xFF;
    w->c160[24] = 0x60;
    w->c160[29] = 0x10;
    w->c160[34] = 0x80;
    w->k158 = 500.0f;
    w->k15c = 30.0f;
    w->k184 = 0x555;
    w->k19c = 0x300;
    w->k1a0 = 0;
    w->k1a4 = 3;
    w->k1a8 = 4;
    w->c1ac[0] = 0xFF;
    w->c1ac[1] = 0x80;
    w->c1ac[2] = 0x10;
    return ret;
}
