/*
 * Places z121's first ring set (fx_orbrings16_place with 16 rings of 8 orbs; rows of 12 in the scratch): ring i has
 * the progress rings16[i] (clamped to 0..0x4000), the centre offset kB4 * kB8 / 16384 in the direction
 * kAC + kA0 * progress / 16384; orb j sits at the angle spin16 * frame +
 * j / 8 of a turn on the radius r16[0] + progress * (r16[1] + |r16[2] * sin(seed)|) / 16384, at the height
 * rise * progress / 16384, with the size s16k[0] + progress * (s16k[1] + |s16k[2] * sin(seed)|) / 16384 (the seed
 * advances by 0x5853 per orb). The ring alpha is col16[3] * level / 16384 until the progress reaches 0x3000, then
 * it fades.
 */
static void fx_vz121_rings_place(void* unused, FxVz121Work* w, FxVz121Scratch* s)
{
    s32 q;
    Vec off;
    s32 i;
    s32 j;
    s32 t;
    s32 base = w->spin16 * w->frame;
    s32 c = 0x5423;
    s32 al = (w->col16[3] * w->level) / 16384;
    f32 r;
    f32 y;
    f32 d = (w->kB4 * (f32)w->kB8) / 16384.0f;

    for (i = 0; i < 16; i++) {
        q = w->rings16[i];
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = w->r16[0] + ((f32)q * (w->r16[1] + (f32)fx_fabs(w->r16[2] * fn_800A99F4(c)))) / 16384.0f;
        t = w->kAC + (w->kA0 * q) / 16384;
        y = (w->rise * (f32)q) / 16384.0f;
        off.x = d * fn_800A99F4(t);
        off.y = 0.0f;
        off.z = d * fn_800A99F4(t + 0x4000);
        for (j = 0; j < 8; j++) {
            t = base + (j * 0x10000) / 8;
            s->r16pos[i][j].x = r * fn_800A99F4(t);
            s->r16pos[i][j].y = y;
            s->r16pos[i][j].z = r * fn_800A99F4(t + 0x4000);
            PSVECAdd(&off, &s->r16pos[i][j], &s->r16pos[i][j]);
            PSVECAdd(&w->centre, &s->r16pos[i][j], &s->r16pos[i][j]);
            s->r16size[i][j] = w->s16k[0] + ((f32)q * (w->s16k[1] + (f32)fx_fabs(w->s16k[2] * fn_800A99F4(c)))) / 16384.0f;
            c += 0x5853;
        }
        if (q < 0x3000) {
            s->r16alpha[i] = al;
        } else {
            s->r16alpha[i] = (al * (0x4000 - q)) / 4096;
        }
    }
}
