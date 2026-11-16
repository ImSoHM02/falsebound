/*
 * Places the 9 x 9 points of a cylinder lattice: row r is at the height bottom + height * r / 8 where bottom and height
 * scale the scratch's size (+0x18) by the progress and by the time left (both clamped to 0..0x4000, / 16384); the
 * points of a row are on a circle of radius `radius` at the point index in eighths of a turn.
 */
typedef struct FxLattice9Work {
    /* 0x000 */ u8 pad0[0x9C];
    /* 0x09C */ s32 life;
    /* 0x0A0 */ u8 padA0[4];
    /* 0x0A4 */ s32 prog;
    /* 0x0A8 */ u8 padA8[0xE4 - 0xA8];
    /* 0x0E4 */ f32 radius;
} FxLattice9Work;

typedef struct FxLattice9Scratch {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ f32 size;
    /* 0x001C */ u8 pad1c[0xF6C - 0x1C];
    /* 0x0F6C */ Vec pts[9][9];
} FxLattice9Scratch;

static void fx_lattice9_place(void* unused, FxLattice9Work* w, FxLattice9Scratch* s)
{
    s32 progress;
    s32 remain;
    s32 row;
    s32 k;
    s32 angle;
    f32 radius;
    f32 y;
    f32 height;
    f32 bottom;

    progress = w->prog;
    if (progress < 0) {
        progress = 0;
    } else if (progress > 0x4000) {
        progress = 0x4000;
    }
    remain = w->life - w->prog;
    bottom = (s->size * (f32)progress) / 16384.0f;
    if (remain < 0) {
        remain = 0;
    } else if (remain > 0x4000) {
        remain = 0x4000;
    }
    radius = w->radius;
    height = (s->size * (f32)remain) / 16384.0f;
    for (row = 0; row <= 8; row++) {
        y = bottom + (height * (f32)row) / 8.0f;
        for (k = 0; k <= 8; k++) {
            angle = (k * 0x10000) / 8;
            s->pts[row][k].x = radius * math_sin(angle);
            s->pts[row][k].y = y;
            s->pts[row][k].z = radius * math_sin(angle + 0x4000);
        }
    }
}
