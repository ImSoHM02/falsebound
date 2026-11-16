/*
 * The two-row 17-point band of the z030 family (fx_band2b_place_r2 with 17 points and a five-way switch for the radius
 * of the row): row j's circle radius is the progress radius moved by one of two offsets.
 */
typedef struct FxBand2eWork {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec org;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[0x3A0 - 0x4C];
    /* 0x3A0 */ Vec org2;
    /* 0x3AC */ s32 prog;
    /* 0x3B0 */ u8 pad3B0[4];
    /* 0x3B4 */ f32 radius;
    /* 0x3B8 */ f32 gap;
    /* 0x3BC */ f32 gap2;
    /* 0x3C0 */ u8 pad3C0[4];
    /* 0x3C4 */ u8 ca;
    /* 0x3C5 */ u8 pad3C5[4];
    /* 0x3C9 */ u8 cb;
    /* 0x3CA */ u8 pad3CA[2];
    /* 0x3CC */ s32 off;
} FxBand2eWork;

typedef struct FxBand2eScratch {
    /* 0x000 */ u8 pad0[0x568];
    /* 0x568 */ f32 sin_t[2][17];
    /* 0x5F0 */ f32 cos_t[2][17];
    /* 0x678 */ u8 alpha[2];
} FxBand2eScratch;

static void fx_band2e_place(void* unused, FxBand2eWork* w, FxBand2eScratch* s)
{
    s32 progress;
    s32 off = 0;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
    f32 base_r;

    if (w->frame % 2 != 0) {
        off = w->off;
    }
    progress = w->prog;
    if (progress < 0) {
        progress = 0;
    }
    if (progress <= 0) {
        w->org2 = w->org;
    } else if (progress > 0x4000) {
        w->org2 = w->org;
    }
    base_r = (w->radius * (f32)progress) / 16384.0f;
    for (j = 0; j <= 1; j++) {
        switch (j) {
        case 0:
            radius = base_r;
            break;
        case 1:
            radius = base_r - w->gap;
            break;
        case 2:
            radius = base_r + w->gap;
            break;
        case 3:
            radius = base_r - w->gap2;
            break;
        default:
            radius = base_r + w->gap2;
            break;
        }
        for (k = 0; k <= 16; k++) {
            angle = off + (k * 0x10000) / 16;
            s->sin_t[j][k] = radius * math_sin(angle);
            s->cos_t[j][k] = radius * math_sin(angle + 0x4000);
        }
    }
    if (progress < 0x2000) {
        s->alpha[0] = w->ca;
        s->alpha[1] = w->cb;
    } else {
        s->alpha[0] = w->ca * (0x4000 - progress) / 8192;
        s->alpha[1] = w->cb * (0x4000 - progress) / 8192;
    }
}
