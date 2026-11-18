/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Work areas of the effect bodies written in the fourth C run (src/effect/lib, docs/effect-lib.md): lattices of
 * points that a `place` body fills every frame, and the effects built on them. Only the fields the bodies read
 * are named.
 */
#ifndef EFFECT_LIB_FXMESH_H
#define EFFECT_LIB_FXMESH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The caller's block of the grid effects: only the centre at +0x74 is read. */
typedef struct FxGridTop {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec src;
    /* 0x044 */ Vec p2;
    /* 0x050 */ u8 pad50[0x74 - 0x50];
    /* 0x074 */ Vec center;
    /* 0x080 */ u8 pad80[0x230 - 0x80];
    /* 0x230 */ Mtx view;
    /* 0x260 */ u8 pad260[0x2CC - 0x260];
    /* 0x2CC */ s32 running;
} FxGridTop;

/*
 * Work area of the 24 x 16 grid effect (b012 family): 24 rows, each with 16 points that have two progress
 * counters (`prog_a`, restarted from the row's counter while `prog_b` is negative).
 */
typedef struct FxGridWork {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x40 - 8];
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 mode;           /* 0xFFFF: stopping at the end, 0x10000: finished */
    /* 0x048 */ s32 stage;          /* 1 once the first mote is far enough */
    /* 0x04C */ u8 pad4C[0x54 - 0x4C];
    /* 0x054 */ Vec start[64];
    /* 0x354 */ Vec end[64];
    /* 0x654 */ s32 mote_prog[64];
    /* 0x754 */ s32 mote_rate;
    /* 0x758 */ u8 pad758[0x77C - 0x758];
    /* 0x77C */ s32 row_prog[24];
    /* 0x7DC */ s32 row_rate;
    /* 0x7E0 */ f32 row_k;
    /* 0x7E4 */ f32 row_m;
    /* 0x7E8 */ f32 row_y;
    /* 0x7EC */ f32 row_dy;
    /* 0x7F0 */ u8 row_color[3];
    /* 0x7F3 */ u8 row_alpha;
    /* 0x7F4 */ s32 prog_a[24][16];
    /* 0xDF4 */ s32 prog_b[24][16];
    /* 0x13F4 */ s32 grid_rate;
    /* 0x13F8 */ f32 g_r;
    /* 0x13FC */ f32 g_y;
    /* 0x1400 */ u8 g_color[3];
    /* 0x1403 */ u8 g_alpha;
} FxGridWork;

typedef struct FxGridScratch {
    /* 0x000 */ u8 pad0[0x480];
    /* 0x480 */ Vec row_pos[24];
    /* 0x5A0 */ f32 row_y[24];
    /* 0x600 */ u8 row_alpha[24];
    /* 0x618 */ Vec pos[24][16];
    /* 0x1818 */ f32 y[24][16];
    /* 0x1E18 */ u8 alpha[24][16];
} FxGridScratch;

/* b012 family: the motes' and sprites' views of the grid effect's work area (see fx_motes64_place,
 * fx_sprites64_draw). */
typedef struct FxMotes64Host {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
    /* 0x44 */ Vec p2;
} FxMotes64Host;

typedef struct FxMotes64Work {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ s32 mode;
    /* 0x050 */ u8 pad50[4];
    /* 0x054 */ Vec start[64];
    /* 0x354 */ Vec end[64];
    /* 0x654 */ s32 prog[64];
    /* 0x754 */ u8 pad754[4];
    /* 0x758 */ f32 kA;
    /* 0x75C */ f32 kB;
    /* 0x760 */ f32 kC;
    /* 0x764 */ u8 pad764[0x773 - 0x764];
    /* 0x773 */ u8 amax1;
    /* 0x774 */ u8 pad774[3];
    /* 0x777 */ u8 amax2;
} FxMotes64Work;

typedef struct FxMotes64Scratch {
    /* 0x000 */ Vec pts[64];
    /* 0x300 */ f32 size[64];
    /* 0x400 */ u8 alpha1[64];
    /* 0x440 */ u8 alpha2[64];
} FxMotes64Scratch;

