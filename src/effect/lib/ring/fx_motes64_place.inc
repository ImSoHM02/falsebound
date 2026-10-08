/*
 * Places the 64 motes of the b012 family's spray: like fx_motes128_place, but the flight is a start point
 * moved to the end point plus a wobble offset (a ring of radius kA * f(progress) on two fixed angle steps), the
 * radius profile depends on the mode (0: 1 - cos, 1: sin, otherwise linear for the size term), and the glow size
 * is kC + kB * profile plus a wobble of 0.5 * kC. A mote at progress 0 restarts at the host points.
 */
typedef struct FxMotes64Host {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
    /* 0x44 */ Vec p2;
} FxMotes64Host;

typedef struct FxMotes64Work {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ s32 mode;
    /* 0x050 */ u8 pad50[4];
    /* 0x054 */ Vec start[64];
    /* 0x354 */ Vec end[64];
    /* 0x654 */ s32 prog[64];
    /* 0x754 */ u8 pad754[4];
    /* 0x758 */ f32 kA;
    /* 0x75C */ f32 kB;
    /* 0x760 */ f32 kC;
    /* 0x764 */ u8 pad764[0x773 - 0x764];
    /* 0x773 */ u8 amax1;
    /* 0x774 */ u8 pad774[3];
    /* 0x777 */ u8 amax2;
} FxMotes64Work;

typedef struct FxMotes64Scratch {
    /* 0x000 */ Vec pts[64];
    /* 0x300 */ f32 size[64];
    /* 0x400 */ u8 alpha1[64];
    /* 0x440 */ u8 alpha2[64];
} FxMotes64Scratch;

static void fx_motes64_place(FxMotes64Host* host, FxMotes64Work* w, FxMotes64Scratch* s)
{
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 c4 = 0x4000;
    s32 c5 = 0;
    s32 i;
    s32 q;
    f32 half;
    f32 rb;
    f32 ra;
    f32 rad;
    f32 wob;
    Vec off;
    Vec d;

    for (i = 0; i < 64; i++) {
        half = 0.5f * w->kC;
        q = w->prog[i];
        if (w->mode == 0) {
            rb = w->kB * (1.0f - fn_800A99F4(q + 0x4000));
            ra = w->kA * (1.0f - fn_800A99F4(q + 0x4000));
            rad = fn_800A99F4(c1) * ra;
        } else if (w->mode == 1) {
            rb = w->kB * fn_800A99F4(q);
            ra = w->kA * fn_800A99F4(q);
            rad = fn_800A99F4(c1) * ra;
        } else {
            rb = (w->kB * (f32)q) / 16384.0f;
            ra = w->kA * fn_800A99F4(q);
            rad = fn_800A99F4(c1) * ra;
        }
        off.x = rad * fn_800A99F4(c3);
        wob = rad * fn_800A99F4(c4);
        off.z = 0.0f;
        off.y = wob;
        if (q <= 0) {
            w->start[i] = host->src;
            w->end[i] = host->p2;
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &d);
        s->pts[i].x = (d.x * (f32)q) / 12288.0f;
        s->pts[i].y = (d.y * (f32)q) / 12288.0f;
        s->pts[i].z = (d.z * (f32)q) / 12288.0f;
        wob = half * fn_800A99F4(c5);
        s->size[i] = (w->kC + rb) + (f32)__fabs(wob);
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (q < 0x3000) {
            s->alpha1[i] = w->amax1;
        } else {
            s->alpha1[i] = (w->amax1 * (0x4000 - q)) / 4096;
        }
        if (q < 0x2000) {
            s->alpha2[i] = w->amax2;
        } else if (q < 0x3000) {
            s->alpha2[i] = (w->amax2 * (q - 0x2000)) / 4096;
        } else {
            s->alpha2[i] = (w->amax2 * (0x4000 - q)) / 4096;
        }
        c1 += 0x3358;
        c3 += 0x865;
        c4 += 0x865;
        c5 += 0x7500;
    }
}
