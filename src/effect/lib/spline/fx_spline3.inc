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
static inline void fx_spline_table(f32* x, f32* y, f32* z, s32 n)
{
    f32 h[8];
    f32 d[8];
    f32 t;
    s32 i;

    z[n - 1] = 0.0f;
    z[0] = 0.0f;
    for (i = 0; i < n - 1; i++) {
        h[i] = x[i + 1] - x[i];
        d[i + 1] = (y[i + 1] - y[i]) / h[i];
    }
    z[1] = d[2] - d[1] - h[0] * z[0];
    d[1] = 2.0f * (x[2] - x[0]);
    for (i = 1; i < n - 2; i++) {
        t = h[i] / d[i];
        z[i + 1] = d[i + 2] - d[i + 1] - t * z[i];
        d[i + 1] = 2.0f * (x[i + 2] - x[i]) - t * h[i];
    }
    z[n - 2] -= h[n - 2] * z[n - 1];
    for (i = n - 2; i > 0; i--) {
        z[i] = (z[i] - h[i] * z[i + 1]) / d[i];
    }
}

static inline f32 fx_spline_value(f32 t, f32* x, f32* y, f32* z, s32 n)
{
    s32 i;
    s32 j;
    s32 k;
    f32 d;
    f32 h;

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
    h = x[i + 1] - x[i];
    d = t - x[i];
    return y[i] + d * (d * (3.0f * z[i] + d * (z[i + 1] - z[i]) / h) + ((y[i + 1] - y[i]) / h - h * (2.0f * z[i] + z[i + 1])));
}

static s32 fx_spline3(FxSpline* sp)
{
    f32 t[8];
    f32 zx[8];
    f32 zy[8];
    f32 zz[8];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ts;
    f32 step;
    f32 fm;
    s32 i;
    s32 k;

    if (sp->n < 3 || sp->n > 8 || sp->m > 6) {
        return 0;
    }
    t[0] = 0.0f;
    for (i = 1; i < sp->n; i++) {
        dx = sp->x[i] - sp->x[i - 1];
        dy = sp->y[i] - sp->y[i - 1];
        dz = sp->z[i] - sp->z[i - 1];
        t[i] = t[i - 1] + fx_sqrtf(dx * dx + dy * dy + dz * dz);
    }
    for (i = 1; i < sp->n; i++) {
        t[i] = t[i] / t[sp->n - 1];
    }
    fx_spline_table(t, sp->x, zx, sp->n);
    fx_spline_table(t, sp->y, zy, sp->n);
    fx_spline_table(t, sp->z, zz, sp->n);
    fm = (f32)sp->m;
    step = 1.0f / ((f32)(sp->n - 1) * fm);
    ts = 0.0f;
    for (k = 0; (f32)k < (f32)(sp->n - 1) * fm; k++) {
        sp->out[k].x = fx_spline_value(ts, t, sp->x, zx, sp->n);
        sp->out[k].y = fx_spline_value(ts, t, sp->y, zy, sp->n);
        sp->out[k].z = fx_spline_value(ts, t, sp->z, zz, sp->n);
        ts += step;
    }
    return 1;
}