typedef struct FxSprites64Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[4];
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padc[0x654 - 0xC];
    /* 0x654 */ s32 prog[64];
    /* 0x754 */ u8 pad754[0x770 - 0x754];
    /* 0x770 */ u8 col[3];
} FxSprites64Work;

typedef struct FxSprites64Scratch {
    /* 0x000 */ Vec pts[64];
    /* 0x300 */ f32 size[64];
    /* 0x400 */ u8 alpha[64];
} FxSprites64Scratch;

/*
 * Work area and scratch of the 128-orb effect with two glow layers (b001 family, fx_orbs3_draw): per orb a
 * progress counter, a position, a size and two alpha values (the second layer has its own colour, scaled
 * by the alpha over a maximum).
 */
typedef struct FxOrbs3Work {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ GameTexBuf* tex0;
    /* 0x0008 */ GameTexBuf* tex1;
    /* 0x000C */ u8 padC[0x4C - 0xC];
    /* 0x004C */ s32 step;
    /* 0x0050 */ u8 pad50[0x2708 - 0x50];
    /* 0x2708 */ s32 prog[128];
    /* 0x2908 */ u8 pad2908[0x2A14 - 0x2908];
    /* 0x2A14 */ s32 spin;
    /* 0x2A18 */ u8 pad2A18[0x2A28 - 0x2A18];
    /* 0x2A28 */ u8 col1[3];
    /* 0x2A2B */ u8 pad2A2B;
    /* 0x2A2C */ u8 col2[3];
    /* 0x2A2F */ u8 col2_max;
} FxOrbs3Work;

typedef struct FxOrbs3Scratch {
    /* 0x0000 */ u8 pad0[0x2DD0];
    /* 0x2DD0 */ Vec pos[128];
    /* 0x33D0 */ f32 size[128];
    /* 0x35D0 */ u8 alpha1[128];
    /* 0x3650 */ u8 alpha2[128];
} FxOrbs3Scratch;

/*
 * Work area and scratch of the chain effect (b001 family: up to 4 chains of 16 points that grow from a start
 * point towards a common end point; fx_chain_place fills the scratch, fx_chain_draw draws it).
 */
typedef struct FxChainWork {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ s32 step;
    /* 0x050 */ u8 pad50[4];
    /* 0x054 */ s32 count;          /* chains in use (at most 4) */
    /* 0x058 */ Vec from[4];        /* start point of each chain */
    /* 0x088 */ Vec to;             /* the common end point */
    /* 0x094 */ u8 pad94[0xC4 - 0x94];
    /* 0x0C4 */ s32 prog[4][16];    /* progress of each point; the point is placed while it grows to 0x4000 */
    /* 0x1C4 */ u8 pad1C4[0x1F4 - 0x1C4];
    /* 0x1F4 */ f32 width[2];       /* the two ribbons' base widths */
    /* 0x1FC */ f32 taper[16];      /* width factor of each point along the chain */
    /* 0x23C */ f32 grow;
    /* 0x240 */ u8 rgb[3][3];       /* colour stops: [component][centre, middle, rim] */
    /* 0x249 */ u8 col[16][3];
} FxChainWork;

typedef struct FxChainScratch {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec pts[4][16];
    /* 0x310 */ f32 size[4][16][2];
    /* 0x510 */ u8 col[4][16][3];
} FxChainScratch;


typedef struct FxMotes256bHost {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
} FxMotes256bHost;

