/*
 * Two helices of 64 points for the funnel effect (like fx_wave_ring): helix j
 * has the radius amp[j] * n[j] / 16384 (n clamped at 0, amp scaled by 1.05 on
 * odd frames), starts at the position pos[j] and winds on with fixed angle
 * steps per point (continuing from the previous helix); its alpha is alpha *
 * fade[j] / 16384. The angles come from one running point counter m over both
 * helices (`a + m * step`: the original's form, which gives its registers; a
 * copy stepped per helix or `t + k * step` colour differently), and the radius
 * is assigned inside the point loop (hoisted by the compiler).
 */
static void fx_funnel_helix2(void* unused, FxFnHelixWork* w, FxFnHelixScratch* s)
{
    s32 spin;
    s32 a1;
    s32 a2;
    s32 j;
    s32 n;
    s32 k;
    s32 m;
    f32 amp;
    f32 sb;
    f32 sa;
    f32 rad;

    spin = w->spin * w->frame;
    a1 = spin + 0x2B8A3;
    a2 = spin + 0x407BC;
    m = 0;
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
        for (k = 0; k < 64; k++) {
            rad = amp * (f32)n / 16384.0f;
            sb = rad * fn_800A99F4(a1 + m * 0x6385);
            sa = rad * fn_800A99F4(a1 + m * 0x6385 + 0x4000);
            s->pts[j][k].x = sa * fn_800A99F4(a2 + m * 0x9364);
            s->pts[j][k].y = sb;
            s->pts[j][k].z = sa * fn_800A99F4(a2 + m * 0x9364 + 0x4000);
            PSVECAdd(&s->org[j], &s->pts[j][k], &s->pts[j][k]);
            m++;
        }
        s->alpha[j] = w->alpha * w->fade[j] / 16384;
    }
}
