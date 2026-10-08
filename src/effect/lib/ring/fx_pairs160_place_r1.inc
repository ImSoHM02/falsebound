/* Retargeted from fx_pairs160_place (same code at other offsets and constants). */
/*
 * Places the 160 spark pairs of the b078 family: spark i has the time left r = 0x4000 - progress (progress
 * clamped to 0..0x4000); its two points are on the XZ plane round the work-area position, the radius being
 * k50C + k510 * sin(r) and the angle a seed that accelerates from spark to spark (the second point 0x4358 and
 * 0x8358 further round), the glow size is k518 + k51C * sin(r) and the alpha is constant until r reaches 0x2000,
 * then fades.
 */
typedef struct FxPairs160Work_fxpairs160placer1 {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ Vec pos;
    /* 0x030 */ u8 pad30[0x1C];
    /* 0x04C */ s32 k60;
    /* 0x050 */ u8 pad50[0x20];
    /* 0x070 */ s32 k98;
    /* 0x074 */ u8 pad74[0x3D8];
    /* 0x44C */ s32 prog[96];
    /* 0x5CC */ u8 pad5CC[0x4];
    /* 0x5D0 */ s32 k508;
    /* 0x5D4 */ f32 k50C;
    /* 0x5D8 */ f32 k510;
    /* 0x5DC */ u8 pad5DC[0x4];
    /* 0x5E0 */ f32 k518;
    /* 0x5E4 */ f32 k51C;
    /* 0x5E8 */ u8 pad5E8[0x7];
    /* 0x5EF */ u8 amax;
} FxPairs160Work_fxpairs160placer1;

typedef struct FxPairs160Scratch_fxpairs160placer1 {
    /* 0x000 */ u8 pad0[0x57D4];
    /* 0x57D4 */ Vec pts1[96];
    /* 0x5C54 */ f32 size[96];
    /* 0x5DD4 */ u8 alpha[96];
    /* 0x5E34 */ Vec pts2[96];
} FxPairs160Scratch_fxpairs160placer1;

static void fx_pairs160_place_r1(void* unused, FxPairs160Work_fxpairs160placer1* w, FxPairs160Scratch_fxpairs160placer1* s)
{
    s32 c = 0x8352;
    s32 base = w->k508 * w->k60;
    s32 al = (w->amax * w->k98) / 16384;
    s32 d = 0;
    s32 t;
    s32 i;
    s32 r;
    s32 q;
    f32 f;
    f32 g;

    for (i = 0; i < 96; i++) {
        q = w->prog[i];
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = 0x4000 - q;
        t = c + base;
        f = w->k510 * fn_800A99F4(r);
        g = w->k50C + f;
        s->pts1[i].x = g * fn_800A99F4(t);
        s->pts1[i].y = 4.0f;
        s->pts1[i].z = g * fn_800A99F4(t + 0x4000);
        PSVECAdd(&w->pos, &s->pts1[i], &s->pts1[i]);
        s->pts2[i].x = g * fn_800A99F4(t + 0x4358);
        s->pts2[i].y = 4.0f;
        s->pts2[i].z = g * fn_800A99F4(t + 0x8358);
        PSVECAdd(&w->pos, &s->pts2[i], &s->pts2[i]);
        s->size[i] = w->k518 + w->k51C * fn_800A99F4(r);
        if (r < 0x2000) {
            s->alpha[i] = al;
        } else {
            s->alpha[i] = (al * (0x4000 - r)) / 8192;
        }
        c += d;
        d += 0x075CA41F;
    }
}
