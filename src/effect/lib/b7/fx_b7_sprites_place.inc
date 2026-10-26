/*
 * Places the sprite clusters of part B of the b007 family (fx_spray_b_place10 for five groups of ten clusters of five
 * sprites): cluster j of group i sits on a sphere round the centre (radius k80 + |k7c sin(progress)|, angles the
 * running cluster counter n (from 7) times two constants), its five sprites on a second sphere round it (radius
 * k80 + |k7c k84 sin(progress)|, angles n times the running sprite counter m (from 7) times two more constants, plus
 * the frame's spin). The glow size is k8c + k88 progress / 16384 +
 * |0.3 k88 sin(angle)|; the first alpha fades over the second half, the second fades in from 0x1000 and out again.
 */
static void fx_b7_sprites_place(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    Vec cen;
    Vec off;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 q;
    s32 m;
    s32 b2;
    s32 a2;
    s32 a;
    s32 b;
    f32 sz;
    f32 k7c;
    f32 k88;
    f32 kk;
    f32 k8c;
    f32 fy;
    f32 fx;
    f32 r1;
    f32 r2;
    f32 k30;
    f32 oy;
    f32 ox;
    s32 t;

    gfx_get_ot();
    t = w->frame * w->spin_a;
    k7c = w->k7c;
    kk = k7c * w->k84;
    k88 = w->k88;
    k30 = 0.3f * k88;
    k8c = w->k8c;
    n = 7;
    m = 7;
    for (i = 0; i < 5; i++) {
        q = w->prog_a[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q < 0) {
            q = 0;
        }
        for (j = 0; j < 10; j++, n++) {
            a = n * 0x4953;
            b = n * 0x9932;
            r1 = w->k80 + (f32)fx_fabs(k7c * math_sin(q));
            fx = r1 * math_sin(a);
            fy = r1 * math_sin(a + 0x4000);
            cen.x = fy * math_sin(b);
            cen.y = fx;
            cen.z = fy * math_sin(b + 0x4000);
            PSVECAdd(&w->center, &cen, &cen);
            r2 = w->k80 + (f32)fx_fabs(kk * math_sin(q));
            sz = k8c + (k88 * (f32)q) / 16384.0f;
            for (k = 0; k < 5; k++, m++) {
                a2 = t + n * (m * 0x9253);
                b2 = t + n * (m * 0x6432);
                ox = r2 * math_sin(a2);
                oy = r2 * math_sin(a2 + 0x4000);
                off.x = oy * math_sin(b2);
                off.y = ox;
                off.z = oy * math_sin(b2 + 0x4000);
                PSVECAdd(&cen, &off, &s->pts[i][j][k]);
                s->size[i][j][k] = sz + (f32)__fabs(k30 * math_sin(a2));
            }
        }
        if (q < 0x2000) {
            s->alpha1[i] = w->col_a[3];
        } else {
            s->alpha1[i] = (w->col_a[3] * (0x4000 - q)) / 8192;
        }
        if (q < 0x1000) {
            s->alpha2[i] = 0;
        } else if (q < 0x2000) {
            s->alpha2[i] = (w->col_b[3] * (q - 0x1000)) / 4096;
        } else {
            s->alpha2[i] = (w->col_b[3] * (0x4000 - q)) / 8192;
        }
    }
}
