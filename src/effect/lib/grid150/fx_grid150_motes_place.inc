/*
 * Places the 64 motes of b150's grid effect (FxGB150Work): like fx_motes128n_place (b136), but a mote that restarts
 * (progress 0 or less) is sent from the controller's start point along the aimed yaw `s->rot[1]` for the length of its
 * own flight, the glow size is kC + rb + half * (1 + sin) (no absolute value, no growth with the progress) and both
 * alphas follow the progress in two steps (full until 0x3000, then falling).
 */
static void fx_grid150_motes_place(FxGridTop* host, FxGB150Work* w, FxGB150Scratch* s)
{
    s32 i;
    s32 q;
    f32 rb;
    f32 rad;
    f32 half;
    f32 fl;
    Vec d;
    Vec off;
    Vec d2;

    for (i = 0; i < 64; i++) {
        half = 0.4f * w->f75c;
        q = w->prog[i];
        if (w->w4c == 0) {
            rb = w->f75c * (1.0f - fn_800A99F4(q + 0x4000));
            rad = fn_800A99F4(i * 0x5853) * (w->f758 * (1.0f - fn_800A99F4(q + 0x4000)));
        } else if (w->w4c == 1) {
            rb = w->f75c * fn_800A99F4(q);
            rad = fn_800A99F4(i * 0x5853) * (w->f758 * fn_800A99F4(q));
        } else {
            rb = (w->f75c * (f32)q) / 16384.0f;
            rad = fn_800A99F4(i * 0x5853) * (w->f758 * fn_800A99F4(q));
        }
        off.x = rad * fn_800A99F4(i * 0x5358);
        off.y = rad * fn_800A99F4(i * 0x2358 + 0x4000);
        off.z = 0.0f;
        if (q <= 0) {
            w->a[i] = host->src;
            w->b[i] = host->p2;
            PSVECSubtract(&w->b[i], &w->a[i], &d2);
            fl = PSVECMag(&d2);
            w->b[i].x = w->a[i].x + fl * fn_800A99F4(s->rot[1]);
            w->b[i].z = w->a[i].z + fl * fn_800A99F4(s->rot[1] + 0x4000);
        }
        PSVECAdd(&w->b[i], &off, &off);
        PSVECSubtract(&off, &w->a[i], &d);
        s->pts[i].x = (d.x * (f32)q) / 12288.0f;
        s->pts[i].y = (d.y * (f32)q) / 12288.0f;
        s->pts[i].z = (d.z * (f32)q) / 12288.0f;
        s->size[i] = w->f760 + rb + (half + half * fn_800A99F4(i * 0x7500));
        PSVECAdd(&w->a[i], &s->pts[i], &s->pts[i]);
        if (q < 0x3000) {
            s->alpha1[i] = w->c773;
            s->alpha2[i] = w->c777;
        } else {
            s->alpha1[i] = (w->c773 * (0x4000 - q)) / 4096;
            s->alpha2[i] = (w->c777 * (0x4000 - q)) / 4096;
        }
    }
}
