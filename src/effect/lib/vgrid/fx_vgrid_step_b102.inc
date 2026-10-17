/* b102's vgrid step: vg_step.inc with its own callees. */
struct FxVolleyWork_fxvolleytrailplacer3;
struct FxVolleyScratch_fxvolleytrailplacer3;
struct FxGridWork_fxgrid24placen1;
struct FxGridScratch_fxgrid24placen1;
static void fx_volley_trail_place_r3(FxWaveCtl* ctl, struct FxVolleyWork_fxvolleytrailplacer3* w, struct FxVolleyScratch_fxvolleytrailplacer3* sc);
static void fx_grid24_place_n1(FxGridTop* top, struct FxGridWork_fxgrid24placen1* w, struct FxGridScratch_fxgrid24placen1* s);
static void fx_vgrid_place_b102(FxWaveCtl* ctl, FxVgWork102* w, FxVgScratch102* sc);
static void fx_vgrid_trail1_draw_b102(FxWaveCtl* ctl, FxVgWork102* w, FxVgScratch102* sc);
static void fx_vgrid_trail2_draw_b102(FxWaveCtl* ctl, FxVgWork102* w, FxVgScratch102* sc);
static void fx_vgrid_grid_draw_b102(FxWaveCtl* ctl, FxVgWork102* w, FxVgScratch102* s);
#define VG_STEP fx_vgrid_step_b102
#define VG_WORK FxVgWork102
#define VG_SCRATCH FxVgScratch102
#define VG_PLACE fx_vgrid_place_b102
#define VG_TRAIL2_PLACE fx_volley_trail_place_r3
#define VG_GRID_PLACE fx_grid24_place_n1
#define VG_TRAIL1_DRAW fx_vgrid_trail1_draw_b102
#define VG_TRAIL2_DRAW fx_vgrid_trail2_draw_b102
#define VG_GRID_DRAW fx_vgrid_grid_draw_b102
#include "effect/lib/vgrid/vg_step.inc"
#undef VG_STEP
#undef VG_WORK
#undef VG_SCRATCH
#undef VG_PLACE
#undef VG_TRAIL2_PLACE
#undef VG_GRID_PLACE
#undef VG_TRAIL1_DRAW
#undef VG_TRAIL2_DRAW
#undef VG_GRID_DRAW
