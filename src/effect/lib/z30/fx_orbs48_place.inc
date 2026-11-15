/*
 * The 48-orb swarm of the z030 family (fx_swarm128b_place for 48 orbs, with a trail point and both points moved by
 * an offset that follows the target: every orb drifts from its birth point towards the target by its progress).
 */
typedef struct FxOrbs48Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec src;
    /* 0x020 */ Vec tgt;
    /* 0x02C */ u8 pad2C[0x3C - 0x2C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xAC - 0x40];
    /* 0x0AC */ Vec org[48];
    /* 0x2EC */ s32 prog[48];
    /* 0x3AC */ f32 flick;
    /* 0x3B0 */ u8 pad3B0[0x3BC - 0x3B0];
    /* 0x3BC */ f32 base;
    /* 0x3C0 */ f32 amp;
    /* 0x3C4 */ f32 rc;
    /* 0x3C8 */ f32 rd;
    /* 0x3CC */ f32 re;
    /* 0x3D0 */ u8 col[4];
} FxOrbs48Work;

typedef struct FxOrbs48Scratch {
    /* 0x000 */ u8 pad0[0x28];
    /* 0x028 */ Vec pos[48];
    /* 0x268 */ Vec trail[48];
    /* 0x4A8 */ f32 scale[48];
    /* 0x568 */ u8 alpha[48];
} FxOrbs48Scratch;

static void fx_orbs48_place(void* unused, FxOrbs48Work* w, FxOrbs48Scratch* s)
{
    s32 i;
    s32 progress;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wob_seed = 0x5423;
    f32 pt_xz;
    f32 wob_rate;
    f32 reach;
    f32 zero = 0.0f;
    f32 sin_v;
    f64 wobble;
    f32 pt_y;
    Vec to_tgt;
    Vec path_pt;

    for (i = 0; i < 48; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->org[i] = w->src;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        PSVECSubtract(&w->tgt, &w->org[i], &to_tgt);
        path_pt.x = (to_tgt.x * (f32)progress) / 12288.0f;
        path_pt.y = (to_tgt.y * (f32)progress) / 12288.0f;
        path_pt.z = (to_tgt.z * (f32)progress) / 12288.0f;
        PSVECAdd(&w->org[i], &path_pt, &path_pt);
        reach = w->amp * math_sin(progress);
        sin_v = math_sin(elev_seed);
        pt_y = sin_v * reach;
        pt_y = w->base + pt_y;
        reach = w->amp * math_sin(progress);
        sin_v = math_sin(elev_seed);
        pt_xz = sin_v * reach;
        pt_xz = w->base + pt_xz;
        wobble = __fabs(w->re * math_sin(wob_seed));
        sin_v = math_sin(progress);
        wob_rate = w->rd + (f32)wobble;
        sin_v = sin_v * wob_rate;
        s->scale[i] = w->rc + sin_v;
        s->pos[i].x = pt_xz * math_sin(turn_seed);
        s->pos[i].y = pt_y;
        s->pos[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&s->pos[i], &path_pt, &s->pos[i]);
        s->trail[i].x = 1.2f * (pt_xz * math_sin(turn_seed + 0x4853));
        s->trail[i].y = 1.2f * pt_y;
        s->trail[i].z = 1.2f * (pt_xz * math_sin(turn_seed + 0x8853));
        PSVECAdd(&s->trail[i], &path_pt, &s->trail[i]);
        if (progress < 0x3000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = w->col[3] * (0x4000 - progress) / 4096;
        }
        if (w->flick != zero) {
            if (w->frame % 2 != 0) {
                s->scale[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        wob_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
