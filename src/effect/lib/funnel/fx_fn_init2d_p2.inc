/* Patched from fx_fn_init2d: same layout, other start values. */
/* Patched from fx_fn_init2c: same layout, other start values. */
/* Patched from fx_fn_init2b: same layout, other start values. */
/*
 * Restart of the second part of the funnel effect (frame 0x37 of b000, b172, b173): the same fields as
 * fx_fn_init2 without the textures, with the larger sparks and the faster streams of the second phase.
 */
static s32 fx_fn_init2d_p2(void* unused0, s32 unused1, FxFnInit2Work* w)
{
    u32 stream;
    s32 ring;
    s32 j;
    s32 ang;
    f32 radius;
    f32 zero;
    s32 ret; /* never set: fx_fn_init2 without its texture loads; the original returns a leftover register value (the caller ignores it) */

    w->k38 = 0;
    w->frame = 0;
    w->stage = 0;
    w->k50 = 0x150;
    w->k54 = 0x800;
    w->k58 = 24.0f;
    w->k5c = 16.0f;
    w->fade_prog = 0;
    w->fade_rate = 0x400;
    w->k6c = 3.0f;
    w->k70 = 3.0f;
    w->k70 = 2.0f;
    w->c84[0] = 0xFF;
    w->c84[1] = 0xC0;
    w->c84[2] = 0xA0;
    w->c84[3] = 0x60;
    w->c84[4] = 0xFF;
    w->c84[5] = 0xC0;
    w->c84[6] = 0x40;
    w->c84[7] = 0x60;
    w->k74 = 0x800;
    w->k78 = 1.04999995f;
    w->ka0 = 800.0f;
    w->ka4 = 10.0f;
    w->ka8 = 20.0f;
    w->grow_prog = 0;
    w->grown = 0;
    w->close_prog = 0;
    w->kac = w->ka0;
    w->cbc[0] = 0x80;
    w->cbc[1] = 0x70;
    w->cbc[2] = 0x50;
    w->cbc[3] = 0xFF;
    w->cbc[4] = 0xC0;
    w->cbc[5] = 0x40;
    w->cbc[7] = 0x60;
    w->cbc[6] = w->cbc[7];
    w->grow_rate = 0x1000;
    w->k9c = 0x200;
    w->hb0[0] = 0x80;
    w->hb0[1] = 0x80;
    w->hb0[2] = 0;
    w->hb0[3] = 0;
    w->hb0[4] = 0x20;
    w->hb0[5] = 0x20;
    w->stream_step = 0x300;
    for (stream = 0; stream < 64; stream++) {
        w->prog64[stream] = ((s32)(stream * -0x4000)) / 64;
        w->lap64[stream] = 0;
    }
    w->stream_rate = 0x480;
    w->stream_radius = 1280.0f;
    w->stream_width = 8.0f;
    w->stream_color[0] = 0xFF;
    w->stream_color[1] = 0xC0;
    w->stream_color[2] = 0x80;
    w->stream_color[3] = 0x60;
    zero = 0.0f;
    for (ring = 0; ring < 2; ring++) {
        radius = 500.0f + 200.0f * (f32)ring;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->screen_inner[ring][j].x = radius * math_sin(ang);
            w->screen_inner[ring][j].y = zero;
            w->screen_inner[ring][j].z = radius * math_sin(ang + 0x4000);
            if (ring == 0) {
                w->screen_outer[ring][j].x = 1.3f * (radius * math_sin(ang));
                w->screen_outer[ring][j].y = 0.0f;
                w->screen_outer[ring][j].z = 1.3f * (radius * math_sin(ang + 0x4000));
            } else {
                w->screen_outer[ring][j].x = 0.7f * (radius * math_sin(ang));
                w->screen_outer[ring][j].y = 0.0f;
                w->screen_outer[ring][j].z = 0.7f * (radius * math_sin(ang + 0x4000));
            }
        }
    }
    w->shell_prog0 = 0;
    w->shell_prog1 = -0x800;
    w->shell_prog2 = -0x1000;
    w->shell_prog3 = -0x1800;
    w->shell_prog4 = -0x2000;
    w->shell_prog5 = -0x2800;
    w->shell_prog6 = -0x3000;
    w->shell_prog7 = -0x3800;
    w->shell_rate = 0x300;
    w->screen_flag = 0;
    w->shell_colors[0] = 0x80;
    w->shell_colors[2] = 0x70;
    w->shell_colors[4] = 0x60;
    w->shell_colors[6] = 0;
    w->shell_colors[1] = 0xFF;
    w->shell_colors[3] = 0xC0;
    w->shell_colors[5] = 0xA0;
    w->shell_colors[7] = 0x80;
    for (stream = 0; stream < 40; stream++) {
        w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
    }
    w->spark_flicker = 0.0f;
    w->spark_colors[0] = 0x80;
    w->spark_colors[1] = 0x50;
    w->spark_colors[2] = 0x30;
    w->spark_colors[3] = 0x20;
    w->spark_colors[4] = 0x10;
    w->spark_colors[5] = 0x14;
    w->spark_colors[6] = 0x18;
    w->spark_colors[7] = 0x80;
    w->spark_rate = 0x280;
    w->kc20 = 0x152;
    w->spark_spin = 0x50;
    w->spark_radius = 300.0f;
    w->spark_scale_base = 60.0f;
    w->spark_scale_swing = 100.0f;
    w->spark_scale_wobble = 60.0f;
    w->spark_tex_w = 128.0f;
    w->spark_tex_h = 64.0f;
    w->spark_ncell = 4;
    w->spark_cells[0] = 0;
    w->spark_cells[4] = 0x20;
    w->spark_cells[8] = 0x20;
    w->spark_cells[12] = 0x20;
    w->spark_cells[1] = 0x20;
    w->spark_cells[5] = 0x20;
    w->spark_cells[9] = 0x20;
    w->spark_cells[13] = 0x20;
    w->spark_cells[2] = 0x40;
    w->spark_cells[6] = 0x20;
    w->spark_cells[10] = 0x20;
    w->spark_cells[14] = 0x20;
    w->spark_cells[3] = 0x60;
    w->spark_cells[7] = 0x20;
    w->spark_cells[11] = 0x20;
    w->spark_cells[15] = 0x20;
    for (stream = 0; stream < 128; stream++) {
        w->prog128[stream] = ((s32)(stream * -0x4000)) / 128;
    }
    w->orb_flicker = 1.0f;
    w->orb_color[0] = 0x80;
    w->orb_color[1] = 0x80;
    w->orb_color[2] = 0x80;
    w->orb_color[3] = 0x80;
    w->orb_rate = 0x487;
    w->k1574 = 0x152;
    w->orb_spin = 0x100;
    w->orb_radius_base = 40.0f;
    w->orb_radius_swing = 480.0f;
    w->k1584 = 40.0f;
    w->orb_scale_base = 5.0f;
    w->orb_scale_swing = 2.5f;
    w->orb_scale_wobble = 5.0f;
    w->orb_ncell = 1;
    w->orb_tex_w = 128.0f;
    w->orb_tex_h = 64.0f;
    w->orb_cells[0] = 0x60;
    w->orb_cells[4] = 0x0;
    w->orb_cells[8] = 0x20;
    w->orb_cells[12] = 0x20;
    w->orb_cells[1] = 0x20;
    w->orb_cells[5] = 0x20;
    w->orb_cells[9] = 0x20;
    w->orb_cells[13] = 0x20;
    w->orb_cells[2] = 0x40;
    w->orb_cells[6] = 0;
    w->orb_cells[10] = 0x20;
    w->orb_cells[14] = 0x20;
    w->orb_cells[3] = 0;
    w->orb_cells[7] = 0x20;
    w->orb_cells[11] = 0x20;
    w->orb_cells[15] = 0x20;
    w->k15c4 = 0;
    w->k15c8 = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_color[0] = 0xFF;
    w->light_color[1] = 0x80;
    w->light_color[2] = 0;
#ifdef TARGET_PC
    ret = 0;
#endif
    return ret;
}
