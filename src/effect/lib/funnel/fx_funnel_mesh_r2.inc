/* Retargeted from fx_funnel_mesh (same code at other offsets and constants). */
/*
 * The 9 x 9 grid of the funnel mesh: row m lies at the height y0 + m * dy / 8
 * where y0 = origin.z * t84 / 16384 (t84 clamped to 0..0x4000) and dy = origin.z *
 * (t7c - t84) / 16384 (clamped the same way); the points of a row are
 * on a circle of radius rc4, 8 steps of 45 degrees (the last repeats the first).
 */
typedef struct FxFnWork_fxfunnelmeshr2 {
    /* 0x000 */ u8 pad0[0x114];
    /* 0x114 */ s32 t7c;
    /* 0x118 */ u8 pad118[0x4];
    /* 0x11C */ s32 t84;
    /* 0x120 */ u8 pad120[0x3C];
    /* 0x15C */ f32 rc4;
} FxFnWork_fxfunnelmeshr2;

typedef struct FxFnScratch_fxfunnelmeshr2 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec origin;
    /* 0x010 */ u8 pad10[0x248];
    /* 0x258 */ Vec grid[9][9];
} FxFnScratch_fxfunnelmeshr2;

static void fx_funnel_mesh_r2(void* unused, FxFnWork_fxfunnelmeshr2* w, FxFnScratch_fxfunnelmeshr2* s)
{
    s32 t;
    s32 u;
    s32 row;
    s32 k;
    s32 a;
    f32 r;
    f32 y;
    f32 dy;
    f32 y0;

    t = w->t84;
    if (t < 0) {
        t = 0;
    } else if (t > 0x4000) {
        t = 0x4000;
    }
    y0 = s->origin.z * (f32)t / 16384.0f;
    u = w->t7c - w->t84;
    if (u < 0) {
        u = 0;
    } else if (u > 0x4000) {
        u = 0x4000;
    }
    dy = s->origin.z * (f32)u / 16384.0f;
    r = w->rc4;
    for (row = 0; row <= 8; row++) {
        y = y0 + dy * (f32)row * 0.125f;
        for (k = 0; k <= 8; k++) {
            a = (k << 16) / 8;
            s->grid[row][k].x = r * fn_800A99F4(a);
            s->grid[row][k].y = y;
            s->grid[row][k].z = r * fn_800A99F4(a + 0x4000);
        }
    }
}
