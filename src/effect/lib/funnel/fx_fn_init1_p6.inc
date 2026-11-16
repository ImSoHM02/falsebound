/* Patched from fx_fn_init1: same layout, other start values. */
/*
 * Start state of the first part of the funnel effect (b000, b172, b173; the part fx_fn_update runs): loads three
 * textures (the result is 5 when one is missing, else 0), resets the effect scale, and sets the constants of the
 * five parts (rings, line, mesh, helices, lattice): sizes, rates, colours and texture cells, with the two ring
 * records (+0xFC / +0x108 and the paired floats and colour bytes) filled in a loop.
 */
#ifndef FX_FN_INIT1_WORK
#define FX_FN_INIT1_WORK
typedef struct FxFnInit1Work {
    /* 0x0000 */ GameTexBuf* tex[3];
    /* 0x000C */ u8 padc[0x44];
    /* 0x0050 */ s32 frame;
    /* 0x0054 */ s32 stage;
    /* 0x0058 */ s32 k58;
    /* 0x005C */ f32 flicker_scale;
    /* 0x0060 */ u8 pad60[0x18];
    /* 0x0078 */ f32 outer_scale;
    /* 0x007C */ s32 sweep_end;
    /* 0x0080 */ s32 sweep_end_rate;
    /* 0x0084 */ s32 sweep_start;
    /* 0x0088 */ s32 sweep_start_rate;
    /* 0x008C */ s32 ring_grow0;
    /* 0x0090 */ s32 ring_grow1;
    /* 0x0094 */ s32 ring_grow_rate;
    /* 0x0098 */ f32 ring_radius00;
    /* 0x009C */ f32 ring_radius01;
    /* 0x00A0 */ f32 ring_radius10;
    /* 0x00A4 */ f32 ring_radius11;
    /* 0x00A8 */ u8 ring_colors[8];
    /* 0x00B0 */ s32 ring_fade;
    /* 0x00B4 */ s32 ring_fade_rate;
    /* 0x00B8 */ s32 ring_phase;
    /* 0x00BC */ f32 kbc;
    /* 0x00C0 */ f32 mesh_radius_base;
    /* 0x00C4 */ f32 mesh_radius;
    /* 0x00C8 */ s16 mesh_uv[6];
    /* 0x00D4 */ u8 mesh_colors[8];
    /* 0x00DC */ f32 line_width_base;
    /* 0x00E0 */ f32 line_width;
    /* 0x00E4 */ f32 line_edge_scale;
    /* 0x00E8 */ s16 line_uv[6];
    /* 0x00F4 */ u8 line_colors[8];
    /* 0x00FC */ s32 helix_grow[2];
    /* 0x0104 */ s32 helix_grow_rate;
    /* 0x0108 */ s32 helix_fade[2];
    /* 0x0110 */ s32 helix_fade_rate;
    /* 0x0114 */ s32 helix_spin;
    /* 0x0118 */ f32 helix_amp_base;
    /* 0x011C */ f32 helix_width_a_base;
    /* 0x0120 */ f32 helix_width_b_base;
    /* 0x0124 */ f32 helix_amp[2];
    /* 0x012C */ f32 helix_width_a[2];
    /* 0x0134 */ f32 helix_width_b[2];
    /* 0x013C */ u8 helix_head_r[2];
    /* 0x013E */ u8 helix_head_g[2];
    /* 0x0140 */ u8 helix_head_b[2];
    /* 0x0142 */ u8 helix_tail_r[2];
    /* 0x0144 */ u8 helix_tail_g[2];
    /* 0x0146 */ u8 helix_tail_b[2];
    /* 0x0148 */ u8 helix_alpha;
    /* 0x0149 */ u8 k149;
    /* 0x014A */ s16 h14a[6];
    /* 0x0156 */ u8 pad156[0x2];
    /* 0x0158 */ f32 lattice_radius;
    /* 0x015C */ f32 lattice_width;
    /* 0x0160 */ u8 lattice_colors[35];
    /* 0x0183 */ u8 pad183[0x1];
    /* 0x0184 */ s32 lattice_phase;
    /* 0x0188 */ s32 lattice_prog0;
    /* 0x018C */ s32 lattice_prog1;
    /* 0x0190 */ s32 lattice_prog2;
    /* 0x0194 */ s32 lattice_prog3;
    /* 0x0198 */ s32 lattice_prog4;
    /* 0x019C */ s32 lattice_rate;
    /* 0x01A0 */ s32 light_lv;
    /* 0x01A4 */ s32 light_slot;
    /* 0x01A8 */ s32 light_flags;
    /* 0x01AC */ u8 light_color[3];
} FxFnInit1Work;
#endif

