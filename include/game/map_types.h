/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The real-time map ("RTS layer", scene SCENE_MAP = 6, code in region A).
 * One large state object at 0x8018E280 (MapScene, 0x7B48 bytes up to the hub
 * state at 0x80195DC8) holds the map flags, game clock, HUD widgets and the
 * unit array. Units are marshal-led groups (an ArmySlot each) that move
 * between bases (towns/forts, "nodes"); when a unit reaches an enemy base the
 * battle scene (SCENE_BATTLE) is pushed.
 *
 * The addresses of the sub-objects relative to the start of MapScene are what
 * the compiled code uses (g_map + 0x2B28 is the unit array), so they
 * are listed as constants. The structure below only spells out the regions
 * that were identified. Of the HUD widgets only the offsets are known.
 */
#ifndef GAME_MAP_TYPES_H
#define GAME_MAP_TYPES_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/card.h>
#include <game/hud_fx.h>
#include <game/hub.h>
#include <game/marshal.h>

#define MAP_UNITS_PER_SIDE 8
#define MAP_SIDES 2        /* group 0 = player units, group 1 = enemy units; group 2 = bases */
#define MAP_SIDE_PLAYER 0  /* the groups of g_map_units[group][index] */
#define MAP_SIDE_ENEMY 1
#define MAP_SIDE_BASES 2

/* MapNode.owner: the side that holds a base; 0 and 1 are also the unit groups of its garrison. */
#define MAP_OWNER_PLAYER 0
#define MAP_OWNER_ENEMY 1
#define MAP_OWNER_NEUTRAL 2 /* a third party: yellow ring, counted apart by SCRIPT_COND_BASE_COUNT */
#define MAP_OWNER_NONE 0xFF /* node record unused (script file) */

#define MAP_GROUP_STRIDE 0x1900
#define MAP_UNIT_SIZE 0x320
#define MAP_NODE_COUNT 8
#define MAP_NODE_SIZE 0x34

/* Offsets of the sub-objects inside the map scene state (base 0x8018E280). */
#define MAPSCENE_OFS_HUD_GAUGES 0x2A74  /* two 0x58 byte widgets (hud_panel_init) at +0x2A74 and +0x2ACC */
#define MAPSCENE_OFS_UNITS 0x2B28       /* MapUnit[3][8], 0x4B00 bytes = 0x80190DA8 */
#define MAPSCENE_OFS_NODES 0x7628       /* MapNode[], 0x484 bytes = 0x801958A8 (script layout) */
#define MAPSCENE_OFS_CAMERA 0x7AAC      /* MapCamera, 0x84 bytes = 0x80195D2C */
#define MAPSCENE_SIZE 0x7B48

/* Clock: the map clock advances 2 game seconds per update (second += 2). */
#define MAP_CLOCK_SECONDS_PER_UPDATE 2
#define MAP_UPDATES_PER_GAME_MINUTE 30
#define MAP_UPDATES_PER_GAME_HOUR 1800
#define MAP_UPDATES_PER_GAME_DAY 43200

/* Bits of MapScene.flags (masks; MAPBIT_* are the bit numbers TestBit takes). Every bit: handbook, "MapScene.flags". */
/* bit 0: an event popup or a cannon shot holds the map, the game clock stops (map_clock_tick) */
#define MAPFLAG_ACTIVE 0x00000001
#define MAPFLAG_START_TOGGLE 0x00000002 /* bit 1: toggled by START on controller 1; never read */
#define MAPFLAG_BATTLE_NEXT 0x00000400 /* bit 10: next update pushes SCENE_BATTLE (map_update) */
#define MAPFLAG_ENGAGE_BLOCK 0x00000800 /* bit 11: a script block runs for the current engagement */
#define MAPFLAG_END_MISSION 0x00001000 /* bit 12: mission over, map_update pops back to the hub */
#define MAPFLAG_CANNON_LABEL 0x00002000 /* bit 13: a cannon's target label is shown */
#define MAPFLAG_NIGHT 0x00100000    /* bit 20: it is night (the dawn and dusk cues play once each) */
#define MAPFLAG_CAMERA_MOVE 0x01000000 /* bit 24: a script camera move runs */
/* bit 29: with END_MISSION, the mission was cleared: map_update advances GameData.mission */
#define MAPFLAG_CLEARED 0x20000000
#define MAPFLAG_CLOCK_RESYNC 0x40000000 /* bit 30: the next map_draw_3d sets the sky model's frame from the clock */
#define MAPFLAG_UNIT_ANIMS 0x80000000 /* bit 31: the next map_units_move refreshes every unit's animation set */

#define MAPBIT_ACTIVE 0
#define MAPBIT_START_TOGGLE 1
#define MAPBIT_BATTLE_NEXT 10
#define MAPBIT_ENGAGE_BLOCK 11
#define MAPBIT_END_MISSION 12
#define MAPBIT_CANNON_LABEL 13
#define MAPBIT_NIGHT 20
#define MAPBIT_CAMERA_MOVE 24
#define MAPBIT_CLEARED 29
#define MAPBIT_CLOCK_RESYNC 30
#define MAPBIT_UNIT_ANIMS 31

/*
 * Map mode (MapScene.mode, +0x14). 0 is normal play. 3 is set when the map is
 * entered (map_enter) and again after some script commands. 4 is set by script
 * opcode 39 (end of mission). 9 is set while an engagement is staged before the
 * battle (map_unit_arrive, map_engage_step). 0x3E7 is the debug start. In 3, 4, 9 and
 * 0x3E7 the interactive AI/camera/HUD updates of map_update are skipped.
 * Modes 1 and 2 are set by map_input: Z opens the unit list, A or Y on a base
 * opens the base menu.
 */
#define MAPMODE_PLAY 0
#define MAPMODE_UNIT_LIST 1
#define MAPMODE_BASE_MENU 2
#define MAPMODE_INTRO 3
#define MAPMODE_END 4
#define MAPMODE_ENGAGE 9
#define MAPMODE_DEBUG 0x3E7

/*
 * Map phase (MapScene.phase, +0x18): the step inside the mode. The values
 * belong to a mode: 0xA is the unit info window in mode 0, the status window
 * in mode 1 and the garrison list in mode 2. Every mode starts at 0.
 */
#define MAP_PHASE_TOP 0                 /* mode 0 free pointer, mode 1 browsing the list, mode 2 the command list */

/* Mode 0 (MAPMODE_PLAY). */
#define MAP_PHASE_MOVE 1                /* A on a player unit: choose its destination with the pointer */
#define MAP_PHASE_INFO 0xA              /* unit info window, marshal page */
#define MAP_PHASE_INFO_MONSTERS 0xB     /* choose one of the three monsters; L and R change info_kind */
#define MAP_PHASE_CARD_ROWS 0xC         /* card page (info_kind 2): choose a card to use */
#define MAP_PHASE_CARD_TARGET 0xD       /* choose the monster the card is used on */
#define MAP_PHASE_CARD_USED 0xE         /* the card was used; back to the card rows when info_timer runs out */
#define MAP_PHASE_ABILITY_ROWS 0x15     /* ability rows (info_kind 0) */
#define MAP_PHASE_BATTLE_ARTS_ROWS 0x16 /* the Battle Art and special attack rows (info_kind 1) */

/* Mode 1 (MAPMODE_UNIT_LIST). */
#define MAP_PHASE_LIST_QUEUE 1          /* X queued units to send together */
#define MAP_PHASE_LIST_SEND 2           /* choose the destination of the queue; A sends it */
#define MAP_PHASE_LIST_STATUS 0xA       /* status window of the listed unit */
#define MAP_PHASE_LIST_STATUS_MONSTERS 0xB /* browse its three monsters */

/* MapScene.menu_kind: the base menu's commands, top to bottom. */
#define BASE_MENU_TEAM 0        /* TEAM COMMAND */
#define BASE_MENU_EQUIPMENT 1   /* EQUIPMENT: build facilities */
#define BASE_MENU_REPLENISH 2   /* REPLENISH: needs a Supply Unit */
#define BASE_MENU_TRADER 3      /* TRADER: needs an event or a Trade Union */
#define BASE_MENU_HEALING 4     /* HEALING: needs a Healer */

