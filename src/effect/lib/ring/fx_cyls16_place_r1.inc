/* Retargeted from fx_cyls16_place (same code at other offsets and constants). */
/*
 * Places 16 cylinders of 9 x 2 points (a ring of 9 columns, each with a bottom and a top point): cylinder i has the
 * time left r = 0x4000 - progress[i]; the bottom ring has the radius k278 * r / 16384, the top ring r * (k278 + 0.3 *
 * k278) / 16384, the height of the point is its row times k27C, the column angle is the column in 8ths of 0x4000
 * plus a seed that advances per cylinder. The alpha rises over the first 0x1000 of the time left and fades over the
 * last 0x1000.
 */
typedef struct FxCyls16Work_fxcyls16placer1 {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ Vec pos;
    /* 0x054 */ u8 pad54[0x10];
    /* 0x064 */ s32 k60;
    /* 0x068 */ u8 pad68[0xA0];
    /* 0x108 */ s32 k98;
    /* 0x10C */ u8 pad10C[0x164];
    /* 0x270 */ s32 prog[16];
    /* 0x2B0 */ u8 pad2B0[0x8];
    /* 0x2B8 */ s32 k274;
    /* 0x2BC */ f32 k278;
    /* 0x2C0 */ f32 k27C;
    /* 0x2C4 */ u8 pad2C4[0x3];
    /* 0x2C7 */ u8 amax;
} FxCyls16Work_fxcyls16placer1;

typedef struct FxCyls16Scratch_fxcyls16placer1 {
    /* 0x000 */ u8 pad0[0x5728];
    /* 0x5728 */ Vec pts[16][9][2];
    /* 0x64A8 */ u8 alpha[16];
} FxCyls16Scratch_fxcyls16placer1;

static void fx_cyls16_place_r1(void* unused, FxCyls16Work_fxcyls16placer1* w, FxCyls16Scratch_fxcyls16placer1* s)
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
