/*
 * fx_ribbon_quads for a ribbon seen from straight above: the direction the quads are widened across is taken
 * from a fixed "eye ray" (0, -100, 0) instead of the camera eye. Returns 0 when the two points are less than
 * 0.5 apart, else 1.
 */
static s32 fx_ribbon_quads_n1(Vec* out, Vec* a, Vec* b, f32 wa, f32 wb, f32 k)
{
    Vec eye_a;
    Vec eye_b;
    Vec side_a;
    Vec side_b;
    Vec off_a;
    Vec off_b;
    Vec axis;
    s32 ok;

    eye_a.x = 0.0f;
    eye_a.y = -100.0f;
    eye_a.z = 0.0f;
    ok = 1;
    eye_b = eye_a;
    PSVECSubtract(a, b, &axis);
    if (PSVECMag(&axis) < 0.5f) {
        ok = 0;
    }
    PSVECCrossProduct(&eye_a, &axis, &side_a);
    PSVECNormalize(&side_a, &side_a);
    PSVECCrossProduct(&eye_b, &axis, &side_b);
    PSVECNormalize(&side_b, &side_b);
    PSVECScale(&side_a, &off_a, wa);
    PSVECScale(&side_b, &off_b, wb);
    PSVECAdd(a, &off_a, &out[0]);
    out[1] = *a;
    out[2] = *b;
    PSVECAdd(b, &off_b, &out[3]);
    PSVECSubtract(a, &off_a, &out[4]);
    out[5] = *a;
    out[6] = *b;
    PSVECSubtract(b, &off_b, &out[7]);
    PSVECScale(&side_a, &off_a, wa * k);
    PSVECScale(&side_b, &off_b, wb * k);
    PSVECAdd(a, &off_a, &out[8]);
    out[9] = out[0];
    out[10] = out[3];
    PSVECAdd(b, &off_b, &out[11]);
    PSVECSubtract(a, &off_a, &out[12]);
    out[13] = out[4];
    out[14] = out[7];
    PSVECSubtract(b, &off_b, &out[15]);
    return ok;
}
