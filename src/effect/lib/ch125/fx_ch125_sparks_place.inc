/*
 * Places the 100 sparks of b125's second part (fn_127_5E68; like fx_funnel_orbs40): a spark at progress 0 (and every
 * spark while the stage is below 2) starts at the controller's source point. Below stage 2 the sparks fall inwards
 * (ramp = 0x4000 - progress) on a sphere of radius k3c + k40 * sin(ramp) (times k44 for flagged sparks), from stage 2 on they
 * rise outwards with a height of 10 * sin(progress). The angle turns with spin * frame; odd sparks get a second point 1.5
 * times farther out at another angle. The size is k48 + sin(ramp) * (k4c + k50 * sin(size_seed)); the alpha is the colour's
 * alpha plus the extra boost * (0x80 - alpha) / 16384, fading over the second half.
 */
static void fx_ch125_sparks_place(FxWaveCtl* ctl, FxCh125Work* w, FxCh125Scratch* s)
{
    s32 progress;
    s32 e;
    s32 ramp;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    s32 spin;
    s32 boost;
    s32 ang;
    f32 rad;
    f32 pt_y;
    f32 pt_xz;
    f32 pt_xz2;

    spin = w->place_spin * w->frame;
    boost = ((0x80 - w->scol[3]) * w->boost) / 16384;
    for (e = 0; e < 100; e++) {
        progress = w->sprog[e];
        if (progress <= 0) {
            progress = 0;
            w->spos[e] = ctl->src;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (w->stage < 2) {
            ramp = 0x4000 - progress;
            w->spos[e] = ctl->src;
        } else {
            ramp = progress;
        }
        if (w->sflag[e] != 0) {
            rad = w->srad0 + w->srad1 * w->srad3 * math_sin(ramp);
        } else {
            rad = w->srad0 + w->srad1 * math_sin(ramp);
        }
        if (w->stage >= 2) {
            pt_y = 10.0f * math_sin(progress);
        } else {
            pt_y = rad * math_sin(elev_seed + 0x4000);
        }
        pt_xz = rad * math_sin(elev_seed);
        s->sscale[e] = w->ssize0 + math_sin(ramp) * (w->ssize1 + w->ssize2 * math_sin(size_seed));
        ang = turn_seed + spin;
        s->spos[e].x = pt_xz * math_sin(ang);
        s->spos[e].y = pt_y;
        s->spos[e].z = pt_xz * math_sin(ang + 0x4000);
        PSVECAdd(&w->spos[e], &s->spos[e], &s->spos[e]);
        if (e % 2 != 0) {
            pt_xz2 = 1.5f * pt_xz;
            s->spos2[e].x = pt_xz2 * math_sin(ang + 0x6563);
            s->spos2[e].y = 1.5f * pt_y;
            s->spos2[e].z = pt_xz2 * math_sin(ang + 0xA563);
            PSVECAdd(&w->spos[e], &s->spos2[e], &s->spos2[e]);
        }
        if (ramp < 0x2000) {
            s->salpha[e] = w->scol[3] + boost;
        } else {
            s->salpha[e] = ((0x4000 - ramp) * (w->scol[3] + boost)) / 8192;
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
