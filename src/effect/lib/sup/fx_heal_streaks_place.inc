/*
 * Places the 32 streaks of the healing aura (z273, fn_46_25AC): streak i is two points on the circle of radius
 * `srad + |swob * sin(..)|` at its own angle, the upper at the height `sheight * sin(progress)` and the lower `slen` of
 * progress behind it (both clamped to 0..0x4000); its size is `ssize + |swsize * sin(..)|`, its alpha the streak colour's
 * alpha fading over the second half. (Both branches of the point test are the same code.)
 */
static void fx_heal_streaks_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    f32 r;
    s32 p;
    s32 pp;
    s32 i;
    s32 j;
    s32 ta;
    s32 tb;
    u8 a0;

    a0 = w->sc[3] * w->level / 16384;
    ta = 0x2356;
    tb = 0x5423;
    for (i = 0; i < 32; i++) {
        p = w->sprog[i];
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        r = w->srad + (f32)fx_fabs(w->swob * fn_800A99F4(tb));
        pp = p;
        for (j = 0; j < 2; j++) {
            if (pp < 0) {
                pp = 0;
            } else if (pp > 0x4000) {
                pp = 0x4000;
            }
            if (j == 0) {
                s->spos[i][j].x = r * fn_800A99F4(ta);
                s->spos[i][j].y = w->sheight * fn_800A99F4(pp);
                s->spos[i][j].z = r * fn_800A99F4(ta + 0x4000);
            } else {
                s->spos[i][j].x = r * fn_800A99F4(ta);
                s->spos[i][j].y = w->sheight * fn_800A99F4(pp);
                s->spos[i][j].z = r * fn_800A99F4(ta + 0x4000);
            }
            pp -= w->slen;
        }
        s->ssz[i] = w->ssize + (f32)fx_fabs(w->swsize * fn_800A99F4(tb));
        if (p < 0x2000) {
            s->sa[i] = a0;
        } else {
            s->sa[i] = a0 * (0x4000 - p) / 8192;
        }
        tb += 0x5853;
        ta += 0x6358;
    }
}
