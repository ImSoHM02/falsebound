/*
 * Places the six ribbons (FxArcWork): ribbon j runs from a[j] to b[j] in 25 points (24 steps of the straight line),
 * each moved by two sine wobbles of the points' index: wob1 (amplitude 1.5, phases 0x1C86, 0x2186, 0x1D87 per point)
 * and wob2 (amplitude 0.6, phases 0x6850, 0x5730, 0x7820 per point), with the phases negated on odd ribbons. The
 * start phase is j * 0x9235 + frame * 0x3553. Original quirk: on even ribbons the second wobble's y uses the
 * x phase (the fifth phase is only used on odd ribbons).
 */
static void fx_arc_place(FxWaveCtl* ctl, FxArcWork* w, FxArcScratch* s)
{
    Vec span;
    Vec wob1;
    Vec wob2;
    s32 j;
    s32 i;
    s32 wob_seed;

    for (j = 0; j < 6; j++) {
        PSVECSubtract(&w->b[j], &w->a[j], &span);
        wob_seed = j * 0x9235 + w->frame * 0x3553;
        for (i = 0; i <= 24; i++) {
            s->pts[j][i].x = span.x * (f32)i / 24.0f;
            s->pts[j][i].y = span.y * (f32)i / 24.0f;
            s->pts[j][i].z = span.z * (f32)i / 24.0f;
            PSVECAdd(&w->a[j], &s->pts[j][i], &s->pts[j][i]);
            if (j % 2 != 0) {
                wob1.x = 1.5f * math_sin(-(wob_seed + i * 0x1C86));
                wob1.y = 1.5f * math_sin(-(wob_seed + i * 0x2186));
                wob1.z = 1.5f * math_sin(-(wob_seed + i * 0x1D87));
                wob2.x = 0.6f * math_sin(-(wob_seed + i * 0x6850));
                wob2.y = 0.6f * math_sin(-(wob_seed + i * 0x5730));
                wob2.z = 0.6f * math_sin(-(wob_seed + i * 0x7820));
            } else {
                wob1.x = 1.5f * math_sin(wob_seed + i * 0x1C86);
                wob1.y = 1.5f * math_sin(wob_seed + i * 0x2186);
                wob1.z = 1.5f * math_sin(wob_seed + i * 0x1D87);
                wob2.x = 0.6f * math_sin(wob_seed + i * 0x6850);
                wob2.y = 0.6f * math_sin(wob_seed + i * 0x6850);
                wob2.z = 0.6f * math_sin(wob_seed + i * 0x7820);
            }
            PSVECAdd(&wob1, &s->pts[j][i], &s->pts[j][i]);
            PSVECAdd(&wob2, &s->pts[j][i], &s->pts[j][i]);
        }
    }
}
