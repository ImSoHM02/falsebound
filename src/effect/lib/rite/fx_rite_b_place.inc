/*
 * Places the two spiralling bands of the rite: band j starts at the centre (the second one is moved along the
 * guide line by its progress) and has two circles of 17 points, of the radii ra[j] and rb[j] (scaled by `amp`
 * and turned by `ph` on odd frames), as sine and cosine tables.
 */
static void fx_rite_b_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 j;
    s32 off = 0;
    s32 ring;
    s32 k;
    s32 progress;
    s32 angle;
    f32 amp = 1.0f;
    f32 rad;
    Vec step;

    if (w->frame % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            w->org[j] = w->center;
        } else {
            progress = w->prog_l;
            if (progress < 0) {
                progress = 0;
            }
            w->org[j] = w->center;
            step.x = (s->dir.x * (f32)progress) / 16384.0f;
            step.y = (s->dir.y * (f32)progress) / 16384.0f;
            step.z = (s->dir.z * (f32)progress) / 16384.0f;
            PSVECAdd(&step, &w->org[j], &w->org[j]);
        }
        for (ring = 0; ring < 2; ring++) {
            if (ring == 0) {
                rad = w->ra[j] * amp;
            } else {
                rad = w->rb[j] * amp;
            }
            for (k = 0; k <= 16; k++) {
                angle = off + (k * 0x10000) / 16;
                s->sin_b[j][ring][k] = rad * math_sin(angle);
                s->cos_b[j][ring][k] = rad * math_sin(angle + 0x4000);
            }
        }
    }
}
