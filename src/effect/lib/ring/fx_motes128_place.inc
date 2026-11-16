/*
 * Places the 128 motes of the b004 family's spray: mote i has the progress prog[i] (a mote at 0 restarts at the
 * host source and destination), flies from its start towards its end (the segment scaled by progress / 12288,
 * lifted by a sine of twice the progress), with a wobble around that line (radius `wobble_radius` + `wobble_grow` *
 * progress / 16384 on two fixed angle steps), a glow size `size_base` + progress * (`size_swing` + wobble) / 16384 and
 * two alphas.
 */
typedef struct FxMotes128Host {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
    /* 0x44 */ u8 pad44[0x74 - 0x44];
    /* 0x74 */ Vec dst;
} FxMotes128Host;

typedef struct FxMotes128Work {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ f32 lift;
    /* 0x04C */ u8 pad4c[4];
    /* 0x050 */ Vec start[128];
    /* 0x650 */ Vec end[128];
    /* 0xC50 */ s32 prog[128];
    /* 0xE50 */ u8 pade50[8];
    /* 0xE58 */ f32 wobble_grow;
    /* 0xE5C */ f32 wobble_radius;
    /* 0xE60 */ f32 size_swing;
    /* 0xE64 */ f32 size_base;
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
    f32 size_base = w->size_base;
    f32 size_swing = w->size_swing;
    f32 half = 0.5f * size_base;
    f32 wobble_radius = w->wobble_radius;
    f32 wobble_grow = w->wobble_grow;
    s32 i;
    s32 progress;
    f32 radius;
    f32 sag;
    f32 offset_y;
    Vec path;
    Vec offset;

    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->start[i] = host->src;
            w->end[i] = host->dst;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        radius = wobble_radius + (wobble_grow * (f32)progress) / 16384.0f;
        sag = w->lift * math_sin(progress * 2);
        offset.x = radius * math_sin(i * 0x2387);
        offset_y = radius * math_sin(i * 0x6893 + 0x4000);
        offset.z = 0.0f;
        offset.y = offset_y;
        PSVECSubtract(&w->end[i], &w->start[i], &path);
        s->pts[i].x = (path.x * (f32)progress) / 12288.0f;
        s->pts[i].y = (path.y * (f32)progress) / 12288.0f - sag;
        s->pts[i].z = (path.z * (f32)progress) / 12288.0f;
        s->size[i] = size_base + ((f32)progress * (size_swing + (f32)fx_fabs(half * math_sin(i * 0x3268)))) / 16384.0f;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        PSVECAdd(&offset, &s->pts[i], &s->pts[i]);
        if (progress < 0x3000) {
            s->alpha1[i] = w->amax1;
        } else {
            s->alpha1[i] = (w->amax1 * (0x4000 - progress)) / 4096;
        }
        if (progress < 0x2000) {
            s->alpha2[i] = w->amax2;
        } else if (progress < 0x3000) {
            s->alpha2[i] = (w->amax2 * (progress - 0x2000)) / 4096;
        } else {
            s->alpha2[i] = (w->amax2 * (0x4000 - progress)) / 4096;
        }
    }
}
