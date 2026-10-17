/*
 * The 17 x 17 point sphere of z269 (fn_43_2AE4; fx_sphere13_place with 16 steps): rings at 17 polar angles (half a turn
 * in 16 steps), 17 points a ring (a full turn in 16 steps), radius and height scaled by a progress sine (every other
 * frame by a third factor), each point shifted by the work area's centre. Also fills the two alphas of the sphere's
 * draw (alpha times the fade).
 */
static void fx_osb17_sphere_place(void* unused, FxOsb17Work* w, FxOsb17Scratch* s)
{
    s32 p;
    s32 i;
    s32 j;
    s32 a1;
    s32 a2;
    f32 fa;
    f32 fb;
    f32 h;
    f32 r;
    f32 t;

    p = w->sph_prog;
    if (p < 0) {
        p = 0;
    } else if (p > 0x4000) {
        p = 0x4000;
    }
    if (w->frame % 2 != 0) {
        t = w->sph_kr * fn_800A99F4(p);
        fa = w->sph_kf * t;
        fb = w->sph_kf * (w->sph_kh * fn_800A99F4(p));
    } else {
        fa = w->sph_kr * fn_800A99F4(p);
        fb = w->sph_kh * fn_800A99F4(p);
    }
    for (i = 0; i <= 16; i++) {
        a1 = (i * 0x8000) / 16;
        h = fb * fn_800A99F4(a1 + 0x4000);
        r = fa * fn_800A99F4(a1);
        for (j = 0; j <= 16; j++) {
            a2 = (j * 0x10000) / 16;
            s->sph[i][j].x = r * fn_800A99F4(a2);
            s->sph[i][j].y = h;
            s->sph[i][j].z = r * fn_800A99F4(a2 + 0x4000);
            PSVECAdd(&w->center, &s->sph[i][j], &s->sph[i][j]);
        }
    }
    s->sph_alpha[0] = (w->sph_ca[0] * w->fade) / 16384;
    s->sph_alpha[1] = (w->sph_ca[1] * w->fade) / 16384;
}
