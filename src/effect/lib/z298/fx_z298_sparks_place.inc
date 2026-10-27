/*
 * Places z298's 128 sparks (the b178 spark spiral without the turn): a spark whose progress is 0 restarts at the screen
 * centre and spirals out on a radius srad0 + srad1 sin(remaining); its size follows the remaining progress, its alpha
 * holds until the last 0x2000. With sflicker set, on odd frames every spark is 1.2 x larger and 0.7 x as bright.
 */
static void fx_z298_sparks_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    int i;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    s32 p;
    s32 q;
    f32 r;
    f32 y;
    f32 h;

    for (i = 0; i < 128; i++) {
        p = w->sprog[i];
        if (p <= 0) {
            p = 0;
            w->spos[i] = s->org;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        q = 0x4000 - p;
        r = w->srad0 + w->srad1 * math_sin(q);
        y = r * math_sin(a + 0x4000);
        h = r * math_sin(a);
        s->ssize[i] = w->ssize0 + math_sin(q) * (w->ssize1 + w->ssize2 * math_sin(c));
        s->spos[i].x = h * math_sin(b);
        s->spos[i].y = y;
        s->spos[i].z = h * math_sin(b + 0x4000);
        PSVECAdd(&w->spos[i], &s->spos[i], &s->spos[i]);
        if (q < 0x2000) {
            s->salpha[i] = w->scol[3];
        } else {
            s->salpha[i] = (w->scol[3] * (0x4000 - q)) / 8192;
        }
        if (w->sflicker && w->frame % 2) {
            s->ssize[i] *= 1.2f;
            s->salpha[i] *= 0.7f;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
