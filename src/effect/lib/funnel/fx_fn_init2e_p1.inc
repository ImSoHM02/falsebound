/* Patched from fx_fn_init2e: same layout, other start values. */
/* Patched from fx_fn_init2: same layout, other start values. */
/*
 * Start state of the second part of the funnel effect (b000, b172, b173; the part fx_fn_update2 runs): loads five
 * textures (the result is 5 when one is missing, else 0), sets the stage, the sizes, rates and colours of the
 * sparks, the orbiting streams and the model shells, and fills the progress tables: 64 sparks (point k starts
 * at -k * 0x4000 / 64), two rings of 25 points (radius 64 and 84; the second table pair is 1.3 and 0.7 times
 * larger), eight shells, 40 streams and 128 motes.
 */
typedef struct FxFnInit2Work {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ u8 pad14[0x24];
    /* 0x0038 */ s32 k38;
    /* 0x003C */ s32 frame;
    /* 0x0040 */ s32 stage;
    /* 0x0044 */ u8 pad44[0xC];
    /* 0x0050 */ s32 k50;
    /* 0x0054 */ s32 k54;
    /* 0x0058 */ f32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ u8 pad60[0xC];
    /* 0x006C */ f32 k6c;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ s32 k74;
    /* 0x0078 */ f32 k78;
    /* 0x007C */ s32 fade_prog;
    /* 0x0080 */ s32 fade_rate;
    /* 0x0084 */ u8 c84[8];
    /* 0x008C */ s32 grow_prog;
    /* 0x0090 */ s32 grow_rate;
    /* 0x0094 */ s16 grown;
    /* 0x0096 */ u8 pad96[0x2];
    /* 0x0098 */ s32 close_prog;
    /* 0x009C */ s32 k9c;
    /* 0x00A0 */ f32 ka0;
    /* 0x00A4 */ f32 ka4;
    /* 0x00A8 */ f32 ka8;
    /* 0x00AC */ f32 kac;
    /* 0x00B0 */ s16 hb0[6];
    /* 0x00BC */ u8 cbc[8];
    /* 0x00C4 */ s32 prog64[64];
    /* 0x01C4 */ s32 lap64[64];
    /* 0x02C4 */ s32 stream_rate;
    /* 0x02C8 */ s32 stream_step;
    /* 0x02CC */ f32 stream_radius;
    /* 0x02D0 */ f32 stream_width;
    /* 0x02D4 */ u8 stream_color[4];
    /* 0x02D8 */ s32 screen_flag;
    /* 0x02DC */ u8 pad2dc[0x4BC - 0x2DC];
    /* 0x04BC */ Vec screen_inner[2][25];
    /* 0x0714 */ Vec screen_outer[2][25];
    /* 0x096C */ s32 shell_prog0;
    /* 0x0970 */ s32 shell_prog1;
    /* 0x0974 */ s32 shell_prog2;
    /* 0x0978 */ s32 shell_prog3;
    /* 0x097C */ s32 shell_prog4;
    /* 0x0980 */ s32 shell_prog5;
    /* 0x0984 */ s32 shell_prog6;
    /* 0x0988 */ s32 shell_prog7;
    /* 0x098C */ s32 shell_rate;
    /* 0x0990 */ u8 shell_colors[8];
    /* 0x0998 */ u8 pad998[0xB78 - 0x998];
    /* 0x0B78 */ s32 prog40[40];
    /* 0x0C18 */ f32 spark_flicker;
    /* 0x0C1C */ s32 spark_rate;
    /* 0x0C20 */ s32 kc20;
    /* 0x0C24 */ s32 spark_spin;
    /* 0x0C28 */ f32 spark_radius;
    /* 0x0C2C */ f32 spark_scale_base;
    /* 0x0C30 */ f32 spark_scale_swing;
    /* 0x0C34 */ f32 spark_scale_wobble;
    /* 0x0C38 */ u8 spark_colors[8];
    /* 0x0C40 */ s32 spark_ncell;
    /* 0x0C44 */ f32 spark_tex_w;
    /* 0x0C48 */ f32 spark_tex_h;
    /* 0x0C4C */ s16 spark_cells[16];
    /* 0x0C6C */ u8 padc6c[0x126C - 0xC6C];
    /* 0x126C */ s32 prog128[128];
    /* 0x146C */ u8 pad146c[0x156C - 0x146C];
    /* 0x156C */ f32 orb_flicker;
    /* 0x1570 */ s32 orb_rate;
    /* 0x1574 */ s32 k1574;
    /* 0x1578 */ s32 orb_spin;
    /* 0x157C */ f32 orb_radius_base;
    /* 0x1580 */ f32 orb_radius_swing;
    /* 0x1584 */ f32 k1584;
    /* 0x1588 */ f32 orb_scale_base;
    /* 0x158C */ f32 orb_scale_swing;
    /* 0x1590 */ f32 orb_scale_wobble;
    /* 0x1594 */ u8 orb_color[4];
    /* 0x1598 */ s32 orb_ncell;
    /* 0x159C */ f32 orb_tex_w;
    /* 0x15A0 */ f32 orb_tex_h;
    /* 0x15A4 */ s16 orb_cells[16];
    /* 0x15C4 */ s32 k15c4;
    /* 0x15C8 */ s32 k15c8;
    /* 0x15CC */ s32 light_slot;
    /* 0x15D0 */ s32 light_flags;
    /* 0x15D4 */ u8 light_color[3];
} FxFnInit2Work;

