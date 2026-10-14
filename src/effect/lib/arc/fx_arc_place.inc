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
    Vec* pt;
    s32 i;
    s32 j;
    s32 p0;
    s32 p1;
    s32 p2;
    s32 p3;
    s32 p4;
    s32 p5;

    for (j = 0; j < 6; j++) {
        PSVECSubtract(&w->b[j], &w->a[j], &d);
        p0 = j * 0x9235 + w->frame * 0x3553;
        p1 = p0;
        p2 = p0;
        p3 = p0;
        p4 = p0;
        p5 = p0;
        pt = &s->pts[j][0];
        for (i = 0; i <= 24; i++) {
            pt->x = d.x * (f32)i / 24.0f;
            pt->y = d.y * (f32)i / 24.0f;
            pt->z = d.z * (f32)i / 24.0f;
            PSVECAdd(&w->a[j], pt, pt);
            if (j % 2 != 0) {
                v1.x = 1.5f * fn_800A99F4(-p0);
                v1.y = 1.5f * fn_800A99F4(-p1);
                v1.z = 1.5f * fn_800A99F4(-p2);
                v2.x = 0.6f * fn_800A99F4(-p3);
                v2.y = 0.6f * fn_800A99F4(-p4);
                v2.z = 0.6f * fn_800A99F4(-p5);
            } else {
                v1.x = 1.5f * fn_800A99F4(p0);
                v1.y = 1.5f * fn_800A99F4(p1);
                v1.z = 1.5f * fn_800A99F4(p2);
                v2.x = 0.6f * fn_800A99F4(p3);
                v2.y = 0.6f * fn_800A99F4(p3);
                v2.z = 0.6f * fn_800A99F4(p5);
            }
            PSVECAdd(&v1, pt, pt);
            PSVECAdd(&v2, pt, pt);
            p0 += 0x1C86;
            p1 += 0x2186;
            p2 += 0x1D87;
            p3 += 0x6850;
            p4 += 0x5730;
            p5 += 0x7820;
            pt++;
        }
    }
}
