/*
 * Places z298's screen swirl: 65 rings of 33 points round the screen centre (radius i x 400 / 64, angle
 * j x 0x18000 / 32, at z = -633). The plain grid gives the texture coordinates. The twisted grid, which is drawn, turns
 * every ring back by twist x (1 - sin(i x 0x4000 / 64)), so the twist is strongest at the centre.
 */
static void fx_z298_swirl_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 twist_off;
    f32 ring_r;
    f32 x;
    f32 y;
    s32 angle;
    s32 twisted_angle;
    int i;
    int j;

    for (i = 0; i <= 0x40; i++) {
        ring_r = (f32)((i * 400) / 64);
        twist_off = (f32)w->twist * (1.0f - math_sin((i * 0x4000) / 64));
        for (j = 0; j <= 0x20; j++) {
            angle = (j * 0x18000) / 32;
            x = ring_r * math_sin(angle);
            y = ring_r * math_sin(angle + 0x4000);
            s->plain[i][j].x = x;
            s->plain[i][j].y = y;
            s->plain[i][j].z = -633.0f;
            twisted_angle = (s32)((f32)angle - twist_off);
            x = ring_r * math_sin(twisted_angle);
            y = ring_r * math_sin(twisted_angle + 0x4000);
            s->twisted[i][j].x = x;
            s->twisted[i][j].y = y;
            s->twisted[i][j].z = -633.0f;
        }
    }
}
