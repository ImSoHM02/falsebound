/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Map scene (SCENE_MAP = 6), the large first unit of region A
 * (src/game/map.c, 0x800060C8-0x80026718): unit movement and
 * collision, mission script commands, battle triggers, HUD and the five
 * scene hooks (leave, update, draw, second draw, enter).
 */
#ifndef GAME_MAP_H
#define GAME_MAP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/card.h>
#include <game/map_types.h>
#include <game/marshal.h>
#include <game/asset_path.h>
#include <game/hud.h>
#include <game/ui.h>

/*
 * Objects of the unit's .bss. They are separate objects in the compiled unit,
 * although together they make up one region.
 */
extern MapScene g_map;
extern MapUnit g_map_units[3][MAP_UNITS_PER_SIDE]; /* [0] player units, [1] enemy units, [2] bases */
/* Rows of the stage geometry table: the console's table has 25 (stages 0-24), and map_build_bases indexes it by the stage without a
 * bound (a stage above 24 reads past it). The PC build gives it a row for every stage id the rest of the code accepts (stage_def_get
 * 0-29); the extra rows start empty and the PC layer fills them. */
#ifdef TARGET_PC
#define MAP_STAGE_NODE_ROWS 30
#else
#define MAP_STAGE_NODE_ROWS 25
#endif
extern MapStageNode map_stage_nodes[MAP_STAGE_NODE_ROWS][8]; /* .data, 0x80181540: static stage geometry, 25 stages x 8 bases (0xC80 bytes) */
extern u8 map_radar_blink; /* .data, 0x801821C0: blink alpha of the radar pointer (starts at 0x80, faded between 0x20 and 0x80) */
extern MapNodes g_map_nodes;
extern MapFogState g_map_fog;         /* time-of-day environment, MapScene + 0x77C8 .. 0x7AAC (see map_types.h) */
extern MapFogKey g_map_fog_keys[3];
extern MapLightState g_map_lights[3];
extern MapLightDesc g_map_light_descs[3];
extern MapLightKey g_map_light_keys[3][3];
extern MapCamera g_map_camera;
extern MapPadSnap g_map_pad;

/* Bits of MapUnit.flags. */
#define MAPUNIT_ACTIVE 0       /* bit 0: out on the map */
#define MAPUNIT_TARGET 1       /* bit 1: has a target (moving), player and enemy units alike */
#define MAPUNIT_REAIM 2        /* bit 2 (0x4): turn toward the target again; set by every order and step, cleared by map_units_move */
#define MAPUNIT_AT_BASE 3      /* bit 3 (0x8): reached a base (enter_node), waits for map_unit_arrive; such a unit can't be picked */
#define MAPUNIT_DEFEATED 4     /* bit 4 (0x10): defeated (script condition 60); set when all three of its monsters are at 0 HP */
#define MAPUNIT_PARKED 5       /* bit 5 (0x20): sent while garrisoned; queued_group/queued_index wait for map_unit_leave_base */
#define MAPUNIT_IN_QUEUE 9     /* bit 9 (0x200): in the selection panel's send queue (MapScene.sel_queue) */
#define MAPUNIT_CURSOR 10      /* bit 10 (0x400): highlighted by the camera's unit cycle */
#define MAPUNIT_HOVER 11       /* bit 11 (0x800): under the pointer (map_hover_update counts these) */
#define MAPUNIT_HILITE_UP 12   /* bit 12 (0x1000): the hover highlight pulse is brightening (cleared at the top, set at the bottom) */
#define MAPUNIT_PUSHED 18      /* bit 18 (0x40000): the unit has a push-out target this frame */

/* One entry of the work stack of the collision push-out (map_push_units_apart): which unit (side, index) is being pushed. 0xFF = empty. */
typedef struct PushEntry {
    u8 side;
    u8 idx;
} PushEntry;

/* Prototypes of this unit (names are the symbols.txt names). */
/* The map scene's entry points (the scene dispatch in scene.c calls them). */
void map_enter(int resume);
void map_exit(void);
void map_update(void);
void map_draw_3d(void);
void map_draw_hud(void);
int map_push_units_apart(void);
void map_fx_update(void);
void map_dust_init(void);
void map_spark_c_init(void);
void map_spark_b_init(void);
void map_spark_a_init(void);
void map_draw_gauges(void);
int map_engage_step(void);
void map_draw_base_menu(void);
void map_engage_init(void);
int map_frame_step(HudFrame* frame);
int map_heal_affordable(u8 mon);
int map_shop_affordable(u8 slot);
int map_refill_affordable(u8 slot);
int map_item_apply(u8 unit, u8 mon, u8 slot, u8 target);
int map_item_use(u8 unit, u8 mon, u8 slot);
int map_item_usable(u8 unit, u8 mon, u8 slot);
int map_facility_affordable(void);
void map_draw_base_list(void);
void map_base_menu_init(void);
void map_menu_outline_init(void);
void map_draw_info_box(void);
void map_draw_unit_info(void);
void map_unit_info_init(void);
void map_draw_sel_panel(void);
void map_sel_panel_init(void);
void map_draw_monster_status(u8 alpha);
void map_draw_marshal_status(u8 alpha);
void map_draw_base_status(u8 alpha);
void map_draw_status_portraits(u8 alpha);

/* Functions of this unit, batch 3. */
void map_status_update(void);
void map_status_init(void);
void map_radar_update(void);
void map_draw_briefing(void);
void map_draw_event_popup(void);
void map_draw_clock(void);
void map_clock_init(void);
void map_draw_pointer_arrow(HudXform* t);
void map_pointer_update(void);
void map_rings_init(void);
void map_pointer_init(void);
int map_affinity_drift(int side, int unit, int amount);
u16 map_army_rating(void);
void map_cannon_update(void);
void map_radar_init(void);
void map_cam_update(void);
void map_draw_marker(int mode, u8 side, u8 unit, const char* text);
int map_base_event(int kind, int base);
int map_unit_enter_base(int side, s32 unit);
int map_unit_arrive(int side, s32 unit);
int map_unit_check_contact(int unit);
void map_units_move(void);
void map_enemy_ai(void);
void map_send_queue(void);
void map_spawn_units(void);
void map_build_bases(void);
void map_on_script_loaded(void);
void map_units_upkeep(void);
void map_send_unit(u8 unit);
int map_unit_leave_base(u8 side, u8 unit, u8 tkind, u8 tidx);
void map_hover_update(u8 hi, u8 lo, u8 out_step, u8 step);
void map_draw_range_ring(void);

/* Functions of other units. */
int evt_is_running(void);
int evt_stop(void);
int evt_start(int index);
u8 map_terrain_at(Vec* pos);    /* terrain id at the position, 0x63 = a wall cell (the grid clamps positions past its edge); stores the height in pos->y */
s32 battle_side_set_army_slot(s32 side, s32 slot); /* defined in battle.c: 1 if set, 0 if out of range */
s32 battle_intro_reset(s32 load);
s32 battle_intro_update(void);
s32 battle_get_winner(void);
u32 sys_frame_count_get(void);   /* GameSysState.frame_count (scene.h) */

#endif /* GAME_MAP_H */
