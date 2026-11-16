/*
 * Places the 64 motes of b150's grid effect (FxGB150Work): like fx_motes128n_place (b136), but a mote that restarts
 * (progress 0 or less) is sent from the controller's start point along the aimed yaw `s->rot[1]` for the length of its
 * own flight, the glow size is base_size + grow + half * (1 + sin) (no absolute value, no growth with the progress) and
 * both alphas follow the progress in two steps (full until 0x3000, then falling).
 */
static void fx_grid150_motes_place(FxGridTop* host, FxGB150Work* w, FxGB150Scratch* s)
{
    s32 i;
    s32 progress;
    f32 grow;
    f32 rad;
    f32 half;
    f32 flight;
    Vec span;
    Vec off;

    for (i = 0; i < 64; i++) {
        half = 0.4f * w->grow_size;
        progress = w->prog[i];
        if (w->pmode == 0) {
            grow = w->grow_size * (1.0f - math_sin(progress + 0x4000));
            rad = math_sin(i * 0x5853) * (w->spread * (1.0f - math_sin(progress + 0x4000)));
        } else if (w->pmode == 1) {
            grow = w->grow_size * math_sin(progress);
            rad = math_sin(i * 0x5853) * (w->spread * math_sin(progress));
        } else {
            grow = (w->grow_size * (f32)progress) / 16384.0f;
            rad = math_sin(i * 0x5853) * (w->spread * math_sin(progress));
        }
        off.x = rad * math_sin(i * 0x5358);
        off.y = rad * math_sin(i * 0x2358 + 0x4000);
        off.z = 0.0f;
        if (progress <= 0) {
            w->a[i] = host->src;
            w->b[i] = host->p2;
            PSVECSubtract(&w->b[i], &w->a[i], &span);
            flight = PSVECMag(&span);
            w->b[i].x = w->a[i].x + flight * math_sin(s->rot[1]);
            w->b[i].z = w->a[i].z + flight * math_sin(s->rot[1] + 0x4000);
        }
        PSVECAdd(&w->b[i], &off, &off);
        PSVECSubtract(&off, &w->a[i], &span);
        s->pts[i].x = (span.x * (f32)progress) / 12288.0f;
        s->pts[i].y = (span.y * (f32)progress) / 12288.0f;
        s->pts[i].z = (span.z * (f32)progress) / 12288.0f;
        s->size[i] = w->base_size + grow + (half + half * math_sin(i * 0x7500));
        PSVECAdd(&w->a[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x3000) {
            s->alpha1[i] = w->amax1;
            s->alpha2[i] = w->amax2;
        } else {
            progress = 0x4000 - progress;
            s->alpha1[i] = (w->amax1 * progress) / 4096;
            s->alpha2[i] = (w->amax2 * progress) / 4096;
        }
    }
}
