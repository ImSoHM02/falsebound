/*
 * Places the 32 streaks of the healing aura (z273, fn_46_25AC): streak i is two points on the circle of radius
 * `srad + |swob * sin(..)|` at its own angle, the upper at the height `sheight * sin(progress)` and the lower `slen` of
 * progress behind it (both clamped to 0..0x4000); its size is `ssize + |swsize * sin(..)|`, its alpha the streak colour's
 * alpha fading over the second half. (Both branches of the point test are the same code.)
 */
static void fx_heal_streaks_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    f32 radius;
    s32 progress;
    s32 tail_prog;
    s32 i;
    s32 j;
    s32 turn;
    s32 wob_seed;
    u8 alpha0;

    alpha0 = w->sc[3] * w->level / 16384;
    turn = 0x2356;
    wob_seed = 0x5423;
    for (i = 0; i < 32; i++) {
        progress = w->sprog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        radius = w->srad + (f32)fx_fabs(w->swob * math_sin(wob_seed));
        tail_prog = progress;
        for (j = 0; j < 2; j++) {
            if (tail_prog < 0) {
                tail_prog = 0;
            } else if (tail_prog > 0x4000) {
                tail_prog = 0x4000;
            }
            if (j == 0) {
                s->spos[i][j].x = radius * math_sin(turn);
                s->spos[i][j].y = w->sheight * math_sin(tail_prog);
                s->spos[i][j].z = radius * math_sin(turn + 0x4000);
            } else {
                s->spos[i][j].x = radius * math_sin(turn);
                s->spos[i][j].y = w->sheight * math_sin(tail_prog);
                s->spos[i][j].z = radius * math_sin(turn + 0x4000);
            }
            tail_prog -= w->slen;
        }
        s->ssz[i] = w->ssize + (f32)fx_fabs(w->swsize * math_sin(wob_seed));
        if (progress < 0x2000) {
            s->sa[i] = alpha0;
        } else {
            s->sa[i] = alpha0 * (0x4000 - progress) / 8192;
        }
        wob_seed += 0x5853;
        turn += 0x6358;
    }
}
