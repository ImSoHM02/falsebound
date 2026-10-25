/*
 * Places the 128 motes of ring A of a path stream of the second kind: the same as fx_motes128f_place_n1, but the
 * start sphere is an ellipsoid (r0 high, r1 wide) and the end shell is that ellipsoid grown by r2 plus a wobble.
 */
static void fx_path2_place_a(void* unused, FxPath2Work* w, FxPath2Scratch* s)
{
    f32 k_pts;
    f32 k_size;
    Vec d;
    Vec off;
    f32 ra;
    f64 fa;
    f32 rb;
    f32 a;
    f32 b;
    s32 i;
    s32 p;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;

    k_pts = 14336.0f;
    k_size = 16384.0f;
    for (i = 0; i < 128; i++) {
        p = w->prog_a[i];
        if (p <= 0) {
            p = 0;
            w->live_a[i] = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        if (w->live_a[i] == 0) {
            p = 0;
            w->start[i] = w->v7c;
            w->end[i] = w->cur;
            fa = __fabs(w->r3 * fn_800A99F4(-c1));
            ra = w->r0;
            rb = w->r1;
            a = ra * fn_800A99F4(c3 + 0x4000);
            b = rb * fn_800A99F4(c3);
            off.x = b * fn_800A99F4(c2);
            off.y = a;
            off.z = b * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&off, &w->start[i], &w->start[i]);
            a = w->r0 + (w->r2 + (f32)fa);
            b = w->r1 + (w->r2 + (f32)fa);
            a = a * fn_800A99F4(c3 + 0x4000);
            b = b * fn_800A99F4(c3);
            off.x = b * fn_800A99F4(c2);
            off.y = a;
            off.z = b * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&off, &w->end[i], &w->end[i]);
            w->live_a[i] = 1;
        }
        PSVECSubtract(&w->end[i], &w->start[i], &d);
        s->pts_a[i].x = (d.x * (f32)p) / k_pts;
        s->pts_a[i].y = (d.y * (f32)p) / k_pts;
        s->pts_a[i].z = (d.z * (f32)p) / k_pts;
        PSVECAdd(&w->start[i], &s->pts_a[i], &s->pts_a[i]);
        fa = __fabs(w->s2 * fn_800A99F4(c1));
        s->size_a[i] = w->s0 + (((f32)p * (w->s1 + (f32)fa)) / k_size);
        if (p < 0x3000) {
            s->alpha_a[i] = w->col_a[3];
        } else {
            s->alpha_a[i] = (w->col_a[3] * (0x4000 - p)) / 4096;
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}
