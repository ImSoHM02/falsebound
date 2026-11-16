/* Same code as fx_surge_sparks_place, with other field offsets and constants. */
/*
 * Places the 128 sparks of the surge effects: spark i at progress progress (clamped to 0..0x4000; at 0 it waits at the
 * source) circles its start point on a radius that swells with sin(progress) (rad1, or rad2 for the second kind, which
 * also rises by rise2 * progress / 16384), on three running angles; its glow size is size0 + sin(progress) * (size +
 * wob * sin(angle)) and its alpha fades over the second half of the flight.
 */
typedef struct FxSurgeSparksPlaceR1Work {
    /* 0x000 */ u8 pad0[0xCC];
    /* 0x0CC */ Vec src;
    /* 0x0D8 */ u8 padD8[0x48];
    /* 0x120 */ Vec start[128];
    /* 0x720 */ s32 prog[128];
    /* 0x920 */ s16 kind[128];
    /* 0xA20 */ u8 padA20[0x10];
    /* 0xA30 */ f32 rad1;
    /* 0xA34 */ f32 wob1;
    /* 0xA38 */ f32 size0;
    /* 0xA3C */ f32 size1;
    /* 0xA40 */ u8 padA40[0x3];
    /* 0xA43 */ u8 amax1;
    /* 0xA44 */ u8 padA44[0xC];
    /* 0xA50 */ f32 rise2;
    /* 0xA54 */ f32 rad2;
    /* 0xA58 */ f32 wob2;
    /* 0xA5C */ f32 size2;
    /* 0xA60 */ u8 padA60[0x3];
    /* 0xA63 */ u8 amax2;
} FxSurgeSparksPlaceR1Work;

static void fx_surge_sparks_place_r1(FxWaveCtl* ctl, FxSurgeSparksPlaceR1Work* w, FxSurgeScratch* s)
{
    s32 i;
    s32 progress;
    s32 tilt;
    s32 turn;
    s32 wob_angle;
    f32 radius;
    f32 y;
    f32 flat;

    tilt = 0x5863;
    turn = 0x2356;
    wob_angle = 0x5423;
    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->start[i] = w->src;
        }
        if (w->kind[i] != 0) {
            radius = w->rad2 * math_sin(progress);
            y = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            s->size[i] = w->size0 + math_sin(progress) * (w->size2 + w->wob2 * math_sin(wob_angle));
            s->pts[i].x = flat * math_sin(turn);
            s->pts[i].y = y + (w->rise2 * (f32)progress) / 16384.0f;
            s->pts[i].z = flat * math_sin(turn + 0x4000);
            if (progress < 0x2000) {
                s->alpha[i] = w->amax2;
            } else {
                s->alpha[i] = (w->amax2 * (0x4000 - progress)) / 8192;
            }
        } else {
            radius = w->rad1 * math_sin(progress);
            y = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            s->size[i] = w->size0 + math_sin(progress) * (w->size1 + w->wob1 * math_sin(wob_angle));
            s->pts[i].x = flat * math_sin(turn);
            s->pts[i].y = y;
            s->pts[i].z = flat * math_sin(turn + 0x4000);
            if (progress < 0x2000) {
                s->alpha[i] = w->amax1;
            } else {
                s->alpha[i] = (w->amax1 * (0x4000 - progress)) / 8192;
            }
        }
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
