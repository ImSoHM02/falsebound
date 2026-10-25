/*
 * Places 16 cylinders of 9 x 2 points (a ring of 9 columns, each with a bottom and a top point): cylinder i has the
 * time left r = 0x4000 - progress[i]; the bottom ring has the radius k278 * r / 16384, the top ring r * (k278 + 0.3 *
 * k278) / 16384, the height of the point is its row times k27C, the column angle is the column in 8ths of 0x4000
 * plus a seed that advances per cylinder. The alpha rises over the first 0x1000 of the time left and fades over the
 * last 0x1000.
 */
typedef struct FxCyls16Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ Vec pos;
    /* 0x050 */ u8 pad50[0x60 - 0x50];
    /* 0x060 */ s32 k60;
    /* 0x064 */ u8 pad64[0x98 - 0x64];
    /* 0x098 */ s32 k98;
    /* 0x09C */ u8 pad9c[0x22C - 0x9C];
    /* 0x22C */ s32 prog[16];
    /* 0x26C */ u8 pad26c[8];
    /* 0x274 */ s32 k274;
    /* 0x278 */ f32 k278;
    /* 0x27C */ f32 k27C;
    /* 0x280 */ u8 pad280[3];
    /* 0x283 */ u8 amax;
} FxCyls16Work;

typedef struct FxCyls16Scratch {
    /* 0x0000 */ u8 pad0[0x5B64];
    /* 0x5B64 */ Vec pts[16][9][2];
    /* 0x68E4 */ u8 alpha[16];
} FxCyls16Scratch;

static void fx_cyls16_place(void* unused, FxCyls16Work* w, FxCyls16Scratch* s)
{
    f32 ka;
    s32 r;
    s32 i;
    s32 m;
    s32 j;
    s32 t;
    s32 q;
    s32 c = 0x8533;
    s32 base = w->k274 * w->k60;
    f32 kb;
    f32 top = 0.3f * w->k278;
    s32 al = (w->amax * w->k98) / 16384;

    for (i = 0; i < 16; i++) {
        q = w->prog[i];
        if (q < 0) {
            q = 0;
        } else if (q > 0x4000) {
            q = 0x4000;
        }
        r = 0x4000 - q;
        ka = (w->k278 * (f32)r) / 16384.0f;
        kb = ((f32)r * (w->k278 + top)) / 16384.0f;
        for (j = 0; j <= 8; j++) {
            t = c + ((j * 0x4000) / 8) + base;
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    s->pts[i][j][m].x = ka * fn_800A99F4(t);
                    s->pts[i][j][m].y = (f32)m * w->k27C;
                    s->pts[i][j][m].z = ka * fn_800A99F4(t + 0x4000);
                } else {
                    s->pts[i][j][m].x = kb * fn_800A99F4(t);
                    s->pts[i][j][m].y = (f32)m * w->k27C;
                    s->pts[i][j][m].z = kb * fn_800A99F4(t + 0x4000);
                }
                PSVECAdd(&w->pos, &s->pts[i][j][m], &s->pts[i][j][m]);
            }
        }
        if (r < 0x1000) {
            s->alpha[i] = (al * r) / 4096;
        } else if (r < 0x3000) {
            s->alpha[i] = al;
        } else {
            s->alpha[i] = (al * (0x4000 - r)) / 4096;
        }
        c += 0x6533;
    }
}
