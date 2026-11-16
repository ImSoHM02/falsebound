/*
 * Places z069's band (fx_band32_place with 16 rings of 13 points): ring i has the progress band[i] (clamped to
 * 0..0x4000), the radius band_r0 + band_r_grow * progress / 16384, the height rise * progress / 16384 and the centre
 * offset of the ring sets; the upper edge is the next ring's lower edge at the next ring's height (the last ring wraps
 * to the first), or the ring's own points when the next ring has not started. Every point is also copied into band2
 * with x and z scaled by 1 - |0.2 * sin(seed)|, where the seed starts at frame * 1024 (lower edges) or one ring step
 * later (upper edges) and advances by 0x1557 per ring: band2 is where the screen copy is looked up. The alpha of both
 * edges is band_c2[3] * level / 16384, fading over the last quarter; the first ring is invisible while band_wrapped is
 * 0.
 */
static void fx_vz069_band_place(void* unused, FxVz069Work* w, FxVz069Scratch* s)
{
    Vec off;
    s32 progress;
    s32 next_prog;
    s32 i;
    s32 angle;
    s32 j;
    s32 tmp_val;
    s32 base = w->frame << 10;
    s32 seed = base;
    s32 alpha_max = (w->band_c2[3] * w->level) / 16384;
    f32 radius;
    f32 ring_y;
    f32 drift = (w->drift_r * (f32)w->drift_prog) / 16384.0f;
    f32 squeeze;

    for (i = 0; i < 16; i++) {
        progress = w->band[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        radius = w->band_r0 + (w->band_r_grow * (f32)progress) / 16384.0f;
        tmp_val = w->drift_ang + (w->twist * progress) / 16384;
        ring_y = (w->rise * (f32)progress) / 16384.0f;
        off.x = drift * math_sin(tmp_val);
        off.y = 0.0f;
        off.z = drift * math_sin(tmp_val + 0x4000);
        for (j = 0; j <= 12; j++) {
            angle = (j * 0x10000) / 12;
            s->band[i][j][0].x = radius * math_sin(angle);
            s->band[i][j][0].y = ring_y;
            s->band[i][j][0].z = radius * math_sin(angle + 0x4000);
            PSVECAdd(&off, &s->band[i][j][0], &s->band[i][j][0]);
            PSVECAdd(&w->centre, &s->band[i][j][0], &s->band[i][j][0]);
            s->band2[i][j][0] = s->band[i][j][0];
            squeeze = 1.0f - (f32)fx_fabs(0.2f * math_sin(seed));
            s->band2[i][j][0].x = s->band[i][j][0].x * squeeze;
            s->band2[i][j][0].z = s->band[i][j][0].z * squeeze;
        }
        if (w->band_wrapped == 0 && i == 0) {
            s->band_alpha[i][0] = 0;
        } else if (progress < 0x3000) {
            s->band_alpha[i][0] = alpha_max;
        } else {
            s->band_alpha[i][0] = (alpha_max * (0x4000 - progress)) / 16384;
        }
        seed += 0x1557;
    }
    seed = base + 0x1557;
    for (i = 0; i < 16; i++) {
        tmp_val = w->band[i];
        if (i + 1 == 16) {
            next_prog = w->band[0];
        } else {
            next_prog = w->band[i + 1];
        }
        if (tmp_val < next_prog) {
            next_prog -= 0x4000;
        }
        if (next_prog < 0) {
            next_prog = 0;
        } else if (next_prog > 0x4000) {
            next_prog = 0x4000;
        }
        ring_y = (w->rise * (f32)next_prog) / 16384.0f;
        for (j = 0; j <= 12; j++) {
            if (next_prog <= 0) {
                s->band[i][j][1] = s->band[i][j][0];
                s->band[i][j][1].y = ring_y;
            } else if (i + 1 == 16) {
                s->band[i][j][1] = s->band[0][j][0];
                s->band[i][j][1].y = ring_y;
            } else {
                s->band[i][j][1] = s->band[i + 1][j][0];
                s->band[i][j][1].y = ring_y;
            }
            s->band2[i][j][1] = s->band[i][j][1];
            squeeze = 1.0f - (f32)fx_fabs(0.2f * math_sin(seed));
            s->band2[i][j][1].x = s->band[i][j][1].x * squeeze;
            s->band2[i][j][1].z = s->band[i][j][1].z * squeeze;
        }
        if (next_prog < 0x3000) {
            s->band_alpha[i][1] = alpha_max;
        } else {
            s->band_alpha[i][1] = (alpha_max * (0x4000 - next_prog)) / 16384;
        }
        seed += 0x1557;
    }
}