typedef struct FxMotes256bWork {
    /* 0x0000 */ GameTexBuf* tex;
    /* 0x0004 */ Vec center;
    /* 0x0010 */ s32 prog[256];
    /* 0x0410 */ s16 lap[256];
    /* 0x0610 */ Vec start[256];
    /* 0x1210 */ s32 mode;           /* 0xFFFF: the motes stop at the end, else they wrap; 0x10000 when all stopped */
    /* 0x1214 */ s32 flag;
    /* 0x1218 */ s32 tick;
    /* 0x121C */ s32 k121C;
    /* 0x1220 */ s32 rate;
    /* 0x1224 */ s32 tick_step;
    /* 0x1228 */ s32 spin;
    /* 0x122C */ s32 spin_rate;
    /* 0x1230 */ f32 spiral_r;
    /* 0x1234 */ f32 glow_size;
    /* 0x1238 */ f32 glow_amp;
    /* 0x123C */ f32 rise_amp;
    /* 0x1240 */ f32 bob_amp;
    /* 0x1244 */ u8 pad1244[3];
    /* 0x1247 */ u8 amax;
    /* 0x1248 */ u8 alpha[256];
} FxMotes256bWork;

typedef struct FxMotes256bScratch {
    /* 0x0000 */ Vec pts[256];
    /* 0x0C00 */ f32 size[256];
    /* 0x1000 */ s32 live[256];
} FxMotes256bScratch;


/*
 * Work area of the b008 family's beam effect (b008, b133, b134, b135, b156; fx_beam_init sets it up and fx_beam_step
 * runs it): the progress tables and rates of the seven parts (orbit shells, bands, discs, strands, helix, halo),
 * their sizes and colours, the saved matrix of the effect and the light. The parts' own place and draw bodies
 * see it through their own views.
 */
typedef struct FxBeamTop {
    /* 0x000 */ GameTexBuf* tex[4];
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;
    /* 0x028 */ s32 w28;
    /* 0x02C */ f32 size;
    /* 0x030 */ s32 w30;
    /* 0x034 */ s32 w34;
    /* 0x038 */ s32 prog3[64];
    /* 0x138 */ s32 lap3[64];
    /* 0x238 */ s32 rate3;
    /* 0x23C */ s32 orbit64c_rate;
    /* 0x240 */ f32 shell3_r;
    /* 0x244 */ f32 orbit64c_width;
    /* 0x248 */ u8 orbit64c_col[4];
    /* 0x24C */ Vec orbit64d_center;
    /* 0x258 */ s32 prog1[64];
    /* 0x358 */ s32 lap1[64];
    /* 0x458 */ s32 rate1;
    /* 0x45C */ s32 orbit64d_rate;
    /* 0x460 */ f32 shell1_r;
    /* 0x464 */ f32 orbit64d_width;
    /* 0x468 */ u8 orbit64d_col[4];
    /* 0x46C */ u8 pad46c[0x484 - 0x46C];
    /* 0x484 */ f32 band1_r;
    /* 0x488 */ f32 band2_r;
    /* 0x48C */ f32 band_outer_scale;
    /* 0x490 */ s32 band_phase;
    /* 0x494 */ f32 band_amp;
    /* 0x498 */ s32 band1_prog;
    /* 0x49C */ s32 band2_prog;
    /* 0x4A0 */ s32 band_rate;
    /* 0x4A4 */ u8 band_col[8];
    /* 0x4AC */ u8 pad4ac[0x56C - 0x4AC];
    /* 0x56C */ f32 disc_r[16];
    /* 0x5AC */ f32 disc_outer_scale;
    /* 0x5B0 */ s32 disc_phase;
    /* 0x5B4 */ f32 disc_amp;
    /* 0x5B8 */ s32 prog4[16];
    /* 0x5F8 */ s32 rate4;
    /* 0x5FC */ s32 lap4[16];
    /* 0x63C */ u8 disc_col[8];
    /* 0x644 */ Mtx mtx;
    /* 0x674 */ Vec beam_src;
    /* 0x680 */ Vec beam_dir;
    /* 0x68C */ f32 beam_len;
    /* 0x690 */ s32 prog2[32];
    /* 0x710 */ s32 lap2[32];
    /* 0x790 */ s32 rate2;
    /* 0x794 */ s32 strands32_rate;
    /* 0x798 */ f32 strand_wobble_r;
    /* 0x79C */ f32 strands32_width;
    /* 0x7A0 */ u8 strands32_col[4];
    /* 0x7A4 */ s32 burst_prog;
    /* 0x7A8 */ s32 burst_rate;
    /* 0x7AC */ s16 burst_full;
    /* 0x7AE */ s16 pad7ae;
    /* 0x7B0 */ s32 burst_fade;
    /* 0x7B4 */ s32 helix_spin;
    /* 0x7B8 */ f32 burst_base_size;
    /* 0x7BC */ f32 width_a;
    /* 0x7C0 */ f32 width_b;
    /* 0x7C4 */ f32 burst_size;
    /* 0x7C8 */ s16 h7c8[6];
    /* 0x7D4 */ u8 col_a[8];
    /* 0x7DC */ f32 halo33_radius;
    /* 0x7E0 */ f32 halo33_width;
    /* 0x7E4 */ u8 c7e4[7];
    /* 0x7EB */ u8 pad7eb;
    /* 0x7EC */ s32 halo33_ph;
    /* 0x7F0 */ s32 halo_prog;
    /* 0x7F4 */ s32 halo_rate;
    /* 0x7F8 */ s32 light_lv;
    /* 0x7FC */ s32 light_prog;
    /* 0x800 */ s32 light_slot;
    /* 0x804 */ s32 light_flags;
    /* 0x808 */ u8 lr;
    /* 0x809 */ u8 lg;
    /* 0x80A */ u8 lb;
    /* 0x80B */ u8 pad80b;
    /* 0x80C */ Vec light_pos;
} FxBeamTop;

