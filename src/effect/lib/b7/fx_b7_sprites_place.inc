/*
 * Places the sprite clusters of part B of the b007 family (fx_spray_b_place10 for five groups of ten clusters of five
 * sprites): cluster j of group i sits on a sphere round the centre (radius k80 + |k7c sin(progress)|, angles from two
 * running seeds), its five sprites on a second sphere round it (radius k80 + |k7c k84 sin(progress)|, angles from two
 * more running seeds times the cluster number plus the frame's spin). The glow size is k8c + k88 progress / 16384 +
 * |0.3 k88 sin(angle)|; the first alpha fades over the second half, the second fades in from 0x1000 and out again.
 */
static void fx_b7_sprites_place(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    Vec cen;
    Vec off;
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 t;
    s32 n;
    s32 ca;
    s32 cb = 0x4305E;
    s32 c1 = 0x40045;
    s32 c2;
    s32 a;
    s32 b;
    f32 k88;
    f32 k7c;
    f32 k30;
    f32 kk;
    f32 k8c;
    f32 r1;
    f32 r2;
    f32 fx;
    f32 fy;

    fn_800A1998();
    t = w->frame * w->spin_a;
    k88 = w->k88;
    k7c = w->k7c;
    k30 = 0.3f * k88;
    kk = k7c * w->k84;
    k8c = w->k8c;
    ca = 0x20145;
    c2 = 0x2BD5E;
    n = 7;
    for (i = 0; i < 5; i++) {
        q = w->prog_a[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q < 0) {
            q = 0;
        }
        for (j = 0; j < 10; j++) {
            r1 = w->k80 + (f32)__fabs(k7c * fn_800A99F4(q));
            fx = r1 * fn_800A99F4(ca);
            fy = r1 * fn_800A99F4(ca + 0x4000);
            cen.y = fx;
            cen.x = fy * fn_800A99F4(cb);
            cen.z = fy * fn_800A99F4(cb + 0x4000);
            PSVECAdd(&w->center, &cen, &cen);
            r2 = w->k80 + (f32)__fabs(kk * fn_800A99F4(q));
            for (k = 0; k < 5; k++) {
                a = t + n * c1;
                b = t + n * c2;
                fx = r2 * fn_800A99F4(a);
                fy = r2 * fn_800A99F4(a + 0x4000);
                off.y = fx;
                off.x = fy * fn_800A99F4(b);
                off.z = fy * fn_800A99F4(b + 0x4000);
                PSVECAdd(&cen, &off, &s->pts[i][j][k]);
                c1 += 0x9253;
                c2 += 0x6432;
                s->size[i][j][k] = k8c + (k88 * (f32)q) / 16384.0f + (f32)__fabs(k30 * fn_800A99F4(a));
            }
            n++;
            ca += 0x4953;
            cb += 0x9932;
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
