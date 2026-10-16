/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Declarations for The Winged Dragon of Ra's special attacks (z164, z182): the path funnel update
 * (src/effect/lib/funnel/fx_fnp_update_z164.inc) and the entry function call bodies that sit after them in the
 * module. File-scope tags so the prototypes name the same types as the definitions (a tag first seen in a
 * parameter list would be local to it).
 */
#ifndef EFFECT_LIB_FXRA_H
#define EFFECT_LIB_FXRA_H

#include <dolphin/types.h>

struct FxBands5Scratch;
struct FxBands5Work;
struct FxFnBandDrawWork_fxfnbanddrawr1;
struct FxFnHelixDrawWork_fxfnhelixdrawr1;
struct FxFnHelixWork_fxfunnelhelix2r1;
struct FxFnHelixScratch;
struct FxFnLineDrawWork_fxfnlinedrawn3;
struct FxFnLineScratch;
struct FxFnScratch;
struct FxFnRingsScratch;
struct FxGrid9Scratch;
struct FxGrid9Work;
struct FxLattice5Scratch;
struct FxLattice5Work;
struct FxLine9Scratch;
struct FxLine9Work;
struct FxRings2DrawWork_z164;
struct FxRings2Scratch;
struct FxRings2Work;
static void fx_rings2_place(void* unused, struct FxRings2Work* w, struct FxRings2Scratch* s);
static void fx_rings2_draw_z164(void* unused, struct FxRings2DrawWork_z164* w, struct FxFnRingsScratch* s);
static void fx_line9_place(void* unused, struct FxLine9Work* w, struct FxLine9Scratch* s);
static void fx_grid9_place(void* unused, struct FxGrid9Work* w, struct FxGrid9Scratch* s);
static void fx_funnel_helix2_r1(void* unused, struct FxFnHelixWork_fxfunnelhelix2r1* w, struct FxFnHelixScratch* s);
static void fx_lattice5_place(void* unused, struct FxLattice5Work* w, struct FxLattice5Scratch* s);
static void fx_fnline_draw_n3(FxWaveHost230* host, struct FxFnLineDrawWork_fxfnlinedrawn3* w, struct FxFnLineScratch* s);
static void fx_fnband_draw_r1(void* unused, struct FxFnBandDrawWork_fxfnbanddrawr1* w, struct FxFnScratch* s);
static void fx_fnhelix_draw_r1(FxWaveHost230* host, struct FxFnHelixDrawWork_fxfnhelixdrawr1* w, struct FxFnHelixScratch* s);
static void fx_bands5_draw(FxWaveHost230* host, struct FxBands5Work* w, struct FxBands5Scratch* s);

/*
 * Views of the second part's work area (fx_fn_update2_ra, at +0x534 of the controller in z164/z182) and of its
 * scratch, as the placing and drawing bodies use them. The scratch keeps the source at +4 and a second origin at
 * +0x10 (the orbiting streams are centred on it); everything after sits 0xC later than in the funnel of b000.
 */
typedef struct FxFn40Work_ra {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ s32 frame;
    /* 0x04C */ s32 mode;
    /* 0x050 */ u8 pad50[0x938 - 0x50];
    /* 0x938 */ Vec pos[40];
    /* 0xB18 */ s32 prog[40];
    /* 0xBB8 */ f32 flicker;
} FxFn40Work_ra;

typedef struct FxFn40Scratch_ra {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec origin;
    /* 0x010 */ Vec origin2;
    /* 0x01C */ u8 pad1c[0x38C - 0x1C];
    /* 0x38C */ Vec pos2[40];
    /* 0x56C */ Vec pos3[40];
    /* 0x74C */ f32 scale[40];
    /* 0x7EC */ u8 alpha[40];
} FxFn40Scratch_ra;

typedef struct FxFnWork_ra {
    /* 0x0000 */ u8 pad0[0x48];
    /* 0x0048 */ s32 frame;
    /* 0x004C */ s32 mode;
    /* 0x0050 */ u8 pad50[0xBBC - 0x50];
    /* 0x0BBC */ Vec pos[128];
    /* 0x11BC */ s32 prog[128];
} FxFnWork_ra;

typedef struct FxFnScratch_ra {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec origin;
    /* 0x0010 */ Vec origin2;
    /* 0x001C */ u8 pad1c[0x814 - 0x1C];
    /* 0x0814 */ Vec pos2[128];
    /* 0x0E14 */ f32 scale[128];
    /* 0x1014 */ u8 alpha[128];
} FxFnScratch_ra;

typedef struct FxOrbit64Work_ra {
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ s32 prog[64];
    /* 0x184 */ s32 laps[64];
} FxOrbit64Work_ra;

typedef struct FxOrbit64Scratch_ra {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec center;
    /* 0x0010 */ Vec center2;
    /* 0x001C */ u8 pad1c[0x1094 - 0x1C];
    /* 0x1094 */ Vec pts[64][7];
    /* 0x2594 */ f32 size[64][7];
    /* 0x2C94 */ u8 alpha[64];
} FxOrbit64Scratch_ra;

