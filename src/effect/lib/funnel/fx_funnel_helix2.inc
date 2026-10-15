/*
 * Two helices of 64 points for the funnel effect (like fx_wave_ring): helix j
 * has the radius amp[j] * n[j] / 16384 (n clamped at 0, amp scaled by 1.05 on
 * odd frames), starts at the position pos[j] and winds on with fixed angle
 * steps per point (continuing from the previous helix); its alpha is alpha *
 * fade[j] / 16384.
 */
static void fx_funnel_helix2(void* unused, FxFnHelixWork* w, FxFnHelixScratch* s)
{
    s32 spin;
    s32 a1;
    s32 a2;
    s32 j;
    s32 n;
    s32 t1;
    s32 t2;
    s32 k;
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
        t1 = a1;
        t2 = a2;
        rad = amp * (f32)n / 16384.0f;
        for (k = 0; k < 64; k++) {
            sb = rad * fn_800A99F4(t1);
            sa = rad * fn_800A99F4(t1 + 0x4000);
            s->pts[j][k].x = sa * fn_800A99F4(t2);
            s->pts[j][k].y = sb;
            s->pts[j][k].z = sa * fn_800A99F4(t2 + 0x4000);
            PSVECAdd(&s->org[j], &s->pts[j][k], &s->pts[j][k]);
            a2 += 0x9364;
            t1 += 0x6385;
            t2 += 0x9364;
            a1 += 0x6385;
        }
        s->alpha[j] = w->alpha * w->fade[j] / 16384;
    }
}
