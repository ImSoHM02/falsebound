/*
 * Places the 9 x 9 points of a cylinder lattice: row r is at the height ka + kb * r / 8 where ka and kb scale the
 * scratch's size (+0x18) by the progress and by the time left (both clamped to 0..0x4000, / 16384); the points of a
 * row are on a circle of radius kE4 at the point index in eighths of a turn.
 */
typedef struct FxLattice9Work {
    /* 0x000 */ u8 pad0[0x9C];
    /* 0x09C */ s32 life;
    /* 0x0A0 */ u8 padA0[4];
    /* 0x0A4 */ s32 prog;
    /* 0x0A8 */ u8 padA8[0xE4 - 0xA8];
    /* 0x0E4 */ f32 kE4;
} FxLattice9Work;

typedef struct FxLattice9Scratch {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ f32 size;
    /* 0x001C */ u8 pad1c[0xF6C - 0x1C];
    /* 0x0F6C */ Vec pts[9][9];
} FxLattice9Scratch;

static void fx_lattice9_place(void* unused, FxLattice9Work* w, FxLattice9Scratch* s)
{
    s32 q;
    s32 r;
    s32 row;
    s32 k;
    s32 t;
    f32 rad;
    f32 y;
    f32 kb;
    f32 ka;

    q = w->prog;
    if (q < 0) {
        q = 0;
    } else if (q > 0x4000) {
        q = 0x4000;
    }
    r = w->life - w->prog;
    ka = (s->size * (f32)q) / 16384.0f;
    if (r < 0) {
        r = 0;
    } else if (r > 0x4000) {
        r = 0x4000;
    }
    rad = w->kE4;
    kb = (s->size * (f32)r) / 16384.0f;
    for (row = 0; row <= 8; row++) {
        y = ka + (kb * (f32)row) / 8.0f;
        for (k = 0; k <= 8; k++) {
            t = (k * 0x10000) / 8;
            s->pts[row][k].x = rad * fn_800A99F4(t);
            s->pts[row][k].y = y;
            s->pts[row][k].z = rad * fn_800A99F4(t + 0x4000);
        }
    }
}
