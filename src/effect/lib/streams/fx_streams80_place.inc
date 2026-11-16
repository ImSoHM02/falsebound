/*
 * Positions of the 80 streams S of a stream burst (7 points each): like fx_orbit64_place, with the ring's own
 * constants: the shell grows as the progress falls (k_s * (0x4000 - progress) / 16384), the points are first set to the
 * beam direction scaled by the same factor and then replaced by the origin plus the shell offset, the glow size
 * (here: the lag) is 4 for every point, and the stream alpha fades in over the first 0x800, holds, and fades out
 * over the last 0x1000 of the progress.
 */
static void fx_streams80_place(void* unused, FxStreamsWork* w, FxStreamsScratch* s)
{
    f32 k = w->k_s;
    s32 i;
    s32 lap;
    s32 j;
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
    s32 head_prog;
    s32 remain;
    f32 tmp;
    f32 lift;
    Vec pt;
    Vec eye_ang;

    cam_get_eye_angles(&eye_ang);
    for (i = 0; i < 80; i++) {
        lap = w->laps_s[i];
        progress = w->prog_s[i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wave_seed = i * 0x5423 + lap * 0x7623;
        head_prog = w->prog_s[i];
        if (head_prog <= 0) {
            head_prog = 0;
        } else if (head_prog > 0x4000) {
            head_prog = 0x4000;
        }
        for (j = 0; j <= 6; j++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            remain = 0x4000 - progress;
            tmp = (w->k_s * (f32)remain) / 16384.0f;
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
            if (turn_seed % 0x10000 <= 0x1000) {
                turn_base = turn_seed + tilt_seed % 0x3000;
            } else if (turn_seed % 0x10000 > 0x7000 && turn_seed % 0x10000 < 0x9000) {
                turn_base = turn_seed + tilt_seed % 0x3000;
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
            s->pts_s[i][j].x = (s->dir.x * (f32)remain) / 16384.0f;
            s->pts_s[i][j].y = (s->dir.y * (f32)remain) / 16384.0f;
            s->pts_s[i][j].z = (s->dir.z * (f32)remain) / 16384.0f;
            s->lag_s[i][j] = 4.0f;
            PSVECAdd(&w->org_s, &pt, &s->pts_s[i][j]);
            progress -= w->lag_s;
        }
        if (head_prog < 0x800) {
            s->alpha_s[i] = w->col_s[3] * head_prog / 2048;
        } else if (head_prog < 0x3000) {
            s->alpha_s[i] = w->col_s[3];
        } else {
            s->alpha_s[i] = w->col_s[3] * (0x4000 - head_prog) / 4096;
        }
    }
}
