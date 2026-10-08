/*
 * Natural cubic spline through up to 8 points (FxSpline): the parameter is
 * the normalised chord length. Solves for the second derivatives of the x, y
 * and z coordinates (tridiagonal system, forward elimination and back
 * substitution), then samples (n - 1) * m points at equal parameter steps
 * into out[]. Returns 0 when n is not in 3..8 or m is above 6, else 1.
 */
static inline void fx_spline_axis(f32* v, f32* t, s32 n, f32* c)
{
    f32 dt[8];
    f32 aa[8];
    f32 mu;
    f32 rhs;
    s32 i;
    s32 k;

    c[n] = 0.0f;
    c[1] = 0.0f;
    for (i = 0; i < n - 1; i++) {
        dt[i] = t[i + 1] - t[i];
        aa[i] = (v[i + 1] - v[i]) / dt[i];
    }
    c[2] = (aa[1] - aa[0]) - dt[0] * c[1];
    aa[0] = 2.0f * (t[2] - t[0]);
    for (k = 1; k < n - 2; k++) {
        mu = dt[k] / aa[k - 1];
        rhs = aa[k + 1] - aa[k];
        aa[k] = 2.0f * (t[k + 2] - t[k]) - mu * dt[k];
        c[k + 2] = rhs - mu * c[k + 1];
    }
    c[n - 1] = c[n - 1] - dt[n - 2] * c[n];
    for (k = n - 1; k >= 2; k--) {
        c[k] = (c[k] - dt[k - 1] * c[k + 1]) / aa[k - 2];
    }
}

static inline s32 fx_spline_find(f32* t, s32 n, f32 ts)
{
    s32 lo = 0;
    s32 hi = n - 1;
    s32 mid;

    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (t[mid] < ts) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }
    return lo;
}

static inline f32 fx_spline_eval(f32* v, f32* t, f32* c, s32 idx, f32 ts)
{
    f32 h = t[idx + 1] - t[idx];
    f32 d = ts - t[idx];
    f32 m0 = c[idx + 1];
    f32 m1 = c[idx + 2];

    return v[idx] + d * ((v[idx + 1] - v[idx]) / h - h * (2.0f * m0 + m1) + d * (3.0f * m0 + d * (m1 - m0) / h));
}

static s32 fx_spline3(FxSpline* sp)
{
    f32 t[9];
    f32 cx[9];
    f32 cy[9];
    f32 cz[9];
    f32 dx, dy, dz, len, ts, step;
    s32 i, k, idx;

    if (sp->n < 3 || sp->n > 8 || sp->m > 6) {
        return 0;
    }
    t[0] = 0.0f;
    for (i = 1; i < sp->n; i++) {
        dx = sp->x[i] - sp->x[i - 1];
        dy = sp->y[i] - sp->y[i - 1];
        dz = sp->z[i] - sp->z[i - 1];
        len = fx_sqrtf(dx * dx + dy * dy + dz * dz);
        t[i] = t[i - 1] + len;
    }
    for (i = 1; i < sp->n; i++) {
        t[i] = t[i] / t[sp->n - 1];
    }
    fx_spline_axis(sp->x, t, sp->n, cx);
    fx_spline_axis(sp->y, t, sp->n, cy);
    fx_spline_axis(sp->z, t, sp->n, cz);
    step = 1.0f / ((f32)(sp->n - 1) * (f32)sp->m);
    ts = 0.0f;
    for (k = 0; (f32)k < (f32)(sp->n - 1) * (f32)sp->m; k++) {
        idx = fx_spline_find(t, sp->n, ts);
        sp->out[k].x = fx_spline_eval(sp->x, t, cx, idx, ts);
        idx = fx_spline_find(t, sp->n, ts);
        sp->out[k].y = fx_spline_eval(sp->y, t, cy, idx, ts);
        idx = fx_spline_find(t, sp->n, ts);
        sp->out[k].z = fx_spline_eval(sp->z, t, cz, idx, ts);
        ts += step;
    }
    return 1;
}
