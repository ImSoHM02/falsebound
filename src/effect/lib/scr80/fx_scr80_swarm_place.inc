/*
 * fx_swarm128b_place for the scr80 family (fields 0x80 further on): the 128-spark swarm with the sparks' origins reset
 * to a point in the scratch (offset 4); a per-spark flag widens the shell radius (radius_base + radius_grow *
 * flag_scale * sin instead of radius_base + radius_grow * sin) and doubles the base of the size wobble (2 size_grow
 * instead of size_grow).
 */
typedef struct FxScr80SwarmWork {
    /* 0x0000 */ u8 pad0[0x40];
    /* 0x0040 */ s32 frame;
    /* 0x0044 */ u8 pad44[0x3528 - 0x44];
    /* 0x3528 */ Vec org[128];
    /* 0x3B28 */ s32 prog[128];
    /* 0x3D28 */ s16 flag[128];
    /* 0x3E28 */ f32 flick;
    /* 0x3E2C */ u8 pad3e2c[0x3E40 - 0x3E2C];
    /* 0x3E40 */ f32 radius_base;
    /* 0x3E44 */ f32 radius_grow;
    /* 0x3E48 */ f32 flag_scale;
    /* 0x3E4C */ f32 size_base;
    /* 0x3E50 */ f32 size_grow;
    /* 0x3E54 */ f32 size_wobble;
    /* 0x3E58 */ u8 pad3e58[3];
    /* 0x3E5B */ u8 amax;
} FxScr80SwarmWork;

typedef struct FxScr80SwarmScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec start;
    /* 0x0010 */ u8 pad10[0xCE0 - 0x10];
    /* 0x0CE0 */ Vec pts[128];
    /* 0x12E0 */ f32 size[128];
    /* 0x14E0 */ u8 alpha[128];
} FxScr80SwarmScratch;

static void fx_scr80_swarm_place(void* unused, FxScr80SwarmWork* w, FxScr80SwarmScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
    s32 elev_seed;
    s32 turn_seed;
    s32 wob_seed;
    f32 radius;
    f32 pt_y;
    f32 tmp_f;
    f32 pt_xz;
    f32 size_rate;

    elev_seed = 0x5863;
    turn_seed = 0x2356;
    wob_seed = 0x5423;
    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org[i] = s->start;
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
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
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