static s32 fx_fn_init2e_p1(void* unused0, s32 unused1, FxFnInit2Work* w)
{
    u32 stream;
    s32 ring;
    s32 j;
    s32 ang;
    f32 radius;
    f32 zero;
    f32 base;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k38 = 0;
    w->frame = 0;
    w->stage = 0;
    w->k50 = 0x150;
    w->k54 = 0x800;
    w->k58 = 24.0f;
    w->k5c = 16.0f;
    w->fade_prog = 0;
    w->fade_rate = 0x400;
    w->k6c = 6.0f;
    w->k70 = 6.0f;
    w->k70 = 2.0f;
    w->c84[0] = 0xFF;
    w->c84[1] = 0xC0;
    w->c84[2] = 0xA0;
    w->c84[3] = 0x60;
    w->c84[4] = 0xFF;
    w->c84[5] = 0x60;
    w->c84[6] = 0x0;
    w->c84[7] = 0x60;
    w->k74 = 0x800;
    w->k78 = 1.04999995f;
    w->ka0 = 400.0f;
    w->ka4 = 20.0f;
    w->ka8 = 20.0f;
    w->grow_prog = 0;
    w->grown = 0;
    w->close_prog = 0;
    w->kac = w->ka0;
    w->cbc[0] = 0x80;
    w->cbc[1] = 0x70;
    w->cbc[2] = 0x50;
    w->cbc[3] = 0xFF;
    w->cbc[4] = 0x60;
    w->cbc[5] = 0x10;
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
    base = 400.0f;
    w->stream_radius = base;
    w->stream_width = 10.0f;
    w->stream_color[0] = 0xFF;
    w->stream_color[1] = 0xC0;
    w->stream_color[2] = 0x80;
    w->stream_color[3] = 0x60;
    zero = 0.0f;
    for (ring = 0; ring < 2; ring++) {
        radius = base + 200.0f * (f32)ring;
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
    w->spark_colors[1] = 0x40;
    w->spark_colors[2] = 0x20;
    w->spark_colors[3] = 0x18;
    w->spark_colors[4] = 8;
    w->spark_colors[5] = 0x10;
    w->spark_colors[6] = 0x14;
    w->spark_colors[7] = 0x80;
    w->spark_rate = 0x480;
    w->kc20 = 0x152;
    w->spark_spin = 0x50;
    w->spark_radius = 150.0f;
    w->spark_scale_base = 40.0f;
    w->spark_scale_swing = 80.0f;
    w->spark_scale_wobble = 40.0f;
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
    w->orb_radius_base = 10.0f;
    w->orb_radius_swing = 200.0f;
    w->k1584 = 1.0f;
    w->orb_scale_base = 2.0f;
    w->orb_scale_swing = 4.0f;
    w->orb_scale_wobble = 2.0f;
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
    w->light_color[1] = 0x30;
    w->light_color[2] = 0;
    return ret;
}