/* Mode 2 (MAPMODE_BASE_MENU), one block of phases per command (menu_kind). */
#define MAP_PHASE_BASE_TEAM 0xA         /* TEAM COMMAND: the garrison tiles */
#define MAP_PHASE_BASE_TEAM_DEST 0xB    /* choose where the garrison unit goes */
#define MAP_PHASE_BASE_BUILD 0x14       /* EQUIPMENT: choose a facility and a slot */
#define MAP_PHASE_BASE_BUILD_ASK 0x16
#define MAP_PHASE_BASE_BUILD_DONE 0x1D
#define MAP_PHASE_BASE_REFILL_UNIT 0x1E /* REPLENISH: the garrison */
#define MAP_PHASE_BASE_REFILL_MONSTER 0x1F
#define MAP_PHASE_BASE_REFILL_CARDS 0x20 /* the monster's three card rows */
#define MAP_PHASE_BASE_REFILL_ASK 0x21
#define MAP_PHASE_BASE_REFILL_DONE 0x27
#define MAP_PHASE_BASE_SHOP 0x28        /* TRADER: the three shop rows */
#define MAP_PHASE_BASE_SHOP_ASK 0x29
#define MAP_PHASE_BASE_SHOP_DONE 0x31
#define MAP_PHASE_BASE_HEAL_UNIT 0x32   /* HEALING: the garrison */
#define MAP_PHASE_BASE_HEAL_MONSTER 0x33
#define MAP_PHASE_BASE_HEAL_ASK 0x34
#define MAP_PHASE_BASE_HEAL_DONE 0x3B

/* One base of the static stage geometry table (map_stage_nodes[25][8] in .data, 0x10 bytes each) that map_build_bases
   copies into the nodes. */
typedef struct MapStageNode {
    /* 0x00 */ f32 x;              /* the node gets 2.0 * x and 2.0 * z */
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ u8 radius;          /* MapNode.radius */
    /* 0x0D */ u8 type;            /* MapNode.type, 0xFF = unused slot */
    /* 0x0E */ s16 heading;        /* MapNode.heading */
} MapStageNode;                    /* size 0x10 */
GAME_STATIC_ASSERT(assert_sizeof_MapStageNode, sizeof(MapStageNode) == 0x10);

/*
 * A base ("node": town, fort or camp), the 0x34 byte record built by
 * map_build_bases for each of the 8 bases of the mission. Geometry comes from the
 * static stage table at 0x80181540 (25 stages x 8 x 0x10 bytes in .data). The
 * rest comes from the mission script (.lsc) node records (0x11 bytes each, starting
 * at script offset 0x11). MapUnit.data points here for the bases of group 2.
 */
typedef struct MapNode {
    /* 0x00 */ f32 x;              /* 2.0 * stage geometry x */
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;              /* 2.0 * stage geometry z */
    /* 0x0C */ s16 heading;        /* degrees; map_build_bases turns it into MapUnit.heading (pi * heading / 180) */
    /* 0x0E */ u8 radius;          /* base radius index (MapUnit.radius) */
    /* 0x0F */ u8 type;            /* 0xFF = node unused, otherwise terrain/arena type (switch in map_unit_arrive) */
    /* 0x10 */ u8 owner;           /* MAP_OWNER_*: side that owns the base, script byte 0x11 */
    /* 0x11 */ u8 attitude;        /* base attitude 0..5 (SUBJUGATED .. REBELLIOUS, message 0x5B4 + attitude); decides
                                      how often a garrison heals */
    /* 0x12 */ u8 kind : 4;        /* high nibble: base kind from the script, 1 = headquarters
                                      (MapScene.hq_player/hq_enemy) */
    /* 0x12 */ u8 event : 4;       /* low nibble: 1 if a random roll (script chance) succeeded or facility 6 */
    /* 0x13 */ u8 garrison_count;  /* number of units inside */
    /* 0x14 */ u8 garrison[8];     /* indices of the garrisoned units, 0xFF = empty */
    /* 0x1C */ union {
        u8 facility[2];            /* the two facility slots, indexed by the facility the menu is building */
        struct {
            u8 facility_a;         /* facility kinds from the script; 1 and 2 start a build timer; 3 and 6 are special
                                      cases */
            u8 facility_b;
        };
    };
    /* 0x1E */ union {
        u8 unk1E[4];
        u16 timer[2];              /* frames until facility 0/1 is ready (0x708 when it is built, drawn as a gauge over
                                      0xE10) */
    };
    /* 0x22 */ u16 value;          /* script byte * 10 */
    /* 0x24 */ u8 reward_card;     /* skill card the player gets with `value` gold when a player unit first takes the
                                      base (skill_card_add below 0x3D) */
    /* 0x25 */ u8 chance;          /* percent chance used for the event roll */
    /* 0x26 */ struct {
        u8 skill;                  /* SkillDef id for sale, SKILL_NONE if empty */
        u8 state;                  /* 0xFF at init */
        u16 price;                 /* SkillDef.price & 0x7FFF */
    } shop[3];
    /* 0x32 */ u8 pad32[2];
} MapNode;                         /* size 0x34 */
GAME_STATIC_ASSERT(assert_sizeof_MapNode, sizeof(MapNode) == 0x34);
GAME_STATIC_ASSERT(assert_MapNode_garrison, GAME_OFFSETOF(MapNode, garrison) == 0x14);
GAME_STATIC_ASSERT(assert_MapNode_value, GAME_OFFSETOF(MapNode, value) == 0x22);
GAME_STATIC_ASSERT(assert_MapNode_shop, GAME_OFFSETOF(MapNode, shop) == 0x26);

/* The base records (the object at 0x801958A8, 0x1A0 bytes; MapScene + 0x7628). The 0x2E4 bytes behind it up to the
 * camera are the time-of-day environment below (five objects). The compiled code reaches them as g_map + offset, so the
 * original had them as separate objects of the unit. */
typedef struct MapNodes {
    MapNode node[MAP_NODE_COUNT];
} MapNodes;

/*
 * Time-of-day environment of the map (map_env_unpack unpacks the stage record into it, map_fog_update,
 * map_lights_update and map_lights_init blend it as the game clock runs). The stage record (StageDef.env) has three
 * stories of 0x1D0 bytes, each a fog and eight lights. The map uses three keys (morning, day, night) of the fog and of
 * the first three lights (ambient, directional, point). Every key carries `time` = {hour it becomes current, hours its
 * blend into the next key takes, hour of the next key}.
 */
typedef struct MapFogKey {
    /* 0x00 */ u8 unk0[9];
    /* 0x09 */ u8 time[3];
    /* 0x0C */ s32 type;           /* fog type (fog_set_simple) */
    /* 0x10 */ f32 start;
    /* 0x14 */ f32 end;
    /* 0x18 */ u8 unk18[4];
    /* 0x1C */ u8 rgb[3];
    /* 0x1F */ u8 unk1F;
} MapFogKey;                       /* size 0x20 */

typedef struct MapFogState {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u8 key;             /* index of the current key */
    /* 0x09 */ u8 time[3];         /* time triple of the current key */
    /* 0x0C */ s32 type;
    /* 0x10 */ f32 start;
    /* 0x14 */ f32 end;
    /* 0x18 */ f32 end_step;       /* change of `end` per update while a blend runs */
    /* 0x1C */ u8 rgb[3];          /* the colour as handed to fog_set_simple (GXColor) */
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ f32 rgbf[3];        /* the same colour as floats, stepped by rgb_step */
    /* 0x2C */ f32 rgb_step[3];
} MapFogState;                     /* size 0x38 */

typedef struct MapLightKey {
    /* 0x00 */ u8 unk0[9];
    /* 0x09 */ u8 time[3];
    /* 0x0C */ s32 flags;          /* creator flags (4 diffuse, 8 specular, 0x10 alpha) */
    /* 0x10 */ u8 rgb[3];
    /* 0x13 */ u8 unk13;
    /* 0x14 */ f32 pos[3];
} MapLightKey;                     /* size 0x20 */

/* Point light parameters of a key (HSD_LightPointDesc layout). */
typedef struct MapLightDesc {
    /* 0x00 */ f32 ref_br;
    /* 0x04 */ f32 ref_dist;
    /* 0x08 */ u32 dist_func;
} MapLightDesc;                    /* size 0xC */

typedef struct MapLightState {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u8 key;
    /* 0x09 */ u8 time[3];
    /* 0x0C */ s32 flags;
    /* 0x10 */ u8 rgb[3];          /* GXColor handed to the light creator */
    /* 0x13 */ u8 unk13;
    /* 0x14 */ f32 rgbf[3];
    /* 0x20 */ f32 rgb_step[3];
    /* 0x2C */ f32 pos[3];
    /* 0x38 */ f32 pos_step[3];
    /* 0x44 */ MapLightDesc desc;  /* point light only */
    /* 0x50 */ f32 desc_step[2];
} MapLightState;                   /* size 0x58 */

GAME_STATIC_ASSERT(assert_sizeof_MapFogKey, sizeof(MapFogKey) == 0x20);
GAME_STATIC_ASSERT(assert_sizeof_MapFogState, sizeof(MapFogState) == 0x38);
GAME_STATIC_ASSERT(assert_sizeof_MapLightKey, sizeof(MapLightKey) == 0x20);
GAME_STATIC_ASSERT(assert_sizeof_MapLightState, sizeof(MapLightState) == 0x58);

