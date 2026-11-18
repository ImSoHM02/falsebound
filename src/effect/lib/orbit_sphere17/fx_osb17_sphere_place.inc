/*
 * The 17 x 17 point sphere of z269 (fn_43_2AE4; fx_sphere13_place with 16 steps): rings at 17 polar angles (half a turn
 * in 16 steps), 17 points a ring (a full turn in 16 steps), radius and height scaled by a progress sine (every other
 * frame by a third factor), each point shifted by the work area's centre. Also fills the two alphas of the sphere's
 * draw (alpha times the fade).
 */
static void fx_osb17_sphere_place(void* unused, FxOsb17Work* w, FxOsb17Scratch* s)
{
    s32 i;
    s32 j;
    s32 p;
    s32 lon;
    s32 lat;
    f32 radius_xz;
    f32 radius_y;
    f32 ring_r;
    f32 ring_y;
    f32 tmp_r;

    p = w->sph_prog;
    if (p < 0) {
        p = 0;
    } else if (p > 0x4000) {
        p = 0x4000;
    }
    if (w->frame % 2 != 0) {
        tmp_r = w->sph_kr * math_sin(p);
        radius_xz = w->sph_kf * tmp_r;
        radius_y = w->sph_kf * (w->sph_kh * math_sin(p));
    } else {
        radius_xz = w->sph_kr * math_sin(p);
        radius_y = w->sph_kh * math_sin(p);
    }
    for (i = 0; i <= 16; i++) {
        lat = (i * 0x8000) / 16;
        ring_y = radius_y * math_sin(lat + 0x4000);
        ring_r = radius_xz * math_sin(lat);
        for (j = 0; j <= 16; j++) {
            lon = (j * 0x10000) / 16;
            s->sph[i][j].x = ring_r * math_sin(lon);
            s->sph[i][j].y = ring_y;
            s->sph[i][j].z = ring_r * math_sin(lon + 0x4000);
            PSVECAdd(&w->center, &s->sph[i][j], &s->sph[i][j]);
        }
    }
    s->sph_alpha[0] = (w->sph_ca[0] * w->fade) / 16384;
    s->sph_alpha[1] = (w->sph_ca[1] * w->fade) / 16384;
}
