/*
 * Places the five glowing helices of the rite: the five centres sit at the centre of the effect; the 25
 * angles of a turn give, for every helix, three radii (kh0, kh0 + kh1, kh0 + 2 kh1, scaled by the
 * helix progress) as x and y offsets. The alpha of a helix is full until its progress reaches 0x2000, then
 * fades.
 */
static void fx_rite_h_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 i;
    s32 k;
    s32 off;
    s32 progress;
    s32 angle;
    f32 sin_a;
    f32 cos_a;
    f32 width;
    f32 inner;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 two = 2.0f;
    f32 radius_1;
    f32 radius_0;
    f32 radius_2;

    if (w->frame % 2 != 0) {
        off = w->ph_h;
    } else {
        off = 0;
    }
    for (i = 0; i < 5; i++) {
        s->cen_h[i].x = zero;
        s->cen_h[i].y = zero;
        s->cen_h[i].z = zero;
        PSVECAdd(&w->center, &s->cen_h[i], &s->cen_h[i]);
    }
    for (k = 0; k <= 24; k++) {
        angle = off + (k * 0x10000) / 24;
        sin_a = math_sin(angle);
        cos_a = math_sin(angle + 0x4000);
        for (i = 0; i < 5; i++) {
            progress = w->prog_h[i];
            width = (w->kh1 * (f32)progress) / 16384.0f;
            inner = (w->kh0 * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                s->alpha_h[i] = w->amax_h[i];
            } else {
                s->alpha_h[i] = (w->amax_h[i] * (0x2000 - (progress - 0x2000))) / 8192;
            }
            radius_0 = inner + zero * width;
            radius_1 = inner + one * width;
            radius_2 = inner + two * width;
            s->x_h[i][0][k] = sin_a * radius_0;
            s->y_h[i][0][k] = cos_a * radius_0;
            s->x_h[i][1][k] = sin_a * radius_1;
            s->y_h[i][1][k] = cos_a * radius_1;
            s->x_h[i][2][k] = sin_a * radius_2;
            s->y_h[i][2][k] = cos_a * radius_2;
        }
    }
}
