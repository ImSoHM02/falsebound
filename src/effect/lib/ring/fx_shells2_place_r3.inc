/* Retargeted from fx_shells2_place (same code at other offsets and constants). */
/*
 * Places up to 2 shells of 64 points (like fx_sphere64_place): shell g has the progress prog[g] (negative counts as
 * 0), the radius kr[g] * progress / 16384 (1.05 times larger on odd frames) round its own start point, and its alpha
 * is amax * left[g] / 16384. The second shell is skipped when the shell count (k60 + 1 against k64) says so; the angle
 * seeds carry over from the first shell to the second.
 */
typedef struct FxShells2Work_fxshells2placer3 {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s32 frame;
    /* 0x048 */ u8 pad48[0x54];
    /* 0x09C */ Vec start1;
    /* 0x0A8 */ u8 padA8[0x18];
    /* 0x0C0 */ Vec start0;
    /* 0x0CC */ u8 padCC[0x18];
    /* 0x0E4 */ s32 k60;
    /* 0x0E8 */ s32 k64;
    /* 0x0EC */ u8 padEC[0xA8];
    /* 0x194 */ s32 prog[2];
    /* 0x19C */ u8 pad19C[0x4];
    /* 0x1A0 */ s32 left[2];
    /* 0x1A8 */ u8 pad1A8[0x4];
    /* 0x1AC */ s32 seed;
    /* 0x1B0 */ u8 pad1B0[0xC];
    /* 0x1BC */ f32 kr[2];
    /* 0x1C4 */ u8 pad1C4[0x1C];
    /* 0x1E0 */ u8 amax;
} FxShells2Work_fxshells2placer3;

typedef struct FxShells2Scratch_fxshells2placer3 {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxShells2Scratch_fxshells2placer3;

static void fx_shells2_place_r3(void* unused, FxShells2Work_fxshells2placer3* w, FxShells2Scratch_fxshells2placer3* s)
{
    s32 base = w->seed * w->frame;
    s32 q;
    s32 c1;
    s32 c2;
    s32 n = 2;
    s32 g;
    s32 t1;
    s32 t2;
    s32 k;
    f32 kr;
    f32 f;
    f32 h;
    f32 rad;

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
            kr = 1.05f * kr;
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
