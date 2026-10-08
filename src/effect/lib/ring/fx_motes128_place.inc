/*
 * Places the 128 motes of the b004 family's spray: mote i has the progress prog[i] (a mote at 0 restarts at the
 * host source and destination), flies from its start towards its end (the segment scaled by progress / 12288,
 * lifted by a sine of twice the progress), with a wobble around that line (radius kE5C + kE58 * progress /
 * 16384 on two fixed angle steps), a glow size kE64 + progress * (kE60 + wobble) / 16384 and two alphas.
 */
typedef struct FxMotes128Host {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
    /* 0x44 */ u8 pad44[0x74 - 0x44];
    /* 0x74 */ Vec dst;
} FxMotes128Host;

typedef struct FxMotes128Work {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ f32 k48;
    /* 0x04C */ u8 pad4c[4];
    /* 0x050 */ Vec start[128];
    /* 0x650 */ Vec end[128];
    /* 0xC50 */ s32 prog[128];
    /* 0xE50 */ u8 pade50[8];
    /* 0xE58 */ f32 kE58;
    /* 0xE5C */ f32 kE5C;
    /* 0xE60 */ f32 kE60;
    /* 0xE64 */ f32 kE64;
    /* 0xE68 */ u8 pade68[0xE77 - 0xE68];
    /* 0xE77 */ u8 amax1;
    /* 0xE78 */ u8 pade78[3];
    /* 0xE7B */ u8 amax2;
} FxMotes128Work;

typedef struct FxMotes128Scratch {
    /* 0x000 */ Vec pts[128];
    /* 0x600 */ f32 size[128];
    /* 0x800 */ u8 alpha1[128];
    /* 0x880 */ u8 alpha2[128];
} FxMotes128Scratch;

static void fx_motes128_place(FxMotes128Host* host, FxMotes128Work* w, FxMotes128Scratch* s)
{
    f32 kE64 = w->kE64;
    f32 kE60 = w->kE60;
    f32 half = 0.5f * kE64;
    f32 kE5C = w->kE5C;
    f32 kE58 = w->kE58;
    s32 c3 = 0;
    s32 c4 = 0x4000;
    s32 c1 = c3;
    s32 i;
    s32 q;
    f32 r;
    f32 h;
    f32 oy;
    Vec d;
    Vec off;

    for (i = 0; i < 128; i++) {
        q = w->prog[i];
        if (q <= 0) {
            q = 0;
            w->start[i] = host->src;
            w->end[i] = host->dst;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = kE5C + (kE58 * (f32)q) / 16384.0f;
        h = w->k48 * fn_800A99F4(q * 2);
        off.x = r * fn_800A99F4(c3);
        oy = r * fn_800A99F4(c4);
        off.z = 0.0f;
        off.y = oy;
        PSVECSubtract(&w->end[i], &w->start[i], &d);
        s->pts[i].x = (d.x * (f32)q) / 12288.0f;
        s->pts[i].y = (d.y * (f32)q) / 12288.0f - h;
        s->pts[i].z = (d.z * (f32)q) / 12288.0f;
        s->size[i] = kE64 + ((f32)q * (kE60 + (f32)__fabs(half * fn_800A99F4(c1)))) / 16384.0f;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        PSVECAdd(&off, &s->pts[i], &s->pts[i]);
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
        c3 += 0x2387;
        c4 += 0x6893;
        c1 += 0x3268;
    }
}
