/*
 * Positions of the 32 streams I of a stream burst (11 points each): like fx_streams80_place for the beam's two end
 * frames. A stream's progress runs 0..0x8000: in the first half (frame 0) it grows out of the first end of the beam
 * with a radius that follows a half sine of the progress, in the second half (frame 1) it hangs on the second end
 * with the full radius; `seg_i` tells the draw which frame to use. The points are shell offsets (three sines of
 * the lap-seeded angles, negated on odd streams) with the height rising along the beam's length by 1.2 times
 * the progress; the glow size is 4 for every point and the stream alpha fades out over the last 0x1000.
 */
static void fx_streams32_place(void* unused, FxStreamsWork* w, FxStreamsScratch* s)
{
    s32 lap;
    s32 angle;
    s32 i;
    s32 j;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wave_seed;
    s32 wave_ang1;
    s32 wave_ang2;
    s32 head_prog;
    s32 seg;
    s32 wave_a;
    s32 wave_b;
    s32 wave_c;
    s32 raw_prog;
    s32 turn_base;
    s32 progress;
    f32 tmp;
    f32 flat;
    f32 z;
    Vec eye_ang;

    cam_get_eye_angles(&eye_ang);
    for (i = 0; i < 32; i++) {
        lap = w->laps_i[i];
        head_prog = w->prog_i[i];
        turn_seed = i * 0x5863 + lap * 0x863;
        tilt_seed = i * 0x2356 + lap * 0x956;
        wave_seed = i * 0x5423 + lap * 0x623;
        raw_prog = w->prog_i[i];
        if (head_prog < 0x4000) {
            seg = 0;
        } else {
            raw_prog = 0x4000;
            head_prog -= 0x4000;
            seg = 1;
        }
        s->seg_i[i] = seg;
        progress = head_prog;
        for (j = 0; j <= 10; j++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            if (raw_prog < 0x4000) {
                tmp = w->k_i * math_sin((s32)(1.8f * (f32)progress));
            } else {
                tmp = w->k_i;
            }
            wave_ang1 = progress * 8;
            wave_a = (s32)(2816.0f * math_sin(wave_seed + wave_ang1));
            wave_ang2 = progress * 0x17;
            wave_b = (s32)(768.0f * math_sin(wave_seed + wave_ang2));
            math_sin(tilt_seed + wave_ang1 + 0x4000);
            wave_c = (s32)(768.0f * math_sin(tilt_seed + wave_ang2 + 0x4000));
            if (i % 2 != 0) {
                wave_a = -wave_a;
                wave_b = -wave_b;
                wave_c = -wave_c;
            }
            if (turn_seed % 0x10000 <= 0x1000) {
                turn_base = turn_seed + tilt_seed % 0x3000;
            } else if (turn_seed % 0x10000 > 0x7000 && turn_seed % 0x10000 < 0x9000) {
                turn_base = turn_seed + tilt_seed % 0x3000;
            } else {
                turn_base = turn_seed;
            }
            angle = turn_base + wave_a + wave_b;
            math_sin(angle + 0x4000);
            flat = tmp * math_sin(angle);
            angle = tilt_seed + wave_a;
            tmp = flat * math_sin(wave_b + angle);
            z = flat * math_sin(wave_c + angle + 0x4000);
            s->pts_i[i][j].x = tmp;
            s->pts_i[i][j].y = (1.2f * w->len[seg] * (f32)progress) / 16384.0f;
            s->pts_i[i][j].z = z;
            s->size_i[i][j] = 4.0f;
            progress -= w->lag_i;
        }
        if (head_prog < 0x3000) {
            s->alpha_i[i] = w->col_i[3];
        } else {
            s->alpha_i[i] = w->col_i[3] * (0x4000 - head_prog) / 4096;
        }
    }
}
