/*
 * The three burst rings of part A of the b007 family (fx_rings3_place for ten beams of 24 points): each point's radius
 * is its ring's base plus a wobble of the point's phase, it goes round a circle of that radius (a leftover first sine
 * call of the angle is kept), its size grows with the progress and its alpha fades out (the third ring fades in and
 * out). A point that has not started is born at its beam's point; one that passes 0x4000 starts again there.
 */
static void fx_b7_rings_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    s32 wobble_ang;
    s32 ring_seed = 7;
    f32 y;
    s32 ang;
    s32 over;
    f64 wobble;
    f32 base;
    s32 ph;
    f32 amp;
    f32 amp2;
    f32 base2;
    s32 e;
    s32 j;
    s32 point_seed;
    s32 progress;

    for (e = 0; e < 10; e++, ring_seed++) {
        for (j = 0, point_seed = 7; j < 24; j++, point_seed++) {
            progress = w->prog2[e][j];
            ph = w->phase2[e][j];
            if (progress <= 0) {
                progress = 0;
                w->org2[e][j] = s->pos[e];
            } else if (progress > 0x4000) {
                over = progress;
                progress = 0x4000;
                w->prog2[e][j] = over - 0x4000;
                w->org2[e][j] = s->pos[e];
            }
            {
                f32 amp;
                f32 base;
                f32 amp2;
                f32 base2;

                amp = w->ring[0].amp;
                base = w->ring[0].base;
                amp2 = w->ring[0].amp2;
                base2 = w->ring[0].base2;
                ang = ph * 0x4358 + (ring_seed + point_seed) * 0x6635;
                wobble_ang = ph * 0x7358 + (ring_seed + point_seed) * 0x5865;
                base = base + (f32)__fabs(amp * math_sin(wobble_ang));
                math_sin(ang);
                y = base * math_sin(ang + 0x4000);
                s->out[0].pos[e][j].x = base * math_sin(ang);
                s->out[0].pos[e][j].y = y;
                s->out[0].pos[e][j].z = base * math_sin(ang + 0x4000);
                wobble = __fabs(0.4f * amp2 * math_sin(e * 0x3268));
                s->out[0].scale[e][j] = base2 + ((f32)progress * (amp2 + (f32)wobble)) / 16384.0f;
                PSVECAdd(&w->org2[e][j], &s->out[0].pos[e][j], &s->out[0].pos[e][j]);
                if (progress < 0x2000) {
                    s->out[0].alpha[e][j] = w->ring[0].col[3];
                } else {
                    s->out[0].alpha[e][j] = w->ring[0].col[3] * (0x4000 - progress) / 8192;
                }
            }
            {
                amp = w->ring[1].amp;
                base = w->ring[1].base;
                amp2 = w->ring[1].amp2;
                base2 = w->ring[1].base2;
                ang = ph * 0x6358 + (ring_seed + point_seed) * 0x4635;
                wobble_ang = ph * 0x9358 + (ring_seed + point_seed) * 0x6865;
                base = base + (f32)__fabs(amp * math_sin(wobble_ang));
                math_sin(ang);
                y = base * math_sin(ang + 0x4000);
                s->out[1].pos[e][j].x = base * math_sin(ang);
                s->out[1].pos[e][j].y = y;
                s->out[1].pos[e][j].z = base * math_sin(ang + 0x4000);
                wobble = __fabs(0.4f * amp2 * math_sin(e * 0x3268));
                s->out[1].scale[e][j] = base2 + ((f32)progress * (amp2 + (f32)wobble)) / 16384.0f;
                PSVECAdd(&w->org2[e][j], &s->out[1].pos[e][j], &s->out[1].pos[e][j]);
                if (progress < 0x2000) {
                    s->out[1].alpha[e][j] = w->ring[1].col[3];
                } else {
                    s->out[1].alpha[e][j] = w->ring[1].col[3] * (0x4000 - progress) / 8192;
                }
            }
            {
                amp = w->ring[2].amp;
                base = w->ring[2].base;
                /* Written this way to match the original build; see docs/hard-functions.md, fx_b7_rings_place. */
                base2 = w->ring[2].amp2;
                amp2 = w->ring[2].base2;
                ang = ph * 0x9358 + (ring_seed + point_seed) * 0x4635;
                wobble_ang = ph * 0x7358 + (ring_seed + point_seed) * 0x6865;
                base = base + (f32)__fabs(amp * math_sin(wobble_ang));
                math_sin(ang);
                y = base * math_sin(ang + 0x4000);
                s->out[2].pos[e][j].x = base * math_sin(ang);
                s->out[2].pos[e][j].y = y;
                s->out[2].pos[e][j].z = base * math_sin(ang + 0x4000);
                wobble = __fabs(0.4f * base2 * math_sin(e * 0x3268));
                s->out[2].scale[e][j] = amp2 + ((f32)progress * (base2 + (f32)wobble)) / 16384.0f;
                PSVECAdd(&w->org2[e][j], &s->out[2].pos[e][j], &s->out[2].pos[e][j]);
                if (progress < 0x1000) {
                    s->out[2].alpha[e][j] = 0;
                } else if (progress < 0x3000) {
                    s->out[2].alpha[e][j] = w->ring[2].col[3] * (progress - 0x1000) / 8192;
                } else {
                    s->out[2].alpha[e][j] = w->ring[2].col[3] * (0x4000 - progress) / 4096;
                }
            }
        }
    }
}
