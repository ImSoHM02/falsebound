/* b107's vgrid step: vg_step.inc with its own callees. */
struct FxVolleyTrailPlaceR2Work;
struct FxVolleyTrailPlaceR2Scratch;
struct FxGrid24PlaceN2Work;
struct FxGrid24PlaceN2Scratch;
static void fx_volley_trail_place_r2(FxWaveCtl* ctl, struct FxVolleyTrailPlaceR2Work* w, struct FxVolleyTrailPlaceR2Scratch* sc);
static void fx_grid24_place_n2(FxGridTop* top, struct FxGrid24PlaceN2Work* w, struct FxGrid24PlaceN2Scratch* s);
struct FxSparks128DrawR3Work;
struct FxSparks128DrawR3Scratch;
static void fx_sparks128_draw_r3(FxWaveHost230* host, struct FxSparks128DrawR3Work* w, struct FxSparks128DrawR3Scratch* s);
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
#include "effect/lib/volley_grid/vg_step.inc"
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
