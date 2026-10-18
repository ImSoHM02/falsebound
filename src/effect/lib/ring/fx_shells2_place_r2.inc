/*
 * The two shells of the path funnel (z064, z154, z068; fx_shells2_place_r1 at other offsets, always both shells): shell
 * 0 is a sphere of 64 points round the near end of the funnel, shell 1 (round the far end) is flattened - its height
 * is the absolute value of the sphere's and its radius in the plane is halved.
 */
typedef struct FxShells2Work_fxshells2placer2 {
    /* 0x000 */ u8 pad0[0x5C];
    /* 0x05C */ Vec start1;
    /* 0x068 */ u8 pad68[0x80 - 0x68];
    /* 0x080 */ Vec start0;
    /* 0x08C */ u8 pad8C[0xD4 - 0x8C];
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ u8 padD8[0x168 - 0xD8];
    /* 0x168 */ s32 prog[2];
    /* 0x170 */ u8 pad170[4];
    /* 0x174 */ s32 left[2];
    /* 0x17C */ u8 pad17C[4];
    /* 0x180 */ s32 seed;
    /* 0x184 */ u8 pad184[0xC];
    /* 0x190 */ f32 kr[2];
    /* 0x198 */ u8 pad198[0x1B4 - 0x198];
    /* 0x1B4 */ u8 amax;           /* read as a byte by the original */
    /* 0x1B5 */ u8 amax_pad[3];
} FxShells2Work_fxshells2placer2;

typedef struct FxShells2Scratch_fxshells2placer2 {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxShells2Scratch_fxshells2placer2;

static void fx_shells2_place_r2(void* unused, FxShells2Work_fxshells2placer2* w, FxShells2Scratch_fxshells2placer2* s)
{
    s32 base = w->seed * w->frame;
    s32 g;
    s32 k;
    s32 q;
    s32 c1;
    s32 c2;
    s32 m;
    f32 kr;
    f32 f;
    f32 h;
    f32 rad;

    c1 = base + 0x2B8A3;
    c2 = base + 0x407BC;
    m = 0;
    for (g = 0; g < 2; g++) {
        q = w->prog[g];
        if (q < 0) {
            q = 0;
        }
        kr = w->kr[g];
        if (w->frame % 2 != 0) {
            kr = 1.05f * kr;
        }
        if (g == 0) {
            s->org[g] = w->start0;
        } else {
            s->org[g] = w->start1;
        }
        for (k = 0; k < 64; k++) {
            rad = (kr * (f32)q) / 16384.0f;
            f = rad * fn_800A99F4(c1 + m * 0x6385);
            h = rad * fn_800A99F4(c1 + m * 0x6385 + 0x4000);
            if (g != 0) {
                f = (f32)fx_fabs(rad * fn_800A99F4(c1 + m * 0x6385));
                h *= 0.5f;
            }
            s->pts[g][k].x = h * fn_800A99F4(c2 + m * 0x9364);
            s->pts[g][k].y = f;
            s->pts[g][k].z = h * fn_800A99F4(c2 + m * 0x9364 + 0x4000);
            PSVECAdd(&s->org[g], &s->pts[g][k], &s->pts[g][k]);
            m++;
        }
        s->alpha[g] = (w->amax * w->left[g]) / 16384;
    }
}