typedef struct FxFnModel8Work_ra {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ Vec dst;
    /* 0x038 */ u8 pad38[0x288 - 0x38];
    /* 0x288 */ Mtx mtx[8];
    /* 0x408 */ Vec org[8];
    /* 0x468 */ u8 pad468[0x918 - 0x468];
    /* 0x918 */ s32 prog[8];
} FxFnModel8Work_ra;

typedef struct FxFnModel8Scratch_ra {
    /* 0x0000 */ u8 pad0[0x2CD4];
    /* 0x2CD4 */ u8 alpha[8][2];
} FxFnModel8Scratch_ra;

typedef struct FxSwarm40DrawWork_ra {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x48 - 0x8];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4c[0xB18 - 0x4C];
    /* 0xB18 */ s32 prog[40];
} FxSwarm40DrawWork_ra;

typedef struct FxSwarm128fWork_ra {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ GameTexBuf* tex;
    /* 0x0010 */ u8 pad10[0x48 - 0x10];
    /* 0x0048 */ s32 frame;
    /* 0x004C */ u8 pad4c[0x11BC - 0x4C];
    /* 0x11BC */ s32 prog[128];
} FxSwarm128fWork_ra;

typedef struct FxSwarm128fScratch_ra {
    /* 0x0000 */ u8 pad0[0x814];
    /* 0x0814 */ Vec pts[128];
    /* 0x0E14 */ f32 size[128];
    /* 0x1014 */ u8 alpha[128];
} FxSwarm128fScratch_ra;

typedef struct FxOrbit64DrawWork_ra {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x48 - 0x14];
    /* 0x048 */ s32 frame;
} FxOrbit64DrawWork_ra;

typedef struct FxFnScreenDrawWork_ra {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x288 - 0x8];
    /* 0x288 */ Mtx mtx[8];
    /* 0x408 */ u8 pad408[0x468 - 0x408];
    /* 0x468 */ Vec inner[2][25];
    /* 0x6C0 */ Vec outer[2][25];
    /* 0x918 */ s32 prog[8];
} FxFnScreenDrawWork_ra;

typedef struct FxFnScreenScratch_ra {
    /* 0x0000 */ u8 pad0[0x2CD4];
    /* 0x2CD4 */ u8 alpha[8][2];
} FxFnScreenScratch_ra;

/*
 * The third part of the Ra effects (at +0x534 + 0x14DC of the controller): 256 sparks that start at five
 * attachment points of the first target (the entry function takes points 1..5 into pts5 every frame) and spiral
 * outwards; fx_ra_sparks_init / _update / _place / _draw.
 */
typedef struct FxRaSparkWork {
    /* 0x0000 */ GameTexBuf* tex[2];
    /* 0x0008 */ u8 pad8[4];
    /* 0x000C */ s32 stage;
    /* 0x0010 */ s32 frame;
    /* 0x0014 */ Vec src;
    /* 0x0020 */ Vec pts5[5];
    /* 0x005C */ u8 pad5c[0x120 - 0x5C];
    /* 0x0120 */ Vec org[256];
    /* 0x0D20 */ s32 prog[256];
    /* 0x1120 */ s16 laps[256];
    /* 0x1320 */ s32 rate;
    /* 0x1324 */ s32 n1324;
    /* 0x1328 */ s32 spin;
    /* 0x132C */ f32 c0;
    /* 0x1330 */ f32 c1;
    /* 0x1334 */ f32 c3;
    /* 0x1338 */ f32 c2;
    /* 0x133C */ u8 col[4];
} FxRaSparkWork;

typedef struct FxRaSparkScratch {
    /* 0x0000 */ Vec pts[256];
    /* 0x0C00 */ f32 size[256];
    /* 0x1000 */ u8 alpha[256];
} FxRaSparkScratch;

typedef struct FxFnPWork_z164 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec path[6];
    /* 0x05C */ Vec b;
    /* 0x068 */ s32 cnt;
    /* 0x06C */ s32 cnt2;
    /* 0x070 */ s32 t;
    /* 0x074 */ s32 moving;
    /* 0x078 */ s32 seg;
    /* 0x07C */ s32 rate;
    /* 0x080 */ Vec a;
    /* 0x08C */ u8 pad8c[0xA4 - 0x8C];
    /* 0x0A4 */ Mtx view;
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ s32 stage;
    /* 0x0DC */ u8 padDC[0xE4 - 0xDC];
    /* 0x0E4 */ f32 f78;
    /* 0x0E8 */ s32 t7c;
    /* 0x0EC */ s32 r80;
    /* 0x0F0 */ s32 t84;
    /* 0x0F4 */ s32 r88;
    /* 0x0F8 */ s32 t8c;
    /* 0x0FC */ s32 t90;
    /* 0x100 */ s32 r94;
    /* 0x104 */ u8 pad104[0x11C - 0x104];
    /* 0x11C */ s32 tb0;
    /* 0x120 */ s32 rb4;
    /* 0x124 */ u8 pad124[0x168 - 0x124];
    /* 0x168 */ s32 tfc;
    /* 0x16C */ s32 t100;
    /* 0x170 */ s32 r104;
    /* 0x174 */ s32 t108;
    /* 0x178 */ s32 t10c;
    /* 0x17C */ s32 r110;
    /* 0x180 */ u8 pad180[0x1F4 - 0x180];
    /* 0x1F4 */ s32 t188;
    /* 0x1F8 */ u8 pad1f8[0x208 - 0x1F8];
    /* 0x208 */ s32 r19c;
    /* 0x20C */ s32 light_lv;
    /* 0x210 */ s32 light_slot;
    /* 0x214 */ s32 light_flags;
    /* 0x218 */ u8 lr;
    /* 0x219 */ u8 lg;
    /* 0x21A */ u8 lb;
    /* 0x21B */ u8 pad21b;
    /* 0x21C */ Vec light_pos;
} FxFnPWork_z164;

