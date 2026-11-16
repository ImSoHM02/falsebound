/*
 * fx_strands32_place for the 40 strands of the Slifer effects (z163, z181; 16 points each): stripe frequencies 9 and
 * 27 (amplitudes 2816 and 1024), the height scaled by the length of the strand's beam (beam laps % 2, target
 * i % target count), and the alpha from the clamped progress.
 */
static void fx_strands40_place_slf(FxOrb64Ctl* ctl, FxSlfStrandsWork* w, FxSlfStrandsScratch* s)
{
    s32 n;
    s32 angle;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wobble_seed;
    s32 wobble_a;
    s32 wobble_b;
    s32 turn_wob_a;
    s32 turn_wob_b;
    s32 tilt_wob;
    s32 turn;
    s32 progress;
    s32 head_prog;
    s32 point_prog;
    s32 m;
    f32 radius;
    f32 ring;
    f32 pt_z;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 40; i++) {
        progress = w->prog_i[i];
        n = w->laps_i[i];
        m = n % 2;
        head_prog = w->prog_i[i];
        if (head_prog < 0) {
            head_prog = 0;
        } else if (head_prog > 0x4000) {
            head_prog = 0x4000;
        }
        turn_seed = i * 0x5863 + n * 0x863;
        tilt_seed = i * 0x2356 + n * 0x956;
        wobble_seed = i * 0x5423 + n * 0x623;
        for (k = 0; k <= 15; k++) {
            point_prog = progress;
            if (progress <= 0) {
                point_prog = 0;
            } else if (progress > 0x4000) {
                point_prog = 0x4000;
            }
            radius = w->strand_r * math_sin((s32)(1.8f * (f32)point_prog));
            wobble_a = point_prog * 9;
            turn_wob_a = (s32)(2816.0f * math_sin(wobble_seed + wobble_a));
            wobble_b = point_prog * 0x1B;
            turn_wob_b = (s32)(1024.0f * math_sin(wobble_seed + wobble_b));
            math_sin(tilt_seed + wobble_a + 0x4000);
            tilt_wob = (s32)(1024.0f * math_sin(tilt_seed + wobble_b + 0x4000));
            if (i % 2 != 0) {
                turn_wob_a = -turn_wob_a;
                turn_wob_b = -turn_wob_b;
                tilt_wob = -tilt_wob;
            }
            if (turn_seed % 0x10000 <= 0x1000) {
                turn = turn_seed + tilt_seed % 0x3000;
            } else if (turn_seed % 0x10000 > 0x7000 && turn_seed % 0x10000 < 0x9000) {
                turn = turn_seed + tilt_seed % 0x3000;
            } else {
                turn = turn_seed;
            }
            angle = turn + turn_wob_a + turn_wob_b;
            math_sin(angle + 0x4000);
            ring = radius * math_sin(angle);
            angle = tilt_seed + turn_wob_a;
            radius = ring * math_sin(turn_wob_b + angle);
            pt_z = ring * math_sin(tilt_wob + angle + 0x4000);
            s->pts_i[i][k].x = radius;
            s->pts_i[i][k].y = (1.2f * s->mag[m][FX_MOD(i, ctl->nb)] * (f32)point_prog) / 16384.0f;
            s->pts_i[i][k].z = pt_z;
            s->size_i[i][k] = 4.0f;
            progress -= w->rate_i;
        }
        if (head_prog < 0x3000) {
            s->alpha_i[i] = w->col_i[3];
        } else {
            s->alpha_i[i] = (w->col_i[3] * (0x4000 - head_prog)) / 4096;
        }
    }
}
