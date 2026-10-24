/*
 * The 13 x 13 point sphere of z299 and z257 (fn_50_2E64): rings at 13 polar angles (half a turn in 12 steps), 13 points
 * a ring (a full turn in 12 steps), radius and height scaled by a progress sine (every other frame by a third factor), each
 * point shifted by the work area's centre. Also fills the two colour scales of the sphere's draw (alpha times the fade).
 */
typedef struct FxSphere13Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0x3C - 0x20];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x60 - 0x40];
    /* 0x060 */ s32 fade;
    /* 0x064 */ u8 pad64[0x104 - 0x64];
    /* 0x104 */ s32 prog;
    /* 0x108 */ u8 pad108[0x110 - 0x108];
    /* 0x110 */ f32 kr;
    /* 0x114 */ f32 kh;
    /* 0x118 */ u8 pad118[0x120 - 0x118];
    /* 0x120 */ f32 kf;
    /* 0x124 */ u8 pad124[0x12A - 0x124];
    /* 0x12A */ u8 ca;
    /* 0x12B */ u8 cb;
} FxSphere13Work;

typedef struct FxSphere13Scratch {
    /* 0x000 */ u8 pad0[0xBC0];
    /* 0xBC0 */ Vec pts[13][13];
    /* 0x13AC */ u8 pad13AC[0x13E0 - 0x13AC];
    /* 0x13E0 */ u8 c0;
    /* 0x13E1 */ u8 c1;
} FxSphere13Scratch;

static void fx_sphere13_place(void* unused, FxSphere13Work* w, FxSphere13Scratch* s)
{
    s32 i;
    s32 j;
    s32 p;
    s32 a2;
    s32 a1;
    f32 fa;
    f32 fb;
    f32 r;
    f32 h;
    f32 t;

    p = w->prog;
    if (p < 0) {
        p = 0;
    } else if (p > 0x4000) {
        p = 0x4000;
    }
    if (w->frame % 2 != 0) {
        t = w->kr * fn_800A99F4(p);
        fa = w->kf * t;
        fb = w->kf * (w->kh * fn_800A99F4(p));
    } else {
        fa = w->kr * fn_800A99F4(p);
        fb = w->kh * fn_800A99F4(p);
    }
    for (i = 0; i <= 12; i++) {
        a1 = (i * 0x8000) / 12;
        h = fb * fn_800A99F4(a1 + 0x4000);
        r = fa * fn_800A99F4(a1);
        for (j = 0; j <= 12; j++) {
            a2 = (j * 0x10000) / 12;
            s->pts[i][j].x = r * fn_800A99F4(a2);
            s->pts[i][j].y = h;
            s->pts[i][j].z = r * fn_800A99F4(a2 + 0x4000);
            PSVECAdd(&w->center, &s->pts[i][j], &s->pts[i][j]);
        }
    }
    s->c0 = (w->ca * w->fade) / 16384;
    s->c1 = (w->cb * w->fade) / 16384;
}
