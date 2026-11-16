/*
 * The 16 corners (four quads of four vertices) of a ribbon between the world
 * points a and b, facing the camera's eye: side_a and side_b are the directions
 * perpendicular to the ribbon at a and b (cross product of the eye ray and
 * the ribbon axis). Quads A and B are the two halves at widths wa and wb,
 * quads C and D the outer edges at widths wa * k and wb * k. *zr keeps the
 * larger of its two floats and is returned.
 */
static f32 fx_ribbon_quads(Vec* out, Vec* a, Vec* b, f32* zr, f32 wa, f32 wb, f32 k)
{
    Vec eye;
    Vec eye_a;
    Vec eye_b;
    Vec side_a;
    Vec side_b;
    Vec off_a;
    Vec off_b;
    Vec axis;

    cam_get_eye(-1, &eye);
    PSVECSubtract(a, &eye, &eye_a);
    PSVECSubtract(b, &eye, &eye_b);
    PSVECSubtract(a, b, &axis);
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
    if (zr[1] > zr[0]) {
        zr[0] = zr[1];
    }
    return zr[0];
}
