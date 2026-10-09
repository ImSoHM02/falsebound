/*
 * Places the 128 motes of the b031 family's spray: mote i flies from a start point to an end point (both are
 * the host's two points plus a random-looking offset on a sphere, chosen when the mote is (re)started: its
 * `live` flag is 0) at the fraction progress / 0x4000. The glow size is a base plus the progress times a
 * wobbling rate, the alpha fades out over the last quarter of the progress. The angle seeds advance by fixed
 * steps per mote, like fx_motes128_place.
 */
typedef struct FxMotes128fWork {
    /* 0x0000 */ u8 pad0[0x20];
    /* 0x0020 */ Vec src;
    /* 0x002C */ Vec dst;
    /* 0x0038 */ u8 pad38[0x44 - 0x38];
    /* 0x0044 */ Vec start[128];
    /* 0x0644 */ Vec end[128];
    /* 0x0C44 */ s32 prog[128];
    /* 0x0E44 */ s16 live[128];
    /* 0x0F44 */ u8 padF44[4];
    /* 0x0F48 */ f32 r0;
    /* 0x0F4C */ f32 r1;
    /* 0x0F50 */ f32 r2;
    /* 0x0F54 */ f32 s0;
    /* 0x0F58 */ f32 s1;
    /* 0x0F5C */ f32 s2;
    /* 0x0F60 */ u8 padF60[0xF73 - 0xF60];
    /* 0x0F73 */ u8 amax;
} FxMotes128fWork;

typedef struct FxMotes128fScratch {
    /* 0x000 */ Vec pts[128];
    /* 0x600 */ f32 size[128];
    /* 0x800 */ u8 alpha[128];
} FxMotes128fScratch;

static void fx_motes128f_place(void* unused, FxMotes128fWork* w, FxMotes128fScratch* s)
{
    f32 k_pts;
    f32 k_size;
    Vec d;
    Vec off;
    f32 ra;
    f64 fa;
    f32 a;
    f32 b;
    f32 rb;
    s32 i;
    s32 p;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;

    k_pts = 14336.0f;
    k_size = 16384.0f;
    for (i = 0; i < 128; i++) {
        p = w->prog[i];
        if (p <= 0) {
            p = 0;
            w->live[i] = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        if (w->live[i] == 0) {
            p = 0;
            w->start[i] = w->src;
            w->end[i] = w->dst;
            fa = __fabs(w->r2 * fn_800A99F4(-c1));
            ra = w->r0;
            a = ra * fn_800A99F4(c3 + 0x4000);
            b = ra * fn_800A99F4(c3);
            off.x = b * fn_800A99F4(c2);
            off.y = a;
            off.z = b * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&off, &w->start[i], &w->start[i]);
            rb = w->r0 + (w->r1 + (f32)fa);
            a = rb * fn_800A99F4(c3 + 0x4000);
            b = rb * fn_800A99F4(c3);
            off.x = b * fn_800A99F4(c2);
            off.y = a;
            off.z = b * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&off, &w->end[i], &w->end[i]);
            w->live[i] = 1;
        }
        PSVECSubtract(&w->end[i], &w->start[i], &d);
        s->pts[i].x = (d.x * (f32)p) / k_pts;
        s->pts[i].y = (d.y * (f32)p) / k_pts;
        s->pts[i].z = (d.z * (f32)p) / k_pts;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        fa = __fabs(w->s2 * fn_800A99F4(c1));
        s->size[i] = w->s0 + (((f32)p * (w->s1 + (f32)fa)) / k_size);
        if (p < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - p)) / 4096;
        }
        c3 += 0x2358;
        c2 += 0x5358;
        c1 += 0x5853;
    }
}
