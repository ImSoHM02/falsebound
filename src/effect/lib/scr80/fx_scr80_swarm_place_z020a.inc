/* Copied from fx_scr80_swarm_place (z020: 96 sparks with a second point each). */
/*
 * z020: the sparks' origins are reset to the work area's beam end point (dst), and every spark gets a second point
 * (pts2) at the angle a2 + 0x3587; but it is overwritten by origin + the first point (after that point already got the
 * origin added), as in the original, so the second point is the first one moved by the origin again.
 *
 * fx_swarm128b_place for the scr80 family (fields 0x80 further on): the 128-spark swarm with the sparks' origins reset
 * to a point in the scratch (offset 4); a per-spark flag widens the shell radius (k3dc0 + k3dc4 * k3dc8 * sin instead
 * of k3dc0 + k3dc4 * sin) and doubles the base of the size wobble (2 k3dd0 instead of k3dd0).
 */
typedef struct FxScr80SwarmWork_fxscr80swarmplacez020a {
    /* 0x000 */ u8 pad0[0xC4];
    /* 0x0C4 */ Vec dst;
    /* 0x0D0 */ u8 padD0[0x74];
    /* 0x144 */ s32 frame;
    /* 0x148 */ u8 pad148[0x39DC];
    /* 0x3B24 */ Vec org[96];
    /* 0x3FA4 */ s32 prog[96];
    /* 0x4124 */ s16 flag[96];
    /* 0x41E4 */ f32 k3da8;
    /* 0x41E8 */ u8 pad41E8[0x14];
    /* 0x41FC */ f32 k3dc0;
    /* 0x4200 */ f32 k3dc4;
    /* 0x4204 */ f32 k3dc8;
    /* 0x4208 */ f32 k3dcc;
    /* 0x420C */ f32 k3dd0;
    /* 0x4210 */ f32 k3dd4;
    /* 0x4214 */ u8 pad4214[0x3];
    /* 0x4217 */ u8 amax;
} FxScr80SwarmWork_fxscr80swarmplacez020a;

typedef struct FxScr80SwarmScratch_fxscr80swarmplacez020a {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec start;
    /* 0x010 */ u8 pad10[0x2240];
    /* 0x2250 */ Vec pts[96];
    /* 0x26D0 */ Vec pts2[96];
    /* 0x2B50 */ f32 size[96];
    /* 0x2CD0 */ u8 alpha[96];
} FxScr80SwarmScratch_fxscr80swarmplacez020a;

static void fx_scr80_swarm_place_z020a(void* unused, FxScr80SwarmWork_fxscr80swarmplacez020a* w, FxScr80SwarmScratch_fxscr80swarmplacez020a* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 p;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 x;
    f32 f1;
    f32 f2;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 96; i++) {
        p = w->prog[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->org[i] = w->dst;
        }
        if (w->flag[i] != 0) {
            f1 = w->k3dc4 * w->k3dc8 * math_sin(p);
            r = w->k3dc0 + f1;
        } else {
            f1 = w->k3dc4 * math_sin(p);
            r = w->k3dc0 + f1;
        }
        y = r * math_sin(a1 + 0x4000);
        x = r * math_sin(a1);
        if (w->flag[i] != 0) {
            f2 = w->k3dd4 * math_sin(a3);
            f2 = 2.0f * w->k3dd0 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->size[i] = w->k3dcc + f1;
        } else {
            f2 = w->k3dd4 * math_sin(a3);
            f2 = w->k3dd0 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->size[i] = w->k3dcc + f1;
        }
        s->pts[i].x = x * math_sin(a2);
        s->pts[i].y = y;
        s->pts[i].z = x * math_sin(a2 + 0x4000);
        s->pts2[i].x = x * math_sin(a2 + 0x3587);
        s->pts2[i].y = y;
        s->pts2[i].z = x * math_sin(a2 + 0xA575);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts2[i]);
        if (p < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - p)) / 8192;
        }
        if (w->k3da8 != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        a3 += 0x5853;
        a1 += 0x2358;
        a2 += 0x5358;
    }
}
