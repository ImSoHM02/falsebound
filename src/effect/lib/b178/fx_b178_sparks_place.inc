/*
 * Places b178's 192 sparks: a spark whose progress is 0 restarts at the source; it rises on a spiral round its origin
 * whose radius shrinks with the progress (srad0 + srad1 sin(remaining), times srad3 for flagged sparks) and turns by
 * `sturn` per frame. Its size follows the remaining progress; its alpha (plus the fading boost sfade) holds until the
 * last 0x2000 and fades out then.
 */
static void fx_b178_sparks_place(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    s32 spin;
    s32 boost;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    s32 p;
    s32 q;
    s32 bb;
    int i;
    f32 r;
    f32 y;
    f32 h;
    f32 t;

    spin = w->sturn * w->frame;
    boost = ((0x80 - w->scol[3]) * w->sfade) / 16384;
    for (i = 0; i < 192; i++) {
        p = w->sprog[i];
        if (p <= 0) {
            p = 0;
            w->spos[i] = w->src;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        q = 0x4000 - p;
        if (w->sflag[i] != 0) {
            r = w->srad0 + w->srad1 * w->srad3 * fn_800A99F4(q);
        } else {
            r = w->srad0 + w->srad1 * fn_800A99F4(q);
        }
        y = r * fn_800A99F4(a + 0x4000);
        h = r * fn_800A99F4(a);
        t = w->ssize1 + w->ssize2 * fn_800A99F4(c);
        s->ssize[i] = w->ssize0 + fn_800A99F4(q) * t;
        bb = b + spin;
        s->spos[i].x = h * fn_800A99F4(bb);
        s->spos[i].y = h * fn_800A99F4(bb + 0x4000);
        s->spos[i].z = y;
        PSVECAdd(&w->spos[i], &s->spos[i], &s->spos[i]);
        if (q < 0x2000) {
            s->salpha[i] = w->scol[3] + boost;
        } else {
            s->salpha[i] = ((0x4000 - q) * (w->scol[3] + boost)) / 8192;
        }
        a += 0x2358;
        b += 0x5358;
        c += 0x5853;
    }
}
