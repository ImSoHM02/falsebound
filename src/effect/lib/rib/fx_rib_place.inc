/*
 * Places the 32 rings of the b073 family's ribbon effect on the scratch area: ring k has the progress prog[k]
 * (the first 0x4000 grow the ring along the line, the next 0x4000 spin it round the end point). The ring's centre
 * (s->pts), its two radii (s->rad: the inner ring's and the outer ring's) and the three alpha bytes of its colours
 * (s->ca, cb, cc: full for the first half of the second phase, then fading out) are stored for fx_rib_draw.
 * `len` (the first word of the scratch) is the length of the line.
 */
typedef struct FxRibScratch {
    /* 0x000 */ f32 len;
    /* 0x004 */ Vec pts[32];
    /* 0x184 */ f32 rad[32][2];
    /* 0x284 */ u8 ca[32];
    /* 0x2A4 */ u8 cb[32];
    /* 0x2C4 */ u8 cc[32];
} FxRibScratch;

static void fx_rib_place(void* unused, FxRibTop* w, FxRibScratch* s)
{
    s32 dead_ang;
    s32 rise;
    s32 spread;
    s32 progress;
    s32 fade_left;
    s32 i;
    s32 wob_seed;
    s32 elev_seed;
    s32 turn_seed;
    f32 lift;
    f32 pt_xz;
    f32 wobble;

    wob_seed = 0x5423;
    elev_seed = 0x5863;
    turn_seed = 0x2356;
    for (i = 0, dead_ang = 0; i < 32; i++, dead_ang += 0x3832) {
        progress = w->prog[i];
        rise = progress;
        spread = progress - 0x4000;
        if (progress > 0x4000) {
            rise = 0x4000;
        } else if (progress <= 0) {
            rise = 0;
        }
        if (spread > 0x4000) {
            spread = 0x4000;
        } else if (spread <= 0) {
            spread = 0;
        }
        if (rise < 0x4000) {
            s->pts[i].x = 0.0f;
            s->pts[i].y = (s->len * (f32)rise) / 16384.0f;
            s->pts[i].z = -w->arc_bow * math_sin(rise * 4);
        } else {
            lift = (w->spread_r * (f32)spread / 16384.0f) * math_sin(elev_seed + 0x4000);
            pt_xz = (w->spread_r * (f32)spread / 16384.0f) * math_sin(elev_seed);
            s->pts[i].x = pt_xz * math_sin(turn_seed);
            s->pts[i].y = s->len + lift;
            s->pts[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        }
        wobble = ((f32)rise * (w->rad_wobble * math_sin(wob_seed))) / 16384.0f;
        if (rise < 0x4000) {
            s->rad[i][0] = wobble + (w->inner_r + ((w->inner_grow * (f32)rise) / 16384.0f));
            s->rad[i][1] = wobble + (w->outer_r + ((w->outer_grow * (f32)rise) / 16384.0f));
        } else {
            s->rad[i][0] = wobble + (w->inner_r + (w->inner_grow * (1.0f + ((w->spread_grow * (f32)spread) / 16384.0f))));
            s->rad[i][1] = wobble + (w->outer_r + (w->outer_grow * (1.0f + ((w->spread_grow * (f32)spread) / 16384.0f))));
        }
        math_sin(dead_ang);
        math_sin(dead_ang + 0x4000);
        if (spread < 0x2000) {
            s->ca[i] = w->col[3];
            s->cb[i] = w->col[7];
            s->cc[i] = w->col[11];
        } else {
            fade_left = 0x4000 - spread;
            s->ca[i] = (w->col[3] * fade_left) / 8192;
            s->cb[i] = (w->col[7] * fade_left) / 8192;
            s->cc[i] = (w->col[11] * fade_left) / 8192;
        }
        wob_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
