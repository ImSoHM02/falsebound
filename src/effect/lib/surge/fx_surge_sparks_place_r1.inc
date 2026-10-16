/* Retargeted from fx_surge_sparks_place (same code at other offsets and constants). */
/*
 * Places the 128 sparks of the surge effects: spark i at progress q (clamped to 0..0x4000; at 0 it waits at the
 * source) circles its start point on a radius that swells with sin(q) (rad1, or rad2 for the second kind, which also
 * rises by rise2 * q / 16384), on three running angles; its glow size is size0 + sin(q) * (size + wob * sin(angle)) and
 * its alpha fades over the second half of the flight.
 */
typedef struct FxSurgeWork_fxsurgesparksplacer1 {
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
} FxSurgeWork_fxsurgesparksplacer1;

static void fx_surge_sparks_place_r1(FxWaveCtl* ctl, FxSurgeWork_fxsurgesparksplacer1* w, FxSurgeScratch* s)
{
    s32 i;
    s32 q;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 h;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 128; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->start[i] = w->src;
        }
        if (w->kind[i] != 0) {
            r = w->rad2 * fn_800A99F4(q);
            y = r * fn_800A99F4(a1 + 0x4000);
            h = r * fn_800A99F4(a1);
            s->size[i] = w->size0 + fn_800A99F4(q) * (w->size2 + w->wob2 * fn_800A99F4(a3));
            s->pts[i].x = h * fn_800A99F4(a2);
            s->pts[i].y = y + (w->rise2 * (f32)q) / 16384.0f;
            s->pts[i].z = h * fn_800A99F4(a2 + 0x4000);
            if (q < 0x2000) {
                s->alpha[i] = w->amax2;
            } else {
                s->alpha[i] = (w->amax2 * (0x4000 - q)) / 8192;
            }
        } else {
            r = w->rad1 * fn_800A99F4(q);
            y = r * fn_800A99F4(a1 + 0x4000);
            h = r * fn_800A99F4(a1);
            s->size[i] = w->size0 + fn_800A99F4(q) * (w->size1 + w->wob1 * fn_800A99F4(a3));
            s->pts[i].x = h * fn_800A99F4(a2);
            s->pts[i].y = y;
            s->pts[i].z = h * fn_800A99F4(a2 + 0x4000);
            if (q < 0x2000) {
                s->alpha[i] = w->amax1;
            } else {
                s->alpha[i] = (w->amax1 * (0x4000 - q)) / 8192;
            }
        }
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        a3 += 0x5853;
        a1 += 0x2358;
        a2 += 0x5358;
    }
}
