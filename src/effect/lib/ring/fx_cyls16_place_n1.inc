/* Same code as fx_cyls16_place, with other field offsets and constants (10 cylinders, columns over 0x8000). */
/*
 * Places 16 cylinders of 9 x 2 points (a ring of 9 columns, each with a bottom and a top point): cylinder i has the
 * time left remain = 0x4000 - progress[i]; the bottom ring has the radius `radius` * remain / 16384, the top ring
 * remain * (`radius` + 0.3 * `radius`) / 16384, the height of the point is its row times `height`, the column angle is
 * the column in 8ths of 0x8000 (z269; 0x4000 elsewhere) plus a seed that advances per cylinder. The alpha rises over
 * the first 0x1000 of the time left and fades over the last 0x1000.
 */
typedef struct FxCyls16PlaceN1Work {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ Vec pos;
    /* 0x030 */ u8 pad30[0x1C];
    /* 0x04C */ s32 k60;
    /* 0x050 */ u8 pad50[0x20];
    /* 0x070 */ s32 fade;
    /* 0x074 */ u8 pad74[0x398];
    /* 0x40C */ s32 prog[10];
    /* 0x434 */ u8 pad434[0x8];
    /* 0x43C */ s32 turn_rate;
    /* 0x440 */ f32 radius;
    /* 0x444 */ f32 height;
    /* 0x448 */ u8 pad448[0x3];
    /* 0x44B */ u8 amax;
} FxCyls16PlaceN1Work;

typedef struct FxCyls16PlaceN1Scratch {
    /* 0x000 */ u8 pad0[0x4F58];
    /* 0x4F58 */ Vec pts[10][9][2];
    /* 0x57C8 */ u8 alpha[10];
} FxCyls16PlaceN1Scratch;

static void fx_cyls16_place_n1(void* unused, FxCyls16PlaceN1Work* w, FxCyls16PlaceN1Scratch* s)
{
    f32 radius_lo;
    s32 remain;
    s32 i;
    s32 m;
    s32 j;
    s32 angle;
    s32 progress;
    s32 turn_seed = 0x8533;
    s32 turn_base = w->turn_rate * w->k60;
    f32 radius_hi;
    f32 top = 0.3f * w->radius;
    s32 alpha_full = (w->amax * w->fade) / 16384;

    for (i = 0; i < 10; i++) {
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        remain = 0x4000 - progress;
        radius_lo = (w->radius * (f32)remain) / 16384.0f;
        radius_hi = ((f32)remain * (w->radius + top)) / 16384.0f;
        for (j = 0; j <= 8; j++) {
            angle = turn_seed + ((j * 0x8000) / 8) + turn_base;
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    s->pts[i][j][m].x = radius_lo * math_sin(angle);
                    s->pts[i][j][m].y = (f32)m * w->height;
                    s->pts[i][j][m].z = radius_lo * math_sin(angle + 0x4000);
                } else {
                    s->pts[i][j][m].x = radius_hi * math_sin(angle);
                    s->pts[i][j][m].y = (f32)m * w->height;
                    s->pts[i][j][m].z = radius_hi * math_sin(angle + 0x4000);
                }
                PSVECAdd(&w->pos, &s->pts[i][j][m], &s->pts[i][j][m]);
            }
        }
        if (remain < 0x1000) {
            s->alpha[i] = (alpha_full * remain) / 4096;
        } else if (remain < 0x3000) {
            s->alpha[i] = alpha_full;
        } else {
            s->alpha[i] = (alpha_full * (0x4000 - remain)) / 4096;
        }
        turn_seed += 0x6533;
    }
}
