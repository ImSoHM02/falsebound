/*
 * fx_orbit64_place of the Ra effects (z164, z182): the streams are centred on the scratch's second origin, the shell
 * scale (RA_OP_K, z164's 160 by default), the point lag (0x300) and the alpha (0x60) are constants.
 */
#ifndef RA_OP_K
#define RA_OP_K 160.0f
#endif

static void fx_orbit64_place_ra(void* unused, FxOrbit64Work_ra* w, FxOrbit64Scratch_ra* s)
{
    s32 i;
    s32 lap;
    s32 turn_alt;
    s32 turn_phase;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wobble_seed;
    s32 wobble_a;
    s32 wobble_b;
    s32 turn_wob_a;
    s32 turn_wob_b;
    s32 tilt_wob_a;
    s32 tilt_wob_b;
    s32 turn;
    s32 angle;
    s32 progress;
    f32 radius;
    f32 height;
    f32 k2cc = RA_OP_K;
    Vec pt;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 64; i++) {
        lap = w->laps[i];
        progress = w->prog[i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wobble_seed = i * 0x5423 + lap * 0x7623;
        for (k = 0; k <= 6; k++, progress -= 0x300) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            radius = (k2cc * (f32)progress) / 16384.0f;
            wobble_a = wobble_seed + progress * 6;
            turn_wob_a = (s32)(1792.0f * math_sin(wobble_a));
            wobble_b = wobble_seed + (progress << 5);
            turn_wob_b = (s32)(336.0f * math_sin(wobble_b));
            tilt_wob_a = (s32)(1536.0f * math_sin(wobble_a + 0x4000));
            tilt_wob_b = (s32)(336.0f * math_sin(wobble_b + 0x4000));
            if (i % 2 != 0) {
                turn_wob_a = -turn_wob_a;
                turn_wob_b = -turn_wob_b;
                tilt_wob_a = -tilt_wob_a;
                tilt_wob_b = -tilt_wob_b;
            }
            turn_phase = turn_seed % 0x10000;
            turn_alt = turn_seed + tilt_seed % 0x3000;
            if (turn_phase <= 0x1000) {
                turn = turn_alt;
            } else if (turn_phase > 0x7000 && turn_phase < 0x9000) {
                turn = turn_alt;
            } else {
                turn = turn_seed;
            }
            angle = turn + turn_wob_a + turn_wob_b;
            height = radius * math_sin(angle + 0x4000);
            radius = radius * math_sin(angle);
            angle = tilt_seed + tilt_wob_a + tilt_wob_b;
            pt.x = radius * math_sin(angle);
            pt.y = height;
            pt.z = radius * math_sin(angle + 0x4000);
            s->size[i][k] = 4.0f;
            PSVECAdd(&s->center2, &pt, &s->pts[i][k]);
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = 0x60;
        } else {
            s->alpha[i] = (0x60 * (0x4000 - w->prog[i])) / 4096;
        }
    }
}
