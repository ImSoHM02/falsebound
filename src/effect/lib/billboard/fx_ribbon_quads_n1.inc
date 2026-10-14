/*
 * fx_ribbon_quads for a ribbon seen from straight above: the direction the quads are widened across is taken
 * from a fixed "eye ray" (0, -100, 0) instead of the camera eye. Returns 0 when the two points are less than
 * 0.5 apart, else 1.
 */
static s32 fx_ribbon_quads_n1(Vec* out, Vec* a, Vec* b, f32 wa, f32 wb, f32 k)
{
    Vec da;
    Vec db;
    Vec s1;
    Vec s2;
    Vec v1;
    Vec v2;
    Vec ab;
    s32 ok;

    da.x = 0.0f;
    da.y = -100.0f;
    da.z = 0.0f;
    ok = 1;
    db = da;
    PSVECSubtract(a, b, &ab);
    if (PSVECMag(&ab) < 0.5f) {
        ok = 0;
    }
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
    return ok;
}
