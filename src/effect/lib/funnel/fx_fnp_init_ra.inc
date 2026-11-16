/*
 * Start state of the path funnel of the Ra effects (z164; fx_fnp_init_p1's fields with other textures, rates, sizes and
 * colours; the second helix takes fixed sizes 64, 2, 3 instead of the first one's times outer_scale). Parameters
 * (z164's are the defaults): RA_FA_* (z182 gives the second helix the first one's sizes). z182's start sets the two
 * segments' ring_grow/ring_radius in a loop over i with an `i == 0` if/else (equal values there); z164's start sets
 * them straight.
 */
#ifndef RA_FA_F104
#define RA_FA_F104 10.0f
#define RA_FA_F108 20.0f
#define RA_FA_F10C 15.0f
#define RA_FA_F110 30.0f
#define RA_FA_F184 240.0f
#define RA_FA_F188 10.0f
#define RA_FA_F18C 10.0f
#define RA_FA_H2A 64.0f
#define RA_FA_H2B 2.0f
#define RA_FA_H2C 3.0f
#endif

typedef struct FxFnPInitWork_ra {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padC[0x5C];
    /* 0x068 */ s32 cnt;
    /* 0x06C */ s32 cnt2;
    /* 0x070 */ s32 t;
    /* 0x074 */ s32 moving;
    /* 0x078 */ s32 seg;
    /* 0x07C */ s32 rate;
    /* 0x080 */ u8 pad80[0xC];
    /* 0x08C */ Vec far_end;
    /* 0x098 */ Vec near_end;
    /* 0x0A4 */ u8 padA4[0x30];
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ s32 stage;
    /* 0x0DC */ s32 nDC;
    /* 0x0E0 */ f32 flicker_scale;
    /* 0x0E4 */ f32 outer_scale;
    /* 0x0E8 */ s32 sweep_end;
    /* 0x0EC */ s32 sweep_end_rate;
    /* 0x0F0 */ s32 sweep_start;
    /* 0x0F4 */ s32 sweep_start_rate;
    /* 0x0F8 */ s32 ring_grow[2];
    /* 0x100 */ s32 ring_grow_rate;
    /* 0x104 */ struct {
        f32 a;
        f32 b;
    } ring_radius[2]; /* [ring].a, .b: the radii of its two circles */
    /* 0x114 */ u8 ring_centre_r;
    /* 0x115 */ u8 ring_centre_g;
    /* 0x116 */ u8 ring_centre_b;
    /* 0x117 */ u8 ring_alpha_a;
    /* 0x118 */ u8 ring_rim_r;
    /* 0x119 */ u8 ring_rim_g;
    /* 0x11A */ u8 ring_rim_b;
    /* 0x11B */ u8 ring_alpha_b;
    /* 0x11C */ s32 ring_fade;
    /* 0x120 */ s32 ring_fade_rate;
    /* 0x124 */ s32 ring_phase;
    /* 0x128 */ f32 f128;
    /* 0x12C */ f32 mesh_radius_base;
    /* 0x130 */ f32 mesh_radius;
    /* 0x134 */ s16 mesh_scroll_u;
    /* 0x136 */ s16 mesh_scroll_v;
    /* 0x138 */ s16 mesh_tex_w;
    /* 0x13A */ s16 mesh_tex_h;
    /* 0x13C */ s16 mesh_cell_u;
    /* 0x13E */ s16 mesh_cell_v;
    /* 0x140 */ u8 mesh_top_r;
    /* 0x141 */ u8 mesh_top_g;
    /* 0x142 */ u8 mesh_top_b;
    /* 0x143 */ u8 mesh_top_a;
    /* 0x144 */ u8 mesh_bottom_r;
    /* 0x145 */ u8 mesh_bottom_g;
    /* 0x146 */ u8 mesh_bottom_b;
    /* 0x147 */ u8 mesh_bottom_a;
    /* 0x148 */ f32 line_width_base;
    /* 0x14C */ f32 line_width;
    /* 0x150 */ f32 line_edge_scale;
    /* 0x154 */ s16 line_scroll_u;
    /* 0x156 */ s16 line_scroll_v;
    /* 0x158 */ s16 line_tex_w;
    /* 0x15A */ s16 line_tex_h;
    /* 0x15C */ s16 line_cell_u;
    /* 0x15E */ s16 line_cell_v;
    /* 0x160 */ u8 line_core_r;
    /* 0x161 */ u8 line_core_g;
    /* 0x162 */ u8 line_core_b;
    /* 0x163 */ u8 line_core_a;
    /* 0x164 */ u8 line_edge_r;
    /* 0x165 */ u8 line_edge_g;
    /* 0x166 */ u8 line_edge_b;
    /* 0x167 */ u8 line_edge_a;
    /* 0x168 */ s32 helix_grow[2];
    /* 0x170 */ s32 helix_grow_rate;
    /* 0x174 */ s32 helix_fade[2];
    /* 0x17C */ s32 helix_fade_rate;
    /* 0x180 */ s32 helix_spin;
    /* 0x184 */ f32 helix_amp_base;
    /* 0x188 */ f32 helix_width_a_base;
    /* 0x18C */ f32 helix_width_b_base;
    /* 0x190 */ f32 helix_amp[2];
    /* 0x198 */ f32 helix_width_a[2];
    /* 0x1A0 */ f32 helix_width_b[2];
    /* 0x1A8 */ u8 helix_colors[6][2];
    /* 0x1B4 */ u8 helix_alpha;
    /* 0x1B5 */ u8 b1B5;
    /* 0x1B6 */ s16 h1B6;
    /* 0x1B8 */ s16 h1B8;
    /* 0x1BA */ s16 h1BA;
    /* 0x1BC */ s16 h1BC;
    /* 0x1BE */ s16 h1BE;
    /* 0x1C0 */ s16 h1C0;
    /* 0x1C2 */ u8 pad1C2[0x2];
    /* 0x1C4 */ f32 lattice_radius;
    /* 0x1C8 */ f32 lattice_width;
    /* 0x1CC */ u8 lattice_inner_r0;
    /* 0x1CD */ u8 lattice_inner_r1;
    /* 0x1CE */ u8 lattice_inner_r2;
    /* 0x1CF */ u8 lattice_inner_r3;
    /* 0x1D0 */ u8 lattice_inner_r4;
    /* 0x1D1 */ u8 lattice_inner_g0;
    /* 0x1D2 */ u8 lattice_inner_g1;
    /* 0x1D3 */ u8 lattice_inner_g2;
    /* 0x1D4 */ u8 lattice_inner_g3;
    /* 0x1D5 */ u8 lattice_inner_g4;
    /* 0x1D6 */ u8 lattice_inner_b0;
    /* 0x1D7 */ u8 lattice_inner_b1;
    /* 0x1D8 */ u8 lattice_inner_b2;
    /* 0x1D9 */ u8 lattice_inner_b3;
    /* 0x1DA */ u8 lattice_inner_b4;
    /* 0x1DB */ u8 lattice_outer_r0;
    /* 0x1DC */ u8 lattice_outer_r1;
    /* 0x1DD */ u8 lattice_outer_r2;
    /* 0x1DE */ u8 lattice_outer_r3;
    /* 0x1DF */ u8 lattice_outer_r4;
    /* 0x1E0 */ u8 lattice_outer_g0;
    /* 0x1E1 */ u8 lattice_outer_g1;
    /* 0x1E2 */ u8 lattice_outer_g2;
    /* 0x1E3 */ u8 lattice_outer_g3;
    /* 0x1E4 */ u8 lattice_outer_g4;
    /* 0x1E5 */ u8 lattice_outer_b0;
    /* 0x1E6 */ u8 lattice_outer_b1;
    /* 0x1E7 */ u8 lattice_outer_b2;
    /* 0x1E8 */ u8 lattice_outer_b3;
    /* 0x1E9 */ u8 lattice_outer_b4;
    /* 0x1EA */ u8 lattice_alpha0;
    /* 0x1EB */ u8 lattice_alpha1;
    /* 0x1EC */ u8 lattice_alpha2;
    /* 0x1ED */ u8 lattice_alpha3;
    /* 0x1EE */ u8 lattice_alpha4;
    /* 0x1EF */ u8 pad1EF[0x1];
    /* 0x1F0 */ s32 lattice_phase;
    /* 0x1F4 */ s32 lattice_prog0;
    /* 0x1F8 */ s32 lattice_prog1;
    /* 0x1FC */ s32 lattice_prog2;
    /* 0x200 */ s32 lattice_prog3;
    /* 0x204 */ s32 lattice_prog4;
    /* 0x208 */ s32 lattice_rate;
    /* 0x20C */ s32 light_lv;
    /* 0x210 */ s32 light_slot;
    /* 0x214 */ s32 light_flags;
    /* 0x218 */ u8 light_r;
    /* 0x219 */ u8 light_g;
    /* 0x21A */ u8 light_b;
} FxFnPInitWork_ra;

