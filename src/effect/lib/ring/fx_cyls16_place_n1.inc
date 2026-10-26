/* Retargeted from fx_cyls16_place (same code at other offsets and constants; z269: 10 cylinders, columns over 0x8000). */
/*
 * Places 16 cylinders of 9 x 2 points (a ring of 9 columns, each with a bottom and a top point): cylinder i has the
 * time left r = 0x4000 - progress[i]; the bottom ring has the radius k278 * r / 16384, the top ring r * (k278 + 0.3 *
 * k278) / 16384, the height of the point is its row times k27C, the column angle is the column in 8ths of 0x8000 (z269; 0x4000 elsewhere)
 * plus a seed that advances per cylinder. The alpha rises over the first 0x1000 of the time left and fades over the
 * last 0x1000.
 */
typedef struct FxCyls16Work_fxcyls16placen1 {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ Vec pos;
    /* 0x030 */ u8 pad30[0x1C];
    /* 0x04C */ s32 k60;
    /* 0x050 */ u8 pad50[0x20];
    /* 0x070 */ s32 k98;
    /* 0x074 */ u8 pad74[0x398];
    /* 0x40C */ s32 prog[10];
    /* 0x434 */ u8 pad434[0x8];
    /* 0x43C */ s32 k274;
    /* 0x440 */ f32 k278;
    /* 0x444 */ f32 k27C;
    /* 0x448 */ u8 pad448[0x3];
    /* 0x44B */ u8 amax;
} FxCyls16Work_fxcyls16placen1;

typedef struct FxCyls16Scratch_fxcyls16placen1 {
    /* 0x000 */ u8 pad0[0x4F58];
    /* 0x4F58 */ Vec pts[10][9][2];
    /* 0x57C8 */ u8 alpha[10];
} FxCyls16Scratch_fxcyls16placen1;

static void fx_cyls16_place_n1(void* unused, FxCyls16Work_fxcyls16placen1* w, FxCyls16Scratch_fxcyls16placen1* s)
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

    for (i = 0; i < 10; i++) {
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
            t = c + ((j * 0x8000) / 8) + base;
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    s->pts[i][j][m].x = ka * math_sin(t);
                    s->pts[i][j][m].y = (f32)m * w->k27C;
                    s->pts[i][j][m].z = ka * math_sin(t + 0x4000);
                } else {
                    s->pts[i][j][m].x = kb * math_sin(t);
                    s->pts[i][j][m].y = (f32)m * w->k27C;
                    s->pts[i][j][m].z = kb * math_sin(t + 0x4000);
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
