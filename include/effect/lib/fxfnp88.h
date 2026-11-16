/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * z088's path funnel (the first part of its work area, +0x30C of the controller, 0x254 bytes; src/effect/lib/funnel/
 * fx_fnp_init_z088.inc): the z068 family's funnel (FxFnPInitWork in fx_fnp_init_p1.inc) with another head: the frame
 * and stage counters sit at +0x44, the second mask's attachment points at +0x54, three of the first target's attachment
 * points at +0xEC, and everything from the band settings on is 0x2C further on. Fields named from the start and the
 * update (fx_fnp_update_z088).
 */
#ifndef EFFECT_LIB_FXFNP88_H
#define EFFECT_LIB_FXFNP88_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxFnPWork_z088 {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padC[0x14 - 0xC];
    /* 0x014 */ Mtx view;
    /* 0x044 */ s32 frame;
    /* 0x048 */ s32 stage;
    /* 0x04C */ s32 k4c;
    /* 0x050 */ f32 fnline_flicker_scale;
    /* 0x054 */ Vec path[6];
    /* 0x09C */ Vec b;
    /* 0x0A8 */ s32 cnt;
    /* 0x0AC */ s32 cnt2;
    /* 0x0B0 */ s32 t;
    /* 0x0B4 */ s32 moving;
    /* 0x0B8 */ s32 seg;
    /* 0x0BC */ s32 rate;
    /* 0x0C0 */ Vec a;            /* source of the funnel this pass (one of att[]) */
    /* 0x0CC */ Vec dir;
    /* 0x0D8 */ Vec src;
    /* 0x0E4 */ s32 pass;
    /* 0x0E8 */ s32 pass_count;
    /* 0x0EC */ Vec att[3];
    /* 0x110 */ f32 outer_scale;
    /* 0x114 */ s32 sweep_end;
    /* 0x118 */ s32 sweep_end_rate;
    /* 0x11C */ s32 sweep_start;
    /* 0x120 */ s32 sweep_start_rate;
    /* 0x124 */ s32 ring_grow0;
    /* 0x128 */ s32 ring_grow1;
    /* 0x12C */ s32 ring_grow_rate;
    /* 0x130 */ f32 f104;
    /* 0x134 */ f32 f108;
    /* 0x138 */ f32 f10C;
    /* 0x13C */ f32 f110;
    /* 0x140 */ u8 centre_color[8];
    /* 0x148 */ s32 ring_fade;
    /* 0x14C */ s32 ring_fade_rate;
    /* 0x150 */ s32 funnelrings2r3_phase;
    /* 0x154 */ f32 f128;
    /* 0x158 */ f32 f12C;
    /* 0x15C */ f32 funnelmeshr2_radius;
    /* 0x160 */ s16 h134[6];
    /* 0x16C */ u8 top_color[8];
    /* 0x174 */ f32 f148;
    /* 0x178 */ f32 fnline_width;
    /* 0x17C */ f32 fnline_edge_scale;
    /* 0x180 */ s16 h154[6];
    /* 0x18C */ u8 fnline_core_color[8];
    /* 0x194 */ s32 helix_grow[2];
    /* 0x19C */ s32 helix_grow_rate;
    /* 0x1A0 */ s32 helix_fade[2];
    /* 0x1A8 */ s32 helix_fade_rate;
    /* 0x1AC */ s32 seed;
    /* 0x1B0 */ f32 f184;
    /* 0x1B4 */ f32 f188;
    /* 0x1B8 */ f32 f18C;
    /* 0x1BC */ f32 f190[2];
    /* 0x1C4 */ f32 width_a[2];
    /* 0x1CC */ f32 width_b[2];
    /* 0x1D4 */ u8 cc[6][2];
    /* 0x1E0 */ u8 amax;
    /* 0x1E1 */ u8 b1B5;
    /* 0x1E2 */ s16 h1B6[6];
    /* 0x1EE */ u8 pad1EE[2];
    /* 0x1F0 */ f32 funnellatticer4_radius;
    /* 0x1F4 */ f32 funnellatticer4_width;
    /* 0x1F8 */ u8 inner_r[7][5];       /* seven colour rows of five */
    /* 0x21B */ u8 pad21B;
    /* 0x21C */ s32 funnellatticer4_phase;
    /* 0x220 */ s32 lattice_prog[5];
    /* 0x234 */ s32 lattice_rate;
    /* 0x238 */ s32 light_lv;
    /* 0x23C */ s32 light_slot;
    /* 0x240 */ s32 light_flags;
    /* 0x244 */ u8 lcol[3];
    /* 0x247 */ u8 pad247;
    /* 0x248 */ Vec light_pos;
} FxFnPWork_z088; /* size 0x254 */

/* Callees of the update (fx_fnp_update_z088), defined later in z088.c. */
struct FxFunnelRings2R3Work;
struct FxFunnelLineR3Work;
struct FxFunnelMeshR2Work;
struct FxShells2PlaceR3Work;
struct FxShells2PlaceR3Scratch;
struct FxFunnelLatticeR4Work;
struct FxFnflRingsDrawN1Work;
struct FxFnflRingsDrawN1Scratch;
struct FxFnlineDrawN5Work;
struct FxFnbandDrawN4Work;
struct FxFnhelixDrawN3Work;
struct FxLattice5DrawR4Work;
static void fx_funnel_rings2_r3(void* unused, struct FxFunnelRings2R3Work* w, struct FxFnRingsScratch* s);
static void fx_funnel_line_r3(void* unused, struct FxFunnelLineR3Work* w, struct FxFnLineScratch* s);
static void fx_funnel_mesh_r2(void* unused, struct FxFunnelMeshR2Work* w, struct FxFnScratch* s);
static void fx_shells2_place_r3(void* unused, struct FxShells2PlaceR3Work* w, struct FxShells2PlaceR3Scratch* s);
static void fx_funnel_lattice_r4(void* unused, struct FxFunnelLatticeR4Work* w, struct FxFnLatticeScratch* s);
static void fx_fnfl_rings_draw_n1(void* unused, struct FxFnflRingsDrawN1Work* w, struct FxFnflRingsDrawN1Scratch* s);
static void fx_fnline_draw_n5(FxWaveHost230* host, struct FxFnlineDrawN5Work* w, struct FxFnLineScratch* s);
static void fx_fnband_draw_n4(void* unused, struct FxFnbandDrawN4Work* w, struct FxFnScratch* s);
static void fx_fnhelix_draw_n3(FxWaveHost230* host, struct FxFnhelixDrawN3Work* w, struct FxFnHelixScratch* s);
static void fx_lattice5_draw_r4(FxWaveHost230* host, struct FxLattice5DrawR4Work* w, struct FxFnLatticeScratch* s);

#endif /* EFFECT_LIB_FXFNP88_H */