static s32 fx_fn_init1_p6(FxWaveCtl* ctl, s32 unused1, FxFnInit1Work* w)
{
    s32 i;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->k58 = -1;
    w->outer_scale = 1.5f;
    w->sweep_end = 0;
    w->sweep_end_rate = 0x800;
    w->sweep_start = 0;
    w->sweep_start_rate = 0x800;
    w->flicker_scale = 1.10000002f;
    w->ring_grow0 = 0;
    w->ring_grow1 = 0;
    w->ring_radius00 = 60.0f;
    w->ring_radius01 = 120.0f;
    w->ring_radius10 = 60.0f;
    w->ring_radius11 = 120.0f;
    w->ring_grow_rate = 0x300;
    w->ring_fade = 0x4000;
    w->ring_fade_rate = 0x400;
    w->ring_colors[0] = 0xFF;
    w->ring_colors[1] = 0xA0;
    w->ring_colors[2] = 0xA0;
    w->ring_colors[3] = 0xFF;
    w->ring_colors[4] = 0xFF;
    w->ring_colors[5] = 0x40;
    w->ring_colors[6] = 0x0;
    w->ring_colors[7] = 0x80;
    w->ring_phase = 0x80;
    w->kbc = 128.0f;
    w->mesh_radius_base = 12.0f;
    w->mesh_radius = w->mesh_radius_base;
    w->mesh_uv[0] = 1;
    w->mesh_uv[1] = 0x10;
    w->mesh_uv[2] = 0x40;
    w->mesh_uv[3] = 0x40;
    w->mesh_uv[4] = (s16) ((w->mesh_uv[2] / 8) * 2);
    w->mesh_uv[5] = (s16) ((w->mesh_uv[3] / 8) * 2);
    w->mesh_colors[0] = 0x80;
    w->mesh_colors[1] = 0x40;
    w->mesh_colors[2] = 0x0;
    w->mesh_colors[3] = 0x80;
    w->mesh_colors[4] = 0x80;
    w->mesh_colors[5] = 0x40;
    w->mesh_colors[6] = 0x0;
    w->mesh_colors[7] = 0x80;
    w->line_width_base = 5.0f;
    w->line_width = w->line_width_base;
    w->line_edge_scale = 3.0f;
    w->line_uv[0] = 1;
    w->line_uv[1] = 0x10;
    w->line_uv[2] = 0x80;
    w->line_uv[3] = 0x80;
    w->line_uv[4] = 0;
    w->line_uv[5] = 0;
    w->line_colors[0] = 0x60;
    w->line_colors[1] = 0x50;
    w->line_colors[2] = 0x50;
    w->line_colors[3] = 0x80;
    w->line_colors[4] = 0xFF;
    w->line_colors[5] = 0x40;
    w->line_colors[6] = 0x0;
    w->line_colors[7] = 0x80;
    w->helix_amp_base = 400.0f;
    w->helix_width_a_base = 20.0f;
    w->helix_width_b_base = 20.0f;
    for (i = 0; i < 2; i++) {
        w->helix_fade[i] = 0x4000;
        w->helix_grow[i] = 0;
        if (i == 0) {
            w->helix_amp[i] = w->helix_amp_base;
            w->helix_width_a[i] = w->helix_width_a_base;
            w->helix_width_b[i] = w->helix_width_b_base;
        } else {
            w->helix_amp[i] = w->helix_amp_base * w->outer_scale;
            w->helix_width_a[i] = w->helix_width_a_base * w->outer_scale;
            w->helix_width_b[i] = w->helix_width_b_base * w->outer_scale;
        }
        w->helix_head_r[i] = 0x80;
        w->helix_head_g[i] = 0x70;
        w->helix_head_b[i] = 0x70;
        w->helix_tail_r[i] = 0xFF;
        w->helix_tail_g[i] = 0x60;
        w->helix_tail_b[i] = 0x10;
    }
    w->k149 = 0x80;
    w->helix_alpha = w->k149;
    w->helix_grow_rate = 0x1000;
    w->helix_fade_rate = 0x400;
    w->helix_spin = 0x200;
    w->h14a[0] = 0x80;
    w->h14a[1] = 0x80;
    w->h14a[2] = 0;
    w->h14a[3] = 0;
    w->h14a[4] = 0x20;
    w->h14a[5] = 0x20;
    w->lattice_prog0 = 0;
    w->lattice_colors[0] = 0x80;
    w->lattice_colors[5] = 0x40;
    w->lattice_colors[10] = 0x30;
    w->lattice_colors[15] = 0xFF;
    w->lattice_colors[20] = 0x60;
    w->lattice_colors[25] = 0x10;
    w->lattice_colors[30] = 0x80;
    w->lattice_prog1 = 0;
    w->lattice_colors[1] = 0x80;
    w->lattice_colors[6] = 0x40;
    w->lattice_colors[11] = 0x30;
    w->lattice_colors[16] = 0xFF;
    w->lattice_colors[21] = 0x60;
    w->lattice_colors[26] = 0x10;
    w->lattice_colors[31] = 0x80;
    w->lattice_prog2 = 0;
    w->lattice_colors[2] = 0x80;
    w->lattice_colors[7] = 0x40;
    w->lattice_colors[12] = 0x30;
    w->lattice_colors[17] = 0xFF;
    w->lattice_colors[22] = 0x60;
    w->lattice_colors[27] = 0x10;
    w->lattice_colors[32] = 0x80;
    w->lattice_prog3 = 0;
    w->lattice_colors[3] = 0x80;
    w->lattice_colors[8] = 0x40;
    w->lattice_colors[13] = 0x30;
    w->lattice_colors[18] = 0xFF;
    w->lattice_colors[23] = 0x60;
    w->lattice_colors[28] = 0x10;
    w->lattice_colors[33] = 0x80;
    w->lattice_prog4 = 0;
    w->lattice_colors[4] = 0x80;
    w->lattice_colors[9] = 0x40;
    w->lattice_colors[14] = 0x30;
    w->lattice_colors[19] = 0xFF;
    w->lattice_colors[24] = 0x60;
    w->lattice_colors[29] = 0x10;
    w->lattice_colors[34] = 0x80;
    w->lattice_radius = 500.0f;
    w->lattice_width = 30.0f;
    w->lattice_phase = 0x555;
    w->lattice_rate = 0x300;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_color[0] = 0xFF;
    w->light_color[1] = 0x80;
    w->light_color[2] = 0x10;
    return ret;
}