/*
 * A map object: a unit (groups 0 and 1) or a base (group 2). 0x320 bytes,
 * 24 of them at 0x80190DA8 (3 groups of 8, MAP_GROUP_STRIDE apart).
 * The position block (+0x24..+0x64) is shared by both kinds. +0x68..+0x30F is
 * drawing state: three HudXform records (ground ring, spark emitter, dust and
 * marker point), the ring's HudLineStrip and the projected screen point.
 * Every byte is mapped in docs/game-structs.md.
 */
typedef struct MapUnit {
    /* 0x000 */ u32 flags;         /* bit 0: out on the map (clear while garrisoned in a base), bit 1: has a target
                                    * (moving; `MAPUNIT_TARGET`), bit 4: defeated, bit 10 (0x400): cursor highlight. The
                                    * MAPUNIT_* bit numbers in map.h */
    /* 0x004 */ u32 flags2;
    /* 0x008 */ u32 respawn_timer;          /* 0x2328 is stored when the unit is eliminated */
    /* 0x00C */ void* data;        /* ArmySlot* for units, MapNode* for bases */
    /* 0x010 */ u8 id;             /* units: marshal type; bases: owner side */
    /* 0x011 */ u8 target_group;   /* group of what the unit walks to (2 = a base, 0xFF = only a point) */
    /* 0x012 */ u8 target_index;   /* index of it in that group, 0xFF = none */
    /* 0x013 */ u8 base;           /* units: index of the base the unit is in/heads to, 0xFF = none (set by
                                      map_spawn_units) */
    /* 0x014 */ u8 queued_group;   /* target (group, index) of a unit sent while garrisoned (map_send_queue), applied by
                                      map_unit_leave_base; 0xFF = none */
    /* 0x015 */ u8 queued_index;
    /* 0x016 */ u8 timer;          /* countdown in frames (set to 0x96 = 5 s by map_push_units_apart); the HUD shows
                                      timer / 30 seconds (map_draw_hud) */
    /* 0x017 */ u8 ai_kind;       /* enemy behaviour 0..2 (map_enemy_ai) */
    /* 0x018 */ u8 ai_state;      /* 0 = walking to its chosen base, else chasing a unit */
    /* 0x019 */ u8 ai_target;     /* index of the base or unit chosen */
    /* 0x01A */ u8 terrain;          /* result of map_terrain_at(&x), a position derived value */
    /* 0x01B */ u8 move_kind;      /* high nibble of the first monster's MonsterStats.move */
    /* 0x01C */ u8 speed_class;    /* low nibble: index 0..4 into the movement speed table (5 floats, read-only
                                      data) */
    /* 0x01D */ u8 hilite;        /* alpha of the selection highlight (0x20..0x80), stepped by map_hover_update */
    /* 0x01E */ u8 pad1E[2];
    /* 0x020 */ f32 y_offset;       /* added to the ground height after every map_terrain_at */
    /* 0x024 */ f32 radius;        /* collision radius = unit_scale * size class (map_spawn_units) */
    /* 0x028 */ f32 target_radius;  /* radius of the target: a base's radius, 0 for a unit, 1.0 for a point (arrival
                                       test) */
    /* 0x02C */ union {
        struct {
            f32 x;                 /* position, map units */
            f32 y;
            f32 z;
        };
        Vec pos;                   /* the same position as a vector (map_input and the script interpreter
                                      map_script_step copy it as a struct) */
    };
    /* 0x038 */ f32 rot_x;          /* model rotation (rot_x, heading, +0x40) handed to model_set_rot as a Vec */
    /* 0x03C */ f32 heading;       /* atan2(velocity), map_enter */
    /* 0x040 */ u8 unk40[0x10];
    /* 0x050 */ f32 target_x;      /* where the unit is heading */
    /* 0x054 */ f32 target_y;
    /* 0x058 */ f32 target_z;
    /* 0x05C */ f32 vel_x;
    /* 0x060 */ f32 vel_y;
    /* 0x064 */ f32 vel_z;
    /* 0x068 */ HudXform ring_xf;  /* transform of the ground ring: pos = the unit's position with y = 0 (bases: every
                                    * frame too). Its matrix is the view hud_draw_line_strip draws the ring with
                                    * (unit_rings_draw in map_draw_3d). Reset and built by map_draw_3d, scale and rot
                                    * stay at the reset values */
    /* 0x0BC */ u32 ring_flags;     /* +0xBC..+0x24C is the HudLineStrip of the ground ring (hud_draw_line_strip;
                                       ring_color, ring follow) */
    /* 0x0C0 */ u32 ring_draw_count;
    /* 0x0C4 */ u8 ring_blend;
    /* 0x0C5 */ u8 ring_width;     /* 0x24 at init */
    /* 0x0C6 */ u8 ring_pad[2];    /* HudLineStrip.padA, never accessed */
    /* 0x0C8 */ GXColor ring_color;   /* colour of the ground ring by side (bases: by owner), map_rings_init: RGBA
                                         10 80 10 20, 80 10 10 20, 80 60 10 20. A GXColor like MapPointer.ring_color:
                                         the stores are struct copies, address before value (map_engage_step,
                                         map_unit_arrive) */
    /* 0x0CC */ Vec ring[32];     /* the ring of 32 points around the unit, radius ring_radius */
    /* 0x24C */ f32 ring_radius;  /* MapUnit.radius at init */
    /* 0x250 */ f32 ring_pulse;   /* 0.5 at init */
    /* 0x254 */ HudXform spark_xf; /* transform of the spark emitter (units only): pos = the unit's position (y kept).
                                    * Its matrix is the view passed to hud_draw_sparks (map_fx_update). Scale and rot
                                    * stay at the reset values */
    /* 0x2A8 */ u8 pad2A8[3];      /* never accessed */
    /* 0x2AB */ u8 spark_alpha;    /* alpha of the spark emitter of this unit, stepped toward 0x20/0x80
                                      (map_fx_update) */
    /* 0x2AC */ HudXform dust_xf;  /* transform of the dust billboards (units only). After the unit stops (flag bit 1
                                    * clear), scale grows toward 3.0 in steps of 0.2; it is held at 0.2 while the unit
                                    * has a target (map_fx_update). Rot stays 0; pos is the model centre
                                    * (model_get_center), the point the HUD markers and the camera cycle use
                                    * (map_draw_marker, cam_track). Its matrix is the view of hud_draw_billboards */
    /* 0x300 */ u8 pad300[3];      /* never accessed */
    /* 0x303 */ u8 dust_alpha;     /* held at 0x30 while the unit has a target; after it stops the dust puff is drawn
                                      and fades by 2 a frame */
    /* 0x304 */ Vec screen;        /* dust_xf.pos projected by map_world_to_screen every frame (x, y in pixels from the
                                    * centre, z view depth); written by map_draw_3d, read by nothing in main.dol */
    /* 0x310 */ f32 push_x;        /* collision push-out target (map_push_units_apart) */
    /* 0x314 */ f32 push_y;        /* ground height at the target, written by map_terrain_at(&push_x) */
    /* 0x318 */ f32 push_z;
    /* 0x31C */ s32 push_timer;    /* set to 10 when a push-out starts; counts the frames vec_step_toward still moves
                                      the unit */
} MapUnit;                         /* size 0x320 */
GAME_STATIC_ASSERT(assert_sizeof_MapUnit, sizeof(MapUnit) == 0x320);
GAME_STATIC_ASSERT(assert_MapUnit_radius, GAME_OFFSETOF(MapUnit, radius) == 0x24);
GAME_STATIC_ASSERT(assert_MapUnit_x, GAME_OFFSETOF(MapUnit, x) == 0x2C);
GAME_STATIC_ASSERT(assert_MapUnit_target, GAME_OFFSETOF(MapUnit, target_x) == 0x50);
GAME_STATIC_ASSERT(assert_MapUnit_push, GAME_OFFSETOF(MapUnit, push_x) == 0x310);
GAME_STATIC_ASSERT(assert_MapUnit_ring_xf, GAME_OFFSETOF(MapUnit, ring_xf) == 0x68);
GAME_STATIC_ASSERT(assert_MapUnit_ring_flags, GAME_OFFSETOF(MapUnit, ring_flags) == 0xBC);
GAME_STATIC_ASSERT(assert_MapUnit_ring_pad, GAME_OFFSETOF(MapUnit, ring_pad) == 0xC6);
GAME_STATIC_ASSERT(assert_MapUnit_ring_radius, GAME_OFFSETOF(MapUnit, ring_radius) == 0x24C);
GAME_STATIC_ASSERT(assert_MapUnit_spark_xf, GAME_OFFSETOF(MapUnit, spark_xf) == 0x254);
GAME_STATIC_ASSERT(assert_MapUnit_pad2A8, GAME_OFFSETOF(MapUnit, pad2A8) == 0x2A8);
GAME_STATIC_ASSERT(assert_MapUnit_spark_alpha, GAME_OFFSETOF(MapUnit, spark_alpha) == 0x2AB);
GAME_STATIC_ASSERT(assert_MapUnit_dust_xf, GAME_OFFSETOF(MapUnit, dust_xf) == 0x2AC);
GAME_STATIC_ASSERT(assert_MapUnit_pad300, GAME_OFFSETOF(MapUnit, pad300) == 0x300);
GAME_STATIC_ASSERT(assert_MapUnit_dust_alpha, GAME_OFFSETOF(MapUnit, dust_alpha) == 0x303);
GAME_STATIC_ASSERT(assert_MapUnit_screen, GAME_OFFSETOF(MapUnit, screen) == 0x304);
GAME_STATIC_ASSERT(assert_MapUnit_push_y, GAME_OFFSETOF(MapUnit, push_y) == 0x314);

