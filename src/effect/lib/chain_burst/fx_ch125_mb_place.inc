/*
 * Places the shell of b125's second part (fn_127_4A18; fx_mb_place_r2 on the FxCh125Work layout): the radii are the
 * two shell radii times grow / 16384 (no base of 1), the wobble is 16384 times the sine of a phase that starts at
 * spin * frame and advances 0x2453 per ring, the alpha ramp falls from the fade (+0xB8), and the scratch's shell
 * origin becomes the part's centre (+0x18).
 */
static void fx_ch125_mb_place(void* unused, FxCh125Work* w, FxCh125Scratch* s)
{
    f32 shell_r0;
    f32 shell_r1;
    f32 ring_ra;
    f32 ring_rb;
    s32 k;
    u32 phase;
    s32 ang;
    s32 j;
    s32 i;
    s32 ang2;
    u8 shell_a;
    s32 start_phase;

    start_phase = w->spin * w->frame;
    shell_r0 = (w->mb_r0 * (f32)w->grow) / 16384.0f;
    shell_r1 = (w->mb_r1 * (f32)w->grow) / 16384.0f;
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = (w->shell_col[3] * w->fade) / 16384;
        } else {
            shell_a = w->shell_col[3];
            w->ramp[k] = (w->fade * (shell_a - (shell_a * (k - 8)) / 8)) / 16384;
        }
    }
    phase = start_phase;

    for (j = 0; j < 16; j++) {
        ring_ra = (shell_r0 * (f32)(j + 1)) / 16.0f;
        ring_rb = (shell_r1 * (f32)(j + 1)) / 16.0f;
        for (i = 0; i <= 32; i++) {
            ang = (i << 16) / 32;
            ang2 = (s32)((f32)ang + 16384.0f * math_sin(phase));
            w->ta[j][i] = ring_ra * math_sin(ang + 0x4000);
            w->tb[j][i] = ring_ra * math_sin(ang);
            w->tc[j][i] = ring_rb * math_sin(ang2 + 0x4000);
            w->td[j][i] = ring_rb * math_sin(ang2);
        }
        phase += 0x2453;
    }
    s->mb_org = w->center;
}
