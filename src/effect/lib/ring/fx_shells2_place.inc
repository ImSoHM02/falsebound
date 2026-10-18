/*
 * Places up to 2 shells of 64 points (like fx_sphere64_place): shell g has the progress prog[g] (negative counts as
 * 0), the radius kr[g] * progress / 16384 (1.05 times larger on odd frames) round its own start point, and its alpha
 * is amax * left[g] / 16384. The second shell is skipped when the shell count (k60 + 1 against k64) says so; the angle
 * seeds carry over from the first shell to the second (one running point counter m over both shells, as in
 * fx_funnel_helix2; the radius is assigned inside the point loop).
 */
typedef struct FxShells2Work {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x60 - 0x54];
    /* 0x060 */ s32 k60;
    /* 0x064 */ s32 k64;
    /* 0x068 */ u8 pad68[0x8C - 0x68];
    /* 0x08C */ Vec start0;
    /* 0x098 */ Vec start1;
    /* 0x0A4 */ u8 pada4[0x128 - 0xA4];
    /* 0x128 */ s32 prog[2];
    /* 0x130 */ u8 pad130[4];
    /* 0x134 */ s32 left[2];
    /* 0x13C */ u8 pad13c[4];
    /* 0x140 */ s32 seed;
    /* 0x144 */ u8 pad144[0x150 - 0x144];
    /* 0x150 */ f32 kr[2];
    /* 0x158 */ u8 pad158[0x174 - 0x158];
    /* 0x174 */ u8 amax;           /* read as a byte by the original */
    /* 0x175 */ u8 amax_pad[3];
} FxShells2Work;

typedef struct FxShells2Scratch {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxShells2Scratch;

static void fx_shells2_place(void* unused, FxShells2Work* w, FxShells2Scratch* s)
{
    s32 base = w->seed * w->frame;
    s32 q;
    s32 c2;
    s32 c1;
    s32 n = 2;
    s32 g;
    s32 k;
    s32 m;
    f32 kr;
    f32 f;
    f32 h;
    f32 rad;

    if (w->k60 + 1 < w->k64) {
        n = 1;
    }
    c1 = base + 0x2B8A3;
    c2 = base + 0x407BC;
    m = 0;
    for (g = 0; g < n; g++) {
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
            s->pts[g][k].x = h * fn_800A99F4(c2 + m * 0x9364);
            s->pts[g][k].y = f;
            s->pts[g][k].z = h * fn_800A99F4(c2 + m * 0x9364 + 0x4000);
            PSVECAdd(&s->org[g], &s->pts[g][k], &s->pts[g][k]);
            m++;
        }
        s->alpha[g] = (w->amax * w->left[g]) / 16384;
    }
}
