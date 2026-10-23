/*
 * Places the 60 sparkles of the support aura (z261, fn_41_25E4). Sparkle i rises with its progress (clamped to
 * 0..0x4000, q = 0x4000 - progress): its radius is `(10 + mrad * sin(q)) * cos(..) + mrad2`, its height the
 * absolute value of that radius times a sine, and it turns round the target at `mspin * frame` plus a wobble of
 * `frame * |mwob * sin(..)|`. Size `msize + sin(q) * (mgrow + |mwsize * sin(..)|)` times the model size; alpha the
 * sparkle colour's alpha, fading out over the second half. On odd frames every sparkle is 1.5 times larger at
 * half the alpha (the twinkle). The three angle sequences per sparkle are counters whose steps grow every
 * sparkle (seeded by the current target's number).
 */
static void fx_sup_motes_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    f64 ay;
    f64 aw;
    f32 r;
    s32 sp;
    s32 p;
    s32 d3;
    s32 d1;
    s32 d2;
    s32 i;
    s32 t3;
    s32 t1;
    s32 t2;
    s32 q;
    u8 a0;

    a0 = w->mc[3] * w->level / 16384;
    t1 = (w->cur + 1) * 0x5863;
    t2 = (w->cur + 5) * 0x2356;
    t3 = (w->cur + 7) * 0x5423;
    d3 = 0x5853;
    d1 = 0x2358;
    d2 = 0x5358;
    for (i = 0; i < 60; i++, d3 += 0x3358, d1 += 0x2358, d2 += 0x1358) {
        p = w->mprog[i];
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        q = 0x4000 - p;
        sp = (s32)((f32)(w->mspin * w->frame) + (f32)w->frame * (f32)fx_fabs((f32)w->mwob * fn_800A99F4(t3)));
        r = 10.0f + w->mrad * fn_800A99F4(q);
        ay = fx_fabs(r * fn_800A99F4(t1));
        r = (r + w->mrad2) * fn_800A99F4(t1 + 0x4000);
        sp = t2 + sp;
        s->mpos[i].x = r * fn_800A99F4(sp);
        s->mpos[i].y = ay;
        s->mpos[i].z = r * fn_800A99F4(sp + 0x4000);
        aw = fx_fabs(w->mwsize * fn_800A99F4(t3));
        r = fn_800A99F4(q);
        r = r * (w->mgrow + (f32)aw);
        s->msz[i] = w->msize + r;
        s->msz[i] = s->msz[i] * w->size;
        if (q < 0x2000) {
            s->ma[i] = w->mc[3];
        } else {
            s->ma[i] = a0 * (0x4000 - q) / 8192;
        }
        if (w->frame % 2 != 0) {
            s->msz[i] *= 1.5f;
            s->ma[i] /= 2;
        }
        t3 += d3;
        t1 += d1;
        t2 += d2;
    }
}
