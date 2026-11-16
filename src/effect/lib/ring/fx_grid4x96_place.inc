/*
 * Places the 4 x 96 motes of the b001 family's sprays: mote j of group g has the progress prog[g][j] (a mote at
 * 0 restarts at the group's source point), flies on a sphere round its start point (radius radius_base + wobble) with
 * two angle seeds that advance by fixed steps per mote (continuing from group to group), a glow size size_base +
 * wobble and an alpha that fades over the second half of the progress.
 */
typedef struct FxGrid4Work {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ GameTexBuf* tex;
    /* 0x0018 */ u8 pad18[0x4C - 0x18];
    /* 0x004C */ s32 step;
    /* 0x0050 */ u8 pad50[0x27C - 0x50];
    /* 0x027C */ Vec start[4][96];
    /* 0x147C */ s32 prog[4][96];
    /* 0x1A7C */ u8 pad1a7c[0x1D84 - 0x1A7C];
    /* 0x1D84 */ s32 spin;
    /* 0x1D88 */ f32 radius_base;
    /* 0x1D8C */ f32 radius_swing;
    /* 0x1D90 */ f32 radius_wobble;
    /* 0x1D94 */ f32 size_base;
    /* 0x1D98 */ f32 size_swing;
    /* 0x1D9C */ f32 size_wobble;
    /* 0x1DA0 */ u8 col[3];
    /* 0x1DA3 */ u8 amax;
    /* 0x1DA4 */ s32 cells;      /* texture cells in use (the group number wraps round them) */
    /* 0x1DA8 */ f32 tex_w;
    /* 0x1DAC */ f32 tex_h;
    /* 0x1DB0 */ s16 tx[4];      /* cell rectangle in texels: x, y, width, height */
    /* 0x1DB8 */ s16 ty[4];
    /* 0x1DC0 */ s16 tw[4];
    /* 0x1DC8 */ s16 th[4];
} FxGrid4Work;

typedef struct FxGrid4Scratch {
    /* 0x0000 */ u8 pad0[0x10];
    /* 0x0010 */ Vec org;
    /* 0x001C */ u8 pad1c[0x5D0 - 0x1C];
    /* 0x05D0 */ Vec pts[4][96];
    /* 0x17D0 */ f32 size[4][96];
    /* 0x1DD0 */ u8 alpha[4][96];
} FxGrid4Scratch;

static void fx_grid4x96_place(void* unused, FxGrid4Work* w, FxGrid4Scratch* s)
{
    s32 group;
    s32 j;
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wobble_seed = 0x5423;
    f64 wobble;
    f32 lift;
    f32 flat;
    f32 radius;
    f32 grow;

    for (group = 0; group < 4; group++) {
        for (j = 0; j < 96; j++) {
            progress = w->prog[group][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                w->start[group][j] = *(Vec*)((u8*)s + group * 0xC0 + 0x10);
            }
            wobble = __fabs(w->radius_wobble * math_sin(wobble_seed));
            radius = math_sin(progress);
            radius = radius * (w->radius_swing + (f32)wobble);
            radius = w->radius_base + radius;
            lift = radius * math_sin(tilt_seed + 0x4000);
            flat = radius * math_sin(tilt_seed);
            wobble = __fabs(w->size_wobble * math_sin(wobble_seed));
            grow = math_sin(progress);
            grow = grow * (w->size_swing + (f32)wobble);
            s->size[group][j] = w->size_base + grow;
            s->pts[group][j].x = flat * math_sin(turn_seed);
            s->pts[group][j].y = lift;
            s->pts[group][j].z = flat * math_sin(turn_seed + 0x4000);
            PSVECAdd(&w->start[group][j], &s->pts[group][j], &s->pts[group][j]);
            if (progress < 0x2000) {
                s->alpha[group][j] = w->amax;
            } else {
                s->alpha[group][j] = (w->amax * (0x4000 - progress)) / 8192;
            }
            wobble_seed += 0x5853;
            tilt_seed += 0x2358;
            turn_seed += 0x5358;
        }
    }
}
