/* b102's trail 1 draw (32 sprites per shot): vg_trail_draw.inc. */
#define VG_TD fx_vgrid_trail1_draw_b102
#define VG_WORK FxVgWork102
#define VG_SCRATCH FxVgScratch102
#define VG_TD_PROG prog1
#define VG_TD_N 32
#define VG_TD_POS pos1
#define VG_TD_SIZE size1
#define VG_TD_ALPHA alpha1
#define VG_TD_COL col1
#define VG_TD_SPIN spin1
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
