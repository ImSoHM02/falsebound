/*
 * Places the 192 spark pairs of the b091 family: spark i has the progress prog[i] (clamped to 0..0x4000); its
 * two points are on a sphere around the work-area position (radius k7CC * sin(progress), two angle seeds that
 * advance by fixed steps per spark, the second point 0x1000 of progress behind the first), the glow size is 1
 * and the alpha is full until the progress reaches 0x2000, then fades over the rest.
 */
typedef struct FxPairs192Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec pos;
    /* 0x020 */ u8 pad20[0x1C8 - 0x20];
    /* 0x1C8 */ s32 prog[192];
    /* 0x4C8 */ u8 pad4c8[0x7CC - 0x4C8];
    /* 0x7CC */ f32 k7CC;
    /* 0x7D0 */ u8 pad7d0[0x7DA - 0x7D0];
    /* 0x7DA */ u8 amax;
} FxPairs192Work;

typedef struct FxPairs192Scratch {
    /* 0x0000 */ u8 pad0[0x298C];
    /* 0x298C */ Vec pts[192][2];
    /* 0x3B8C */ f32 size[192];
    /* 0x3E8C */ u8 alpha[192];
} FxPairs192Scratch;

static void fx_pairs192_place(void* unused, FxPairs192Work* w, FxPairs192Scratch* s)
{
    s32 c2 = 0x12145;
    s32 c1 = 0x2AF5E;
    s32 i;
    s32 k;
    s32 n = 7;
    s32 q;
    s32 qq;
    s32 t1;
    s32 t2;
    f32 f;
    f32 g;
    f32 h;

    for (i = 0; i < 192; i++) {
        q = w->prog[i];
        if (q < 0) {
            q = 0;
        }
        if (q > 0x4000) {
            q = 0x4000;
        }
        qq = q;
        t1 = c2 + (n % 3) * 0x2556;
        t2 = c1 + (n % 5) * 0x1235;
        for (k = 0; k < 2; k++) {
            if (qq < 0) {
                qq = 0;
            }
            if (qq > 0x4000) {
                qq = 0x4000;
            }
            f = w->k7CC * fn_800A99F4(qq);
            g = f * fn_800A99F4(t1);
            h = f * fn_800A99F4(t1 + 0x4000);
            s->pts[i][k].x = h * fn_800A99F4(t2);
            s->pts[i][k].y = g;
            s->pts[i][k].z = h * fn_800A99F4(t2 + 0x4000);
            PSVECAdd(&w->pos, &s->pts[i][k], &s->pts[i][k]);
            qq -= 0x1000;
        }
        s->size[i] = 1.0f;
        if (q < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - q)) / 16384;
        }
        c2 += 0x2953;
        c1 += 0x6232;
        n++;
    }
}
