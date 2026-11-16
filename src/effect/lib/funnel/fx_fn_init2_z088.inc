/*
 * z088's copy of b002's fx_fn_init2_r1 (fn_24_6D0): the start of the funnel's second part, with other settings for the
 * 40 orbs and 128 motes in mode 0 (rate 0x280, radius 32, colours 0x28/0x20/0x18, the motes at rate 0x487 and sizes
 * 8/48/8) and b002's otherwise. The mode is a fourth parameter: _unresolved passes 0 at the start and 1 when it
 * restarts the part at frame 0x37.
 */
/*
 * Start state of the second part of the funnel effect (b000, b172, b173; the part fx_fn_update2 runs): loads five
 * textures (the result is 5 when one is missing, else 0), sets the stage, the sizes, rates and colours of the
 * sparks, the orbiting streams and the model shells, and fills the progress tables: 64 sparks (point k starts
 * at -k * 0x4000 / 64), two rings of 25 points (radius 64 and 84; the second table pair is 1.3 and 0.7 times
 * larger), eight shells, 40 streams and 128 motes.
 */
typedef struct FxFnInit2Work_z088 {
    /* 0x000 */ GameTexBuf* tex[5];
    /* 0x014 */ u8 pad14[0x4C];
    /* 0x060 */ s32 k38;
    /* 0x064 */ s32 frame;
    /* 0x068 */ s32 stage;
    /* 0x06C */ u8 pad6C[0xC];
    /* 0x078 */ s32 k50;
    /* 0x07C */ s32 k54;
    /* 0x080 */ f32 k58;
    /* 0x084 */ f32 k5c;
    /* 0x088 */ u8 pad88[0xC];
    /* 0x094 */ f32 k6c;
    /* 0x098 */ f32 k70;
    /* 0x09C */ s32 k74;
    /* 0x0A0 */ f32 k78;
    /* 0x0A4 */ s32 fade_prog;
    /* 0x0A8 */ s32 fade_rate;
    /* 0x0AC */ u8 c84[8];
    /* 0x0B4 */ s32 grow_prog;
    /* 0x0B8 */ s32 grow_rate;
    /* 0x0BC */ s16 grown;
    /* 0x0BE */ u8 padBE[0x2];
    /* 0x0C0 */ s32 close_prog;
    /* 0x0C4 */ s32 k9c;
    /* 0x0C8 */ f32 ka0;
    /* 0x0CC */ f32 ka4;
    /* 0x0D0 */ f32 ka8;
    /* 0x0D4 */ f32 kac;
    /* 0x0D8 */ s16 hb0[6];
    /* 0x0E4 */ u8 cbc[8];
    /* 0x0EC */ s32 prog64[64];
    /* 0x1EC */ s32 lap64[64];
    /* 0x2EC */ s32 stream_rate;
    /* 0x2F0 */ s32 stream_step;
    /* 0x2F4 */ f32 stream_radius;
    /* 0x2F8 */ f32 stream_width;
    /* 0x2FC */ u8 stream_color[4];
    /* 0x300 */ s32 screen_flag;
    /* 0x304 */ u8 pad304[0x1E0];
    /* 0x4E4 */ Vec screen_inner[2][25];
    /* 0x73C */ Vec screen_outer[2][25];
    /* 0x994 */ s32 shell_prog0;
    /* 0x998 */ s32 shell_prog1;
    /* 0x99C */ s32 shell_prog2;
    /* 0x9A0 */ s32 shell_prog3;
    /* 0x9A4 */ s32 shell_prog4;
    /* 0x9A8 */ s32 shell_prog5;
    /* 0x9AC */ s32 shell_prog6;
    /* 0x9B0 */ s32 shell_prog7;
    /* 0x9B4 */ s32 shell_rate;
    /* 0x9B8 */ u8 shell_colors[8];
    /* 0x9C0 */ u8 pad9C0[0x1E0];
    /* 0xBA0 */ s32 prog40[40];
    /* 0xC40 */ f32 spark_flicker;
    /* 0xC44 */ s32 spark_rate;
    /* 0xC48 */ s32 kc20;
    /* 0xC4C */ s32 spark_spin;
    /* 0xC50 */ f32 spark_radius;
    /* 0xC54 */ f32 spark_scale_base;
    /* 0xC58 */ f32 spark_scale_swing;
    /* 0xC5C */ f32 spark_scale_wobble;
    /* 0xC60 */ u8 spark_colors[8];
    /* 0xC68 */ s32 spark_ncell;
    /* 0xC6C */ f32 spark_tex_w;
    /* 0xC70 */ f32 spark_tex_h;
    /* 0xC74 */ s16 spark_cells[16];
    /* 0xC94 */ u8 padC94[0x600];
    /* 0x1294 */ s32 prog128[128];
    /* 0x1494 */ u8 pad1494[0x100];
    /* 0x1594 */ f32 orb_flicker;
    /* 0x1598 */ s32 orb_rate;
    /* 0x159C */ s32 k1574;
    /* 0x15A0 */ s32 orb_spin;
    /* 0x15A4 */ f32 orb_radius_base;
    /* 0x15A8 */ f32 orb_radius_swing;
    /* 0x15AC */ f32 k1584;
    /* 0x15B0 */ f32 orb_scale_base;
    /* 0x15B4 */ f32 orb_scale_swing;
    /* 0x15B8 */ f32 orb_scale_wobble;
    /* 0x15BC */ u8 orb_color[4];
    /* 0x15C0 */ s32 orb_ncell;
    /* 0x15C4 */ f32 orb_tex_w;
    /* 0x15C8 */ f32 orb_tex_h;
    /* 0x15CC */ s16 orb_cells[16];
    /* 0x15EC */ s32 k15c4;
    /* 0x15F0 */ s32 k15c8;
    /* 0x15F4 */ s32 light_slot;
    /* 0x15F8 */ s32 light_flags;
    /* 0x15FC */ u8 light_color[3];
} FxFnInit2Work_z088;

