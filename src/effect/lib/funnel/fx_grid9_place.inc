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
    s32 t;
    s32 u;
    s32 j;
    s32 k;
    s32 a;
    f32 r;
    f32 y;
    f32 dy;
    f32 y0;

    t = w->kf0;
    if (t < 0) {
        t = 0;
    } else if (t > 0x4000) {
        t = 0x4000;
    }
    y0 = (s->scale * (f32)t) / 16384.0f;
    u = w->ke8 - w->kf0;
    if (u < 0) {
        u = 0;
    } else if (u > 0x4000) {
        u = 0x4000;
    }
    dy = (s->scale * (f32)u) / 16384.0f;
    r = w->k130;
    for (j = 0; j <= 8; j++) {
        y = y0 + dy * (f32)j / 8.0f;
        for (k = 0; k <= 8; k++) {
            a = (k * 0x10000) / 8;
            s->grid[j][k].x = r * fn_800A99F4(a);
            s->grid[j][k].y = y;
            s->grid[j][k].z = r * fn_800A99F4(a + 0x4000);
        }
    }
}
