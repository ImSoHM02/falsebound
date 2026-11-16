/*
 * The 40 orbiting streams of b178 (fx_orbit64_place with moving centres): each stream circles its own centre, which
 * lies on a circle round the target of radius 1000 + 5000 sin(c4) at the angle of the stream's lap; the shell grows to
 * `orad` over the progress. A stream turns its plane by turn_seed + tilt_seed % 0x3000 except when turn_seed is a
 * multiple of 0x8000. The alpha fades over the last 0x1000.
 */
static void fx_b178_orbit_place(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    f32 orad = w->orad;
    Vec pt;
    Vec center;
    Vec eye_ang;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wave_seed;
    s32 wave_a;
    s32 wave_b;
    s32 wave_c;
    s32 wave_ang1;
    s32 wave_ang2;
    s32 wave_d;
    s32 progress;
    s32 lap;
    s32 turn_base;
    s32 angle;
    s32 place_ang;
    f32 flat;
    f32 lift;
    f32 radius;

    cam_get_eye_angles(&eye_ang);
    for (i = 0; i < 40; i++) {
        progress = w->oprog[i];
        lap = w->olaps[i];
        radius = 1000.0f + 5000.0f * math_sin(i * 0x3368);
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wave_seed = i * 0x5423 + lap * 0x7623;
        place_ang = tilt_seed + lap;
        center.x = w->dst.x + radius * math_sin(place_ang);
        center.y = w->dst.y;
        center.z = w->dst.z + radius * math_sin(place_ang + 0x4000);
        for (k = 0; k <= 6; k++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            radius = (orad * (f32)progress) / 16384.0f;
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
            if (turn_seed % 0x8000 != 0) {
                turn_base = turn_seed + tilt_seed % 0x3000;
            } else {
                turn_base = turn_seed;
            }
            angle = turn_base + wave_a + wave_b;
            lift = radius * math_sin(angle);
            flat = radius * math_sin(angle + 0x4000);
            angle = tilt_seed + wave_c + wave_d;
            pt.x = flat * math_sin(angle);
            pt.y = lift;
            pt.z = flat * math_sin(angle + 0x4000);
            s->osize[i][k] = 4.0f;
            PSVECAdd(&center, &pt, &s->opts[i][k]);
            progress -= w->olag;
        }
        if (w->oprog[i] < 0x3000) {
            s->oalpha[i] = w->ocol[3];
        } else {
            s->oalpha[i] = (w->ocol[3] * (0x4000 - w->oprog[i])) / 4096;
        }
    }
}
