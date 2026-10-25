/*
 * Places z069's band (fx_band32_place with 16 rings of 13 points): ring i has the progress band[i] (clamped to
 * 0..0x4000), the radius kC8 + kCC * progress / 16384, the height rise * progress / 16384 and the centre offset of
 * the ring sets; the upper edge is the next ring's lower edge at the next ring's height (the last ring wraps to the
 * first), or the ring's own points when the next ring has not started. Every point is also copied into band2 with
 * x and z scaled by 1 - |0.2 * sin(seed)|, where the seed starts at frame * 1024 (lower edges) or one ring step
 * later (upper edges) and advances by 0x1557 per ring: band2 is where the screen copy is looked up. The alpha of
 * both edges is band_c2[3] * level / 16384, fading over the last quarter; the first ring is invisible while k1A4
 * is 0.
 */
static void fx_vz069_band_place(void* unused, FxVz069Work* w, FxVz069Scratch* s)
{
    Vec off;
    s32 q;
    s32 nq;
    s32 i;
    s32 q2;
    s32 j;
    s32 t;
    s32 base = w->frame << 10;
    s32 seed = base;
    s32 al = (w->band_c2[3] * w->level) / 16384;
    f32 r;
    f32 y;
    f32 d = (w->kB4 * (f32)w->kB8) / 16384.0f;
    f32 f;

    for (i = 0; i < 16; i++) {
        q = w->band[i];
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = w->kC8 + (w->kCC * (f32)q) / 16384.0f;
        t = w->kAC + (w->kA0 * q) / 16384;
        y = (w->rise * (f32)q) / 16384.0f;
        off.x = d * fn_800A99F4(t);
        off.y = 0.0f;
        off.z = d * fn_800A99F4(t + 0x4000);
        for (j = 0; j <= 12; j++) {
            q2 = (j * 0x10000) / 12;
            s->band[i][j][0].x = r * fn_800A99F4(q2);
            s->band[i][j][0].y = y;
            s->band[i][j][0].z = r * fn_800A99F4(q2 + 0x4000);
            PSVECAdd(&off, &s->band[i][j][0], &s->band[i][j][0]);
            PSVECAdd(&w->centre, &s->band[i][j][0], &s->band[i][j][0]);
            s->band2[i][j][0] = s->band[i][j][0];
            f = 1.0f - (f32)fx_fabs(0.2f * fn_800A99F4(seed));
            s->band2[i][j][0].x = s->band[i][j][0].x * f;
            s->band2[i][j][0].z = s->band[i][j][0].z * f;
        }
        if (w->k1A4 == 0 && i == 0) {
            s->band_alpha[i][0] = 0;
        } else if (q < 0x3000) {
            s->band_alpha[i][0] = al;
        } else {
            s->band_alpha[i][0] = (al * (0x4000 - q)) / 16384;
        }
        seed += 0x1557;
    }
    seed = base + 0x1557;
    for (i = 0; i < 16; i++) {
        t = w->band[i];
        if (i + 1 == 16) {
            nq = w->band[0];
        } else {
            nq = w->band[i + 1];
        }
        if (t < nq) {
            nq -= 0x4000;
        }
        if (nq < 0) {
            nq = 0;
        } else if (nq > 0x4000) {
            nq = 0x4000;
        }
        y = (w->rise * (f32)nq) / 16384.0f;
        for (j = 0; j <= 12; j++) {
            if (nq <= 0) {
                s->band[i][j][1] = s->band[i][j][0];
                s->band[i][j][1].y = y;
            } else if (i + 1 == 16) {
                s->band[i][j][1] = s->band[0][j][0];
                s->band[i][j][1].y = y;
            } else {
                s->band[i][j][1] = s->band[i + 1][j][0];
                s->band[i][j][1].y = y;
            }
            s->band2[i][j][1] = s->band[i][j][1];
            f = 1.0f - (f32)fx_fabs(0.2f * fn_800A99F4(seed));
            s->band2[i][j][1].x = s->band[i][j][1].x * f;
            s->band2[i][j][1].z = s->band[i][j][1].z * f;
        }
        if (nq < 0x3000) {
            s->band_alpha[i][1] = al;
        } else {
            s->band_alpha[i][1] = (al * (0x4000 - nq)) / 16384;
        }
        seed += 0x1557;
    }
}
