/* Same code as fx_grid4x96_place, with other field offsets and constants. */
/*
 * Places the 4 x 96 motes of the b001 family's sprays: mote j of group g has the progress prog[g][j] (a mote at
 * 0 restarts at the group's source point), flies on a sphere round its start point (radius radius_base + wobble) with
 * two angle seeds that advance by fixed steps per mote (continuing from group to group), a glow size size_base +
 * wobble and an alpha that fades over the second half of the progress.
 */
typedef struct FxGrid4x96PlaceR1Work {
    /* 0x000 */ u8 pad0[0x298];
    /* 0x298 */ Vec start[8][32];
    /* 0xE98 */ s32 prog[8][32];
    /* 0x1298 */ u8 pad1298[0x20C];
    /* 0x14A4 */ f32 radius_base;
    /* 0x14A8 */ f32 radius_swing;
    /* 0x14AC */ f32 radius_wobble;
    /* 0x14B0 */ f32 size_base;
    /* 0x14B4 */ f32 size_swing;
    /* 0x14B8 */ f32 size_wobble;
    /* 0x14BC */ u8 pad14BC[0x3];
    /* 0x14BF */ u8 amax;
} FxGrid4x96PlaceR1Work;

typedef struct FxGrid4x96PlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x5E0];
    /* 0x5E0 */ Vec pts[8][32];
    /* 0x11E0 */ f32 size[8][32];
    /* 0x15E0 */ u8 alpha[8][32];
} FxGrid4x96PlaceR1Scratch;

static void fx_grid4x96_place_r1(void* unused, FxGrid4x96PlaceR1Work* w, FxGrid4x96PlaceR1Scratch* s)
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

    for (group = 0; group < 8; group++) {
        for (j = 0; j < 32; j++) {
            progress = w->prog[group][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                w->start[group][j] = *(Vec*)((u8*)s + group * 0x60 + 0x20);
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