/*
 * Work area of the b032 family's effect (b032, b034, b092, b170, b171; src/effect/lib/screen_mesh): built by the init,
 * advanced by fx_scrmesh_step and read by the parts it draws (they see it through their own types).
 */
typedef struct FxScrMeshTop {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ f32 prio;
    /* 0x0018 */ Vec src;
    /* 0x0024 */ Vec dst;
    /* 0x0030 */ Vec dir;
    /* 0x003C */ s32 w3c;
    /* 0x0040 */ s32 tick;
    /* 0x0044 */ s32 stage;
    /* 0x0048 */ Vec ctr;
    /* 0x0054 */ s32 k54;
    /* 0x0058 */ s32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ f32 k60;
    /* 0x0064 */ Vec pt;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ f32 rscale;
    /* 0x0078 */ s32 phase;
    /* 0x007C */ f32 amp;
    /* 0x0080 */ s32 ramp;
    /* 0x0084 */ s32 ramp_rate;
    /* 0x0088 */ u8 ca[4];
    /* 0x008C */ u8 cb[4];
    /* 0x0090 */ s32 burst_prog;
    /* 0x0094 */ s32 burst_rate;
    /* 0x0098 */ s16 burst_full;
    /* 0x009A */ s16 k9a;
    /* 0x009C */ s32 burst_fade;
    /* 0x00A0 */ s32 helix_spin;
    /* 0x00A4 */ f32 burst_base_size;
    /* 0x00A8 */ f32 ka8;
    /* 0x00AC */ f32 kac;
    /* 0x00B0 */ f32 burst_size;
    /* 0x00B4 */ s16 hb4[6];
    /* 0x00C0 */ u8 cc0[8];
    /* 0x00C8 */ s32 kc8;
    /* 0x00CC */ Mtx mtx;
    /* 0x00FC */ s32 head_prog;
    /* 0x0100 */ s32 head_rate;
    /* 0x0104 */ s32 fade;
    /* 0x0108 */ s32 fade_rate;
    /* 0x010C */ u8 pad10c[0x220C - 0x10C];
    /* 0x220C */ s32 k220c;
    /* 0x2210 */ f32 k2210;
    /* 0x2214 */ f32 k2214;
    /* 0x2218 */ s32 grow;
    /* 0x221C */ s32 grow_max;
    /* 0x2220 */ s32 grow_max2;
    /* 0x2224 */ s32 orbit64b_scale_den;
    /* 0x2228 */ s32 grow_rate;
    /* 0x222C */ s32 grow_rate2;
    /* 0x2230 */ s32 k2230;
    /* 0x2234 */ u8 rgb[4];
    /* 0x2238 */ u8 alpha[17];
    /* 0x2249 */ u8 pad2249[0x224C - 0x2249];
    /* 0x224C */ s32 pb[64];
    /* 0x234C */ s32 lapb[64];
    /* 0x244C */ s32 rate_b;
    /* 0x2450 */ s32 orbit64b_rate;
    /* 0x2454 */ f32 orbit64b_shell_radius;
    /* 0x2458 */ f32 orbit64b_width;
    /* 0x245C */ u8 orbit64b_col[4];
    /* 0x2460 */ s32 flag;
    /* 0x2464 */ u8 pad2464[0x25E4 - 0x2464];
    /* 0x25E4 */ Vec posd[8];
    /* 0x2644 */ Vec tb1[2][25];
    /* 0x289C */ Vec tb2[2][25];
    /* 0x2AF4 */ s32 pd[8];
    /* 0x2B14 */ s32 rate_d;
    /* 0x2B18 */ u8 cd[8];
    /* 0x2B20 */ s32 k2b20;
    /* 0x2B24 */ s32 k2b24;
    /* 0x2B28 */ s32 k2b28;
    /* 0x2B2C */ s32 k2b2c;
    /* 0x2B30 */ u8 ce[8];
    /* 0x2B38 */ Vec sel[2];
    /* 0x2B50 */ Vec posa[128];
    /* 0x3150 */ s32 pa[128];
    /* 0x3350 */ s16 lapa[128];
    /* 0x3450 */ f32 swarm128_flick;
    /* 0x3454 */ s32 flag_a;
    /* 0x3458 */ s32 rate_a;
    /* 0x345C */ s32 step_a;
    /* 0x3460 */ s32 k3460;
    /* 0x3464 */ s32 swarm128_spin;
    /* 0x3468 */ f32 swarm128_radius_grow;
    /* 0x346C */ f32 swarm128_size_base;
    /* 0x3470 */ f32 swarm128_size_grow;
    /* 0x3474 */ f32 swarm128_size_wobble;
    /* 0x3478 */ u8 swarm128_col[4];
    /* 0x347C */ s32 swarm128_ncell;
    /* 0x3480 */ f32 swarm128_tw;
    /* 0x3484 */ f32 swarm128_th;
    /* 0x3488 */ s16 h3488[16];
    /* 0x34A8 */ Vec posc[128];
    /* 0x3AA8 */ s32 pc[128];
    /* 0x3CA8 */ s16 lapc[128];
    /* 0x3DA8 */ f32 swarm128b_flick;
    /* 0x3DAC */ s32 flag_c;
    /* 0x3DB0 */ s32 rate_c;
    /* 0x3DB4 */ s32 step_c;
    /* 0x3DB8 */ s32 k3db8;
    /* 0x3DBC */ s32 swarm128b_spin;
    /* 0x3DC0 */ f32 swarm128b_radius_base;
    /* 0x3DC4 */ f32 swarm128b_radius_grow;
    /* 0x3DC8 */ f32 swarm128b_flag_scale;
    /* 0x3DCC */ f32 swarm128b_size_base;
    /* 0x3DD0 */ f32 swarm128b_size_grow;
    /* 0x3DD4 */ f32 swarm128b_size_wobble;
    /* 0x3DD8 */ u8 swarm128b_col[4];
    /* 0x3DDC */ s32 swarm128b_ncell;
    /* 0x3DE0 */ f32 swarm128b_tw;
    /* 0x3DE4 */ f32 swarm128b_th;
    /* 0x3DE8 */ s16 h3de8[16];
    /* 0x3E08 */ s32 k3e08;
    /* 0x3E0C */ s32 k3e0c;
    /* 0x3E10 */ s32 k3e10;
    /* 0x3E14 */ s32 k3e14;
    /* 0x3E18 */ u8 c3e18[4];
} FxScrMeshTop;

