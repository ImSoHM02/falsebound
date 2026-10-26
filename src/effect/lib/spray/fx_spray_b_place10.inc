/*
 * Places the ten sprite groups of part B of the spray effects (b004 family), ten sprites each: group i has the
 * progress prog10[i] (clamped to 0..0x4000) and a lap count that turns its two angle seeds; its centre is on a
 * sphere round the effect centre (radius k94 + |k90 sin(progress)|) and its ten sprites lie on a second sphere
 * round that centre (radius k94 + |k90 k98 sin(progress)|, angles from a running pair of seeds). The glow size
 * is kA0 + k9C progress / 16384 + |0.3 k9C sin(angle)|; both alphas ramp up over the first eighth of the
 * progress and fade over the last half (the second one over the last three quarters).
 */
static void fx_spray_b_place10(void* unused, FxSprayB* w, FxSprayScratchB* s)
{
    Vec cen;
    Vec off;
    s32 i;
    s32 j;
    s32 n;
    s32 q;
    s32 lap;
    s32 b2;
    s32 a2;
    s32 b1;
    s32 a1;
    s32 k;
    f32 k90;
    f32 k9C;
    f32 kk;
    f32 kA0;
    f32 fy;
    f32 fx;
    f32 r1;
    f32 r2;
    f32 sz;
    f32 k30;
    f32 oy;
    f32 ox;
    s32 t;

    gfx_get_ot();
    t = w->frame * w->spin_a;
    k90 = w->k90;
    kk = k90 * w->k98;
    k9C = w->k9C;
    k30 = 0.3f * k9C;
    kA0 = w->kA0;
    k = 7;
    n = 7;
    for (i = 0; i < 10; i++, n++) {
        q = w->prog10[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q < 0) {
            q = 0;
        }
        lap = w->lap10[i];
        a1 = n * 0x4353 + lap * 0x6862;
        b1 = n * 0x3932 + lap * 0x4225;
        r1 = w->k94 + (f32)fx_fabs(k90 * math_sin(q));
        fx = r1 * math_sin(a1);
        fy = r1 * math_sin(a1 + 0x4000);
        cen.x = fy * math_sin(b1);
        cen.y = fx;
        cen.z = fy * math_sin(b1 + 0x4000);
        PSVECAdd(&w->center, &cen, &cen);
        r2 = w->k94 + (f32)fx_fabs(kk * math_sin(q));
        sz = kA0 + (k9C * (f32)q) / 16384.0f;
        for (j = 0; j < 10; j++, k++) {
            a2 = n * (k * 0x6253) + t;
            b2 = n * (k * 0x4932) + t;
            a2 += w->lap10[i] * 0x3583;
            b2 += w->lap10[i] * 0x6837;
            ox = r2 * math_sin(a2);
            oy = r2 * math_sin(a2 + 0x4000);
            off.x = oy * math_sin(b2);
            off.y = ox;
            off.z = oy * math_sin(b2 + 0x4000);
            PSVECAdd(&cen, &off, &s->pts[i][j]);
            s->size[i][j] = sz + (f32)__fabs(k30 * math_sin(a2));
        }
        if (q < 0x800) {
            s->alpha1[i] = (w->amax10a * q) / 2048;
        } else if (q < 0x2000) {
            s->alpha1[i] = w->amax10a;
        } else {
            s->alpha1[i] = (w->amax10a * (0x4000 - q)) / 8192;
        }
        if (q < 0x800) {
            s->alpha2[i] = (w->amax10b * q) / 2048;
        } else if (q < 0x2000) {
            s->alpha2[i] = w->amax10b;
        } else {
            s->alpha2[i] = (w->amax10b * (0x4000 - q)) / 8192;
        }
    }
}
