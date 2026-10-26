/*
 * Places the 100 sparks of b125's second part (fn_127_5E68; like fx_funnel_orbs40): a spark at progress 0 (and every
 * spark while the stage is below 2) starts at the controller's source point. Below stage 2 the sparks fall inwards
 * (r = 0x4000 - t) on a sphere of radius k3c + k40 * sin(r) (times k44 for flagged sparks), from stage 2 on they
 * rise outwards with a height of 10 * sin(t). The angle turns with spin * frame; odd sparks get a second point 1.5
 * times farther out at another angle. The size is k48 + sin(r) * (k4c + k50 * sin(c)); the alpha is the colour's
 * alpha plus the extra boost * (0x80 - alpha) / 16384, fading over the second half.
 */
static void fx_ch125_sparks_place(FxWaveCtl* ctl, FxCh125Work* w, FxCh125Scratch* s)
{
    s32 t;
    s32 e;
    s32 r;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    s32 tk;
    s32 boost;
    s32 ang;
    f32 rad;
    f32 sy;
    f32 sx;
    f32 sx2;

    tk = w->place_spin * w->frame;
    boost = ((0x80 - w->scol[3]) * w->boost) / 16384;
    for (e = 0; e < 100; e++) {
        t = w->sprog[e];
        if (t <= 0) {
            t = 0;
            w->spos[e] = ctl->src;
        } else if (t > 0x4000) {
            t = 0x4000;
        }
        if (w->stage < 2) {
            r = 0x4000 - t;
            w->spos[e] = ctl->src;
        } else {
            r = t;
        }
        if (w->sflag[e] != 0) {
            rad = w->k2b3c + w->k2b40 * w->k2b44 * fn_800A99F4(r);
        } else {
            rad = w->k2b3c + w->k2b40 * fn_800A99F4(r);
        }
        if (w->stage >= 2) {
            sy = 10.0f * fn_800A99F4(t);
        } else {
            sy = rad * fn_800A99F4(a + 0x4000);
        }
        sx = rad * fn_800A99F4(a);
        s->sscale[e] = w->k2b48 + fn_800A99F4(r) * (w->k2b4c + w->k2b50 * fn_800A99F4(c));
        ang = b + tk;
        s->spos[e].x = sx * fn_800A99F4(ang);
        s->spos[e].y = sy;
        s->spos[e].z = sx * fn_800A99F4(ang + 0x4000);
        PSVECAdd(&w->spos[e], &s->spos[e], &s->spos[e]);
        if (e % 2 != 0) {
            sx2 = 1.5f * sx;
            s->spos2[e].x = sx2 * fn_800A99F4(ang + 0x6563);
            s->spos2[e].y = 1.5f * sy;
            s->spos2[e].z = sx2 * fn_800A99F4(ang + 0xA563);
            PSVECAdd(&w->spos[e], &s->spos2[e], &s->spos2[e]);
        }
        if (r < 0x2000) {
            s->salpha[e] = w->scol[3] + boost;
        } else {
            s->salpha[e] = ((0x4000 - r) * (w->scol[3] + boost)) / 8192;
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
