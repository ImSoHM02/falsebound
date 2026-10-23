/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The z030 family (z030, z075, z150; src/effect/lib/z30): work areas of the two effects the module runs (the three-ring
 * and 16-orb effect, the 48-orb swarm with the two 64-orb rings) and the prototypes of the bodies, which the
 * module's `_unresolved` and the two update bodies call before their definitions. File-scope tags so the prototypes
 * name the same types as the definitions.
 */
#ifndef EFFECT_LIB_FXZ30_H
#define EFFECT_LIB_FXZ30_H

#include <dolphin/types.h>

struct FxOrbView;
struct FxBand2dWork;
struct FxBand2dScratch;
struct FxRings3Work;
struct FxRings3Scratch;
struct FxOrbs16Work;
struct FxOrbs16Scratch;
struct FxBand2eWork;
struct FxBand2eScratch;
struct FxBand2fDrawWork;
struct FxBand2fDrawScratch;
struct FxRings3DrawWork;
struct FxRings3DrawScratch;
struct FxSwarm128fWork_fxswarm128fdrawr2;
struct FxSwarm128fScratch_fxswarm128fdrawr2;
struct FxBand3DrawWork;
struct FxBand3DrawScratch;
static void fx_band2d_place(FxWaveCtl* ctl, struct FxBand2dWork* w, struct FxBand2dScratch* s);
static void fx_rings3_place(void* unused, struct FxRings3Work* w, struct FxRings3Scratch* s);
static void fx_orbs16_place(void* unused, struct FxOrbs16Work* w, struct FxOrbs16Scratch* s);
static void fx_band2e_place(void* unused, struct FxBand2eWork* w, struct FxBand2eScratch* s);
static void fx_band2f_draw(FxWaveHost230* host, struct FxBand2fDrawWork* w, struct FxBand2fDrawScratch* s);
static void fx_rings3_draw(struct FxOrbView* view3d, struct FxRings3DrawWork* w, struct FxRings3DrawScratch* s);
static void fx_swarm128f_draw_r2(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128fdrawr2* w, struct FxSwarm128fScratch_fxswarm128fdrawr2* s);
static void fx_band3_draw(FxWaveHost230* host, struct FxBand3DrawWork* w, struct FxBand3DrawScratch* s);
struct FxOrbs48Work;
struct FxOrbs48Scratch;
struct FxOrbs64WorkC;
struct FxOrbs64ScratchC;
struct FxOrbs64WorkD;
struct FxOrbs64ScratchD;
struct FxSwarm40DrawWork_fxswarm40drawr4;
struct FxFn40Scratch_fxswarm40drawr4;
struct FxSwarm40DrawWork_fxswarm40drawr3;
struct FxFn40Scratch_fxswarm40drawr3;
struct FxSwarm128fWork_fxswarm128fdrawr3;
struct FxSwarm128fScratch_fxswarm128fdrawr3;
static void fx_orbs48_place(void* unused, struct FxOrbs48Work* w, struct FxOrbs48Scratch* s);
static void fx_orbs64_place_c(void* unused, struct FxOrbs64WorkC* w, struct FxOrbs64ScratchC* s);
static void fx_orbs64_place_d(void* unused, struct FxOrbs64WorkD* w, struct FxOrbs64ScratchD* s);
static void fx_swarm40_draw_r4(FxWaveHost230* host, struct FxSwarm40DrawWork_fxswarm40drawr4* w, struct FxFn40Scratch_fxswarm40drawr4* s);
static void fx_swarm40_draw_r3(FxWaveHost230* host, struct FxSwarm40DrawWork_fxswarm40drawr3* w, struct FxFn40Scratch_fxswarm40drawr3* s);
static void fx_swarm128f_draw_r3(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128fdrawr3* w, struct FxSwarm128fScratch_fxswarm128fdrawr3* s);

