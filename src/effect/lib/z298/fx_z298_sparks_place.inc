/*
 * Places z298's 128 sparks (the b178 spark spiral without the turn): a spark whose progress is 0 restarts at the screen
 * centre and spirals out on a radius srad0 + srad1 sin(remaining). Its size follows the remaining progress, its alpha
 * holds until the last 0x2000. With sflicker set, on odd frames every spark is 1.2 x larger and 0.7 x as bright.
 */
static void fx_z298_sparks_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    int i;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    s32 progress;
    s32 remain;
    f32 radius;
    f32 y;
    f32 flat;

    for (i = 0; i < 128; i++) {
        progress = w->sprog[i];
        if (progress <= 0) {
            progress = 0;
            w->spos[i] = s->org;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        remain = 0x4000 - progress;
        radius = w->srad0 + w->srad1 * math_sin(remain);
        y = radius * math_sin(tilt + 0x4000);
        flat = radius * math_sin(tilt);
        s->ssize[i] = w->ssize0 + math_sin(remain) * (w->ssize1 + w->ssize2 * math_sin(wob_angle));
        s->spos[i].x = flat * math_sin(turn);
        s->spos[i].y = y;
        s->spos[i].z = flat * math_sin(turn + 0x4000);
        PSVECAdd(&w->spos[i], &s->spos[i], &s->spos[i]);
        if (remain < 0x2000) {
            s->salpha[i] = w->scol[3];
        } else {
            s->salpha[i] = (w->scol[3] * (0x4000 - remain)) / 8192;
        }
        if (w->sflicker && w->frame % 2) {
            s->ssize[i] *= 1.2f;
            s->salpha[i] *= 0.7f;
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