/*
 * Map camera, 0x84 bytes at 0x80195D2C (MapScene + 0x7AAC), updated by
 * map_cam_update and map_cam_cycle and pushed to the HSD camera with
 * cam_set_interest (interest) and cam_set_eye (eye).
 */
typedef struct MapCamera {
    /* 0x00 */ u32 flags;          /* bit 10 and 11: cycle to previous/next unit */
    /* 0x04 */ u32 timer;          /* frames left of a camera move */
    /* 0x08 */ u8 xform[0x48];     /* a HudXform (hud_xform_reset, hud_xform_build) */
    /* 0x50 */ f32 focus[3];       /* point the camera looks at (x, y, z) */
    /* 0x5C */ f32 eye[3];         /* camera position */
    /* 0x68 */ f32 offset[3];      /* the focus put on the ground (map_terrain_at): the interest point handed to
                                      cam_set_interest */
    /* 0x74 */ f32 pitch;          /* Euler angles handed to math_mtx_euler, with yaw */
    /* 0x78 */ f32 yaw;
    /* 0x7C */ f32 distance;       /* length of the vector from the focus to the eye (rotated by pitch and yaw) */
    /* 0x80 */ u8 cycle_index;     /* unit highlighted while cycling units, 0..0x18 */
    /* 0x81 */ u8 pad81[3];
} MapCamera;                       /* size 0x84 */
/* Bits of MapCamera.flags (no code sets them in the retail game): step the unit cycle. */
#define MAPCAM_CYCLE_NEXT 0x400
#define MAPCAM_CYCLE_PREV 0x800
#define MAPCAM_BIT_CYCLE_NEXT 10
#define MAPCAM_BIT_CYCLE_PREV 11
GAME_STATIC_ASSERT(assert_sizeof_MapCamera, sizeof(MapCamera) == 0x84);

/*
 * Input snapshot of pad 0 taken by the map input code (map_input), a separate 0x10 byte object right behind the
 * camera (0x80195DB0). The compiled code reaches it as its own object (g_map + 0x7B30), not as a camera field.
 */
typedef struct MapPadSnap {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ s8 stick_x;         /* game_pad_get_stick(0, axis 0..3) and game_pad_get_analog(0, 2/3) */
    /* 0x09 */ s8 stick_y;
    /* 0x0A */ s8 cstick_x;
    /* 0x0B */ s8 cstick_y;
    /* 0x0C */ u8 analog_l;
    /* 0x0D */ u8 analog_r;
    /* 0x0E */ u8 padE[2];
} MapPadSnap;                      /* size 0x10 */
GAME_STATIC_ASSERT(assert_sizeof_MapPadSnap, sizeof(MapPadSnap) == 0x10);

/*
 * The effect emitters at the end of the map state (MapScene.fx, 0x1248..0x2A74). There are three spark
 * emitters (one per terrain kind, each followed by its particles) and the dust billboards of the
 * units. Initialised by map_spark_a_init, map_spark_b_init, map_spark_c_init and map_dust_init, advanced and drawn
 * by map_fx_update. The emitter structures are the HUD ones of hud_fx.h.
 */
typedef struct MapEffects {
    /* 0x1248 */ HudSparks spark_a;                /* terrain 5, 64 particles */
    /* 0x128C */ HudParticle spark_a_parts[0x40];
    /* 0x168C */ HudSparks spark_b;                /* terrain 2 and 3, 128 particles */
    /* 0x16D0 */ HudParticle spark_b_parts[0x80];
    /* 0x1ED0 */ HudSparks spark_c;                /* terrain 1, 128 particles */
    /* 0x1F14 */ HudParticle spark_c_parts[0x80];
    /* 0x2714 */ HudBillboards dust;               /* 64 billboards */
    /* 0x2774 */ Vec dust_rots[0x40];              /* Euler angles of the billboards, filled with random values */
} MapEffects;                                      /* offsets are MapScene offsets */
GAME_STATIC_ASSERT(assert_sizeof_MapEffects, sizeof(MapEffects) == 0x2A74 - 0x1248);
GAME_STATIC_ASSERT(assert_MapEffects_dust, GAME_OFFSETOF(MapEffects, dust) == 0x2714 - 0x1248);
GAME_STATIC_ASSERT(assert_MapEffects_dust_rots, GAME_OFFSETOF(MapEffects, dust_rots) == 0x2774 - 0x1248);

/*
 * The pointer of the map screen, 0x2B0 bytes at MapScene + 0x300. It is a point on the ground moved with the stick,
 * with its ring effect and the target a unit is sent to. Only the fields with evidence are named; the offsets in the
 * comments are MapScene offsets.
 */
typedef struct MapCursor {
    /* 0x300 */ u32 flags;          /* bit 10 (0x400): it follows a unit, bit 20 (0x100000): it was clamped to the
                                       screen */
    /* 0x304 */ u8 arrow_xf_head[0x40]; /* +4: matrix and scale of the arrow's HudXform (0x308..0x35C, built by
                                           map_draw_3d, drawn by map_draw_pointer_arrow) */
    /* 0x344 */ Vec arrow_rot;      /* rot of that HudXform; its pos is `pos` */
    /* 0x350 */ Vec pos;            /* position on the ground (x, height, z) */
    /* 0x35C */ Vec ray;            /* scratch: the screen point converted to a point in the world */
    /* 0x368 */ Vec delta;          /* how far the ground point under the pointer moved (new minus old) */
    /* 0x374 */ f32 screen_x;       /* screen position of the pointer, within [-230, 230] x [-150, 50] */
    /* 0x378 */ f32 screen_y;
    /* 0x37C */ f32 unk37C;
    /* 0x380 */ f32 prev_x;         /* where the pointer was before the stick moved it */
    /* 0x384 */ f32 prev_y;
    /* 0x388 */ f32 unk388;
    /* 0x38C */ f32 margin;         /* 4.0: distance kept from the edge of the map */
    /* 0x390 */ f32 height;         /* ground height at pos, from map_terrain_at */
    /* 0x394 */ s32 fx_flags;       /* flags of the light (light_set_point_attn slot 3), 4 */
    /* 0x398 */ GXColor fx_color;   /* colour of the point light that follows the pointer (rgb 0xFF) */
    /* 0x39C */ Vec fx_pos;         /* position of the light, 40 above the ground point */
    /* 0x3A8 */ f32 fx_attn[6];     /* HSD_LightAttn of the light: a0..a2 = 0, k0, k1 = 0, k2 = 0.0002 (distance
                                       attenuation) */
    /* 0x3C0 */ u8 terrain;         /* map_terrain_at result at pos */
    /* 0x3C1 */ u8 ring_xf_head[0x40C - 0x3C1]; /* +3: matrix, scale and rot of the ring's HudXform (0x3C4..0x418, the
                                                 ring strip's matrix); its pos is `dest` */
    /* 0x40C */ Vec dest;           /* where the selected unit is sent (map_send_unit) */
    /* 0x418 */ u32 ring_flags;     /* +0x418..+0x5A8 is the HudLineStrip of the ring (hud_draw_line_strip), like
                                       MapUnit's */
    /* 0x41C */ u32 ring_draw_count;
    /* 0x420 */ u8 ring_blend;      /* 1 */
    /* 0x421 */ u8 ring_width;      /* 0x18 */
    /* 0x422 */ u8 pad422[2];
    /* 0x424 */ GXColor ring_color;
    /* 0x428 */ Vec ring[32];       /* points of the ring around the pointer, radius ring_radius */
    /* 0x5A8 */ f32 ring_radius;
    /* 0x5AC */ f32 ring_pulse;     /* lift of the ring points above the ground (0.5 at init), like
                                       MapUnit.ring_pulse */
} MapCursor;                        /* size 0x2B0 */
GAME_STATIC_ASSERT(assert_MapCursor_pos, GAME_OFFSETOF(MapCursor, pos) == 0x50);
GAME_STATIC_ASSERT(assert_MapCursor_ring, GAME_OFFSETOF(MapCursor, ring) == 0x128);
/* Bits of MapCursor.flags (masks; MAP_POINTER_BIT_* are the bit numbers TestBit takes). */
#define MAP_POINTER_MARGIN_SHRINK 0x100 /* X steps the screen margin down (set at its maximum 60, cleared at 4) */
#define MAP_POINTER_FOLLOW 0x400        /* it follows a unit */
#define MAP_POINTER_CLAMPED 0x100000    /* it was clamped to the screen */
#define MAP_POINTER_BIT_MARGIN_SHRINK 8
#define MAP_POINTER_BIT_FOLLOW 10
#define MAP_POINTER_BIT_CLAMPED 20
GAME_STATIC_ASSERT(assert_sizeof_MapCursor, sizeof(MapCursor) == 0x2B0);

