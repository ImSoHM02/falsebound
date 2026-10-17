/*
 * Places z298's 128 sparks (the b178 spark spiral without the turn): a spark whose progress is 0 restarts at the screen
 * centre and spirals out on a radius srad0 + srad1 sin(remaining); its size follows the remaining progress, its alpha
 * holds until the last 0x2000. With sflicker set, on odd frames every spark is 1.2 x larger and 0.7 x as bright.
 */
static void fx_z298_sparks_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    s32 p;
    s32 q;
    int i;
    f32 r;
    f32 y;
    f32 h;
    f32 t;

    for (i = 0; i < 128; i++) {
        p = w->sprog[i];
        if (p <= 0) {
            p = 0;
            w->spos[i] = s->org;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        q = 0x4000 - p;
        r = w->srad0 + w->srad1 * fn_800A99F4(q);
        y = r * fn_800A99F4(a + 0x4000);
        h = r * fn_800A99F4(a);
        t = w->ssize1 + w->ssize2 * fn_800A99F4(c);
        s->ssize[i] = w->ssize0 + fn_800A99F4(q) * t;
        s->spos[i].x = h * fn_800A99F4(b);
        s->spos[i].y = y;
        s->spos[i].z = h * fn_800A99F4(b + 0x4000);
        PSVECAdd(&w->spos[i], &s->spos[i], &s->spos[i]);
        if (q < 0x2000) {
            s->salpha[i] = w->scol[3];
        } else {
            s->salpha[i] = (w->scol[3] * (0x4000 - q)) / 8192;
        }
        if (w->sflicker != 0.0f && w->frame % 2 != 0) {
            s->ssize[i] = s->ssize[i] * 1.2f;
            s->salpha[i] = (f32)s->salpha[i] * 0.7f;
        }
        a += 0x2358;
        b += 0x5358;
        c += 0x5853;
    }
}
