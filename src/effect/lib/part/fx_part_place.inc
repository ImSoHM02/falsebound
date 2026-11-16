/*
 * Places the 256 particles of the swarm. A particle whose progress is in (0, 0x4000] is on the way out: its
 * position slides to the last position it had (out) scaled by the progress. Otherwise (finished, or not
 * started) it is put on its circle: radius `radius * sin(0x4000 - progress)`, turned by an angle that grows with the
 * tick and the particle number, lifted by a wave, and moved to `center`. The alpha ramps up over the first
 * half of the progress; the size depends on the progress and the tick. In the stop mode (0xFFFF) a particle
 * that passed 0x4000 stays there and is counted; when all 256 stopped the mode becomes 0x10000.
 */
static void fx_part_place(void* unused, FxPartWork* w, FxPartScratch* s)
{
    f32 scale = w->scale;
    f32 radius = w->radius;
    f32 hgt = w->hgt;
    f32 k = 0.2f * scale;
    s32 progress;
    s32 i;
    s32 spin_base = w->spin2 * w->tick;
    s32 done = 0;
    s32 turn;
    s32 tilt;
    s32 wrapped;
    s32 remain;
    s32 arc_angle;
    f32 ring_r;
    f32 y;
    f32 x;
    f32 z;
    f32 lift;
    Vec path;

    for (i = 0; i < 256; i++) {
        turn = i * 0x3850 + w->laps[i] * 0x3586 + spin_base;
        tilt = i * 0xA235 + w->laps[i] * 0x1503;
        progress = w->prog[i];
        if (progress <= 0 || progress > 0x4000) {
            if (progress > 0x4000) {
                if (w->mode < 0xFFFF) {
                    w->prog[i] -= 0x4000;
                    w->laps[i]++;
                } else {
                    done++;
                    w->prog[i] = 0x4000;
                }
            }
            wrapped = w->prog[i];
            arc_angle = (wrapped * 0x6000) / 16384 + 0x2000;
            if (wrapped >= 0 && wrapped < 0x4000) {
                s->live[i] = 1;
            } else {
                s->live[i] = 0;
            }
            if (wrapped <= 0) {
                wrapped = 0;
            } else if (wrapped >= 0x4000) {
                wrapped = 0x4000;
            }
            if (wrapped <= 0x2000) {
                w->alpha[i] = (w->amax * wrapped) / 8192;
            } else {
                w->alpha[i] = w->amax;
            }
            remain = 0x4000 - wrapped;
            ring_r = radius * math_sin(remain);
            y = ring_r * math_sin(tilt + 0x4000);
            x = ring_r * math_sin(tilt);
            z = w->depth_amp * math_sin(remain + 0x4000);
            lift = w->lift_amp * math_sin(arc_angle);
            s->size[i] = hgt + scale * math_sin(remain) + k * math_sin(turn);
            w->out[i].x = x * math_sin(turn);
            w->out[i].y = y + lift;
            w->out[i].z = z + x * math_sin(turn + 0x4000);
            PSVECAdd(&w->center, &w->out[i], &w->out[i]);
            s->pos[i] = w->out[i];
        } else {
            s->live[i] = 1;
            if (progress <= 0x2000) {
                w->alpha[i] = (w->amax * progress) / 8192;
            } else {
                w->alpha[i] = w->amax;
            }
            PSVECSubtract(&w->center, &w->out[i], &path);
            path.x = path.x * (f32)progress / 16384.0f;
            path.y = path.y * (f32)progress / 16384.0f;
            path.z = path.z * (f32)progress / 16384.0f;
            PSVECAdd(&path, &w->out[i], &s->pos[i]);
            s->size[i] = hgt + scale * math_sin(0x4000 - progress) + k * math_sin(turn);
        }
    }
    if (done == 256) {
        w->mode = 0x10000;
    }
}