/* A message window of the map screen (map_draw_briefing, map_draw_event_popup): 0x20 bytes, a fading rectangle with
   texts. */
typedef struct MapPopup {
    /* 0x00 */ u32 flags;   /* bit 0 active, bit 14 fade in, bit 15 fade out */
    /* 0x04 */ s32 timer;   /* frames since it opened */
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 w;
    /* 0x14 */ s32 h;
    /* 0x18 */ u8 mode;     /* which text page */
    /* 0x19 */ u8 alpha;
    /* 0x1A */ u16 value;   /* an amount (gold) or a count */
    /* 0x1C */ u8 id[3];    /* skill ids, or a skill id, pad and a unit index */
    /* 0x1F */ u8 pad1F;
} MapPopup;
GAME_STATIC_ASSERT(assert_sizeof_MapPopup, sizeof(MapPopup) == 0x20);
/* Bits of MapPopup.flags (masks; MAP_POPUP_BIT_* are the bit numbers TestBit takes). */
#define MAP_POPUP_OPEN 1          /* the window is shown */
#define MAP_POPUP_FADE_IN 0x4000  /* alpha rises to 0x80 */
#define MAP_POPUP_FADE_OUT 0x8000 /* alpha falls to 0, then the window closes */
#define MAP_POPUP_BIT_OPEN 0
#define MAP_POPUP_BIT_FADE_IN 14
#define MAP_POPUP_BIT_FADE_OUT 15

/*
 * Core of the map scene state (the identified head of the object at
 * 0x8018E280). Fields past 0x100 are HUD widgets and scratch data, see the
 * MAPSCENE_OFS_* constants and docs/game-structs.md.
 */
/* Bit 0 of MapScene.flags2: the debug start of map mode 0x3E7 (no engagement step). */
#define MAPFLAG2_DEBUG_START 1
#define MAPBIT2_DEBUG_START 0
/* Bit 11 of MapScene.cannon_flags: an enemy facility fired at a player unit (script condition 62 tests and clears it). */
#define MAP_CANNON_FIRED 0x800
#define MAP_CANNON_BIT_FIRED 11

/* Bits of MapScene.sel_state, the unit selection panel (masks; MAP_SEL_BIT_* are the bit numbers). */
#define MAP_SEL_SHOWN 1
#define MAP_SEL_ROWS_EXTEND 0x1000  /* the rows slide out (sel_step up to 0x30) */
#define MAP_SEL_ROWS_RETRACT 0x2000  /* and back */
#define MAP_SEL_FADE_IN 0x4000
#define MAP_SEL_FADE_OUT 0x8000  /* then the panel hides */
#define MAP_SEL_QUEUE_IN 0x100000  /* a unit's picture flies into the send queue */
#define MAP_SEL_QUEUE_OUT 0x200000  /* the first queued picture flies out */
#define MAP_SEL_BIT_SHOWN 0
#define MAP_SEL_BIT_ROWS_EXTEND 12
#define MAP_SEL_BIT_ROWS_RETRACT 13
#define MAP_SEL_BIT_FADE_IN 14
#define MAP_SEL_BIT_FADE_OUT 15
#define MAP_SEL_BIT_QUEUE_IN 20
#define MAP_SEL_BIT_QUEUE_OUT 21

/* Bits of MapScene.info_state, the unit info window (masks; MAP_INFO_BIT_* are the bit numbers). */
#define MAP_INFO_SHOWN 1
#define MAP_INFO_FADE_IN 0x4000
#define MAP_INFO_FADE_OUT 0x8000  /* then the window hides */
#define MAP_INFO_CURSOR_INIT 0x80000  /* set up the selection frame (after the fade-in) */
#define MAP_INFO_BIT_SHOWN 0
#define MAP_INFO_BIT_FADE_IN 14
#define MAP_INFO_BIT_FADE_OUT 15
#define MAP_INFO_BIT_CURSOR_INIT 19

/* Bits of MapScene.menu_state, the base menu window (masks; MAP_MENU_BIT_* are the bit numbers). */
#define MAP_MENU_SHOWN 1
#define MAP_MENU_SLIDE_IN 0x400
#define MAP_MENU_SLIDE_OUT 0x800  /* then the window hides */
#define MAP_MENU_CURSOR_INIT 0x80000  /* set up the selection frame */
#define MAP_MENU_COMMAND_START 0x100000  /* a command opens: reset the rows, start the resize */
#define MAP_MENU_RESIZE_X 0x200000
#define MAP_MENU_RESIZE_Y 0x400000
#define MAP_MENU_TEAM_CHECK 0x2000000  /* a garrisoned unit was sent: fix the row cursor */
#define MAP_MENU_PAY 0x4000000  /* apply the paid build, refill, purchase or healing */
#define MAP_MENU_ADD_CARDS 0x8000000  /* add the bought skill cards */
#define MAP_MENU_BIT_SHOWN 0
#define MAP_MENU_BIT_SLIDE_IN 10
#define MAP_MENU_BIT_SLIDE_OUT 11
#define MAP_MENU_BIT_CURSOR_INIT 19
#define MAP_MENU_BIT_COMMAND_START 20
#define MAP_MENU_BIT_RESIZE_X 21
#define MAP_MENU_BIT_RESIZE_Y 22
#define MAP_MENU_BIT_TEAM_CHECK 25
#define MAP_MENU_BIT_PAY 26
#define MAP_MENU_BIT_ADD_CARDS 27

/* Bits of MapScene.radar_flags (masks; MAP_RADAR_BIT_* are the bit numbers). Each move bit clears itself when its
   step is done. */
#define MAP_RADAR_SHOWN 1
#define MAP_RADAR_SLIDE_IN 0x400   /* slides down into view */
#define MAP_RADAR_SLIDE_OUT 0x800  /* slides up out of view, then hides */
#define MAP_RADAR_GROW 0x1000      /* the map grows to 270 x 270, big dots */
#define MAP_RADAR_SHRINK 0x2000    /* back to 90 x 90, small dots */
#define MAP_RADAR_FADE_IN 0x4000
#define MAP_RADAR_FADE_OUT 0x8000
#define MAP_RADAR_BIT_SHOWN 0
#define MAP_RADAR_BIT_SLIDE_IN 10
#define MAP_RADAR_BIT_SLIDE_OUT 11
#define MAP_RADAR_BIT_GROW 12
#define MAP_RADAR_BIT_SHRINK 13
#define MAP_RADAR_BIT_FADE_IN 14
#define MAP_RADAR_BIT_FADE_OUT 15

/* Bits of MapScene.stat_flags, the monster status window (masks; MAP_STAT_BIT_* are the bit numbers). */
#define MAP_STAT_SHOWN 1
#define MAP_STAT_CLOSE_LEFT 0x200  /* slides out to the left, hides and brings the radar back */
#define MAP_STAT_RISE 0x400        /* rises from the bottom edge */
#define MAP_STAT_DROP 0x800        /* drops below the bottom edge, then hides */
#define MAP_STAT_EXPAND 0x1000     /* grows up to the top of the screen */
#define MAP_STAT_COLLAPSE 0x2000   /* back to its normal height */
#define MAP_STAT_BIT_SHOWN 0
#define MAP_STAT_BIT_CLOSE_LEFT 9
#define MAP_STAT_BIT_RISE 10
#define MAP_STAT_BIT_DROP 11
#define MAP_STAT_BIT_EXPAND 12
#define MAP_STAT_BIT_COLLAPSE 13

