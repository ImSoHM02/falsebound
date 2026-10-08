/*
 * The 16 corners (four quads of four vertices) of a ribbon between the world
 * points a and b, facing the camera's eye: s1 and s2 are the directions
 * perpendicular to the ribbon at a and b (cross product of the eye ray and
 * the ribbon axis). Quads A and B are the two halves at widths wa and wb,
 * quads C and D the outer edges at widths wa * k and wb * k. *zr keeps the
 * larger of its two floats and is returned.
 */
static f32 fx_ribbon_quads(Vec* out, Vec* a, Vec* b, f32* zr, f32 wa, f32 wb, f32 k)
{
    Vec eye;
    Vec da;
    Vec db;
    Vec s1;
    Vec s2;
    Vec v1;
    Vec v2;
    Vec ab;

    fn_800943E8(-1, &eye);
    PSVECSubtract(a, &eye, &da);
    PSVECSubtract(b, &eye, &db);
    PSVECSubtract(a, b, &ab);
    PSVECCrossProduct(&da, &ab, &s1);
    PSVECNormalize(&s1, &s1);
    PSVECCrossProduct(&db, &ab, &s2);
    PSVECNormalize(&s2, &s2);
    PSVECScale(&s1, &v1, wa);
    PSVECScale(&s2, &v2, wb);
    PSVECAdd(a, &v1, &out[0]);
    out[1] = *a;
    out[2] = *b;
    PSVECAdd(b, &v2, &out[3]);
    PSVECSubtract(a, &v1, &out[4]);
    out[5] = *a;
    out[6] = *b;
    PSVECSubtract(b, &v2, &out[7]);
    PSVECScale(&s1, &v1, wa * k);
    PSVECScale(&s2, &v2, wb * k);
    PSVECAdd(a, &v1, &out[8]);
    out[9] = out[0];
    out[10] = out[3];
    PSVECAdd(b, &v2, &out[11]);
    PSVECSubtract(a, &v1, &out[12]);
    out[13] = out[4];
    out[14] = out[7];
    PSVECSubtract(b, &v2, &out[15]);
    if (zr[1] > zr[0]) {
        zr[0] = zr[1];
    }
    return zr[0];
}
