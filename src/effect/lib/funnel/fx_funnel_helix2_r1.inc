/* Retargeted from fx_funnel_helix2 (same code at other offsets and constants). */
/*
 * Two helices of 64 points for the funnel effect (like fx_wave_ring): helix j
 * has the radius amp[j] * n[j] / 16384 (n clamped at 0, amp scaled by 1.05 on
 * odd frames), starts at the position pos[j] and winds on with fixed angle
 * steps per point (continuing from the previous helix); its alpha is alpha *
 * fade[j] / 16384.
 */
typedef struct FxFnHelixWork_fxfunnelhelix2r1 {
    /* 0x000 */ u8 pad0[0x5C];
    /* 0x05C */ Vec pos1;
    /* 0x068 */ u8 pad68[0x18];
    /* 0x080 */ Vec pos0;
    /* 0x08C */ u8 pad8C[0x48];
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ u8 padD8[0x90];
    /* 0x168 */ s32 n[2];
    /* 0x170 */ u8 pad170[0x4];
    /* 0x174 */ s32 fade[2];
    /* 0x17C */ u8 pad17C[0x4];
    /* 0x180 */ s32 spin;
    /* 0x184 */ u8 pad184[0xC];
    /* 0x190 */ f32 amp[2];
    /* 0x198 */ u8 pad198[0x1C];
    /* 0x1B4 */ u8 alpha;
} FxFnHelixWork_fxfunnelhelix2r1;

typedef struct FxFnHelixScratch_fxfunnelhelix2r1 {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxFnHelixScratch_fxfunnelhelix2r1;

static void fx_funnel_helix2_r1(void* unused, FxFnHelixWork_fxfunnelhelix2r1* w, FxFnHelixScratch_fxfunnelhelix2r1* s)
{
    s32 spin;
    s32 a1;
    s32 a2;
    s32 j;
    s32 k;
    s32 n;
    f32 amp;
    f32 rad;
    f32 sa;
    f32 sb;

    spin = w->spin * w->frame;
    a1 = spin + 0x2B8A3;
    a2 = spin + 0x407BC;
    for (j = 0; j < 2; j++) {
        n = w->n[j];
        if (n < 0) {
            n = 0;
        }
        amp = w->amp[j];
        if (w->frame % 2 != 0) {
            amp = 1.05f * amp;
        }
        if (j == 0) {
            s->org[j] = w->pos0;
        } else {
            s->org[j] = w->pos1;
        }
        rad = amp * (f32)n / 16384.0f;
        for (k = 0; k < 64; k++) {
            sb = rad * fn_800A99F4(a1);
            sa = rad * fn_800A99F4(a1 + 0x4000);
            s->pts[j][k].x = sa * fn_800A99F4(a2);
            s->pts[j][k].y = sb;
            s->pts[j][k].z = sa * fn_800A99F4(a2 + 0x4000);
            PSVECAdd(&s->org[j], &s->pts[j][k], &s->pts[j][k]);
            a1 += 0x6385;
            a2 += 0x9364;
        }
        s->alpha[j] = w->alpha * w->fade[j] / 16384;
    }
}
