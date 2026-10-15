/*
 * The two-row 17-point band of the z030 family (fx_band2b_place_r2 with 17 points and a five-way switch for the radius
 * of the row): row j's circle radius is the progress radius moved by one of two offsets.
 */
typedef struct FxBand2cWork {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec org;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[0x3A0 - 0x4C];
    /* 0x3A0 */ Vec org2;
    /* 0x3AC */ s32 prog;
    /* 0x3B0 */ u8 pad3B0[4];
    /* 0x3B4 */ f32 k3b4;
    /* 0x3B8 */ f32 k3b8;
    /* 0x3BC */ f32 k3bc;
    /* 0x3C0 */ u8 pad3C0[4];
    /* 0x3C4 */ u8 ca;
    /* 0x3C5 */ u8 pad3C5[4];
    /* 0x3C9 */ u8 cb;
    /* 0x3CA */ u8 pad3CA[2];
    /* 0x3CC */ s32 off;
} FxBand2cWork;

typedef struct FxBand2cScratch {
    /* 0x000 */ u8 pad0[0x568];
    /* 0x568 */ f32 sin_t[2][17];
    /* 0x5F0 */ f32 cos_t[2][17];
    /* 0x678 */ u8 alpha[2];
} FxBand2cScratch;

static void fx_band2c_place(void* unused, FxBand2cWork* w, FxBand2cScratch* s)
{
    s32 t;
    s32 off = 0;
    s32 j;
    s32 k;
    s32 u;
    f32 f;
    f32 f0;

    if (w->frame % 2 != 0) {
        off = w->off;
    }
    t = w->prog;
    if (t < 0) {
        t = 0;
    }
    if (t <= 0) {
        w->org2 = w->org;
    } else if (t > 0x4000) {
        w->org2 = w->org;
    }
    f0 = (w->k3b4 * (f32)t) / 16384.0f;
    for (j = 0; j <= 1; j++) {
        switch (j) {
        case 0:
            f = f0;
            break;
        case 1:
            f = f0 - w->k3b8;
            break;
        case 2:
            f = f0 + w->k3b8;
            break;
        case 3:
            f = f0 - w->k3bc;
            break;
        default:
            f = f0 + w->k3bc;
            break;
        }
        for (k = 0; k <= 16; k++) {
            u = off + (k * 0x10000) / 16;
            s->sin_t[j][k] = f * fn_800A99F4(u);
            s->cos_t[j][k] = f * fn_800A99F4(u + 0x4000);
        }
    }
    if (t < 0x2000) {
        s->alpha[0] = w->ca;
        s->alpha[1] = w->cb;
    } else {
        s->alpha[0] = w->ca * (0x4000 - t) / 8192;
        s->alpha[1] = w->cb * (0x4000 - t) / 8192;
    }
}
