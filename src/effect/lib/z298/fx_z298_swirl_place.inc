/*
 * Places z298's screen swirl: 65 rings of 33 points round the screen centre (radius i x 400 / 64, angle
 * j x 0x18000 / 32, at z = -633). The plain grid gives the texture coordinates; the twisted grid, which is drawn, turns
 * every ring back by twist x (1 - sin(i x 0x4000 / 64)), so the twist is strongest at the centre.
 */
static void fx_z298_swirl_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 r;
    f32 tw;
    s32 a;
    s32 b;
    int i;
    int j;

    for (i = 0; i <= 0x40; i++) {
        r = (f32)((i * 400) / 64);
        tw = (f32)w->twist * (1.0f - fn_800A99F4((i * 0x4000) / 64));
        for (j = 0; j <= 0x20; j++) {
            a = (j * 0x18000) / 32;
            s->plain[i][j].x = r * fn_800A99F4(a);
            s->plain[i][j].y = r * fn_800A99F4(a + 0x4000);
            s->plain[i][j].z = -633.0f;
            b = (s32)((f32)a - tw);
            s->twisted[i][j].x = r * fn_800A99F4(b);
            s->twisted[i][j].y = r * fn_800A99F4(b + 0x4000);
            s->twisted[i][j].z = -633.0f;
        }
    }
}
