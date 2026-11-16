/*
 * Natural cubic spline through up to 8 points (FxSpline): the parameter is
 * the normalised chord length. Solves for the second derivatives of the x, y
 * and z coordinates (tridiagonal system, forward elimination and back
 * substitution), then samples (n - 1) * m points at equal parameter steps
 * into out[]. Returns 0 when n is not in 3..8 or m is above 6, else 1.
 * The two helpers are the textbook natural spline (table of y''/6 per knot,
 * binary search of the segment): x[] are the knots, y[] the values, z[] the
 * table; d[] is used 1-based.
 */
static inline void fx_spline_table(f32* x, f32* y, f32* z, int n)
{
    f32 gap[8];
    f32 work[8];
    f32 ratio;
    int i;

    z[n - 1] = 0.0f;
    z[0] = 0.0f;
    for (i = 0; i < n - 1; i++) {
        gap[i] = x[i + 1] - x[i];
        work[i + 1] = (y[i + 1] - y[i]) / gap[i];
    }
    z[1] = work[2] - work[1] - gap[0] * z[0];
    work[1] = 2.0f * (x[2] - x[0]);
    for (i = 1; i < n - 2; i++) {
        ratio = gap[i] / work[i];
        z[i + 1] = work[i + 2] - work[i + 1] - ratio * z[i];
        work[i + 1] = 2.0f * (x[i + 2] - x[i]) - ratio * gap[i];
    }
    z[n - 2] -= gap[n - 2] * z[n - 1];
    for (i = n - 2; i > 0; i--) {
        z[i] = (z[i] - gap[i] * z[i + 1]) / work[i];
    }
}

static inline f32 fx_spline_value(f32 t, f32* x, f32* y, f32* z, int n)
{
    int i;
    int j;
    int k;
    f32 dt;
    f32 gap;

    i = 0;
    j = n - 1;
    while (i < j) {
        k = (i + j) / 2;
        if (x[k] < t) {
            i = k + 1;
        } else {
            j = k;
        }
    }
    if (i > 0) {
        i--;
    }
    gap = x[i + 1] - x[i];
    dt = t - x[i];
    return y[i] + dt * (dt * (3.0f * z[i] + dt * (z[i + 1] - z[i]) / gap) + ((y[i + 1] - y[i]) / gap - gap * (2.0f * z[i] + z[i + 1])));
}

static s32 fx_spline3(FxSpline* sp)
{
    f32 knot[8];
    f32 curv_x[8];
    f32 curv_y[8];
    f32 curv_z[8];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 at;
    f32 step;
    f32 per_seg;
    int i;
    int k;

    if (sp->n < 3 || sp->n > 8 || sp->m > 6) {
        return 0;
    }
    knot[0] = 0.0f;
    for (i = 1; i < sp->n; i++) {
        dx = sp->x[i] - sp->x[i - 1];
        dy = sp->y[i] - sp->y[i - 1];
        dz = sp->z[i] - sp->z[i - 1];
        knot[i] = knot[i - 1] + fx_sqrtf(dx * dx + dy * dy + dz * dz);
    }
    for (i = 1; i < sp->n; i++) {
        knot[i] = knot[i] / knot[sp->n - 1];
    }
    fx_spline_table(knot, sp->x, curv_x, sp->n);
    fx_spline_table(knot, sp->y, curv_y, sp->n);
    fx_spline_table(knot, sp->z, curv_z, sp->n);
    per_seg = (f32)sp->m;
    step = 1.0f / ((f32)(sp->n - 1) * per_seg);
    at = 0.0f;
    for (k = 0; (f32)k < (f32)(sp->n - 1) * per_seg; k++) {
        sp->out[k].x = fx_spline_value(at, knot, sp->x, curv_x, sp->n);
        sp->out[k].y = fx_spline_value(at, knot, sp->y, curv_y, sp->n);
        sp->out[k].z = fx_spline_value(at, knot, sp->z, curv_z, sp->n);
        at += step;
    }
    return 1;
}
