/*
 * Places the six ribbons (FxArcWork): ribbon j runs from a[j] to b[j] in 25 points (24 steps of the straight line),
 * each moved by two sine wobbles of the points' index: v1 (amplitude 1.5, phases 0x1C86, 0x2186, 0x1D87 per point)
 * and v2 (amplitude 0.6, phases 0x6850, 0x5730, 0x7820 per point), with the phases negated on odd ribbons. The
 * start phase is j * 0x9235 + frame * 0x3553. Original quirk: on even ribbons the second wobble's y uses the
 * x phase (the fifth phase is only used on odd ribbons).
 */
static void fx_arc_place(FxWaveCtl* ctl, FxArcWork* w, FxArcScratch* s)
{
    Vec d;
    Vec v1;
    Vec v2;
    s32 j;
    s32 i;
    s32 p;

    for (j = 0; j < 6; j++) {
        PSVECSubtract(&w->b[j], &w->a[j], &d);
        p = j * 0x9235 + w->frame * 0x3553;
        for (i = 0; i <= 24; i++) {
            s->pts[j][i].x = d.x * (f32)i / 24.0f;
            s->pts[j][i].y = d.y * (f32)i / 24.0f;
            s->pts[j][i].z = d.z * (f32)i / 24.0f;
            PSVECAdd(&w->a[j], &s->pts[j][i], &s->pts[j][i]);
            if (j % 2 != 0) {
                v1.x = 1.5f * math_sin(-(p + i * 0x1C86));
                v1.y = 1.5f * math_sin(-(p + i * 0x2186));
                v1.z = 1.5f * math_sin(-(p + i * 0x1D87));
                v2.x = 0.6f * math_sin(-(p + i * 0x6850));
                v2.y = 0.6f * math_sin(-(p + i * 0x5730));
                v2.z = 0.6f * math_sin(-(p + i * 0x7820));
            } else {
                v1.x = 1.5f * math_sin(p + i * 0x1C86);
                v1.y = 1.5f * math_sin(p + i * 0x2186);
                v1.z = 1.5f * math_sin(p + i * 0x1D87);
                v2.x = 0.6f * math_sin(p + i * 0x6850);
                v2.y = 0.6f * math_sin(p + i * 0x6850);
                v2.z = 0.6f * math_sin(p + i * 0x7820);
            }
            PSVECAdd(&v1, &s->pts[j][i], &s->pts[j][i]);
            PSVECAdd(&v2, &s->pts[j][i], &s->pts[j][i]);
        }
    }
}
