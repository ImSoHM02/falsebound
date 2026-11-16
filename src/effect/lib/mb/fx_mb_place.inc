/*
 * Places the shell of the motes burst (FxMbWork): four tables of 16 rings x 33 points of offsets, the outer edge
 * (ta, tb: cosine and sine of the point's angle times the ring's radius) and the inner edge (tc, td: the same with the
 * angle moved by a wobble of the ring), and the shell's alpha ramp (the colour's alpha times the fade, falling over
 * the last half). The origin of the shell in the scratch is the world origin.
 */
static void fx_mb_place(FxWaveCtl* ctl, FxMbWork* w, FxMbScratch* s)
{
    f32 poly_max;
    f32 tex_max;
    f32 poly_r;
    f32 tex_r;
    u32 phase;
    s32 j; /* the shell alpha, then the ring counter */
    s32 i;
    s32 tex_angle;
    s32 k; /* the ramp counter, then the point's angle */

    poly_max = (w->shell_r * (f32)w->shell_grow) / 16384.0f;
    tex_max = (w->shell_tex_r * (f32)w->shell_grow) / 16384.0f;
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = (w->shell_col[3] * w->shell_fade) / 16384;
        } else {
            j = w->shell_col[3];
            w->ramp[k] = (w->shell_fade * (j - (j * (k - 8)) / 8)) / 16384;
        }
    }
    for (j = 0; j < 16; j++) {
        phase = j * 0x1435;
        poly_r = poly_max * (f32)(j + 1) / 16.0f;
        tex_r = tex_max * (f32)(j + 1) / 16.0f;
        for (i = 0; i <= 32; i++) {
            k = (i << 16) / 32;
            tex_angle = (s32)((f32)k + (f32)w->shell_wobble * math_sin(phase));
            w->ta[j][i] = poly_r * math_sin(k + 0x4000);
            w->tb[j][i] = poly_r * math_sin(k);
            w->tc[j][i] = tex_r * math_sin(tex_angle + 0x4000);
            w->td[j][i] = tex_r * math_sin(tex_angle);
        }
    }
    s->org.x = 0.0f;
    s->org.y = 0.0f;
    s->org.z = 0.0f;
}
