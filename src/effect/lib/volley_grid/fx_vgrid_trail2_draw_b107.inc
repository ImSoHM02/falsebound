/* b107's trail 2 draw (64 sprites per shot): vg_trail_draw.inc. */
#define VG_TD fx_vgrid_trail2_draw_b107
#define VG_WORK FxVgWork107
#define VG_SCRATCH FxVgScratch107
#define VG_TD_PROG prog2
#define VG_TD_N 64
#define VG_TD_POS pos2
#define VG_TD_SIZE size2
#define VG_TD_ALPHA alpha2
#define VG_TD_COL col2
#define VG_TD_SPIN spin2
#include "effect/lib/volley_grid/vg_trail_draw.inc"
#undef VG_TD
#undef VG_WORK
#undef VG_SCRATCH
#undef VG_TD_PROG
#undef VG_TD_N
#undef VG_TD_POS
#undef VG_TD_SIZE
#undef VG_TD_ALPHA
#undef VG_TD_COL
#undef VG_TD_SPIN