/*
 * Work area of the b073 family's ribbon-ring effect (b073, b146; src/effect/lib/ribbon_rings): built by the init, advanced
 * by fx_rib_step and read by the parts it places and draws (they see it through their own types).
 */
typedef struct FxRibTop {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ Vec src;
    /* 0x0020 */ Vec dst;
    /* 0x002C */ Vec dir;
    /* 0x0038 */ s32 k38;
    /* 0x003C */ s32 tick;
    /* 0x0040 */ s32 stage;
    /* 0x0044 */ s32 k44;
    /* 0x0048 */ s32 k48;
    /* 0x004C */ f32 k4c;
    /* 0x0050 */ f32 k50;
    /* 0x0054 */ s32 prog[32];
    /* 0x00D4 */ s32 rate;
    /* 0x00D8 */ f32 arc_bow;
    /* 0x00DC */ f32 rad_wobble;
    /* 0x00E0 */ f32 inner_r;
    /* 0x00E4 */ f32 outer_r;
    /* 0x00E8 */ f32 inner_grow;
    /* 0x00EC */ f32 outer_grow;
    /* 0x00F0 */ f32 spread_grow;
    /* 0x00F4 */ f32 spread_r;
    /* 0x00F8 */ u8 col[12];
    /* 0x0104 */ Vec posd[256];
    /* 0x0D04 */ s32 progd[256];
    /* 0x1104 */ s16 lapd[256];
    /* 0x1304 */ f32 flicker;
    /* 0x1308 */ s32 rate_d;
    /* 0x130C */ s32 step_d;
    /* 0x1310 */ s32 k1310;
    /* 0x1314 */ s32 spin;
    /* 0x1318 */ f32 radius;
    /* 0x131C */ f32 size_base;
    /* 0x1320 */ f32 size_swing;
    /* 0x1324 */ f32 size_wobble;
    /* 0x1328 */ u8 color[4];
    /* 0x132C */ f32 tex_w;
    /* 0x1330 */ f32 tex_h;
    /* 0x1334 */ s16 h1334[4];
    /* 0x133C */ u8 pad133c[0x16FC - 0x133C];
    /* 0x16FC */ s32 proge[80];
    /* 0x183C */ s16 lape[80];
    /* 0x18DC */ s32 k18dc;
    /* 0x18E0 */ s32 k18e0;
    /* 0x18E4 */ s32 k18e4;
    /* 0x18E8 */ s32 k18e8;
    /* 0x18EC */ f32 k18ec;
    /* 0x18F0 */ f32 k18f0;
    /* 0x18F4 */ f32 k18f4;
    /* 0x18F8 */ f32 k18f8;
    /* 0x18FC */ u8 c18fc[8];
    /* 0x1904 */ s32 phase;
    /* 0x1908 */ s32 k1908;
    /* 0x190C */ s32 k190c;
    /* 0x1910 */ s32 k1910;
    /* 0x1914 */ u8 c1914[3];
} FxRibTop;

