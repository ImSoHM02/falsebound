/*
 * The three burst rings of part A of the b007 family (fx_rings3_place for ten beams of 24 points): each point's radius
 * is its ring's base plus a wobble of the point's phase, it goes round a circle of that radius (a leftover first sine
 * call of the angle is kept), its size grows with the progress and its alpha fades out (the third ring fades in and
 * out). A point that has not started is born at its beam's point; one that passes 0x4000 starts again there.
 */
static void fx_b7_rings_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    s32 a1;
    s32 ke = 7;
    f32 y;
    s32 ang;
    s32 t;
    s32 over;
    f64 cs;
    f32 base;
    s32 ph;
    s32 a = 0;
    f32 amp2;
    f32 amp;
    f32 base2;
    s32 e;
    s32 j;
    s32 kj;

    for (e = 0; e < 10; e++) {
        kj = 7;
        for (j = 0; j < 24; j++) {
            t = w->prog2[e][j];
            ph = w->phase2[e][j];
            if (t <= 0) {
                t = 0;
                w->org2[e][j] = s->pos[e];
            } else if (t > 0x4000) {
                over = t;
                t = 0x4000;
                w->prog2[e][j] = over - 0x4000;
                w->org2[e][j] = s->pos[e];
            }
            {
                amp = w->ring[0].amp;
                base = w->ring[0].base;
                amp2 = w->ring[0].amp2;
                base2 = w->ring[0].base2;
                a1 = ph * 0x7358 + (ke + kj) * 0x5865;
                ang = ph * 0x4358 + (ke + kj) * 0x6635;
                base = base + (f32)__fabs(amp * fn_800A99F4(a1));
                fn_800A99F4(ang);
                y = base * fn_800A99F4(ang + 0x4000);
                s->out[0].pos[e][j].x = base * fn_800A99F4(ang);
                s->out[0].pos[e][j].y = y;
                s->out[0].pos[e][j].z = base * fn_800A99F4(ang + 0x4000);
                cs = __fabs(0.4f * amp2 * fn_800A99F4(a));
                s->out[0].scale[e][j] = base2 + ((f32)t * (amp2 + (f32)cs)) / 16384.0f;
                PSVECAdd(&w->org2[e][j], &s->out[0].pos[e][j], &s->out[0].pos[e][j]);
                if (t < 0x2000) {
                    s->out[0].alpha[e][j] = w->ring[0].col[3];
                } else {
                    s->out[0].alpha[e][j] = w->ring[0].col[3] * (0x4000 - t) / 8192;
                }
            }
            {
                amp = w->ring[1].amp;
                base = w->ring[1].base;
                amp2 = w->ring[1].amp2;
                base2 = w->ring[1].base2;
                a1 = ph * 0x9358 + (ke + kj) * 0x6865;
                ang = ph * 0x6358 + (ke + kj) * 0x4635;
                base = base + (f32)__fabs(amp * fn_800A99F4(a1));
                fn_800A99F4(ang);
                y = base * fn_800A99F4(ang + 0x4000);
                s->out[1].pos[e][j].x = base * fn_800A99F4(ang);
                s->out[1].pos[e][j].y = y;
                s->out[1].pos[e][j].z = base * fn_800A99F4(ang + 0x4000);
                cs = __fabs(0.4f * amp2 * fn_800A99F4(a));
                s->out[1].scale[e][j] = base2 + ((f32)t * (amp2 + (f32)cs)) / 16384.0f;
                PSVECAdd(&w->org2[e][j], &s->out[1].pos[e][j], &s->out[1].pos[e][j]);
                if (t < 0x2000) {
                    s->out[1].alpha[e][j] = w->ring[1].col[3];
                } else {
                    s->out[1].alpha[e][j] = w->ring[1].col[3] * (0x4000 - t) / 8192;
                }
            }
            {
                amp = w->ring[2].amp;
                base = w->ring[2].base;
                amp2 = w->ring[2].amp2;
                base2 = w->ring[2].base2;
                a1 = ph * 0x7358 + (ke + kj) * 0x6865;
                ang = ph * 0x9358 + (ke + kj) * 0x4635;
                base = base + (f32)__fabs(amp * fn_800A99F4(a1));
                fn_800A99F4(ang);
                y = base * fn_800A99F4(ang + 0x4000);
                s->out[2].pos[e][j].x = base * fn_800A99F4(ang);
                s->out[2].pos[e][j].y = y;
                s->out[2].pos[e][j].z = base * fn_800A99F4(ang + 0x4000);
                cs = __fabs(0.4f * amp2 * fn_800A99F4(a));
                s->out[2].scale[e][j] = base2 + ((f32)t * (amp2 + (f32)cs)) / 16384.0f;
                PSVECAdd(&w->org2[e][j], &s->out[2].pos[e][j], &s->out[2].pos[e][j]);
                if (t < 0x1000) {
                    s->out[2].alpha[e][j] = 0;
                } else if (t < 0x3000) {
                    s->out[2].alpha[e][j] = w->ring[2].col[3] * (t - 0x1000) / 8192;
                } else {
                    s->out[2].alpha[e][j] = w->ring[2].col[3] * (0x4000 - t) / 4096;
                }
            }
            kj++;
        }
        a += 0x3268;
        ke++;
    }
}
