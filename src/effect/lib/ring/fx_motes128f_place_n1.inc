/* Copied from fx_motes128f_place: the same code with the host points at other offsets (src 0x78, dst 0x54); typed with the path stream's work area (FxPathWork, FxPathScratch). */
/*
 * Places the 128 motes of the b031 family's spray: mote i flies from a start point to an end point (both are
 * the host's two points plus a random-looking offset on a sphere, chosen when the mote is (re)started: its
 * `live` flag is 0) at the fraction progress / 0x4000. The glow size is a base plus the progress times a
 * wobbling rate, the alpha fades out over the last quarter of the progress. The angle seeds advance by fixed
 * steps per mote, like fx_motes128_place.
 */
static void fx_motes128f_place_n1(void* unused, FxPathWork* w, FxPathScratch* s)
{
    f32 k_pts;
    f32 k_size;
    Vec d;
    Vec off;
    f32 ra;
    f64 fa;
    f32 a;
    f32 b;
    f32 rb;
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
            w->start[i] = w->v78;
            w->end[i] = w->cur;
            fa = __fabs(w->r2 * fn_800A99F4(-c1));
            ra = w->r0;
            a = ra * fn_800A99F4(c3 + 0x4000);
            b = ra * fn_800A99F4(c3);
            off.x = b * fn_800A99F4(c2);
            off.y = a;
            off.z = b * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&off, &w->start[i], &w->start[i]);
            rb = w->r0 + (w->r1 + (f32)fa);
            a = rb * fn_800A99F4(c3 + 0x4000);
            b = rb * fn_800A99F4(c3);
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
        c3 += 0x2358;
        c2 += 0x5358;
        c1 += 0x5853;
    }
}