/*
 * Pool entry of the swelling-ellipse effect (0x34 bytes), see src/effect/lib/debris/fx_cones_step.inc.
 */
typedef struct FxCone {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01/0x02: rx/ry pulse, 0x04: screen-copy flag on the front quad, 0x40: no fade-out */
    /* 0x04 */ s32 dur;
    /* 0x08 */ GXColor color;
    /* 0x0C */ f32 r;
    /* 0x10 */ f32 dr;
    /* 0x14 */ f32 amp;
    /* 0x18 */ f32 freq;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec vel;
} FxCone; /* size 0x34 */

/*
 * Pool entry of the light-prism effects (0x2C bytes), see src/effect/lib/beam/fx_prisms_step.inc.
 */
typedef struct FxPrism {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 pad2;
    /* 0x03 */ u8 flags; /* 0x02: sorted by `prio`, 0x40: no fade-out */
    /* 0x04 */ s32 prio;
    /* 0x08 */ f32 half; /* half width of the cross section */
    /* 0x0C */ GXColor c2; /* colour of the far vertices */
    /* 0x10 */ GXColor c1; /* colour of the near vertices */
    /* 0x14 */ Vec start;
    /* 0x20 */ Vec end;
} FxPrism; /* size 0x2C */

#endif /* EFFECT_LIB_FXMESH_H */
