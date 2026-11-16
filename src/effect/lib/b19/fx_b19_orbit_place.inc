/* fx_orbit64c_place_r2 at the b019 family's offsets (b019, z010): 96 streams, no camera fetch. */
/*
 * The 96 orbiting streams of the b019 family (fx_orbit64_place's code): the shell scale is shell_radius, the centre and the
 * direction vector sit at the start of the scratch (the points are first set to the direction scaled by the progress,
 * then overwritten by centre plus offset), the stream alpha fades over 4096.
 */
typedef struct FxB19OrbitWork {
    /* 0x000 */ u8 pad0[0xAA4];
    /* 0xAA4 */ s32 prog[96];
    /* 0xC24 */ s32 laps[96];
    /* 0xDA4 */ u8 padDA4[0x4];
    /* 0xDA8 */ s32 rate;
    /* 0xDAC */ f32 shell_radius;
    /* 0xDB0 */ u8 padDB0[0x7];
    /* 0xDB7 */ u8 amax;
} FxB19OrbitWork;

typedef struct FxB19OrbitScratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec center;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ u8 pad24[0x10EC - 0x24];
    /* 0x10EC */ Vec pts[96][7];
    /* 0x306C */ f32 size[96][7];
    /* 0x3AEC */ u8 alpha[96];
} FxB19OrbitScratch;

static void fx_b19_orbit_place(void* unused, FxB19OrbitWork* w, FxB19OrbitScratch* s)
{
    s32 i;
    s32 lap;
    s32 turn_phase;
    s32 turn_alt;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wave_seed;
    s32 wave_ang1;
    s32 wave_ang2;
    s32 wave_a;
    s32 wave_b;
    s32 wave_c;
    s32 wave_d;
    s32 turn_base;
    s32 angle;
    s32 progress;
    f32 tmp;
    f32 lift;
    Vec pt;

    for (i = 0; i < 96; i++) {
        lap = w->laps[i];
        progress = w->prog[i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wave_seed = i * 0x5423 + lap * 0x7623;
        turn_phase = turn_seed % 0x10000;
        turn_alt = turn_seed + tilt_seed % 0x3000;
        for (k = 0; k <= 6; k++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            tmp = (w->shell_radius * (f32)progress) / 16384.0f;
            wave_ang1 = wave_seed + progress * 6;
            wave_a = (s32)(1792.0f * math_sin(wave_ang1));
            wave_ang2 = wave_seed + (progress << 5);
            wave_b = (s32)(336.0f * math_sin(wave_ang2));
            wave_c = (s32)(1536.0f * math_sin(wave_ang1 + 0x4000));
            wave_d = (s32)(336.0f * math_sin(wave_ang2 + 0x4000));
            if (i % 2 != 0) {
                wave_a = -wave_a;
                wave_b = -wave_b;
                wave_c = -wave_c;
                wave_d = -wave_d;
            }
            if (turn_phase <= 0x1000) {
                turn_base = turn_alt;
            } else if (turn_phase > 0x7000 && turn_phase < 0x9000) {
                turn_base = turn_alt;
            } else {
                turn_base = turn_seed;
            }
            angle = turn_base + wave_a + wave_b;
            lift = tmp * math_sin(angle + 0x4000);
            tmp = tmp * math_sin(angle);
            angle = tilt_seed + wave_c + wave_d;
            pt.x = tmp * math_sin(angle);
            pt.y = lift;
            pt.z = tmp * math_sin(angle + 0x4000);
            s->pts[i][k].x = (s->dir.x * (f32)progress) / 16384.0f;
            s->pts[i][k].y = (s->dir.y * (f32)progress) / 16384.0f;
            s->pts[i][k].z = (s->dir.z * (f32)progress) / 16384.0f;
            s->size[i][k] = 4.0f;
            PSVECAdd(&s->center, &pt, &s->pts[i][k]);
            progress -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - w->prog[i])) / 4096;
        }
    }
}
