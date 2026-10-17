/* b107's vgrid step: vg_step.inc with its own callees. */
struct FxVolleyWork_fxvolleytrailplacer2;
struct FxVolleyScratch_fxvolleytrailplacer2;
struct FxGridWork_fxgrid24placen2;
struct FxGridScratch_fxgrid24placen2;
static void fx_volley_trail_place_r2(FxWaveCtl* ctl, struct FxVolleyWork_fxvolleytrailplacer2* w, struct FxVolleyScratch_fxvolleytrailplacer2* sc);
static void fx_grid24_place_n2(FxGridTop* top, struct FxGridWork_fxgrid24placen2* w, struct FxGridScratch_fxgrid24placen2* s);
struct FxSparks128Work_fxsparks128drawr3;
struct FxSparks128Scratch_fxsparks128drawr3;
static void fx_sparks128_draw_r3(FxWaveHost230* host, struct FxSparks128Work_fxsparks128drawr3* w, struct FxSparks128Scratch_fxsparks128drawr3* s);
static void fx_vgrid_place_b107(FxWaveCtl* ctl, FxVgWork107* w, FxVgScratch107* sc);
static void fx_vgrid_trail1_draw_b107(FxWaveCtl* ctl, FxVgWork107* w, FxVgScratch107* sc);
static void fx_vgrid_trail2_draw_b107(FxWaveCtl* ctl, FxVgWork107* w, FxVgScratch107* sc);
static void fx_vgrid_grid_draw_b107(FxWaveCtl* ctl, FxVgWork107* w, FxVgScratch107* s);
static void fx_vgrid_sparks_place_b107(FxWaveCtl* ctl, FxVgWork107* w, FxVgScratch107* s);
#define VG_STEP fx_vgrid_step_b107
#define VG_WORK FxVgWork107
#define VG_SCRATCH FxVgScratch107
#define VG_PLACE fx_vgrid_place_b107
#define VG_TRAIL2_PLACE fx_volley_trail_place_r2
#define VG_GRID_PLACE fx_grid24_place_n2
#define VG_TRAIL1_DRAW fx_vgrid_trail1_draw_b107
#define VG_TRAIL2_DRAW fx_vgrid_trail2_draw_b107
#define VG_GRID_DRAW fx_vgrid_grid_draw_b107
#define VG_SPARKS
#define VG_SPARKS_PLACE fx_vgrid_sparks_place_b107
#define VG_SPARKS_DRAW fx_sparks128_draw_r3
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
#undef VG_SPARKS
#undef VG_SPARKS_PLACE
#undef VG_SPARKS_DRAW
