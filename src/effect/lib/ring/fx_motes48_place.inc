/*
 * Places the 48 motes of the b004 family's rising swarm: mote i has the progress prog[i] (clamped to
 * 0..0x4000; a mote at either end is reset to the host position), a spiral point around the start (its own
 * wobble angles advance by fixed steps per mote), a glow size k11F4 + progress * (k + wobble) / 16384 and two
 * alphas that fade over the second half of the progress.
 */
typedef struct FxMotes48Host {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec pos;
} FxMotes48Host;

typedef struct FxMotes48Work {
    /* 0x0000 */ u8 pad0[0xE80];
    /* 0x0E80 */ Vec start[48];
    /* 0x10C0 */ s32 prog[48];
    /* 0x1180 */ u8 pad1180[4];
    /* 0x1184 */ s16 kind[48];
    /* 0x11E4 */ u8 pad11e4[0x11EC - 0x11E4];
    /* 0x11EC */ f32 k11EC;
    /* 0x11F0 */ f32 k11F0;
    /* 0x11F4 */ f32 k11F4;
    /* 0x11F8 */ u8 pad11f8[3];
    /* 0x11FB */ u8 amax1;
    /* 0x11FC */ u8 pad11fc[0x1203 - 0x11FC];
    /* 0x1203 */ u8 amax2;
} FxMotes48Work;

typedef struct FxMotes48Scratch {
    /* 0x0000 */ u8 pad0[0x900];
    /* 0x0900 */ Vec pts[48];
    /* 0x0B40 */ f32 size[48];
    /* 0x0C00 */ u8 alpha1[48];
    /* 0x0C30 */ u8 alpha2[48];
    /* 0x0C60 */ f32 k;
} FxMotes48Scratch;

static void fx_motes48_place(FxMotes48Host* host, FxMotes48Work* w, FxMotes48Scratch* s)
{
    f32 ksize = w->k11F4;
    s32 i;
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 remain;
    f32 rad;
    f32 wob;
    f32 amp;
    f32 g;
    f32 h;

    for (i = 0; i < 48; i++) {
        progress = w->prog[i];
        if (progress <= 0) {
            progress = 0;
            w->start[i] = host->pos;
        } else if (progress > 0x4000) {
            progress = 0x4000;
            w->start[i] = host->pos;
        }
        if (w->kind[i] == 0) {
            s->pts[i].x = 0.0f;
            s->pts[i].y = s->k * math_sin(progress);
            s->pts[i].z = 0.0f;
            g = w->k11EC;
            rad = g;
            wob = 0.2f * g;
        } else {
            amp = w->k11F0 * math_sin(progress);
            rad = amp * math_sin(tilt_seed + 0x4000);
            amp = amp * math_sin(tilt_seed);
            s->pts[i].x = amp * math_sin(turn_seed);
            s->pts[i].y = rad;
            s->pts[i].z = amp * math_sin(turn_seed + 0x4000);
            h = w->k11F0;
            rad = h;
            wob = 0.2f * h;
        }
        s->size[i] = ksize + ((f32)progress * (rad + (f32)fx_fabs(wob * math_sin(i * 0x3268)))) / 16384.0f;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x2000) {
            s->alpha1[i] = w->amax1;
            s->alpha2[i] = w->amax2;
        } else {
            remain = 0x4000 - progress;
            s->alpha1[i] = (w->amax1 * remain) / 8192;
            s->alpha2[i] = (w->amax2 * remain) / 8192;
        }
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
