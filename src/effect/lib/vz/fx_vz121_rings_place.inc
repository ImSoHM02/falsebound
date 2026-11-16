/*
 * Places z121's first ring set (fx_orbrings16_place with 16 rings of 8 orbs; rows of 12 in the scratch): ring i has
 * the progress rings16[i] (clamped to 0..0x4000), the centre offset drift_r * drift_prog / 16384 in the direction
 * drift_ang + twist * progress / 16384; orb j sits at the angle spin16 * frame +
 * j / 8 of a turn on the radius r16[0] + progress * (r16[1] + |r16[2] * sin(seed)|) / 16384, at the height
 * rise * progress / 16384, with the size s16k[0] + progress * (s16k[1] + |s16k[2] * sin(seed)|) / 16384 (the seed
 * advances by 0x5853 per orb). The ring alpha is col16[3] * level / 16384 until the progress reaches 0x3000, then
 * it fades.
 */
static void fx_vz121_rings_place(void* unused, FxVz121Work* w, FxVz121Scratch* s)
{
    s32 progress;
    Vec off;
    s32 i;
    s32 j;
    s32 drift_ang;
    s32 base = w->spin16 * w->frame;
    s32 wob_seed = 0x5423;
    s32 alpha_max = (w->col16[3] * w->level) / 16384;
    f32 radius;
    f32 ring_y;
    f32 drift = (w->drift_r * (f32)w->drift_prog) / 16384.0f;

    for (i = 0; i < 16; i++) {
        progress = w->rings16[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        radius = w->r16[0] + ((f32)progress * (w->r16[1] + (f32)fx_fabs(w->r16[2] * math_sin(wob_seed)))) / 16384.0f;
        drift_ang = w->drift_ang + (w->twist * progress) / 16384;
        ring_y = (w->rise * (f32)progress) / 16384.0f;
        off.x = drift * math_sin(drift_ang);
        off.y = 0.0f;
        off.z = drift * math_sin(drift_ang + 0x4000);
        for (j = 0; j < 8; j++) {
            drift_ang = base + (j * 0x10000) / 8;
            s->r16pos[i][j].x = radius * math_sin(drift_ang);
            s->r16pos[i][j].y = ring_y;
            s->r16pos[i][j].z = radius * math_sin(drift_ang + 0x4000);
            PSVECAdd(&off, &s->r16pos[i][j], &s->r16pos[i][j]);
            PSVECAdd(&w->centre, &s->r16pos[i][j], &s->r16pos[i][j]);
            s->r16size[i][j] = w->s16k[0] + ((f32)progress * (w->s16k[1] + (f32)fx_fabs(w->s16k[2] * math_sin(wob_seed)))) / 16384.0f;
            wob_seed += 0x5853;
        }
        if (progress < 0x3000) {
            s->r16alpha[i] = alpha_max;
        } else {
            s->r16alpha[i] = (alpha_max * (0x4000 - progress)) / 4096;
        }
    }
}
