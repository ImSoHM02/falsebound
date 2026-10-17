/*
 * Places b105's 12 x 16 sparks round the target's foot point: each row turns at its own angle, the radius is the
 * cone's base (pulsing with the row angle) plus `swob` x sin(progress); the spark rises to `shgt` over its progress and
 * wobbles on a small circle (0.6 x the radius, 0.3 x the height). The size grows with the progress and pulses; the
 * alpha fades in over the first 0x800, holds until 0x2000 and fades out until 0x4000.
 */
static void fx_b105_sparks_place(FxWaveCtl* ctl, B105Work* w, B105Scratch* s)
{
    f32 srad;
    f32 swob;
    f32 half;
    f32 shgt;
    f32 ra;
    f32 rb;
    f32 ang;
    f32 ang2;
    f32 r;
    f32 r2;
    f32 h;
    f32 sz;
    s32 p;
    s32 ia;
    s32 ic;
    s32 ib;
    int i;
    int j;

    srad = w->srad;
    ra = 0.0f;
    rb = ra;
    swob = w->swob;
    half = 0.5f * srad;
    shgt = w->shgt;
    for (i = 0; i < 12; i++) {
        ia = (s32)ra;
        ic = (s32)(16384.0f + ra);
        for (j = 0; j < 16; j++) {
            p = w->sprog[i][j];
            if (p < 0) {
                p = 0;
            }
            r2 = swob * fn_800A99F4(p);
            r = srad + half * fn_800A99F4(ia);
            r = r + r2;
            r2 = 0.6f * r;
            h = (shgt * (f32)p) / 16384.0f;
            s->spos[i][j].x = r * fn_800A99F4(ia);
            s->spos[i][j].y = h;
            s->spos[i][j].z = r * fn_800A99F4(ic);
            ib = (s32)rb;
            s->spos[i][j].x += r2 * fn_800A99F4(ib);
            s->spos[i][j].y += 0.3f * h * fn_800A99F4((s32)(8192.0f + rb));
            s->spos[i][j].z += r2 * fn_800A99F4((s32)(16384.0f + rb));
            PSVECAdd(&w->target, &s->spos[i][j], &s->spos[i][j]);
            sz = w->ssize;
            s->ssize[i][j] = (w->sgrow * (f32)p) / 16384.0f + (sz + (sz + sz * fn_800A99F4(ib)));
            if (p < 0x800) {
                s->salpha[i][j] = (w->scol[3] * p) / 2048;
            } else if (p < 0x2000) {
                s->salpha[i][j] = w->scol[3];
            } else {
                s->salpha[i][j] = (w->scol[3] * (0x4000 - p)) / 8192;
            }
            rb += 30838.0f;
        }
        ra += 37238.0f;
    }
}
