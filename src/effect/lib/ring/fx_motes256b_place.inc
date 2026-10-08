/*
 * Places the 256 motes of the b015 family's whirl: mote i has the progress prog[i] (a negative one restarts at
 * the host source), its lap count lap[i] seeds three angles that advance by fixed steps per mote, the point is a
 * wobbling spiral (radius k1230 * sin(time left), height from two sines), the glow size is k1234 + k1238 *
 * sin(time left) + 0.2 * k1238 * sin(angle), the alpha rises over the first half of the progress and a flag says
 * that the mote is alive.
 */
typedef struct FxMotes256bHost {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
} FxMotes256bHost;

typedef struct FxMotes256bWork {
    /* 0x0000 */ u8 pad0[0x10];
    /* 0x0010 */ s32 prog[256];
    /* 0x0410 */ s16 lap[256];
    /* 0x0610 */ Vec start[256];
    /* 0x1210 */ u8 pad1210[8];
    /* 0x1218 */ s32 k1218;
    /* 0x121C */ u8 pad121c[0x122C - 0x121C];
    /* 0x122C */ s32 k122C;
    /* 0x1230 */ f32 k1230;
    /* 0x1234 */ f32 k1234;
    /* 0x1238 */ f32 k1238;
    /* 0x123C */ f32 k123C;
    /* 0x1240 */ f32 k1240;
    /* 0x1244 */ u8 pad1244[3];
    /* 0x1247 */ u8 amax;
    /* 0x1248 */ u8 alpha[256];
} FxMotes256bWork;

typedef struct FxMotes256bScratch {
    /* 0x0000 */ Vec pts[256];
    /* 0x0C00 */ f32 size[256];
    /* 0x1000 */ s32 live[256];
} FxMotes256bScratch;

static void fx_motes256b_place(FxMotes256bHost* host, FxMotes256bWork* w, FxMotes256bScratch* s)
{
    s32 c1 = 0;
    s32 c2 = 0;
    s32 i;
    s32 q;
    s32 lap;
    s32 t2;
    s32 t1;
    s32 t3;
    s32 r;
    s32 base = w->k122C * w->k1218;
    f32 k38 = w->k1238;
    f32 k30 = w->k1230;
    f32 k34 = w->k1234;
    f32 m = 0.2f * k38;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;

    for (i = 0; i < 256; i++) {
        lap = w->lap[i];
        t1 = c1 + (lap * 0x3586 + base);
        t2 = c2 + lap * 0x1503;
        if (w->prog[i] < 0) {
            w->start[i] = host->src;
        }
        q = w->prog[i];
        t3 = (q * 0x6000) / 16384 + 0x2000;
        if (q >= 0 && q < 0x4000) {
            s->live[i] = 1;
        } else {
            s->live[i] = 0;
        }
        if (q <= 0) {
            q = 0;
        } else if (q >= 0x4000) {
            q = 0x4000;
        }
        if (q <= 0x2000) {
            w->alpha[i] = (w->amax * q) / 8192;
        } else {
            w->alpha[i] = w->amax;
        }
        r = 0x4000 - q;
        a = k30 * fn_800A99F4(r);
        b = a * fn_800A99F4(t2 + 0x4000);
        c = a * fn_800A99F4(t2);
        d = w->k123C * fn_800A99F4(r + 0x4000);
        e = w->k1240 * fn_800A99F4(t3);
        a = m * fn_800A99F4(t1);
        s->size[i] = k34 + k38 * fn_800A99F4(r) + a;
        s->pts[i].x = c * fn_800A99F4(t1);
        s->pts[i].y = b + e;
        s->pts[i].z = d + c * fn_800A99F4(t1 + 0x4000);
        c2 += 0xA235;
        c1 += 0x3850;
    }
}
