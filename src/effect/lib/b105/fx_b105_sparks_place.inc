/*
 * Places b105's 12 x 16 sparks round the target's foot point: each row turns at its own angle, the radius is the
 * cone's base (pulsing with the row angle) plus `swob` x sin(progress); the spark rises to `shgt` over its progress and
 * wobbles on a small circle (0.6 x the radius, 0.3 x the height). The size grows with the progress and pulses; the
 * alpha fades in over the first 0x800, holds until 0x2000 and fades out until 0x4000.
 */
static void fx_b105_sparks_place(FxWaveCtl* ctl, B105Work* w, B105Scratch* s)
{
    f32 srad;
    f32 base_size;
    f32 swob;
    f32 half;
    f32 shgt;
    f32 ring_ang;
    f32 pt_ang;
    f32 radius;
    f32 height;
    f32 wob_r;
    s32 pt_turn;
    int i;
    int j;
    s32 p;

    srad = w->srad;
    ring_ang = 0.0f;
    pt_ang = ring_ang;
    swob = w->swob;
    half = 0.5f * srad;
    shgt = w->shgt;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            p = w->sprog[i][j];
            if (p < 0) {
                p = 0;
            }
            radius = srad + half * math_sin((s32)ring_ang) + swob * math_sin(p);
            height = (shgt * (f32)p) / 16384.0f;
            wob_r = 0.6f * radius;
            s->spos[i][j].x = radius * math_sin((s32)ring_ang);
            s->spos[i][j].y = height;
            s->spos[i][j].z = radius * math_sin((s32)(16384.0f + ring_ang));
            pt_turn = (s32)pt_ang;
            s->spos[i][j].x += wob_r * math_sin(pt_turn);
            s->spos[i][j].y += 0.3f * height * math_sin((s32)(8192.0f + pt_ang));
            s->spos[i][j].z += wob_r * math_sin((s32)(16384.0f + pt_ang));
            PSVECAdd(&w->target, &s->spos[i][j], &s->spos[i][j]);
            base_size = w->ssize;
            s->ssize[i][j] = (w->sgrow * (f32)p) / 16384.0f + (base_size + (base_size + base_size * math_sin(pt_turn)));
            if (p < 0x800) {
                s->salpha[i][j] = (w->scol[3] * p) / 2048;
            } else if (p < 0x2000) {
                s->salpha[i][j] = w->scol[3];
            } else {
                s->salpha[i][j] = (w->scol[3] * (0x4000 - p)) / 8192;
            }
            pt_ang += 30838.0f;
        }
        ring_ang += 37238.0f;
    }
}