typedef struct MapScene {
    /* 0x000 */ u32 flags;
    /* 0x004 */ u32 draw_count;     /* counted up at the end of every map draw; the HUD blinks with it (draw_count % 30
                                       < 15) */
    /* 0x008 */ u32 input_guard;    /* number of HUD animations running (cursor frames moving, windows sliding): a menu
                                       step raises it, the animation lowers it when done. The map input handlers do
                                       nothing while it is not 0 */
    /* 0x00C */ u32 player_node_mask; /* bit n set when base n is owned by the player (map_build_bases) */
    /* 0x010 */ s32 gold;          /* mirrors GameData.gold */
    /* 0x014 */ s32 mode;          /* MAPMODE_* */
    /* 0x018 */ s32 phase;
    /* 0x01C */ s32 story;         /* GameData.story at mission start */
    /* 0x020 */ s32 mission;       /* GameData.mission */
    /* 0x024 */ u16 stage_id;         /* mission_get_stage result */
    /* 0x026 */ u8 stage;          /* stage number from the debug variable of SCENE_MAP */
    /* 0x027 */ u8 player_units;   /* number of live slots in group 0 */
    /* 0x028 */ u8 enemy_units;    /* group 1 */
    /* 0x029 */ u8 node_count;     /* bases in group 2 */
    /* 0x02A */ u8 hover_side;     /* the unit or base under the pointer (units marked with bit 11 of MapUnit.flags):
                                      group, index and how many (map_hover_update) */
    /* 0x02B */ u8 hover_unit;
    /* 0x02C */ u8 hover_count;
    /* 0x02D */ u8 prev_side;      /* the same one frame earlier */
    /* 0x02E */ u8 prev_unit;
    /* 0x02F */ u8 prev_count;
    /* 0x030 */ u8 pick_side;      /* the unit or base picked from the hover (hover_side/hover_unit copied on A): group
                                      and index the info window, orders and items act on */
    /* 0x031 */ u8 pick_unit;      /* (in mode 2 a base, units[2][..], whose owner decides the third gauge,
                                      map_draw_gauges) */
    /* 0x032 */ u8 gauge[3];       /* alpha (0..0x80) of the three bottom HUD icons, faded by map_draw_gauges */
    /* 0x035 */ u8 pad35;
    /* 0x036 */ u16 facility_price[7];      /* seven values scaled by 10 from the mission script header (+9..+0xF): the
                                               facility prices (map_facility_affordable) */
    /* 0x044 */ u8 konami_state;   /* progress through the button code (hud_konami_step) */
    /* 0x045 */ u8 pad45[3];
    /* 0x048 */ f32 battle_pos[3]; /* point of the engagement (x, z of the units or base; the camera steps to it,
                                      map_engage_step) */
    /* 0x054 */ Vec retreat_a;     /* where the player unit of an engagement retreats to (map_engage_step) */
    /* 0x060 */ Vec retreat_b;     /* same for the enemy unit */
    /* 0x06C */ s32 retreat_a_timer; /* 10 while the retreat of unit a is being walked, 0 = not retreating */
    /* 0x070 */ s32 retreat_b_timer;
    /* 0x074 */ u8 battle_arena;    /* arena of the next battle: the grid id at battle_pos (map_terrain_at), the base
                                       node type (map_base_arena) or a script byte; handed to the battle as debug
                                       variable 3 */
    /* 0x075 */ u8 sel_player;     /* selected/engaged unit of group 0, 0xFF = none */
    /* 0x076 */ u8 sel_enemy;      /* group 1 */
    /* 0x077 */ u8 sel_node;       /* base where the engagement happens */
    /* 0x078 */ u8 battle_winner;   /* battle_get_winner() after the battle */
    /* 0x079 */ u8 hq_player;      /* index of the player's headquarters base, 0xFF = none */
    /* 0x07A */ u8 hq_enemy;
    /* 0x07B */ u8 pad7B;
    /* 0x07C */ u32 flags2;        /* bit 0: test/debug start */
    /* 0x080 */ u32 time_total;    /* updates between the mission start and end times */
    /* 0x084 */ u32 time_left;     /* counted down once per update */
    /* 0x088 */ u8 day;            /* game clock */
    /* 0x089 */ u8 hour;
    /* 0x08A */ u8 minute;
    /* 0x08B */ u8 second;         /* += 2 per update */
    /* 0x08C */ u8 end_day;        /* mission end time from the script header */
    /* 0x08D */ u8 end_hour;
    /* 0x08E */ u8 end_minute;
    /* 0x08F */ u8 pad8F;
    /* 0x090 */ u32 cannon_flags;   /* bit 11: an enemy facility fired at a player unit (map_cannon_update trigger);
                                       script condition 62 tests and clears it */
    /* 0x094 */ u32 engage_wait;    /* 0x1E frames waited after the facility event (map_cannon_update state 2) */
    /* 0x098 */ s32 engage_state;  /* state of the battle trigger sequence (map_cannon_update switch) */
    /* 0x09C */ f32 engage_pos[3]; /* camera focus for the engagement */
    /* 0x0A8 */ u8 engage_unit;    /* unit that triggered it */
    /* 0x0A9 */ u8 engage_slot;    /* marshal slot / monster index */
    /* 0x0AA */ u8 engage_event;    /* event played for the firing facility (facility kind - 1, evt_start) */
    /* 0x0AB */ u8 engage_side;
    /* 0x0AC */ u8 engage_target;
    /* 0x0AD */ u8 padAD[3];
    /* 0x0B0 */ Mtx range_view;        /* view matrix of the range ring */
    /* 0x0E0 */ u8 range_scale_rot[0xF8 - 0xE0]; /* scale and rot of the range ring's HudXform at 0xB0 (its matrix is
                                                   range_view, its pos range_center) */
    /* 0x0F8 */ Vec range_center;      /* centre of the range ring: the base under the pointer */
    /* 0x104 */ HudLineStrip range_ring; /* the circle that shows how far the facilities of a base reach
                                            (map_draw_range_ring) */
    /* 0x294 */ f32 range_radius;      /* 500 for a facility 5 base, else 250 */
    /* 0x298 */ f32 range_height;      /* lift of the ring above the ground */
    /* 0x29C */ u32 fade_flags;        /* screen fade of the script commands 13/14: bit 0 active, 14 fade in, 15 fade
                                          out */
    /* 0x2A0 */ u8 fade_draw_count[4]; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0x2A4 */ u8 fade_r;             /* colour of the fade */
    /* 0x2A5 */ u8 fade_g;
    /* 0x2A6 */ u8 fade_b;
    /* 0x2A7 */ u8 fade_a;             /* current alpha, 0..0x80 */
    /* 0x2A8 */ s8 fade_step;          /* alpha step per frame (0x80 / frames) */
    /* 0x2A9 */ u8 unk2A9[0x300 - 0x2A9];
    /* 0x300 */ MapCursor pointer;     /* the world-space pointer the player moves with the stick
                                          (map_pointer_update) */
    /* 0x5B0 */ MapPopup popup[2];   /* message windows: [0] mission objectives / rewards, [1] unit and base messages */
    /* 0x5F0 */ u32 radar_flags;       /* flags word of the radar widget: MAP_RADAR_* */
    /* 0x5F4 */ u32 radar_draw_count;
    /* 0x5F8 */ u8 radar_alpha;
    /* 0x5F9 */ u8 pad5F9[3];
    /* 0x5FC */ s32 radar_x;       /* rectangle of the radar (top-left pixel, size) */
    /* 0x600 */ s32 radar_y;
    /* 0x604 */ s32 radar_w;
    /* 0x608 */ s32 radar_h;
    /* 0x60C */ HudPolyline radar_line;   /* line from a unit to its target */
    /* 0x624 */ HudRotSprite radar_sprite[5]; /* [0] the map, [1] player unit dot, [2] enemy unit dot, [3] base dot, [4]
                                                 cursor */
    /* 0x764 */ Vec radar_line_pts[2];
    /* 0x77C */ u32 stat_flags;    /* animation bits of the status window: MAP_STAT_* */
    /* 0x780 */ u32 stat_draw_count; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0x784 */ u8 stat_side;      /* monster status window (map_draw_monster_status): the selected unit is
                                      units[sel_side][sel_unit] of the selection panel */
    /* 0x785 */ u8 stat_mon;       /* its monster (0..2, mapped by hud_mon_order) */
    /* 0x786 */ u8 unk786;
    /* 0x787 */ u8 unk787;
    /* 0x788 */ s32 stat_x;        /* top-left corner of the status window */
    /* 0x78C */ s32 stat_y;
    /* 0x790 */ s32 stat_w;
    /* 0x794 */ s32 stat_prog;     /* how far the window has opened (the marshal page shows its rows past 0xBA, 0x108,
                                      0x14C, 0x165, 0x166, 0x182) */
    /* 0x798 */ f32 stat_anim[4];  /* the four values above as floats, stepped by step_down_f32 / step_up_f32 */
    /* 0x7A8 */ Sprite2D stat_icon; /* affinity icon, tinted with the monster's three affinity values */
    /* 0x7E4 */ u8 unk7E4[4];
    /* 0x7E8 */ Sprite2D stat_sprite; /* monster portrait / facility icon of the base and marshal windows */
    /* 0x824 */ u8 unk824[4];
    /* 0x828 */ HubBar stat_bar;     /* HP gauge of the portraits */
    /* 0x874 */ HudRotSprite stat_portrait; /* portrait of the marshal or base in the corner of the window */
    /* 0x8B4 */ HudTrail stat_trail; /* ruled lines of the window */
    /* 0x8EC */ HudTrail stat_trail2; /* outline around the selected monster slot (map_draw_status_portraits) */
    /* 0x924 */ Vec stat_trail_pts[2];
    /* 0x93C */ Vec stat_trail2_pts[5];
    /* 0x978 */ u32 info_state;    /* animation bits of the unit info window: MAP_INFO_* */
    /* 0x97C */ u32 info_timer;    /* frames left of MAP_PHASE_CARD_USED before the card rows return
                                      (map_draw_unit_info) */
    /* 0x980 */ u32 info_flags;    /* bits 0..2: skill rows marked as used */
    /* 0x984 */ u8 info_kind;      /* 2 = skill page */
    /* 0x985 */ u8 tip_mon;        /* monster (0..2, mapped by hud_mon_order) the info box describes */
    /* 0x986 */ u8 tip_skill;      /* skill or ability row of that monster */
    /* 0x987 */ u8 info_mon;
    /* 0x988 */ u8 info_alpha;     /* alpha of the unit info window */
    /* 0x989 */ u8 tip_alpha;      /* alpha of the info box (map_draw_info_box), faded in and out */
    /* 0x98A */ u8 info_alpha_b;   /* blink alpha of the skill row marks */
    /* 0x98B */ u8 pad98B;
    /* 0x98C */ s32 info_x;        /* rectangle of the unit info window */
    /* 0x990 */ s32 info_y;
    /* 0x994 */ s32 info_w;
    /* 0x998 */ s32 info_h;
    /* 0x99C */ s32 tip_x;         /* position of the info box text */
    /* 0x9A0 */ s32 tip_y;
    /* 0x9A4 */ s32 tip_w;
    /* 0x9A8 */ s32 tip_h;
    /* 0x9AC */ HudFrame info_cursor; /* selection frame of the unit info window */
    /* 0xA58 */ u32 sel_state;     /* unit selection panel (map_draw_sel_panel): MAP_SEL_* */
    /* 0xA5C */ u32 sel_draw_count; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0xA60 */ u8 sel_side;       /* group (0 player, 1 enemy, 2 bases) the panel lists */
    /* 0xA61 */ u8 sel_unit;       /* selected row */
    /* 0xA62 */ u8 sel_last;       /* index of the last row (unit count - 1) */
    /* 0xA63 */ u8 sel_alpha;
    /* 0xA64 */ u8 sel_count;      /* units in the queue */
    /* 0xA65 */ u8 sel_queue[8];   /* unit indices of the queue, marked with MapUnit.flags bit 9 */
    /* 0xA6D */ u8 sel_alpha_b;    /* blink alpha of the row marks */
    /* 0xA6E */ u8 padA6E[2];
    /* 0xA70 */ s32 sel_x;
    /* 0xA74 */ s32 sel_y;
    /* 0xA78 */ s32 unkA78;
    /* 0xA7C */ s32 sel_step;      /* row spacing (0x30 when open) */
    /* 0xA80 */ Sprite2D sel_side_icon;
    /* 0xABC */ u8 unkABC[4];
    /* 0xAC0 */ Sprite2D sel_unit_icon;
    /* 0xAFC */ u8 unkAFC[4];
    /* 0xB00 */ Sprite2D sel_drag;  /* the unit being dragged into the queue */
    /* 0xB3C */ u8 unkB3C[4];
    /* 0xB40 */ Sprite2D sel_row;   /* row icon of the list */
    /* 0xB7C */ u8 unkB7C[4];
    /* 0xB80 */ Sprite2D sel_tag;
    /* 0xBBC */ u8 unkBBC[4];
    /* 0xBC0 */ HudTrail sel_trail;
    /* 0xBF8 */ Vec sel_trail_pts[5];
    /* 0xC34 */ u32 menu_state;   /* base menu window state bits: MAP_MENU_* */
    /* 0xC38 */ u32 menu_draw_count; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0xC3C */ u32 menu_flags;    /* bits 0..2 of the item/shop menu (map_shop_affordable counts them) */
    /* 0xC40 */ s32 menu_amount;   /* amount of money/healing available to the item menu (the predicates compare against
                                      it) */
    /* 0xC44 */ u8 menu_base;      /* base (units[2][..]) the menu is opened at */
    /* 0xC45 */ u8 menu_kind;     /* BASE_MENU_*: selects what map_draw_base_menu shows and which counters are drawn */
    /* 0xC46 */ u8 menu_slot;      /* garrison slot of that base (MapNode.garrison[]) */
    /* 0xC47 */ u8 menu_item;      /* cursor row 0..2 of the base menu window: facility slot, refill or shop entry
                                      (menu_flags bit, node facility[]/shop[] index) */
    /* 0xC48 */ u8 menu_mon;       /* monster (0..2) of the selected unit, mapped by hud_mon_order */
    /* 0xC49 */ u8 list_alpha;    /* alpha of the garrison list screen (map_draw_base_list) */
    /* 0xC4A */ u8 menu_alpha_a;   /* alpha (0..0x80) of the menu window text, faded in/out by map_draw_base_menu */
    /* 0xC4B */ u8 menu_alpha_b;
    /* 0xC4C */ u8 menu_alpha_c;   /* alpha of the gold counter */
    /* 0xC4D */ u8 menu_alpha_d;   /* alpha of the item counter */
    /* 0xC4E */ u8 list_alpha_b;  /* blink alpha of the unit list's selection marks */
    /* 0xC4F */ u8 padC4F;
    /* 0xC50 */ s32 list_x;        /* rectangle of the garrison list screen */
    /* 0xC54 */ s32 list_y;
    /* 0xC58 */ s32 list_w;
    /* 0xC5C */ s32 list_h;
    /* 0xC60 */ f32 list_anim;     /* slide phase of that screen */
    /* 0xC64 */ f32 list_anim_ywh[3]; /* 16, 280, 448 at init (map_base_menu_init): list_y, list_w, list_h as floats, as
                                         list_anim is list_x */
    /* 0xC70 */ s32 win_x;         /* rectangle of the menu window (pixels) */
    /* 0xC74 */ s32 win_y;
    /* 0xC78 */ s32 win_w;
    /* 0xC7C */ s32 win_h;
    /* 0xC80 */ f32 win_xf;         /* win_x as a float (-280 at init; win_x is truncated from it) */
    /* 0xC84 */ f32 win_yf;         /* win_y as a float (88 at init) */
    /* 0xC88 */ f32 win_anim_x;    /* animation phases stepped by step_up_f32 / step_down_f32 */
    /* 0xC8C */ f32 win_anim_y;
    /* 0xC90 */ Sprite2D unit_icon;   /* class icon of the unit list (map_draw_base_list) */
    /* 0xCCC */ u8 unkCCC[4];
    /* 0xCD0 */ Sprite2D portrait;    /* monster portrait of the unit list */
    /* 0xD0C */ u8 unkD0C[4];
    /* 0xD10 */ Sprite2D menu_sprite; /* sprite the menu draws its icons with (hud_draw_sprite) */
    /* 0xD4C */ u8 unkD4C[4];
    /* 0xD50 */ HubBar hp_bar;        /* gauge bar (hud_draw_bar) */
    /* 0xD9C */ HudTrail trail;       /* ribbon of the list frame (hud_draw_trail) */
    /* 0xDD4 */ Vec trail_pts[2];
    /* 0xDEC */ HudFrame cursor;      /* selection frame: ix..ih is where it was, jx..jh where it goes (map_frame_step
                                         steps x..h toward it) */
    /* 0xE98 */ u8 unkE98[8];
    /* 0xEA0 */ HudRotSprite clock[3]; /* clock dial, the rotating hand pair and the bar frame (map_clock_init,
                                          map_draw_clock) */
    /* 0xF60 */ HubBar clock_bar;     /* gauge below the clock: time left until the mission ends */
    /* 0xFAC */ u8 clock_alpha;
    /* 0xFAD */ u8 padFAD[3];
    /* 0xFB0 */ HudTrail outline;      /* rectangle outline ribbon (map_menu_outline_init) */
    /* 0xFE8 */ Vec outline_pts[7];
    /* 0x103C */ u8 unk103C[0x1048 - 0x103C];
    /* 0x1048 */ Sprite2D pointer_mark; /* blinking mark at the pointer's screen position (map_draw_3d sets x, y; w 20,
                                           h 64) */
    /* 0x1084 */ u8 unk1084[4];
    /* 0x1088 */ u32 msg_window_flags;      /* bit 0 is cleared at every step of the script interpreter
                                               (map_script_step) */
    /* 0x108C */ u8 unk108C[0x1098 - 0x108C];
    /* 0x1098 */ HudTrail pointer_link; /* ribbon from the pointer's ground point to the unit or base a window is about
                                           (map_draw_3d draws it in modes 0 and 2) */
    /* 0x10D0 */ union {
        Vec pointer_link_pts[2];   /* the two points of that ribbon (pointer_link.pts) */
        struct {
            Vec link_from;         /* the pointer's ground point */
            Vec focus_pos;         /* position of the unit or base a window is about (copied from MapUnit x, y, z by
                                      map_input) */
        };
    };
    /* 0x10E8 */ s32 unk10E8;
    /* 0x10EC */ u32 engage_frame; /* frame counter of the engagement sequence (map_engage_step): events at 5, 0x5A,
                                      0x6E and 0x78 */
    /* 0x10F0 */ u8 unk10F0[0x1104 - 0x10F0];
    /* 0x1104 */ HudRotSprite sprite[5]; /* HUD sprites of the map screen, 0x40 bytes each (set up by
                                            map_engage_init) */
    /* 0x1244 */ u8 unk1244[4];      /* set 60 40 40 60 at map start; [3] stepped 0..0xFF by the stick in a debug start
                                        (flags2 bit 0, map_input); no reader found */
    /* 0x1248 */ MapEffects fx;         /* spark emitters and dust billboards */
} MapScene;                           /* size 0x2A74 (the dtk symbol size of g_map) */
GAME_STATIC_ASSERT(assert_MapScene_gold, GAME_OFFSETOF(MapScene, gold) == 0x10);
GAME_STATIC_ASSERT(assert_MapScene_gauge, GAME_OFFSETOF(MapScene, gauge) == 0x32);
GAME_STATIC_ASSERT(assert_MapScene_retreat_b, GAME_OFFSETOF(MapScene, retreat_b) == 0x60);
GAME_STATIC_ASSERT(assert_MapScene_fx, GAME_OFFSETOF(MapScene, fx) == 0x1248);
GAME_STATIC_ASSERT(assert_MapScene_pointer_mark, GAME_OFFSETOF(MapScene, pointer_mark) == 0x1048);
GAME_STATIC_ASSERT(assert_MapScene_pointer_link, GAME_OFFSETOF(MapScene, pointer_link) == 0x1098);
GAME_STATIC_ASSERT(assert_MapScene_focus_pos, GAME_OFFSETOF(MapScene, focus_pos) == 0x10DC);
GAME_STATIC_ASSERT(assert_sizeof_MapScene, sizeof(MapScene) == 0x2A74);
GAME_STATIC_ASSERT(assert_MapScene_stage, GAME_OFFSETOF(MapScene, stage) == 0x26);
GAME_STATIC_ASSERT(assert_MapScene_sel, GAME_OFFSETOF(MapScene, sel_player) == 0x75);
GAME_STATIC_ASSERT(assert_MapScene_day, GAME_OFFSETOF(MapScene, day) == 0x88);
GAME_STATIC_ASSERT(assert_MapScene_engage_state, GAME_OFFSETOF(MapScene, engage_state) == 0x98);

