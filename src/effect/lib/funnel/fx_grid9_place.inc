/*
 * The 9 x 9 grid of a funnel mesh (the variant with the sweep progress in kf0 / ke8): row j lies at the height
 * scale * kf0 / 16384 + j * (scale * (ke8 - kf0) / 16384) / 8, the points of a row are on a circle of radius
 * k130, 8 steps of 45 degrees (the last repeats the first).
 */
typedef struct FxGrid9Work {
    /* 0x000 */ u8 pad0[0xE8];
    /* 0x0E8 */ s32 ke8;
    /* 0x0EC */ u8 padec[4];
    /* 0x0F0 */ s32 kf0;
    /* 0x0F4 */ u8 padf4[0x130 - 0xF4];
    /* 0x130 */ f32 k130;
} FxGrid9Work;

typedef struct FxGrid9Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ f32 scale;
    /* 0x010 */ u8 pad10[0x258 - 0x10];
    /* 0x258 */ Vec grid[9][9];
} FxGrid9Scratch;

static void fx_grid9_place(void* unused, FxGrid9Work* w, FxGrid9Scratch* s)
{
    s32 start_prog;
    s32 span_prog;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
    f32 row_y;
    f32 span_y;
    f32 start_y;

    start_prog = w->kf0;
    if (start_prog < 0) {
        start_prog = 0;
    } else if (start_prog > 0x4000) {
        start_prog = 0x4000;
    }
    start_y = (s->scale * (f32)start_prog) / 16384.0f;
    span_prog = w->ke8 - w->kf0;
    if (span_prog < 0) {
        span_prog = 0;
    } else if (span_prog > 0x4000) {
        span_prog = 0x4000;
    }
    span_y = (s->scale * (f32)span_prog) / 16384.0f;
    radius = w->k130;
    for (j = 0; j <= 8; j++) {
        row_y = start_y + span_y * (f32)j / 8.0f;
        for (k = 0; k <= 8; k++) {
            angle = (k * 0x10000) / 8;
            s->grid[j][k].x = radius * math_sin(angle);
            s->grid[j][k].y = row_y;
            s->grid[j][k].z = radius * math_sin(angle + 0x4000);
        }
    }
}
