/* b107's vgrid start state: vg_init.inc with two shots and the sparks. */
#define VG_INIT fx_vgrid_init_b107
#define VG_WORK FxVgWork107
#define VG_SPARKS
#define VG_I_TEX1 0x28
#define VG_I_TEX3 0x28
#define VG_I_COUNT 2
#define VG_I_RATE_FLY 0x280
#define VG_I_ARC_H 2.0f
#define VG_I_U2 4.0f
#define VG_I_U3 6.0f
#define VG_I_U4 2.0f
#define VG_I_COL1 0x60
#define VG_I_COL3 0x10
#define VG_I_RATE2 0x300
#define VG_I_V3 6.0f
#define VG_I_ROW_RATE 0x1D3
#define VG_I_G_RATE 0x187
#define VG_I_ROW_K 32.0f
#define VG_I_ROW_Y 6.0f
#define VG_I_ROW_A 0x08
#include "effect/lib/volley_grid/vg_init.inc"
#undef VG_INIT
#undef VG_WORK
#undef VG_SPARKS
#undef VG_I_TEX1
#undef VG_I_TEX3
#undef VG_I_COUNT
#undef VG_I_RATE_FLY
#undef VG_I_ARC_H
#undef VG_I_U2
#undef VG_I_U3
#undef VG_I_U4
#undef VG_I_COL1
#undef VG_I_COL3
#undef VG_I_RATE2
#undef VG_I_V3
#undef VG_I_ROW_RATE
#undef VG_I_G_RATE
#undef VG_I_ROW_K
#undef VG_I_ROW_Y
#undef VG_I_ROW_A