/*
 * Mission script file (y%02d.lsc, s%02d.lsc, j%02d.lsc, dbg.lsc), exactly
 * 0x4130 bytes, loaded into the arena (map_get_script returns its address).
 * Header, eight node records, sixteen unit placements and 0x400 commands.
 * Read by map_enter (header), map_build_bases (nodes), map_spawn_units (placements)
 * and map_script_step (commands).
 */
typedef struct ScriptHeader {
    /* 0x00 */ u8 day_cues;         /* nonzero: map_update plays the dawn and dusk cues and switches the night flag */
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 start_day;        /* initial game clock (MapScene.day/hour/minute) */
    /* 0x03 */ u8 start_hour;
    /* 0x04 */ u8 start_minute;
    /* 0x05 */ u8 end_day;          /* mission end time (MapScene.end_*) */
    /* 0x06 */ u8 end_hour;
    /* 0x07 */ u8 end_minute;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 value10[7];       /* multiplied by 10 into MapScene.facility_price[7] */
    /* 0x10 */ u8 unk10;
} ScriptHeader;                     /* size 0x11 */

typedef struct ScriptNode {
    /* 0x00 */ u8 owner;            /* MapNode.owner; 0 = player, also sets MapScene.player_node_mask */
    /* 0x01 */ u8 attitude;         /* MapNode.attitude */
    /* 0x02 */ u8 kind;             /* MapNode.kind (high nibble of MapNode +0x12) */
    /* 0x03 */ u8 facility_a;
    /* 0x04 */ u8 facility_b;
    /* 0x05 */ u8 value10;          /* MapNode.value = value10 * 10 */
    /* 0x06 */ u8 reward_card;      /* MapNode.reward_card */
    /* 0x07 */ u8 chance;           /* percent, MapNode.chance */
    /* 0x08 */ u8 shop[3];          /* SkillDef ids for sale */
    /* 0x0B */ u8 unused[5];         /* read by nothing, zero in every script on the disc */
    /* 0x10 */ u8 clear_gold10;     /* node 7 only: the gold for winning the mission / 10 (opcode 39) */
} ScriptNode;                       /* size 0x11 */

