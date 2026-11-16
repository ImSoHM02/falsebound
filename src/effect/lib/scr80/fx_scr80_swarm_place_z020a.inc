/* Copied from fx_scr80_swarm_place (z020: 96 sparks with a second point each). */
/*
 * z020: the sparks' origins are reset to the work area's beam end point (dst), and every spark gets a second point
 * (pts2) at the angle turn_seed + 0x3587; but it is overwritten by origin + the first point (after that point already
 * got the origin added), as in the original, so the second point is the first one moved by the origin again.
 *
 * fx_swarm128b_place for the scr80 family (fields 0x80 further on): the 128-spark swarm with the sparks' origins reset
 * to a point in the scratch (offset 4); a per-spark flag widens the shell radius (radius_base + radius_grow *
 * flag_scale * sin instead of radius_base + radius_grow * sin) and doubles the base of the size wobble (2 size_grow
 * instead of size_grow).
 */
typedef struct FxScr80SwarmPlaceZ020aWork {
    /* 0x000 */ u8 pad0[0xC4];
    /* 0x0C4 */ Vec dst;
    /* 0x0D0 */ u8 padD0[0x74];
    /* 0x144 */ s32 frame;
    /* 0x148 */ u8 pad148[0x39DC];
    /* 0x3B24 */ Vec org[96];
    /* 0x3FA4 */ s32 prog[96];
    /* 0x4124 */ s16 flag[96];
    /* 0x41E4 */ f32 flick;
    /* 0x41E8 */ u8 pad41E8[0x14];
    /* 0x41FC */ f32 radius_base;
    /* 0x4200 */ f32 radius_grow;
    /* 0x4204 */ f32 flag_scale;
    /* 0x4208 */ f32 size_base;
    /* 0x420C */ f32 size_grow;
    /* 0x4210 */ f32 size_wobble;
    /* 0x4214 */ u8 pad4214[0x3];
    /* 0x4217 */ u8 amax;
} FxScr80SwarmPlaceZ020aWork;

typedef struct FxScr80SwarmPlaceZ020aScratch {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec start;
    /* 0x010 */ u8 pad10[0x2240];
    /* 0x2250 */ Vec pts[96];
    /* 0x26D0 */ Vec pts2[96];
    /* 0x2B50 */ f32 size[96];
    /* 0x2CD0 */ u8 alpha[96];
} FxScr80SwarmPlaceZ020aScratch;

static void fx_scr80_swarm_place_z020a(void* unused, FxScr80SwarmPlaceZ020aWork* w, FxScr80SwarmPlaceZ020aScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
    s32 elev_seed;
    s32 turn_seed;
    s32 wob_seed;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;
    f32 tmp_f;
    f32 size_rate;

    elev_seed = 0x5863;
    turn_seed = 0x2356;
    wob_seed = 0x5423;
    for (i = 0; i < 96; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org[i] = w->dst;
        }
        if (w->flag[i] != 0) {
            tmp_f = w->radius_grow * w->flag_scale * math_sin(progress);
            radius = w->radius_base + tmp_f;
        } else {
            tmp_f = w->radius_grow * math_sin(progress);
            radius = w->radius_base + tmp_f;
        }
        pt_y = radius * math_sin(elev_seed + 0x4000);
        pt_xz = radius * math_sin(elev_seed);
        if (w->flag[i] != 0) {
            size_rate = w->size_wobble * math_sin(wob_seed);
            size_rate = 2.0f * w->size_grow + size_rate;
            tmp_f = math_sin(progress);
            tmp_f = tmp_f * size_rate;
            s->size[i] = w->size_base + tmp_f;
        } else {
            size_rate = w->size_wobble * math_sin(wob_seed);
            size_rate = w->size_grow + size_rate;
            tmp_f = math_sin(progress);
            tmp_f = tmp_f * size_rate;
            s->size[i] = w->size_base + tmp_f;
        }
        s->pts[i].x = pt_xz * math_sin(turn_seed);
        s->pts[i].y = pt_y;
        s->pts[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        s->pts2[i].x = pt_xz * math_sin(turn_seed + 0x3587);
        s->pts2[i].y = pt_y;
        s->pts2[i].z = pt_xz * math_sin(turn_seed + 0xA575);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts2[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - progress)) / 8192;
        }
        if (w->flick != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        wob_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
