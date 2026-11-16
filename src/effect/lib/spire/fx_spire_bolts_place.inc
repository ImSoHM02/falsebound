/*
 * Places the 32 wavy bolts of the spire effects (b025 family), eleven points each: bolt i has the progress prog32[i]
 * (clamped to 0..0x4000 and stepped back by step32 for each further point), three angle seeds (i times 0x5863, 0x2356,
 * 0x5423) that its lap count turns, and a swing of two sine pairs (1792 and 336, 1536 and 336 units) that odd bolts
 * mirror. The point is (swing x, 1.3 * length * progress / 16384, swing z) with a glow size of 4, and the bolt's alpha
 * is full until the progress reaches 0x3000, then fades.
 */
static void fx_spire_bolts_place(void* unused, FxSpire* w, FxSpireScratch* s)
{
    Vec eye_ang;
    s32 turn_phase;
    s32 turn_alt;
    s32 i;
    s32 j;
    s32 lap;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wave_seed;
    s32 turn_base;
    s32 wave_a;
    s32 wave_b;
    s32 wave_c;
    s32 wave_d;
    s32 turn;
    s32 tilt;
    s32 wave_ang1;
    s32 wave_ang2;
    s32 progress;
    f32 tmp;
    f32 flat;
    f32 bolt_z;

    cam_get_eye_angles(&eye_ang);
    for (i = 0; i < 32; i++) {
        progress = w->prog32[i];
        lap = w->lap32[i];
        turn_seed = i * 0x5863 + lap * 0x863;
        tilt_seed = i * 0x2356 + lap * 0x956;
        wave_seed = i * 0x5423 + lap * 0x623;
        turn_phase = turn_seed % 0x10000;
        turn_alt = turn_seed + (tilt_seed % 0x3000);
        for (j = 0; j <= 10; j++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            tmp = w->bolt_wobble * math_sin((s32)(1.5f * (f32)progress));
            wave_ang1 = wave_seed + progress * 6;
            wave_a = (s32)(1792.0f * math_sin(wave_ang1));
            wave_ang2 = wave_seed + progress * 32;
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
            turn = turn_base + wave_a + wave_b;
            math_sin(turn + 0x4000);
            flat = tmp * math_sin(turn);
            tilt = tilt_seed + wave_c + wave_d;
            tmp = flat * math_sin(tilt);
            bolt_z = flat * math_sin(tilt + 0x4000);
            s->bolt[i][j].x = tmp;
            s->bolt[i][j].y = (1.3f * w->aim_len * (f32)progress) / 16384.0f;
            s->bolt[i][j].z = bolt_z;
            s->boltsize[i][j] = 4.0f;
            progress -= w->step32;
        }
        if (w->prog32[i] < 0x3000) {
            s->boltalpha[i] = w->amax32;
        } else {
            s->boltalpha[i] = (w->amax32 * (0x4000 - w->prog32[i])) / 4096;
        }
    }
}