static s32 fx_fn_init2_z088(void* unused0, s32 unused1, FxFnInit2Work_z088* w, s32 mode)
{
    u32 stream;
    s32 ring;
    s32 j;
    s32 ang;
    f32 radius;
    f32 zero;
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
    w->k6c = 3.0f;
    w->k70 = 3.0f;
    w->k70 = 2.0f;
    w->c84[0] = 0xFF;
    w->c84[1] = 0xB0;
    w->c84[2] = 0xB0;
    w->c84[3] = 0x60;
    w->c84[4] = 0xFF;
    w->c84[5] = 0x40;
    w->c84[6] = 0x40;
    w->c84[7] = 0x60;
    w->k74 = 0x800;
    w->k78 = 1.04999995f;
    w->ka0 = 40.0f;
    w->ka4 = 1.0f;
    w->ka8 = 2.0f;
    w->grow_prog = 0;
    w->grown = 0;
    w->close_prog = 0;
    w->kac = w->ka0;
    w->cbc[0] = 0x80;
    w->cbc[1] = 0x70;
    w->cbc[2] = 0x70;
    w->cbc[3] = 0xFF;
    w->cbc[4] = 0x40;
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
    w->stream_radius = 60.0f;
    w->stream_width = 0.5f;
    w->stream_color[0] = 0x80;
    w->stream_color[1] = 0x80;
    w->stream_color[2] = 0x80;
    w->stream_color[3] = 0x60;
    zero = 0.0f;
    for (ring = 0; ring < 2; ring++) {
        radius = 64.0f + 20.0f * (f32)ring;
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
    w->shell_colors[0] = 0;
    w->shell_colors[2] = 0x80;
    w->shell_colors[4] = 0x80;
    w->shell_colors[6] = 0;
    w->shell_colors[1] = 0xC0;
    w->shell_colors[3] = 0xD0;
    w->shell_colors[5] = 0xFF;
    w->shell_colors[7] = 0x80;
    if (mode == 0) {
        for (stream = 0; stream < 40; stream++) {
            w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
        }
        w->spark_flicker = 0.0f;
        w->spark_colors[0] = 0x50;
        w->spark_colors[1] = 0x68;
        w->spark_colors[2] = 0x80;
        w->spark_colors[3] = 0x28;
        w->spark_colors[4] = 0x20;
        w->spark_colors[5] = 0x18;
        w->spark_colors[6] = 0x10;
        w->spark_colors[7] = 0x80;
        w->spark_rate = 0x280;
        w->kc20 = 0x152;
        w->spark_spin = 0x50;
        w->spark_radius = 32.0f;
        w->spark_scale_base = 8.0f;
        w->spark_scale_swing = 10.0f;
        w->spark_scale_wobble = 3.0f;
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
        w->orb_radius_base = 8.0f;
        w->orb_radius_swing = 48.0f;
        w->k1584 = 8.0f;
        w->orb_scale_base = 1.0f;
        w->orb_scale_swing = 0.5f;
        w->orb_scale_wobble = 1.0f;
        w->orb_ncell = 1;
        w->orb_tex_w = 128.0f;
        w->orb_tex_h = 64.0f;
        w->orb_cells[0] = 0x20;
        w->orb_cells[4] = 0x20;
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
    } else {
        for (stream = 0; stream < 40; stream++) {
            w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
        }
        w->spark_flicker = 0.0f;
        w->spark_colors[0] = 0x50;
        w->spark_colors[1] = 0x68;
        w->spark_colors[2] = 0x80;
        w->spark_colors[3] = 0x10;
        w->spark_colors[4] = 0x10;
        w->spark_colors[5] = 0x10;
        w->spark_colors[6] = 0x10;
        w->spark_colors[7] = 0x80;
        w->spark_rate = 0x580;
        w->kc20 = 0x152;
        w->spark_spin = 0x50;
        w->spark_radius = 20.0f;
        w->spark_scale_base = 8.0f;
        w->spark_scale_swing = 8.0f;
        w->spark_scale_wobble = 3.0f;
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
        w->orb_rate = 0x587;
        w->k1574 = 0x152;
        w->orb_spin = 0x100;
        w->orb_radius_base = 1.0f;
        w->orb_radius_swing = 30.0f;
        w->k1584 = 2.0f;
        w->orb_scale_base = 1.0f;
        w->orb_scale_swing = 0.5f;
        w->orb_scale_wobble = 1.0f;
        w->orb_ncell = 1;
        w->orb_tex_w = 128.0f;
        w->orb_tex_h = 64.0f;
        w->orb_cells[0] = 0x20;
        w->orb_cells[4] = 0x20;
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
    }
    w->k15c4 = 0;
    w->k15c8 = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_color[0] = 0xFF;
    w->light_color[1] = 0x20;
    w->light_color[2] = 0;
    return ret;
}