static s32 fx_fnp_init_ra(FxOrb64Ctl* ctl, s32 cmd, FxFnPInitWork_ra* w)
{
    FxWaveCtl* wc = (FxWaveCtl*)ctl;
    s32 ret;
    s32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    wc->scale.x = 1.0f;
    wc->scale.y = 1.0f;
    wc->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->nDC = -1;
    w->near_end = ctl->src;
    w->far_end = ctl->dir;
    w->cnt = 0;
    w->cnt2 = 0;
    w->t = 0;
    w->moving = 0;
    w->rate = 0x200;
    w->seg = 0;
    w->outer_scale = 1.5f;
    w->sweep_end = 0;
    w->sweep_end_rate = 0x800;
    w->sweep_start = 0;
    w->sweep_start_rate = 0x800;
    w->flicker_scale = 1.10000002f;
#ifdef RA_FA_SAME_HELIX
    for (i = 0; i < 2; i++) {
        w->ring_grow[i] = 0;
        if (i == 0) {
            w->ring_radius[i].a = RA_FA_F104;
            w->ring_radius[i].b = RA_FA_F108;
        } else {
            w->ring_radius[i].a = RA_FA_F10C;
            w->ring_radius[i].b = RA_FA_F110;
        }
    }
#else
    w->ring_grow[0] = 0;
    w->ring_radius[0].a = RA_FA_F104;
    w->ring_radius[0].b = RA_FA_F108;
    w->ring_grow[1] = 0;
    w->ring_radius[1].a = RA_FA_F10C;
    w->ring_radius[1].b = RA_FA_F110;
#endif
    w->ring_grow_rate = 0x300;
    w->ring_fade = 0x4000;
    w->ring_fade_rate = 0x400;
    w->ring_centre_r = 0xFF;
    w->ring_centre_g = 0xA0;
    w->ring_centre_b = 0xA0;
    w->ring_alpha_a = 0xFF;
    w->ring_rim_r = 0xFF;
    w->ring_rim_g = 0x40;
    w->ring_rim_b = 0;
    w->ring_alpha_b = 0x80;
    w->ring_phase = 0x80;
    w->f128 = 128.0f;
    w->mesh_radius_base = 10.0f;
    w->mesh_radius = w->mesh_radius_base;
    w->mesh_scroll_u = 1;
    w->mesh_scroll_v = 0x10;
    w->mesh_tex_w = 0x80;
    w->mesh_tex_h = 0x80;
    w->mesh_cell_u = (((s16) w->mesh_tex_w / 8) * 2);
    w->mesh_cell_v = (((s16) w->mesh_tex_h / 8) * 2);
    w->mesh_top_r = 0x80;
    w->mesh_top_g = 0x40;
    w->mesh_top_b = 0;
    w->mesh_top_a = 0x80;
    w->mesh_bottom_r = 0x80;
    w->mesh_bottom_g = 0x40;
    w->mesh_bottom_b = 0;
    w->mesh_bottom_a = 0x80;
    w->line_width_base = 6.0f;
    w->line_width = w->line_width_base;
    w->line_edge_scale = 3.0f;
    w->line_scroll_u = 1;
    w->line_scroll_v = 0x10;
    w->line_tex_w = 0x80;
    w->line_tex_h = 0x80;
    w->line_cell_u = 0;
    w->line_cell_v = 0;
    w->line_core_r = 0x60;
    w->line_core_g = 0x50;
    w->line_core_b = 0x50;
    w->line_core_a = 0x80;
    w->line_edge_r = 0xFF;
    w->line_edge_g = 0x40;
    w->line_edge_b = 0;
    w->line_edge_a = 0x80;
    w->helix_amp_base = RA_FA_F184;
    w->helix_width_a_base = RA_FA_F188;
    w->helix_width_b_base = RA_FA_F18C;
    for (i = 0; i < 2; i++) {
        w->helix_fade[i] = 0x4000;
        w->helix_grow[i] = 0;
#ifdef RA_FA_SAME_HELIX
        w->helix_amp[i] = w->helix_amp_base;
        w->helix_width_a[i] = w->helix_width_a_base;
        w->helix_width_b[i] = w->helix_width_b_base;
#else
        if (i == 0) {
            w->helix_amp[i] = w->helix_amp_base;
            w->helix_width_a[i] = w->helix_width_a_base;
            w->helix_width_b[i] = w->helix_width_b_base;
        } else {
            w->helix_amp[i] = RA_FA_H2A;
            w->helix_width_a[i] = RA_FA_H2B;
            w->helix_width_b[i] = RA_FA_H2C;
        }
#endif
        w->helix_colors[0][i] = 0x80;
        w->helix_colors[1][i] = 0x70;
        w->helix_colors[2][i] = 0x70;
        w->helix_colors[3][i] = 0xFF;
        w->helix_colors[4][i] = 0x60;
        w->helix_colors[5][i] = 0x10;
    }
    w->b1B5 = 0x80;
    w->helix_alpha = w->b1B5;
    w->helix_grow_rate = 0x1000;
    w->helix_fade_rate = 0x400;
    w->helix_spin = 0x100;
    w->h1B6 = 0x80;
    w->h1B8 = 0x80;
    w->h1BA = 0;
    w->h1BC = 0;
    w->h1BE = 0x20;
    w->h1C0 = 0x20;
    w->lattice_prog0 = 0;
    w->lattice_inner_r0 = 0x80;
    w->lattice_inner_g0 = 0x40;
    w->lattice_inner_b0 = 0x30;
    w->lattice_outer_r0 = 0xFF;
    w->lattice_outer_g0 = 0x60;
    w->lattice_outer_b0 = 0x10;
    w->lattice_alpha0 = 0x80;
    w->lattice_prog1 = 0;
    w->lattice_inner_r1 = 0x80;
    w->lattice_inner_g1 = 0x40;
    w->lattice_inner_b1 = 0x30;
    w->lattice_outer_r1 = 0xFF;
    w->lattice_outer_g1 = 0x60;
    w->lattice_outer_b1 = 0x10;
    w->lattice_alpha1 = 0x80;
    w->lattice_prog2 = 0;
    w->lattice_inner_r2 = 0x80;
    w->lattice_inner_g2 = 0x40;
    w->lattice_inner_b2 = 0x30;
    w->lattice_outer_r2 = 0xFF;
    w->lattice_outer_g2 = 0x60;
    w->lattice_outer_b2 = 0x10;
    w->lattice_alpha2 = 0x80;
    w->lattice_prog3 = 0;
    w->lattice_inner_r3 = 0x80;
    w->lattice_inner_g3 = 0x40;
    w->lattice_inner_b3 = 0x30;
    w->lattice_outer_r3 = 0xFF;
    w->lattice_outer_g3 = 0x60;
    w->lattice_outer_b3 = 0x10;
    w->lattice_alpha3 = 0x80;
    w->lattice_prog4 = 0;
    w->lattice_inner_r4 = 0x80;
    w->lattice_inner_g4 = 0x40;
    w->lattice_inner_b4 = 0x30;
    w->lattice_outer_r4 = 0xFF;
    w->lattice_outer_g4 = 0x60;
    w->lattice_outer_b4 = 0x10;
    w->lattice_alpha4 = 0x80;
    w->lattice_radius = 400.0f;
    w->lattice_width = 40.0f;
    w->lattice_phase = 0x555;
    w->lattice_rate = 0x300;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_r = 0xFF;
    w->light_g = 0x80;
    w->light_b = 0x10;
    return ret;
}
