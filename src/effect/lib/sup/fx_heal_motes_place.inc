/*
 * Places the 48 sparkles of the healing aura (z273, fn_46_1F28). Sparkle i rises with its progress p (clamped to
 * 0..0x4000) to `mheight * p / 0x4000`, at the radius `mrad + |mrad2 * sin(..)|`, turning round the target at
 * `mspin * frame` plus a wobble of `frame * |mwob * sin(..)|`; size `msize + sin(p) * (mgrow + |mwsize * sin(..)|)`,
 * alpha the sparkle colour's alpha fading over the second half; on odd frames 1.5 times larger at half the alpha.
 */
static void fx_heal_motes_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    f64 aw;
    f32 y;
    f32 r;
    s32 sp;
    s32 d2;
    s32 i;
    s32 p;
    s32 t1;
    s32 t2;
    s32 t3;
    u8 a0;

    a0 = w->mc[3] * w->level / 16384;
    t1 = 0x5863;
    t2 = 0x2356;
    t3 = 0x5423;
    for (i = 0, d2 = 0x5358; i < 48; i++, d2 += 0x1358, t3 += 0x5853, t1 += 0x2358) {
        p = w->mprog[i];
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        sp = (s32)((f32)(w->mspin * w->frame) + (f32)w->frame * (f32)fx_fabs((f32)w->mwob * fn_800A99F4(t3)));
        y = (w->mheight * (f32)p) / 16384.0f;
        r = w->mrad + (f32)fx_fabs(w->mrad2 * fn_800A99F4(t1));
        sp = t2 + sp;
        s->mpos[i].x = r * fn_800A99F4(sp);
        s->mpos[i].y = y;
        s->mpos[i].z = r * fn_800A99F4(sp + 0x4000);
        aw = fx_fabs(w->mwsize * fn_800A99F4(t3));
        r = fn_800A99F4(p);
        r = r * (w->mgrow + (f32)aw);
        s->msz[i] = w->msize + r;
        if (p < 0x2000) {
            s->ma[i] = w->mc[3];
        } else {
            s->ma[i] = a0 * (0x4000 - p) / 8192;
        }
        if (w->frame % 2 != 0) {
            s->msz[i] *= 1.5f;
            s->ma[i] /= 2;
        }
        t2 += d2;
    }
}