typedef struct ScriptPlacement {
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ u8 mode;             /* 0: starts garrisoned in `base`, 1: starts on the map at (x, z), other: slot
                                       unused */
    /* 0x03 */ u8 base;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 z;
} ScriptPlacement;                  /* size 8, index = side * 8 + unit */

/* ScriptCmd.kind. */
#define SCRIPT_KIND_CMD 0          /* a command: opcode in `op` (SCRIPT_OP_*, SCRIPT_COND_*) */
#define SCRIPT_KIND_MARKER 0x4C    /* a block marker */
#define SCRIPT_KIND_SKIP 0xFF      /* a skip record that ends a section */
/* What map_script_fetch returns besides an opcode. */
#define SCRIPT_FETCH_MARKER 0x4C6B  /* a block marker (kind 0x4C) */
#define SCRIPT_FETCH_SKIP (-1)      /* a skip record (kind 0xFF) */

/* One script command, 0x10 bytes. kind 0 = command with opcode in `op`. 0x4C = block marker: the u16 at +2 is the
   script mode, and map_script_fetch returns SCRIPT_FETCH_MARKER. 0xFF = skip record that ends a section
   (SCRIPT_FETCH_SKIP). Any other kind acts as opcode 0. */
typedef struct ScriptCmd {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 op;               /* opcode of a kind-0 command: 0-65 in map_script_step (every one in handbook 3.3),
                                       e.g. 39 = end of mission */
    /* 0x02 */ u8 arg[14];
} ScriptCmd;                        /* size 0x10 */

typedef struct MissionScript {
    /* 0x000 */ ScriptHeader header;
    /* 0x011 */ ScriptNode node[MAP_NODE_COUNT];
    /* 0x099 */ u8 reward_cards[3];  /* skill ids given when the mission is won (opcode 39), 0xFF = none */
    /* 0x09C */ u16 win_msg[3];       /* message ids of the victory conditions, 0xFFFF = unused (map_draw_briefing) */
    /* 0x0A2 */ u16 lose_msg[3];      /* the defeat conditions */
    /* 0x0A8 */ ScriptPlacement placement[MAP_SIDES * MAP_UNITS_PER_SIDE];
    /* 0x128 */ u16 resume_cmd;       /* byte offset of the hub's resume command (HubScript.entry_a) */
    /* 0x12A */ u16 start_cmd;        /* byte offset of the first command that runs (map_script_offset_to_index converts
                                         it to a command index) */
    /* 0x12C */ u8 pad12C[4];
    /* 0x130 */ ScriptCmd cmd[0x400];
} MissionScript;                    /* size 0x4130 */
GAME_STATIC_ASSERT(assert_sizeof_ScriptNode, sizeof(ScriptNode) == 0x11);
GAME_STATIC_ASSERT(assert_MissionScript_node, GAME_OFFSETOF(MissionScript, node) == 0x11);
GAME_STATIC_ASSERT(assert_MissionScript_placement, GAME_OFFSETOF(MissionScript, placement) == 0xA8);
GAME_STATIC_ASSERT(assert_MissionScript_cmd, GAME_OFFSETOF(MissionScript, cmd) == 0x130);
GAME_STATIC_ASSERT(assert_sizeof_MissionScript, sizeof(MissionScript) == 0x4130);

/*
 * Script execution context, at 0x80195F7C while the map scene runs. It
 * overlays the lower part of the hub scene state; hub_get_script returns it.
 * map_script_fetch fetches the opcode of the command at `pc`.
 */
typedef struct MapScriptCtx {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u32 pc;              /* index of the current command */
    /* 0x0C */ u32 unkC;
    /* 0x10 */ ScriptCmd* cmd;      /* current command pointer */
    /* 0x14 */ u8 unk14[8];
    /* 0x1C */ u8 flag[16];         /* script flags, cleared by map_update when a mission part ends */
} MapScriptCtx;
GAME_STATIC_ASSERT(assert_MapScriptCtx_cmd, GAME_OFFSETOF(MapScriptCtx, cmd) == 0x10);
GAME_STATIC_ASSERT(assert_MapScriptCtx_flag, GAME_OFFSETOF(MapScriptCtx, flag) == 0x1C);

#endif /* GAME_MAP_TYPES_H */
