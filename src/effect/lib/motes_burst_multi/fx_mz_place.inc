/*
 * Places the shell of the motes burst (FxMzWork): four tables of 16 rings x 33 points of offsets, the outer edge
 * (ta, tb: cosine and sine of the point's angle times the ring's radius) and the inner edge (tc, td: the same with the
 * angle moved by a wobble of the ring), and the shell's alpha ramp (the colour's alpha times the fade, falling over
 * the last half). The origin of the shell in the scratch is the world origin.
 */
static void fx_mz_place(FxWaveCtl* ctl, FxMzWork* w, FxMzScratch* s)
{
    f32 shell_r0;
    f32 shell_r1;
    f32 ring_ra;
    f32 ring_rb;
    f32 wob;
    s32 ang;
    s32 i;
    s32 k;
    s32 phase;
    s32 ang2;
    u8 shell_a;

    /* `ang` first holds the growth, then the point's angle (one variable, two jobs: the target's numbering) */
    ang = w->shell_grow;
    shell_r0 = (w->shell_r * (f32)ang) / 16384.0f;
    shell_r1 = (w->shell_tex_r * (f32)ang) / 16384.0f;
    for (k = 0; k < 9; k++) {
        if (k < 4) {
            w->ramp[k] = (w->shell_col[3] * w->shell_fade) / 16384;
        } else {
            shell_a = w->shell_col[3];
            w->ramp[k] = (w->shell_fade * (shell_a - (shell_a * (k - 4)) / 4)) / 16384;
        }
    }
    for (k = 0; k < 8; k++) {
        phase = k * 0x1435;
        ring_ra = shell_r0 * (f32)(k + 1) / 8.0f;
        ring_rb = shell_r1 * (f32)(k + 1) / 8.0f;
        for (i = 0; i <= 16; i++) {
            ang = (i << 16) / 16;
            wob = (f32)w->shell_wobble * math_sin(phase);
            ang2 = (s32)((f32)ang + wob);
            w->ta[k][i] = ring_ra * math_sin(ang + 0x4000);
            w->tb[k][i] = ring_ra * math_sin(ang);
            w->tc[k][i] = ring_rb * math_sin(ang2 + 0x4000);
            w->td[k][i] = ring_rb * math_sin(ang2);
        }
    }
    s->org.x = 0.0f;
    s->org.y = 0.0f;
    s->org.z = 0.0f;
}
