/*
 * The 13 x 13 point grid of the b019 family (b019, z010): a flat rectangle of half sizes hx, hy round the origin
 * (copied with the sizes into the scratch, with the alpha amax * prog / 16384). From mode 2 every point is pushed by a
 * sphere offset of radius amp * sin(shake_angle) along two running seeds. While `wave` is set the points also bob up
 * and down by amp2 * sin(prog + 0x4000) * sin(seed). The cell size of the grid is kept in the work area.
 */
typedef struct FxB19GridWork {
    /* 0x000 */ u8 pad0[0xDC];
    /* 0x0DC */ Vec org;
    /* 0x0E8 */ Vec cell;
    /* 0x0F4 */ s32 prog;
    /* 0x0F8 */ u8 padF8[4];
    /* 0x0FC */ s32 shake_angle;
    /* 0x100 */ u8 pad100[4];
    /* 0x104 */ f32 amp;
    /* 0x108 */ u8 pad108[0x110 - 0x108];
    /* 0x110 */ s32 mode;
    /* 0x114 */ u8 pad114[4];
    /* 0x118 */ f32 amp2;
    /* 0x11C */ s32 seed;
    /* 0x120 */ u8 pad120[4];
    /* 0x124 */ s32 wave;
    /* 0x128 */ f32 hx;
    /* 0x12C */ f32 hy;
    /* 0x130 */ u8 pad130[3];
    /* 0x133 */ u8 amax;
} FxB19GridWork;

typedef struct FxB19GridScratch {
    /* 0x000 */ u8 pad0[0x68];
    /* 0x068 */ Vec org;
    /* 0x074 */ Vec pts[13][13];
    /* 0x860 */ f32 hx;
    /* 0x864 */ f32 hy;
    /* 0x868 */ u8 alpha;
} FxB19GridScratch;

static void fx_b19_grid_place(void* unused, FxB19GridWork* w, FxB19GridScratch* s)
{
    f32 hx = w->hx;
    f32 hy = w->hy;
    f32 x0 = -hx;
    f32 sx = 2.0f * hx;
    f32 sy = 2.0f * hy;
    f32 shake_r = w->amp * math_sin(w->shake_angle);
    s32 i;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    f32 wave_amp;
    f32 y;
    f32 flat;
    s32 j;
    s32 wave_angle;
    Vec shake;
    Vec wave_off;

    wave_amp = w->amp2 * math_sin(w->prog + 0x4000);
    s->org = w->org;
    s->hx = w->hx;
    s->hy = w->hy;
    s->alpha = (w->amax * w->prog) / 16384;
    for (i = 0; i <= 12; i++) {
        wave_angle = w->seed + 0x5358;
        for (j = 0; j <= 12; j++, wave_angle += 0x3869) {
            s->pts[i][j].x = x0 + (sx * (f32)i) / 12.0f;
            s->pts[i][j].y = hy - (sy * (f32)j) / 12.0f;
            s->pts[i][j].z = 0.0f;
            if (w->mode > 1) {
                y = shake_r * math_sin(tilt + 0x4000);
                flat = shake_r * math_sin(tilt);
                shake.x = flat * math_sin(turn);
                shake.y = y;
                shake.z = flat * math_sin(turn + 0x4000);
                PSVECAdd(&shake, &s->pts[i][j], &s->pts[i][j]);
            }
            if (w->wave != 0) {
                wave_off.x = 0.0f;
                wave_off.y = wave_amp * math_sin(wave_angle);
                wave_off.z = 0.0f;
                PSVECAdd(&wave_off, &s->pts[i][j], &s->pts[i][j]);
            }
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
    w->cell.x = sx / 12.0f;
    w->cell.y = -sy / 12.0f;
    w->cell.z = 0.0f;
}