typedef struct FxFnUpd2Work_ra {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ Vec center;
    /* 0x0020 */ Vec src2;
    /* 0x002C */ Vec dst;
    /* 0x0038 */ u8 pad38[0x48 - 0x38];
    /* 0x0048 */ s32 frame;
    /* 0x004C */ s32 stage;
    /* 0x0050 */ Vec p50;
    /* 0x005C */ u8 pad5c[0x68 - 0x5C];
    /* 0x0068 */ s32 t68;
    /* 0x006C */ s32 t6c;
    /* 0x0070 */ s16 f70;
    /* 0x0072 */ u8 pad72[2];
    /* 0x0074 */ s32 t74;
    /* 0x0078 */ u8 pad78[0x84 - 0x78];
    /* 0x0084 */ s32 prog64[64];
    /* 0x0184 */ s32 laps[64];
    /* 0x0284 */ u8 pad284[0x408 - 0x284];
    /* 0x0408 */ Vec org8[8];
    /* 0x0468 */ u8 pad468[0x918 - 0x468];
    /* 0x0918 */ s32 prog8[8];
    /* 0x0938 */ Vec pos40[40];
    /* 0x0B18 */ s32 prog40[40];
    /* 0x0BB8 */ u8 padbb8[0xBBC - 0xBB8];
    /* 0x0BBC */ Vec pos128[128];
    /* 0x11BC */ s32 prog128[128];
} FxFnUpd2Work_ra;

/* The parts the entry function (src/effect/lib/ra/ra_unresolved.inc) starts and runs. */
struct FxFnPWork_z164;
struct FxFnPInitWork_ra;
struct FxFnUpd2Work_ra;
struct FxFnInit2Work_ra;
static s32 fx_collect_targets_2_z164(void* arg, s32 cmd);
static s32 fx_fnp_init_ra(FxOrb64Ctl* ctl, s32 cmd, struct FxFnPInitWork_ra* w);
static s32 fx_fn_init2_ra(void* unused0, s32 unused1, struct FxFnInit2Work_ra* w);
static void fx_fnp_update_z164(FxOrb64Ctl* ctl, s32 unused, struct FxFnPWork_z164* w);
static void fx_fn_update2_ra(FxWaveCtl* ctl, s32 unused, struct FxFnUpd2Work_ra* w);
static s32 fx_ra_sparks_init(FxWaveCtl* ctl, s32 cmd, FxRaSparkWork* w);
static void fx_ra_sparks_update(FxWaveCtl* ctl, s32 unused, FxRaSparkWork* w);
static void fx_ra_sparks_place(void* unused, FxRaSparkWork* w, FxRaSparkScratch* s);
static void fx_ra_sparks_draw(FxOrbView* view3d, FxRaSparkWork* w, FxRaSparkScratch* s);

static void fx_funnel_orbs40_ra(void* unused, FxFn40Work_ra* w, FxFn40Scratch_ra* s);
static void fx_funnel_orbs_ra(void* unused, FxFnWork_ra* w, FxFnScratch_ra* s);
static void fx_orbit64_place_ra(void* unused, FxOrbit64Work_ra* w, FxOrbit64Scratch_ra* s);
static void fx_fnmodel8_mtx_ra(FxWaveCtl* ctl, FxFnModel8Work_ra* w, FxFnModel8Scratch_ra* s);
static void fx_swarm40_draw_ra(FxWaveHost230* host, FxSwarm40DrawWork_ra* w, FxFn40Scratch_ra* s);
static void fx_swarm128f_draw_ra(FxWaveHost230* host, FxSwarm128fWork_ra* w, FxSwarm128fScratch_ra* s);
static void fx_orbit64_draw_ra(FxWaveHost230* host, FxOrbit64DrawWork_ra* w, FxOrbit64Scratch_ra* s);
static void fx_fnscreen_draw_ra(void* unused, FxFnScreenDrawWork_ra* w, FxFnScreenScratch_ra* s);

#endif /* EFFECT_LIB_FXRA_H */
