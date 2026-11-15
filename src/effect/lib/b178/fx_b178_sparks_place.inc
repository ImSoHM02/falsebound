/*
 * Places b178's 192 sparks: a spark whose progress is 0 restarts at the source; it rises on a spiral round its origin
 * whose radius shrinks with the progress (srad0 + srad1 sin(remaining), times srad3 for flagged sparks) and turns by
 * `sturn` per frame. Its size follows the remaining progress; its alpha (plus the fading boost sfade) holds until the
 * last 0x2000 and fades out then.
 */
static void fx_b178_sparks_place(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    int i;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    s32 spin;
    s32 boost;
    s32 progress;
    s32 spun_turn;
    s32 remain;
    f32 radius;
    f32 y;
    f32 flat;

    spin = w->sturn * w->frame;
    boost = ((0x80 - w->scol[3]) * w->sfade) / 16384;
    for (i = 0; i < 192; i++) {
        progress = w->sprog[i];
        if (progress <= 0) {
            progress = 0;
            w->spos[i] = w->src;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        remain = 0x4000 - progress;
        if (w->sflag[i] != 0) {
            radius = w->srad0 + w->srad1 * w->srad3 * math_sin(remain);
        } else {
            radius = w->srad0 + w->srad1 * math_sin(remain);
        }
        y = radius * math_sin(tilt + 0x4000);
        flat = radius * math_sin(tilt);
        s->ssize[i] = w->ssize0 + math_sin(remain) * (w->ssize1 + w->ssize2 * math_sin(wob_angle));
        spun_turn = turn + spin;
        s->spos[i].x = flat * math_sin(spun_turn);
        s->spos[i].y = flat * math_sin(spun_turn + 0x4000);
        s->spos[i].z = y;
        PSVECAdd(&w->spos[i], &s->spos[i], &s->spos[i]);
        if (remain < 0x2000) {
            s->salpha[i] = w->scol[3] + boost;
        } else {
            s->salpha[i] = ((0x4000 - remain) * (w->scol[3] + boost)) / 8192;
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