typedef struct FxZ30UpdWork {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec src;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ s32 frame;
    /* 0x04C */ s32 stage;
    /* 0x050 */ Vec org_a;
    /* 0x05C */ s32 size;
    /* 0x060 */ s32 size_rate;
    /* 0x064 */ s32 prog_b;
    /* 0x068 */ s32 rate_b;
    /* 0x06C */ s32 mode;
    /* 0x070 */ u8 pad70[0x94 - 0x70];
    /* 0x094 */ Vec org_r[16];
    /* 0x154 */ s32 prog_r[16];
    /* 0x194 */ s32 phase_r[16];
    /* 0x1D4 */ s32 rate_r;
    /* 0x1D8 */ u8 pad1D8[0x22C - 0x1D8];
    /* 0x22C */ Vec org_o[16];
    /* 0x2EC */ s32 prog_o[16];
    /* 0x32C */ u8 pad32C[0x350 - 0x32C];
    /* 0x350 */ s32 rate_o;
    /* 0x354 */ u8 pad354[0x3A0 - 0x354];
    /* 0x3A0 */ Vec org_b;
    /* 0x3AC */ s32 prog_c;
    /* 0x3B0 */ s32 rate_c;
    /* 0x3B4 */ u8 pad3B4[0x3D4 - 0x3B4];
    /* 0x3D4 */ s32 light_mode;
    /* 0x3D8 */ s32 light_lv;
    /* 0x3DC */ s32 light_slot;
    /* 0x3E0 */ s32 light_flags;
    /* 0x3E4 */ u8 light_rgb[3];
    /* 0x3E7 */ u8 pad3E7;
    /* 0x3E8 */ Vec light_pos;
} FxZ30UpdWork;


typedef struct FxZ30UpdBWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec dst;
    /* 0x020 */ Vec cur;
    /* 0x02C */ u8 pad2C[0x3C - 0x2C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ s32 stage;
    /* 0x044 */ u8 pad44[0x60 - 0x44];
    /* 0x060 */ s32 sec;
    /* 0x064 */ Vec bpos[3]; /* attachment points of the three b targets */
    /* 0x088 */ u8 pad88[0xAC - 0x88];
    /* 0x0AC */ Vec org1[48];
    /* 0x2EC */ s32 prog1[48];
    /* 0x3AC */ u8 pad3AC[4];
    /* 0x3B0 */ s32 rate1;
    /* 0x3B4 */ u8 pad3B4[0x404 - 0x3B4];
    /* 0x404 */ Vec org2[2][64];
    /* 0xA04 */ s32 prog2[64];
    /* 0xB04 */ u8 padB04[4];
    /* 0xB08 */ s32 rate2;
    /* 0xB0C */ u8 padB0C[0xB5C - 0xB0C];
    /* 0xB5C */ Vec org3[2][64];
    /* 0x115C */ s32 prog3[64];
    /* 0x125C */ u8 pad125C[0x12E0 - 0x125C];
    /* 0x12E0 */ s32 rate3;
    /* 0x12E4 */ u8 pad12E4[0x1330 - 0x12E4];
    /* 0x1330 */ s32 light_mode;
    /* 0x1334 */ s32 light_lv;
    /* 0x1338 */ s32 light_slot;
    /* 0x133C */ s32 light_flags;
    /* 0x1340 */ u8 light_rgb[3];
    /* 0x1343 */ u8 pad1343;
    /* 0x1344 */ Vec light_pos;
} FxZ30UpdBWork;

/* fx_dual128_init is declared by the _unresolved templates that call it (z30_unresolved.inc, fnp_unresolved.inc):
 * it is compiled into .init in a linked module, and a static function stays in the section current at its first
 * declaration. */
struct FxDual128Work;
struct FxZ30InitAWork;
struct FxZ30InitBWork;
static s32 fx_z30_init_a(FxWaveCtl* ctl, s32 cmd, struct FxZ30InitAWork* w);
static s32 fx_z30_init_b(FxWaveCtl* ctl, s32 cmd, struct FxZ30InitBWork* w);
static void fx_z30_update_a(FxWaveCtl* ctl, s32 cmd, FxZ30UpdWork* w);
static void fx_z30_update_b(FxOrb64Ctl* ctl, s32 cmd, FxZ30UpdBWork* w);

#endif /* EFFECT_LIB_FXZ30_H */
