/*
 * Places the 256 particles of the swarm. A particle whose progress is in (0, 0x4000] is on the way out: its
 * position slides to the last position it had (out) scaled by the progress; otherwise (finished, or not
 * started) it is put on its circle: radius `radius * sin(0x4000 - t)`, turned by an angle that grows with the
 * tick and the particle number, lifted by a wave, and moved to `center`. The alpha ramps up over the first
 * half of the progress; the size depends on the progress and the tick. In the stop mode (0xFFFF) a particle
 * that passed 0x4000 stays there and is counted; when all 256 stopped the mode becomes 0x10000.
 */
static void fx_part_place(void* unused, FxPartWork* w, FxPartScratch* s)
{
    f32 radius = w->radius;
    f32 hgt = w->hgt;
    f32 scale = w->scale;
    f32 k = 0.2f * scale;
    s32 tk = w->spin2 * w->tick;
    s32 i;
    s32 a0;
    s32 a1;
    s32 t;
    s32 p;
    s32 q;
    s32 ang;
    s32 done = 0;
    f32 r;
    f32 x;
    f32 y;
    f32 z;
    f32 sz;
    Vec d;

    for (i = 0; i < 256; i++) {
        t = w->prog[i];
        a0 = i * 0x3850 + (w->laps[i] * 0x3586 + tk);
        a1 = i * 0xA235 + w->laps[i] * 0x1503;
        if (t <= 0 || t > 0x4000) {
            if (t > 0x4000) {
                if (w->mode < 0xFFFF) {
                    w->prog[i] -= 0x4000;
                    w->laps[i]++;
                } else {
                    done++;
                    w->prog[i] = 0x4000;
                }
            }
            p = w->prog[i];
            ang = (p * 0x6000) / 16384 + 0x2000;
            if (p >= 0 && p < 0x4000) {
                s->live[i] = 1;
            } else {
                s->live[i] = 0;
            }
            if (p <= 0) {
                p = 0;
            } else if (p >= 0x4000) {
                p = 0x4000;
            }
            if (p <= 0x2000) {
                w->alpha[i] = (w->amax * p) / 8192;
            } else {
                w->alpha[i] = w->amax;
            }
            q = 0x4000 - p;
            r = radius * fn_800A99F4(q);
            y = r * fn_800A99F4(a1 + 0x4000);
            x = r * fn_800A99F4(a1);
            z = w->k1254 * fn_800A99F4(q + 0x4000);
            sz = w->k1258 * fn_800A99F4(ang);
            s->size[i] = w->hgt + scale * fn_800A99F4(q) + k * fn_800A99F4(a0);
            w->out[i].x = x * fn_800A99F4(a0);
            w->out[i].y = y + sz;
            w->out[i].z = z + x * fn_800A99F4(a0 + 0x4000);
            PSVECAdd(&w->center, &w->out[i], &w->out[i]);
            s->pos[i] = w->out[i];
        } else {
            s->live[i] = 1;
            if (t <= 0x2000) {
                w->alpha[i] = (w->amax * t) / 8192;
            } else {
                w->alpha[i] = w->amax;
            }
            PSVECSubtract(&w->center, &w->out[i], &d);
            d.x = d.x * (f32)t / 16384.0f;
            d.y = d.y * (f32)t / 16384.0f;
            d.z = d.z * (f32)t / 16384.0f;
            PSVECAdd(&d, &w->out[i], &s->pos[i]);
            s->size[i] = w->hgt + scale * fn_800A99F4(0x4000 - t) + k * fn_800A99F4(a0);
        }
    }
    if (done == 256) {
        w->mode = 0x10000;
    }
}
