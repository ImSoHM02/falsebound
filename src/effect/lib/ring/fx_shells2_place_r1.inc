/* Retargeted from fx_shells2_place (same code at other offsets and constants). */
/*
 * Places up to 2 shells of 64 points (like fx_sphere64_place): shell g has the progress prog[g] (negative counts as
 * 0), the radius kr[g] * progress / 16384 (1.05 times larger on odd frames) round its own start point, and its alpha
 * is amax * left[g] / 16384. The second shell is skipped when the shell count (k60 + 1 against k64) says so; the angle
 * seeds carry over from the first shell to the second.
 */
typedef struct FxShells2Work_fxshells2placer1 {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0xC];
    /* 0x060 */ s32 k60;
    /* 0x064 */ s32 k64;
    /* 0x068 */ u8 pad68[0x18];
    /* 0x080 */ Vec start0;
    /* 0x08C */ Vec start1;
    /* 0x098 */ u8 pad98[0x84];
    /* 0x11C */ s32 prog[2];
    /* 0x124 */ u8 pad124[0x4];
    /* 0x128 */ s32 left[2];
    /* 0x130 */ u8 pad130[0x4];
    /* 0x134 */ s32 seed;
    /* 0x138 */ u8 pad138[0xC];
    /* 0x144 */ f32 kr[2];
    /* 0x14C */ u8 pad14C[0x1C];
    /* 0x168 */ u8 amax;           /* read as a byte by the original */
    /* 0x169 */ u8 amax_pad[3];
} FxShells2Work_fxshells2placer1;

typedef struct FxShells2Scratch_fxshells2placer1 {
    /* 0x000 */ u8 pad0[0x13A4];
    /* 0x13A4 */ Vec org[2];
    /* 0x13BC */ Vec pts[2][64];
    /* 0x19BC */ u8 alpha[2];
} FxShells2Scratch_fxshells2placer1;

static void fx_shells2_place_r1(void* unused, FxShells2Work_fxshells2placer1* w, FxShells2Scratch_fxshells2placer1* s)
{
    s32 n = 2;
    s32 base = w->seed * w->frame;
    s32 g;
    s32 k;
    s32 q;
    s32 c1;
    s32 c2;
    s32 t1;
    s32 t2;
    f32 kr;
    f32 rad;
    f32 f;
    f32 h;

    if (w->k60 + 1 < w->k64) {
        n = 1;
    }
    c1 = base + 0x2B8A3;
    c2 = base + 0x407BC;
    for (g = 0; g < n; g++) {
        q = w->prog[g];
        if (q < 0) {
            q = 0;
        }
        kr = w->kr[g];
        if (w->frame % 2 != 0) {
            kr *= 1.05f;
        }
        if (g == 0) {
            s->org[g] = w->start0;
        } else {
            s->org[g] = w->start1;
        }
        t1 = c1;
        t2 = c2;
        rad = (kr * (f32)q) / 16384.0f;
        for (k = 0; k < 64; k++) {
            f = rad * fn_800A99F4(t1);
            h = rad * fn_800A99F4(t1 + 0x4000);
            s->pts[g][k].x = h * fn_800A99F4(t2);
            s->pts[g][k].y = f;
            s->pts[g][k].z = h * fn_800A99F4(t2 + 0x4000);
            PSVECAdd(&s->org[g], &s->pts[g][k], &s->pts[g][k]);
            c2 += 0x9364;
            t1 += 0x6385;
            t2 += 0x9364;
            c1 += 0x6385;
        }
        s->alpha[g] = (w->amax * w->left[g]) / 16384;
    }
}
