/* Same code as fx_streams48_place_slf, with other field offsets and constants. */
/*
 * fx_streams80_place for the 48 streams of the Slifer effects (z163, z181): the streams are centred on the scratch's
 * source point instead of a work-area origin.
 */
typedef struct FxStreams48PlaceZ110Work {
    /* 0x000 */ u8 pad0[0x2B8];
    /* 0x2B8 */ s32 prog_s[48];
    /* 0x378 */ s32 laps_s[48];
    /* 0x438 */ u8 pad438[0x4];
    /* 0x43C */ s32 lag_s;
    /* 0x440 */ f32 k_s;
    /* 0x444 */ u8 pad444[0x4];
    /* 0x448 */ u8 col_s[4];
} FxStreams48PlaceZ110Work;

typedef struct FxStreams48PlaceZ110Scratch {
    /* 0x000 */ Vec src;
    /* 0x00C */ u8 padC[0xC];
    /* 0x018 */ Vec dir;
    /* 0x024 */ u8 pad24[0xE80];
    /* 0xEA4 */ Vec pts_s[48][7];
    /* 0x1E64 */ f32 lag_s[48][7];
    /* 0x23A4 */ u8 alpha_s[48];
} FxStreams48PlaceZ110Scratch;

static void fx_streams48_place_z110(void* unused, FxStreams48PlaceZ110Work* w, FxStreams48PlaceZ110Scratch* s)
{
    f32 k = w->k_s;
    s32 i;
    s32 n;
    s32 j;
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
    s32 head_prog;
    s32 remaining;
    f32 radius;
    f32 height;
    Vec pt;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 48; i++) {
        n = w->laps_s[i];
        progress = w->prog_s[i];
        turn_seed = i * 0x5863 + n * 0x7863;
        tilt_seed = i * 0x2356 + n * 0x7956;
        wobble_seed = i * 0x5423 + n * 0x7623;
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
            remaining = 0x4000 - progress;
            radius = (w->k_s * (f32)remaining) / 16384.0f;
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
            if (turn_seed % 0x10000 <= 0x1000) {
                turn = turn_seed + tilt_seed % 0x3000;
            } else if (turn_seed % 0x10000 > 0x7000 && turn_seed % 0x10000 < 0x9000) {
                turn = turn_seed + tilt_seed % 0x3000;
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
            s->pts_s[i][j].x = (s->dir.x * (f32)remaining) / 16384.0f;
            s->pts_s[i][j].y = (s->dir.y * (f32)remaining) / 16384.0f;
            s->pts_s[i][j].z = (s->dir.z * (f32)remaining) / 16384.0f;
            s->lag_s[i][j] = 4.0f;
            PSVECAdd(&s->src, &pt, &s->pts_s[i][j]);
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
