/*
 * Map scene (SCENE_MAP = 6): the real-time map layer. See
 * include/game/unit_800060C8.h, include/game/map.h and docs/game-structs.md.
 *
 * Build notes (docs/matching-notes.md, "game/unit_800060C8.c"):
 *  - Region A is built with `-inline deferred,auto`, which emits the functions
 *    and the data in reverse source order. The functions are therefore written
 *    in reverse address order: the highest address first, the lowest (the
 *    first function of the unit) last, and the .bss objects in reverse order of
 *    their addresses.
 *  - The unit is matched in batches by address order. A new batch adds its
 *    functions ABOVE the ones that are already here.
 */
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <game/gdiv.h>
#include <sysdolphin/baselib/random.h>
#include <game/card_data.h>
#include <game/effect.h>
#include <game/light.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/sound_if.h>
#include <game/unit_800A99F4.h>
#include <game/unit_800060C8.h>
#include <game/unit_800CFFBC.h>

/*
 * .data: the stage geometry table (MapStageNode, 25 stages x 8 bases; a base with type 0xFF is an unused slot) and the blink alpha of the
 * radar pointer. The rest of the unit's .data (0x801821C4-0x80182328) is the compiler's jump tables.
 */
u8 lbl_801821C0 = 0x80;
MapStageNode lbl_80181540[25][8] = {
    /* stage 0 */ {
        { 512.0f, -0.01f, 64.0f, 13, 2, 270 },
        { -208.0f, 4.56f, 96.0f, 13, 5, 0 },
        { 16.0f, 2.41f, 400.0f, 7, 6, 0 },
        { 80.0f, 32.37f, -256.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 1 */ {
        { -544.0f, 0.24f, -288.0f, 10, 3, 0 },
        { 16.0f, 0.0f, 512.0f, 10, 3, 0 },
        { 560.0f, 8.17f, 400.0f, 13, 5, 0 },
        { -272.0f, 0.0f, -528.0f, 7, 6, 0 },
        { -128.0f, 0.0f, 48.0f, 7, 6, 0 },
        { -544.0f, 0.07f, 288.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 2 */ {
        { 400.0f, -24.36f, -64.0f, 13, 2, 0 },
        { -48.0f, -20.78f, 96.0f, 10, 3, 0 },
        { -208.0f, 0.0f, 640.0f, 10, 3, 0 },
        { -592.0f, -18.73f, -128.0f, 13, 5, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 3 */ {
        { 464.0f, 0.0f, 352.0f, 16, 0, 270 },
        { 304.0f, 0.0f, -384.0f, 13, 2, 55 },
        { 64.0f, 76.64f, 288.0f, 13, 2, 90 },
        { -624.0f, 0.0f, -288.0f, 13, 2, 0 },
        { -272.0f, 0.0f, -576.0f, 10, 3, 0 },
        { -336.0f, 0.0f, 256.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 4 */ {
        { -528.0f, 5.2f, -496.0f, 16, 0, 0 },
        { 528.0f, 5.2f, 320.0f, 13, 2, 0 },
        { -288.0f, 12.52f, 544.0f, 10, 3, 0 },
        { 288.0f, 20.2f, -496.0f, 10, 3, 0 },
        { -176.0f, 19.2f, -208.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 5 */ {
        { 576.0f, 10.0f, -272.0f, 13, 2, 0 },
        { -144.0f, 0.0f, -496.0f, 7, 6, 0 },
        { 288.0f, 10.0f, 272.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 6 */ {
        { -368.0f, 7.8f, 576.0f, 13, 2, 0 },
        { -240.0f, 4.34f, -432.0f, 10, 3, 0 },
        { 288.0f, 11.2f, 64.0f, 10, 3, 0 },
        { 576.0f, 19.18f, 304.0f, 10, 3, 0 },
        { -272.0f, 2.02f, -16.0f, 10, 3, 0 },
        { 544.0f, 19.12f, -496.0f, 13, 5, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 7 */ {
        { 288.0f, 14.76f, -256.0f, 16, 0, 0 },
        { 176.0f, 17.91f, 320.0f, 16, 0, 335 },
        { 464.0f, 56.5f, 224.0f, 16, 0, 60 },
        { -144.0f, 0.0f, -128.0f, 16, 0, 270 },
        { 560.0f, 20.18f, -224.0f, 13, 2, 0 },
        { -112.0f, -0.35f, 544.0f, 13, 2, 270 },
        { -352.0f, -0.83f, -160.0f, 13, 5, 0 },
        { 640.0f, 41.34f, 464.0f, 13, 5, 0 },
    },
    /* stage 8 */ {
        { 640.0f, 13.47f, 64.0f, 13, 2, 180 },
        { 176.0f, 5.32f, 0.0f, 10, 3, 0 },
        { -464.0f, 4.47f, -48.0f, 13, 5, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 9 */ {
        { 432.0f, -1.29f, 112.0f, 16, 0, 0 },
        { -464.0f, 0.0f, 80.0f, 13, 5, 0 },
        { 96.0f, 0.0f, 368.0f, 13, 5, 0 },
        { -80.0f, -0.87f, -176.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 10 */ {
        { 448.0f, 0.0f, 352.0f, 16, 0, 270 },
        { -624.0f, 0.0f, -224.0f, 13, 2, 0 },
        { 304.0f, 0.0f, -384.0f, 13, 2, 55 },
        { -336.0f, 0.0f, 256.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 11 */ {
        { -432.0f, 28.37f, 448.0f, 16, 0, 0 },
        { -208.0f, 1.15f, -432.0f, 13, 5, 0 },
        { 176.0f, 6.2f, -560.0f, 13, 5, 0 },
        { 624.0f, 45.68f, 432.0f, 13, 5, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 12 */ {
        { -432.0f, 0.0f, -304.0f, 7, 6, 0 },
        { -16.0f, 6.0f, 240.0f, 7, 6, 0 },
        { -480.0f, 3.0f, 480.0f, 7, 6, 0 },
        { 432.0f, -3.0f, -448.0f, 7, 6, 0 },
        { 480.0f, 6.0f, 496.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 13 */ {
        { -496.0f, 6.94f, -400.0f, 16, 0, 45 },
        { -512.0f, 5.56f, 16.0f, 16, 0, 90 },
        { -96.0f, 13.76f, -528.0f, 16, 0, 0 },
        { 640.0f, 24.84f, -208.0f, 10, 3, 0 },
        { 304.0f, 10.02f, 560.0f, 10, 3, 0 },
        { 560.0f, 11.68f, 352.0f, 13, 5, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 14 */ {
        { 0.0f, 14.0f, -32.0f, 16, 0, 0 },
        { 448.0f, 8.74f, -352.0f, 16, 0, 335 },
        { 320.0f, -2.52f, 528.0f, 16, 0, 315 },
        { -240.0f, 16.78f, 224.0f, 16, 0, 0 },
        { 528.0f, 6.56f, -480.0f, 10, 4, 0 },
        { 656.0f, 4.97f, 640.0f, 13, 5, 0 },
        { -432.0f, 11.22f, -416.0f, 13, 5, 0 },
        { -640.0f, 16.84f, -48.0f, 13, 5, 0 },
    },
    /* stage 15 */ {
        { 464.0f, 52.0f, 48.0f, 16, 1, 270 },
        { -192.0f, 1.75f, -144.0f, 13, 2, 0 },
        { -576.0f, 43.08f, -480.0f, 13, 5, 0 },
        { -240.0f, 2.01f, 208.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 16 */ {
        { 552.0f, 0.0f, -472.0f, 10, 8, 0 },
        { -78.0f, 0.0f, -168.0f, 10, 8, 0 },
        { -568.0f, 0.0f, -472.0f, 10, 8, 0 },
        { -264.0f, 0.0f, 340.0f, 10, 8, 0 },
        { -568.0f, 0.0f, 552.0f, 10, 8, 0 },
        { 636.0f, 0.0f, 552.0f, 10, 8, 0 },
        { -60.0f, 0.0f, 40.0f, 10, 8, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 17 */ {
        { 8.0f, 0.0f, 24.0f, 10, 7, 0 },
        { 8.0f, 0.0f, -552.0f, 10, 8, 0 },
        { -472.0f, 0.0f, 536.0f, 10, 8, 0 },
        { 8.0f, 0.0f, 392.0f, 10, 8, 0 },
        { 488.0f, 0.0f, 536.0f, 10, 8, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 18 */ {
        { 304.0f, 0.0f, -432.0f, 7, 6, 0 },
        { -240.0f, 6.0f, -16.0f, 7, 6, 0 },
        { -480.0f, 3.0f, -480.0f, 7, 6, 0 },
        { 448.0f, -3.0f, 432.0f, 7, 6, 0 },
        { -496.0f, 6.0f, 480.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 19 */ {
        { -576.0f, 7.8f, -368.0f, 13, 2, 0 },
        { 432.0f, 4.34f, -240.0f, 10, 3, 0 },
        { -64.0f, 11.2f, 288.0f, 10, 3, 0 },
        { -304.0f, 19.18f, 576.0f, 10, 3, 0 },
        { 26.0f, 2.02f, -272.0f, 10, 3, 0 },
        { 496.0f, 19.12f, 544.0f, 13, 5, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 20 */ {
        { -576.0f, 10.0f, -272.0f, 13, 2, 0 },
        { 144.0f, 0.0f, -496.0f, 7, 6, 0 },
        { -288.0f, 10.0f, 272.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 21 */ {
        { 512.0f, 0.0f, -416.0f, 10, 3, 0 },
        { -288.0f, 0.0f, -352.0f, 10, 3, 0 },
        { 96.0f, 0.0f, -112.0f, 10, 3, 0 },
        { -464.0f, 0.0f, -32.0f, 10, 3, 0 },
        { -496.0f, 0.0f, 448.0f, 10, 3, 0 },
        { -64.0f, 0.0f, 608.0f, 10, 3, 0 },
        { 384.0f, 0.0f, 288.0f, 10, 3, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 22 */ {
        { 304.0f, 0.0f, -432.0f, 7, 6, 0 },
        { -240.0f, 6.0f, -16.0f, 7, 9, 0 },
        { -480.0f, 3.0f, -480.0f, 7, 6, 0 },
        { 448.0f, -3.0f, 432.0f, 7, 6, 0 },
        { -496.0f, 6.0f, 480.0f, 7, 6, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 23 */ {
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
    /* stage 24 */ {
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
        { 0.0f, 0.0f, 0.0f, 10, 0xFF, 0 },
    },
};

/*
 * .bss: -inline deferred lays the objects out in reverse order of definition, so they are defined
 * from the highest address down. The unit's .bss is 0x8018E280-0x80195DC0 (0x7B40 bytes); the
 * objects with unknown contents are plain arrays for now.
 */
MapPadSnap lbl_80195DB0;
MapCamera lbl_80195D2C;
MapLightKey lbl_80195C0C[3][3];                   /* [story][light]: keys of the ambient, directional and point light (0x120 bytes) */
MapLightDesc lbl_80195BE8[3];                     /* point light parameters per key */
MapLightState lbl_80195AE0[3];                    /* ambient, directional and point light being blended */
MapFogKey lbl_80195A80[3];                        /* the three fog keys */
MapFogState lbl_80195A48;                         /* the fog being blended */
MapNodes lbl_801958A8;
MapUnit lbl_80190DA8[3][MAP_UNITS_PER_SIDE];
u32 lbl_80190DA4;
HudPanel lbl_80190CF4[2];                         /* the two menu panels the unit info window flips between (HudPanel, 0x58 bytes each) */
MapScene lbl_8018E280;

static void clamp_push(MapUnit* u);
static u16 facility_price(MapScene* g, MapNode* node);
static u16 shop_price(MapNode* node, u8 slot);
static u16 refill_cost(MapScene* g, MapUnit* base, u8 slot);
static int bounds_fail(MapUnit* p, int slot);

/* The base node a unit is in or heads to; all three monsters of an army slot are dead. */
#define BASE_NODE(u) ((MapNode*) g_map_units[2][(u)->base].data)
#define SLOT_DEAD(s) ((s)->monster[0].stats.hp == 0 && (s)->monster[1].stats.hp == 0 && (s)->monster[2].stats.hp == 0)

static ArmySlotMonster* sel_monster(MapScene* g, MapUnit* base);
static MapNode* node_of(MapUnit* base);

#define MENU_NODE(base) ((MapNode*) (base)->data)

/* Monster i of an ArmySlot (MapUnit.data), reached the way the original does: the ArmySlot seen from the start of monster i.
 * ArmySlot and ArmySlotMonster hold pointers (def, roster, marshal_def, marshal_rec), so the stride is sizeof(ArmySlotMonster)
 * (0x24 on the GameCube, 0x2C on x64), never a literal 0x24. */
#define ARMY_MON(data, i) (((HudMonView*) ((u8*) (data) + (i) * sizeof(ArmySlotMonster)))->m)

/* A node seen from `off` bytes into it (the original indexes the facility bytes and timers by adding to the pointer).
 * x64-safe: pointer-free (MapNode has no pointer field). */
#define NODE_AT(n, off) ((MapNode*) ((u8*) (n) + (off)))

static int move_blocked(MapUnit* p, int slot, int side, int self);

double atan2(double y, double x);
static void set_target(MapUnit* u, MapUnit* t, int kind, int idx);
static void engage_overlay(void);
static void spark_a_update(void);
static void spark_b_update(void);
static void spark_c_update(void);
static void dust_update(void);
void map_dead_cell_pos(Vec* out, int gx, int gz);
/* @@NEXT_BATCH_ABOVE@@ */

/* @@BLOCK_80024008@@ fn_80024008..fn_80025724 and their file-scope helpers go below this line, highest address first. */

#include <game/unit_8009C110.h>
#include <game/fog.h>
void fn_8001CFEC(void);
void fn_8002066C(void);
void fn_8001C97C(void);
void fn_8001BE54(void);
void fn_8001BB30(void);
void fn_8001B0B4(void);
void fn_8001B638(int row, int icon, u16 msg);
void fn_8001B6FC(void);
void fn_80024008(void);
void fn_800240F0(void);
void fn_800240F4(void);
void fn_8002478C(void);
void fn_80025174(void);
void fn_80025724(int resume);
void fn_8001C464(void);
void fn_8001B968(void);

/* The transform records inside a MapUnit (MapUnit has a pointer, `data`, at +0xC, so its byte offsets differ on x64: reach
 * them through the named fields). unk68 is a HudXform (0x68..0xBC, pos at 0xB0), spark_view starts one (0x254..0x2A8, pos at
 * 0x29C, which the spark emitter reads as the unit's raised position). */
#define UNIT_XF(u) ((HudXform*) (u)->unk68)
#define UNIT_SPARK_XF(u) ((HudXform*) &(u)->spark_view)

/* A transform record of the map scene seen at a byte offset. x64-safe: pointer-free; every use is below
 * MapScene offset 0x620 (0xB0, 0x2AC, 0x308, 0x3C4), before the first pointer field (radar_line.pts). The fields
 * further in (the pointer mark and link at 0x1048 / 0x1098, the info cursor trail) are named members now. */
#define XFORM_4008(p, off) ((HudXform*) ((u8*) (p) + (off)))

/* Places the unit and base models (the same loop runs on a fresh entry and on every resume). */
#define PLACE_MODELS_4008 \
    for (side = 0; side < 3; side++) { \
        for (i = 0; i < 8; i++) { \
            if (side == 2) { \
                fn_80096FB8(i + 0x1E, 1); \
                model_set_pos(i + 0x1E, &g_map_units[2][i].pos); \
                model_set_rot(i + 0x1E, (Vec*) &g_map_units[2][i].unk38); \
            } else if (TestBit(g_map_units[side][i].flags, 0)) { \
                fn_80096FB8(side * 8 + i, 1); \
                model_set_pos(side * 8 + i, &g_map_units[side][i].pos); \
                g_map_units[side][i].heading = atan2(g_map_units[side][i].vel_x, g_map_units[side][i].vel_z); \
                model_set_rot(side * 8 + i, (Vec*) &g_map_units[side][i].unk38); \
            } else { \
                fn_80096FB8(side * 8 + i, 0); \
            } \
        } \
    }

/* Scene enter hook of the map scene: resume is 0 on a fresh entry (sets up the whole scene) and nonzero when the scene is entered again from
 * a pushed scene (battle, menu); in both cases the models and the lighting are placed again. */
void fn_80025724(int resume)
{
    char buf[24];
    MapScene* g = &g_map;
    HubScript* ctx;
    MissionScript* script;
    int side;
    int i;
    int k;
    int idx;
    int t;
    int start_total;
    int end_total;
    int ang;
    MapUnit* row;

    ctx = hub_get_script();
    script = fn_8002B848();
    {
    Vec scale_a = { 2.0f, 2.0f, 2.0f };
    Vec scale_b = { 2.0f, 3.0f, 2.0f };
    g->story = fn_800A7218();
    g->mission = fn_800A71DC();
    g->unk24 = fn_800A523C();
    g->stage = dbg_var_get(6);
    asset_release(2, 0);
    asset_load(2, 0, g->stage);
    if (!(fn_800A6DAC() & 2) && g->mode != 9) {
        g->mode = 3;
        sprintf(buf, "map%003d_map_%003d.dat", g->stage, g->stage);
        dvd_request_queue_simple(0x40000000, buf, fn_8002B888(), -1, NULL, 0);
        sprintf(buf, "map%003dW.dat", g->stage);
        dvd_request_queue_simple(0x40000000, buf, fn_8002B86C(), -1, NULL, 0);
        dvd_request_queue_simple(0x40000000, "dbg.lsc", fn_8002B848(), -1, (DvdRequestCallback) fn_8001AE84, 0);
    }
    if (g->mode == 9) {
        sprintf(buf, "map%003d_map_%003d.dat", g->stage, g->stage);
        dvd_request_queue_simple(0x40000000, buf, fn_8002B888(), -1, NULL, 0);
        sprintf(buf, "map%003dW.dat", g->stage);
        dvd_request_queue_simple(0x40000000, buf, fn_8002B86C(), -1, NULL, 0);
        if (!(fn_800A6DAC() & 2)) {
            dvd_request_queue_simple(0x40000000, "dbg.lsc", fn_8002B848(), -1, NULL, 0);
        } else {
            if (g->story == 0) {
                sprintf(buf, "y%02d.lsc", g->mission + 1);
            } else if (g->story == 1) {
                sprintf(buf, "s%02d.lsc", g->mission + 1);
            } else if (g->story == 2) {
                sprintf(buf, "j%02d.lsc", g->mission + 1);
            }
            dvd_request_queue_simple(0x40000000, buf, fn_8002B848(), -1, NULL, 0);
        }
    }
    if (resume == 0) {
        g->flags = 0;
        g->unk44 = 0;
        g->unk8 = 0;
        g->unk4 = 0;
        g->phase = 0;
        g->hover_count = 0;
        g->hover_unit = 0;
        g->hover_side = 0;
        g->prev_count = 0;
        g->prev_unit = 0;
        g->prev_side = 0;
        if (!(fn_800A6DAC() & 2)) {
            t = dbg_var_get(7);
            if (t == 3) {
                g->mode = 0x3E7;
                g->flags2 |= 1;
            } else {
                g->flags2 &= ~1;
            }
            g->day = 0;
            if (t == 0) {
                g->hour = 7;
            } else if (t == 1) {
                g->hour = 0x11;
            } else if (t == 2) {
                g->hour = 0x13;
            } else if (t == 3) {
                g->hour = 0xC;
            }
            g->minute = 0;
            g->second = 0;
            g->time_total = 0x3E8;
            g->time_left = 0x3E8;
            g->gold = 0x1662;
        } else {
            for (k = 0; k < 16; k++) {
                ctx->flag[k] = 0;
            }
            g->day = script->header.start_day;
            g->hour = script->header.start_hour;
            g->minute = script->header.start_minute;
            g->second = 0;
            g->end_day = script->header.end_day;
            g->end_hour = script->header.end_hour;
            g->end_minute = script->header.end_minute;
            start_total = g->day * 0xA8C0 + (g->hour * 0x708 + g->minute * 0x1E);
            end_total = g->end_day * 0xA8C0 + (g->end_hour * 0x708 + g->end_minute * 0x1E);
            g->time_left = end_total;
            g->time_left = g->time_total = end_total - start_total;
            if ((g->hour == 0x12 && g->minute >= 0x2D) || g->hour > 0x12 || (g->hour == 6 && g->minute <= 0xF) || g->hour < 6) {
                g->flags |= 0x100000;
            }
            g->gold = fn_800A7040();
            g->unk36[0] = script->header.value10[0] * 10;
            g->unk36[1] = script->header.value10[1] * 10;
            g->unk36[2] = script->header.value10[2] * 10;
            g->unk36[3] = script->header.value10[3] * 10;
            g->unk36[4] = script->header.value10[4] * 10;
            g->unk36[5] = script->header.value10[5] * 10;
            g->unk36[6] = script->header.value10[6] * 10;
            fn_8001AAF0();
            fn_8001A27C();
            PLACE_MODELS_4008
        }
        fn_8001B968();
        g->fade_flags = 1;
        *(u32*) g->unk2A0 = 0;
        g->fade_b = 0;
        g->fade_g = 0;
        g->fade_r = 0;
        g->fade_a = 0x80;
        g->fade_step = 0x10;
        if (!(fn_800A6DAC() & 1)) {
            g->fade_a = 0;
        }
        if (TestBit(g->flags2, 0)) {
            for (i = 0, row = g_map_units[0]; i < 3; i++, row += 8) {
                row[0].flags &= ~1;
                row[1].flags &= ~1;
                row[2].flags &= ~1;
                row[3].flags &= ~1;
                row[4].flags &= ~1;
                row[5].flags &= ~1;
                row[6].flags &= ~1;
                row[7].flags &= ~1;
            }
            g_map_units[0][0].flags |= 1;
            for (k = 1; k < 0x28; k++) {
                fn_80096FB8(k, 0);
            }
            g->player_units = 1;
            g->enemy_units = 0;
            g->node_count = 0;
        }
        g_map_camera.flags = 0;
        g_map_camera.timer = 0;
        g_map_camera.cycle_index = 0;
        g_map_camera.pitch = -1.05f;
        g_map_camera.yaw = 3.1415927f;
        g_map_camera.distance = 500.0f;
        g_map_camera.eye[0] = 0.0f;
        g_map_camera.eye[1] = 280.0f;
        g_map_camera.eye[2] = 792.0f;
        g_map_camera.offset[0] = -672.0f;
        g_map_camera.offset[1] = 0.0f;
        g_map_camera.offset[2] = 512.0f;
        fn_8002D260((HudXform*) g_map_camera.unk8);
        g_map_camera.focus[0] = g_map_camera.offset[0];
        g_map_camera.focus[2] = g_map_camera.offset[2];
        fn_8001C74C();
        fn_80015C20();
        lbl_80190DA4 = 0;
        fn_8002BC50(&lbl_80190CF4[0], 0x1AA, 0xF4, 0x80);
        fn_8002BC50(&lbl_80190CF4[1], 0x1AA, 0xF4, 0);
        lbl_80190CF4[0].flags |= 1;
        g->popup[0].flags = 0;
        g->popup[0].timer = 0;
        g->popup[0].alpha = 0;
        g->popup[0].x = 0x6E;
        g->popup[0].y = 0x78;
        g->popup[0].w = 0x1A4;
        g->popup[0].h = 0x10E;
        g->popup[0].value = 0x7D0;
        g->popup[0].id[0] = 5;
        g->popup[0].id[1] = 7;
        g->popup[0].id[2] = 3;
        g->popup[1].flags = 0;
        g->popup[1].timer = 0;
        g->popup[1].alpha = 0;
        g->popup[1].x = 0xA0;
        g->popup[1].y = 0x9B;
        g->popup[1].w = 0x140;
        g->popup[1].h = 0x80;
        g->popup[1].value = 0;
        g->popup[1].id[0] = 0;
        g->popup[1].id[1] = 0;
        g->popup[1].id[2] = 0;
        fn_80014950();
        g->unk5F0 |= 1;
        fn_80013C84();
        g->info_state = 0;
        g->info_timer = 0;
        g->info_flags = 0;
        g->info_kind = 2;
        g->tip_mon = 1;
        g->tip_skill = 0;
        g->info_mon = 1;
        g->info_alpha = 0;
        g->info_x = 0x10;
        g->info_y = 0x10;
        g->info_w = 0x118;
        g->info_h = 0x1C0;
        g->tip_x = 0x130;
        g->tip_y = 0x58;
        g->tip_w = 0x140;
        g->tip_h = 0x9C;
        g->tip_alpha = 0;
        fn_80029CB4(&g->info_cursor, 0x76, 0x15E, 0x4C, 0x4C);
        g->info_cursor.trail.blend = 1;
        fn_8001068C();
        fn_8000E210();
        fn_80008668();
        g->unk90 = 0;
        g->unk94 = 0;
        g->range_ring.flags = 0;
        g->range_ring.draw_count = 0;
        g->range_ring.width = 0x18;
        g->range_ring.blend = 1;
        g->range_ring.color.r = 0x80;
        g->range_ring.color.g = 0x80;
        g->range_ring.color.b = 0x80;
        g->range_ring.color.a = 0x20;
        g->range_radius = 250.0f;
        for (k = 0; k < 32; k++) {
            ang = (s32) (32768.0f * (0.20268340408802032f * (f32) k) / 3.1415927f);
            g->range_ring.pt[k].x = g->range_radius * fn_800A99F4(ang);
            g->range_ring.pt[k].z = g->range_radius * fn_800A99F4(ang + 0x4000);
            g->range_ring.pt[k].y = 0.0f;
        }
        g->pointer.unk5AC = 1.0f;
        fn_80007480();
        fn_800072EC();
        fn_80007108();
        fn_80006F20();
    }
    if (resume != 0) {
        g->flags &= ~0x400;
        g->unk5F0 |= 1;
        g->unk78 = fn_800AE69C();
        if (g->unk78 == 0) {
            g_map_units[1][g->sel_enemy].flags &= ~2;
        } else if (g->unk78 == 1) {
            g_map_units[0][g->sel_player].flags &= ~2;
        } else {
            g_map_units[0][g->sel_player].flags &= ~2;
            g_map_units[1][g->sel_enemy].flags &= ~2;
        }
    }
    g->flags |= 0x40000000;
    g->flags |= 0x80000000;
    PLACE_MODELS_4008
    for (k = 0x14; k < 0x27; k++) {
        model_set_scale(k, &scale_a);
    }
    model_set_scale(0x1D, &scale_b);
    if (g->mode != 9) {
        fn_8001C464();
        fn_800A3670(100.0f);
        fn_8001BE54();
        for (k = 0; k < 3; k++) {
            if (g->hour >= g_map_fog_keys[k].time[0] && g->hour < g_map_fog_keys[k].time[2]) {
                g_map_fog.key = k;
                break;
            }
            g_map_fog.key = 2;
        }
        g_map_fog.time[0] = g_map_fog_keys[g_map_fog.key].time[0];
        g_map_fog.time[1] = g_map_fog_keys[g_map_fog.key].time[1];
        g_map_fog.time[2] = g_map_fog_keys[g_map_fog.key].time[2];
        g_map_fog.type = g_map_fog_keys[g_map_fog.key].type;
        g_map_fog.rgbf[0] = (f32) g_map_fog_keys[g_map_fog.key].rgb[0];
        g_map_fog.rgbf[1] = (f32) g_map_fog_keys[g_map_fog.key].rgb[1];
        g_map_fog.rgbf[2] = (f32) g_map_fog_keys[g_map_fog.key].rgb[2];
        g_map_fog.end_step = 0.0f;
        g_map_fog.rgb_step[2] = 0.0f;
        g_map_fog.rgb_step[1] = 0.0f;
        g_map_fog.rgb_step[0] = 0.0f;
        g_map_fog.end = g_map_fog_keys[g_map_fog.key].end;
        fog_set_simple(g_map_fog_keys[g_map_fog.key].type, (GXColor*) g_map_fog.rgb, g_map_fog.start, g_map_fog.end);
        fn_8001BB30();
    } else {
        fn_8001BE54();
        fn_8001BB30();
        for (k = 0; k < g->player_units; k++) {
            ArmySlot* s = fn_800A69F4(0, k, -1, 0);
            idx = 0;
            if (MON_IS_ROSTER(s->monster[0].id)) {
                idx = 0;
            } else if (MON_IS_ROSTER(s->monster[1].id)) {
                idx = 1;
            } else if (MON_IS_ROSTER(s->monster[2].id)) {
                idx = 2;
            }
            g_map_units[i][k].move_kind = s->monster[idx].stats.move_kind;
            g_map_units[i][k].speed_class = s->monster[idx].stats.speed;
        }
    }
    cam_set_eye(0, (Vec*) g_map_camera.eye);
    cam_set_interest(0, (Vec*) g_map_camera.offset);
    fn_800166B8();
    fn_800ACC30(0, 0, 0x386C, 0xDAFA, 0xFFFF);
    fn_800ACC30(1, 0, 0x386C, 0xDAFA, 0xFFFF);
    fn_800ACC30(2, 0, 0x386C, 0xDAFA, 0xFFFF);
    fn_800AC5FC(0, 0, 0x800C, 0xFFFF);
    fn_800164C0();
    g->gauge[2] = 0;
    g->gauge[1] = 0;
    g->gauge[0] = 0;
    g->unk1244[0] = 0x60;
    g->unk1244[1] = 0x40;
    g->unk1244[2] = 0x40;
    g->unk1244[3] = 0x60;
    g->pointer_mark.flags = 0;
    g->pointer_mark.draw_count = 0;
    g->pointer_mark.blend = 0;
    g->pointer_mark.group = 0;
    g->pointer_mark.index = 0;
    g->pointer_mark.sub = 4;
    g->pointer_mark.image = asset_get_image(0, 0, 4);
    g->pointer_mark.u0 = 0.0f;
    g->pointer_mark.v0 = 0.0f;
    g->pointer_mark.u1 = 1.0f;
    g->pointer_mark.v1 = 1.0f;
    g->pointer_mark.color[0] = 0x80;
    g->pointer_mark.color[1] = 0x40;
    g->pointer_mark.color[2] = 0x40;
    g->pointer_mark.color[3] = 0x40;
    g->pointer_mark.x = 0.0f;
    g->pointer_mark.y = 0.0f;
    g->pointer_mark.w = 20.0f;
    g->pointer_mark.h = 64.0f;
    fn_8000E5C8();
    g->pointer_link.flags = 0x10000000;
    g->pointer_link.draw_count = 0;
    lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
    g->pointer_link.blend = 0;
    g->pointer_link.width = 0x40;
    g->pointer_link.count = 2;
    g->pointer_link.group = 0;
    g->pointer_link.index = 1;
    g->pointer_link.sub = 6;
    g->pointer_link.tex = (GameTexBuf*) asset_get_image(0, 1, 6);
    g->pointer_link.length = 8.0f;
    g->pointer_link.phase = 0.1f;
    g->pointer_link.u0 = 0.0f;
    g->pointer_link.v0 = 0.0f;
    g->pointer_link.u1 = 0.0f;
    g->pointer_link.v1 = 10.0f;
    g->pointer_link.color.r = 0x80;
    g->pointer_link.color.g = 0x80;
    g->pointer_link.color.b = 0x80;
    g->pointer_link.color.a = 0x80;
    g->pointer_link.pts = g->pointer_link_pts;
    g->link_from.x = 0.0f;
    g->link_from.y = 0.0f;
    g->link_from.z = 0.0f;
    g->focus_pos.x = 0.0f;
    g->focus_pos.y = 0.0f;
    g->focus_pos.z = 0.0f;
    if (TestBit(g->flags2, 0)) {
        g_map_camera.cycle_index = 1;
        g->pointer.flags |= 0x400;
    }
    }
}

void fn_80025174(void)
{
    MapScene* g = &g_map;
    int i;
    int k;
    int side;
    int count;
    int slot;
    int ang;
    Vec p;
    Vec v;
    MapScene* q;

    if (g->unk4 == 0) {
        fn_8002D260(XFORM_4008(g, 0x2AC));
        fn_8002D260(XFORM_4008(g, 0x308));
        fn_8002D260(XFORM_4008(g, 0x3C4));
        fn_8002D260(XFORM_4008(g, 0xB0));
        for (side = 0; side < 3; side++) {
            for (i = 0; i < 8; i++) {
                fn_8002D260((HudXform*) g_map_units[side][i].unk68);
                fn_8002D260((HudXform*) &g_map_units[side][i].spark_view);
                fn_8002D260((HudXform*) &g_map_units[side][i].dust_view);
            }
        }
    }
    fn_8002D210(XFORM_4008(g, 0x2AC));
    fn_8002D210((HudXform*) g_map_camera.unk8);
    fn_8002D210((HudXform*) &g->pointer.unk304[4]);
    g->pointer.dest = g->pointer.pos;
    fn_8002D210((HudXform*) &g->pointer.unk3C1[3]);
    fn_8002D210(XFORM_4008(g, 0xB0));
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            count = g->player_units;
        } else if (side == 1) {
            count = g->enemy_units;
        }
        for (i = 0; i < count; i++) {
            UNIT_SPARK_XF(&g_map_units[side][i])->pos = g_map_units[side][i].pos;
            UNIT_XF(&g_map_units[side][i])->pos = UNIT_SPARK_XF(&g_map_units[side][i])->pos;
            UNIT_XF(&g_map_units[side][i])->pos.y = 0.0f;
            fn_8002D210((HudXform*) g_map_units[side][i].unk68);
            fn_8002D210((HudXform*) &g_map_units[side][i].spark_view);
            model_get_center(side * 8 + i, &g_map_units[side][i].head);
            fn_8002D210((HudXform*) &g_map_units[side][i].dust_view);
            fn_8002D188(&g_map_units[side][i].head, (Vec*) g_map_units[side][i].unk304);
        }
    }
    for (i = 0; i < g->node_count; i++) {
        UNIT_XF(&g_map_units[2][i])->pos = g_map_units[2][i].pos;
        UNIT_XF(&g_map_units[2][i])->pos.y = 0.0f;
        fn_8002D210((HudXform*) g_map_units[2][i].unk68);
    }
    if (g->mode != 3 && g->mode != 4 && g->mode != 9 && g->mode != 0x3E7) {
        model_set_dir(0x1D, 1);
    } else {
        model_set_dir(0x1D, 0);
    }
    if (TestBit(g->flags, 0x1E)) {
        fn_80096418(0x1D, (f32) (int) ((u32) g->second >> 1) + (f32) ((g->hour - 5) * 0x708 + g->minute * 0x1E));
        g->flags &= ~0x40000000;
    }
    for (side = 0; side < 3; side++) {
        for (i = 0; i < 8; i++) {
            if (TestBit(g_map_units[side][i].flags, 0)
                && ((side < 2 && model_is_in_view(side * 8 + i, NULL, NULL, 1.0f) != 0) || (side == 2 && fn_80096F68(i + 0x1E) != 0))) {
                for (k = 0; k < 32; k++) {
                    p.x = g_map_units[side][i].ring[k].x + UNIT_XF(&g_map_units[side][i])->pos.x;
                    p.z = g_map_units[side][i].ring[k].z + UNIT_XF(&g_map_units[side][i])->pos.z;
                    if (fn_8001B768(&p) == 2 && p.y < 0.0f) {
                        p.y = 0.0f;
                    }
                    g_map_units[side][i].ring[k].y = p.y + g_map_units[side][i].ring_pulse;
                }
                fn_8002B59C((HudLineStrip*) &g_map_units[side][i].unkBC, (MtxPtr) g_map_units[side][i].unk68);
            }
        }
    }
    fn_800170C0();
    q = &g_map;
    q->pointer.ring_radius = q->pointer.margin;
    for (k = 0; k < 32; k++) {
        ang = (s32) (32768.0f * (0.20268340408802032f * (f32) k) / 3.1415927f);
        q->pointer.ring[k].x = q->pointer.ring_radius * fn_800A99F4(ang);
        q->pointer.ring[k].z = q->pointer.ring_radius * fn_800A99F4(ang + 0x4000);
        v.x = q->pointer.ring[k].x + q->pointer.dest.x;
        v.z = q->pointer.ring[k].z + q->pointer.dest.z;
        if (fn_8001B768(&v) == 2 && v.y < 0.0f) {
            v.y = 0.0f;
        }
        q->pointer.ring[k].y = v.y + q->pointer.unk5AC;
    }
    fn_8002B59C((HudLineStrip*) ((u8*) q + 0x418), (MtxPtr) ((u8*) q + 0x3C4)); /* x64-safe: pointer-free prefix */
    fn_80015E98(XFORM_4008(q, 0x308));
    fn_80006C80();
    if ((g->mode == 0 && g->phase == 1) || (g->mode == 2 && g->phase == 0xB)) {
        g->link_from = g->pointer.dest;
        fn_8001B768(&g->link_from);
        fn_8002A350(&g->pointer_link, NULL);
    }
    if (g->unk4 % 20 < 10) {
        g->pointer_mark.y = -g->pointer.screen_y;
        g->pointer_mark.x = -((g->pointer_mark.w * 0.5f) - g->pointer.screen_x);
    }
}

void fn_8002478C(void)
{
    char buf[16];
    GXColor col;
    MapScene* g = &g_map;
    int side;
    int i;
    int count;
    int n;

    if (TestBit(g->flags, 0xD)) {
        switch (g->engage_state) {
        case 0:
            fn_80017780(0, g->engage_side, g->engage_target, "\x83\x8d\x83\x62\x83\x4e\x83\x49\x83\x93\x81\x49");
            break;
        case 2:
            fn_80017780(0, g->engage_side, g->engage_target, "\x83\x5f\x83\x81\x81\x5b\x83\x57\x81\x49");
            break;
        case 3:
            break;
        }
    }
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            count = g->player_units;
        } else if (side == 1) {
            count = g->enemy_units;
        }
        for (i = 0; i < count; i++) {
            if (g_map_units[side][i].timer != 0) {
                sprintf(buf, "%d", g_map_units[side][i].timer / 30);
                fn_80017780(1, side, i, buf);
            }
        }
    }
    if (TestBit(g->unk5F0, 0)) {
        if ((g->mode == 0 && g->phase >= 10) || (g->mode == 2 && g->phase != 0xB) || g->mode == 9 || g->mode == 3 || g->mode == 4) {
            g->unk5F0 |= 0x8000;
            g->unk5F0 &= ~0x4000;
        } else {
            g->unk5F0 |= 0x4000;
            g->unk5F0 &= ~0x8000;
        }
        fn_800140D0();
    }
    if (TestBit(g->sel_state, 0)) {
        fn_8000F808();
    }
    if (TestBit(g->stat_flags, 0)) {
        fn_80013614();
    }
    if (TestBit(g->info_state, 0)) {
        fn_8000EEA4();
    }
    if (TestBit(g->menu_state, 0)) {
        fn_8000BBA8();
    }
    if (TestBit(g->unk1088, 0)) {
        fn_800269FC((HudMsgRef*) &g->unk1088);
    }
    if (TestBit(lbl_80190CF4[1 - lbl_80190DA4].flags, 0x1F)) {
        fn_8001B6FC();
        if (!TestBit(g->flags, 0)) {
            if (g->mode == 0) {
                if (g->phase == 0) {
                    if (g->hover_count == 1) {
                        if (g->hover_side == 0) {
                            fn_8001B638(1, 0, 0x70);
                            fn_8001B638(2, 3, 0x7C);
                        } else if (g->hover_side == 1) {
                            fn_8001B638(2, 3, 0x7C);
                        } else if (g->hover_side == 2) {
                            if (((MapNode*) g_map_units[2][g->hover_unit].data)->owner == 0) {
                                fn_8001B638(2, 0, 0x77);
                            } else if (((MapNode*) g_map_units[2][g->hover_unit].data)->type < 4) {
                                fn_8001B638(2, 3, 0x73);
                            } else {
                                fn_8001B638(2, 3, 0x78);
                            }
                        }
                    }
                    fn_8001B638(4, 4, 0x6C);
                } else if (g->phase == 1) {
                    fn_8001B638(1, 0, 0x76);
                    fn_8001B638(3, 1, 0x74);
                } else if (g->phase == 10) {
                    fn_8001B638(2, 3, 0x83);
                    fn_8001B638(3, 1, 0x74);
                } else if (g->phase == 11) {
                    if (g->info_kind == 0) {
                        if (g->hover_side == 0) {
                            fn_8001B638(1, 0, 0x81);
                        }
                        fn_8001B638(2, 6, 0x7E);
                    } else if (g->info_kind == 1) {
                        if (g->hover_side == 0) {
                            fn_8001B638(1, 0, 0x81);
                        }
                        fn_8001B638(2, 6, 0x6D);
                    } else {
                        if (g->hover_side == 0) {
                            fn_8001B638(1, 0, 0x6D);
                        }
                        fn_8001B638(2, 6, 0x6F);
                    }
                    fn_8001B638(3, 1, 0x74);
                } else if (g->phase == 12) {
                    fn_8001B638(1, 0, 0x7D);
                    fn_8001B638(3, 1, 0x74);
                } else if (g->phase == 13) {
                    fn_8001B638(1, 0, 0x7B);
                    fn_8001B638(3, 1, 0x74);
                } else if (g->phase == 14) {
                } else if (g->phase == 21) {
                    fn_8001B638(3, 1, 0x82);
                } else if (g->phase == 22) {
                    fn_8001B638(3, 1, 0x82);
                }
            } else if (g->mode == 1) {
                switch (g->phase) {
                case 0:
                    if (g->sel_side == 0 && !TestBit(g_map_units[0][g->sel_unit].flags, 4)) {
                        fn_8001B638(1, 0, 0x70);
                    }
                    if (g->sel_side == 2) {
                        if (((MapNode*) g_map_units[2][g->sel_unit].data)->type < 4) {
                            fn_8001B638(2, 3, 0x73);
                        } else {
                            fn_8001B638(2, 3, 0x78);
                        }
                    } else {
                        fn_8001B638(2, 3, 0x80);
                    }
                    if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, 4)) {
                        fn_8001B638(3, 6, 0x84);
                    }
                    break;
                case 1:
                    if (g->sel_side == 0) {
                        fn_8001B638(1, 0, 0x70);
                    }
                    fn_8001B638(2, 3, 0x80);
                    break;
                case 2:
                    fn_8001B638(1, 0, 0x76);
                    fn_8001B638(2, 3, 0x80);
                    fn_8001B638(3, 1, 0x74);
                    break;
                case 10:
                    if (g->sel_side != 2) {
                        fn_8001B638(2, 3, 0x83);
                    }
                    fn_8001B638(3, 1, 0x74);
                    break;
                case 11:
                    if (g->stat_side == 0) {
                        fn_8001B638(2, 6, 0x7E);
                    } else if (g->stat_side == 1) {
                        fn_8001B638(2, 6, 0x6D);
                    } else {
                        fn_8001B638(2, 6, 0x6F);
                    }
                    fn_8001B638(3, 1, 0x74);
                    break;
                }
                fn_8001B638(4, 4, 0x6B);
            } else if (g->mode == 2) {
                switch (g->phase) {
                case 0:
                    if (((MapNode*) g_map_units[2][g->menu_base].data)->owner == 0) {
                        fn_8001B638(2, 0, 0x75);
                    }
                    fn_8001B638(4, 1, 0x82);
                    break;
                case 10:
                    fn_8001B638(2, 0, 0x79);
                    fn_8001B638(4, 1, 0x82);
                    break;
                case 11:
                    fn_8001B638(2, 0, 0x76);
                    fn_8001B638(4, 1, 0x82);
                    break;
                case 20:
                    fn_8001B638(2, 0, 0x75);
                    fn_8001B638(4, 1, 0x74);
                    break;
                case 22:
                    fn_8001B638(2, 0, 0x7A);
                    fn_8001B638(4, 1, 0x74);
                    break;
                case 30:
                case 31:
                case 32:
                    fn_8001B638(2, 0, 0x75);
                    fn_8001B638(4, 1, 0x82);
                    break;
                case 33:
                    fn_8001B638(2, 0, 0x7F);
                    fn_8001B638(4, 1, 0x74);
                    break;
                case 40:
                    fn_8001B638(2, 0, 0x75);
                    fn_8001B638(4, 1, 0x82);
                    break;
                case 41:
                    fn_8001B638(2, 0, 0x72);
                    fn_8001B638(4, 1, 0x74);
                    break;
                case 50:
                case 51:
                case 52:
                    fn_8001B638(2, 0, 0x75);
                    fn_8001B638(4, 1, 0x82);
                    break;
                case 29:
                case 39:
                case 49:
                case 59:
                    fn_8001B638(2, 0, 0x71);
                    break;
                }
            }
        }
        lbl_80190DA4 = 1 - lbl_80190DA4;
        lbl_80190CF4[lbl_80190DA4].flags &= 0x7FFFFFFF;
        lbl_80190CF4[lbl_80190DA4].flags |= 1;
    }
    fn_8001B0B4();
    engage_overlay();
    fn_80007618();
    fn_80015A24();
    if (g->mode != 3 && g->mode != 4 && g->mode != 9 && g->mode != 0x3E7) {
        fn_80024008();
    }
    if (TestBit(g->popup[1].flags, 0)) {
        fn_80015464();
    }
    if (TestBit(g->fade_flags, 0)) {
        fn_8002ACF0((HubFade*) &g->fade_flags);
    }
    if (TestBit(g->popup[0].flags, 0)) {
        fn_80014D94();
    }
    g->unk4++;
}

void fn_800240F4(void)
{
    HubScript* ctx;
    int j;
    MapUnit* b;
    MapScene* g = &g_map;
    MapUnit* u;
    int i;
    s32 n;

    ctx = hub_get_script();
    if (fn_8002B848()->header.unk0[0] != 0) {
        if (g->hour == 6 && g->minute == 0xF && TestBit(g->flags, 0x14)) {
            snd_play(0x100C);
            g->flags &= ~0x100000;
        }
        if (g->hour == 0x12 && g->minute == 0x2D && !TestBit(g->flags, 0x14)) {
            snd_play(0x100D);
            g->flags |= 0x100000;
        }
    }
    if (TestBit(g->flags2, 0) == 0) {
        fn_800079D4();
        if (TestBit(g->flags, 0xA)) {
            dbg_var_set(3, g->unk74);
            dbg_var_set(7, g_map_lights[0].key);
            scene_request_push(3, 0);
            return;
        }
    }
    if (TestBit(g->flags, 0xC)) {
        if (TestBit(g->flags, 0x1D)) {
            for (i = 0; i < g->player_units; i++) {
                fn_800168E0(0, i, 2);
            }
            fn_800A6D98(0);
            ctx->pc = 0;
            fn_800A715C(fn_800A71DC() + 1);
            g->flags &= ~0x20000000;
        }
        fn_800A702C(g->gold);
        for (i = 0; i < 16; i++) {
            ctx->flag[i] = 0;
        }
        g->flags &= ~0x1000;
        snd_play(0x1037);
        scene_request_pop();
        return;
    }
    if (TestBit(g->flags, 0)) {
        if (game_pad_query(0, 1, 0x100) != 0 && TestBit(g->popup[1].flags, 0) && !TestBit(g->popup[1].flags, 0xE)) {
            g->popup[1].flags |= 0x8000;
        }
    } else {
        fn_800A6D98(fn_800A6DAC() & 0xFFFFFBFF);
        while (!(fn_800A6DAC() & 0x400)) {
            fn_8002066C();
        }
        fn_8001CFEC();
        if (g->mode != 3 && g->mode != 4 && g->mode != 9 && g->mode != 0x3E7) {
            fn_80018F50();
        }
        fn_80018318();
        if (g->mode != 3 && g->mode != 4 && g->mode != 9 && g->mode != 0x3E7) {
            fn_8001BE54();
            fn_8001BB30();
        }
        fn_8001C97C();
        fn_8001C74C();
        fn_80016058();
        model_set_pos(0x27, &g->pointer.fx_pos);
        fn_800174AC(0x80, 0x20, 8, 6);
        if (g->mode != 3 && g->mode != 4 && g->mode != 9 && g->mode != 0x3E7) {
            for (n = 0; n < g_map.node_count; n++) {
                b = &g_map_units[2][n];
                if (node_of(b)->garrison_count != 0) {
                    for (j = 0; j < node_of(b)->garrison_count; j++) {
                        u = &g_map_units[node_of(b)->owner][node_of(b)->garrison[j]];
                        if (TestBit(u->flags, 5)) {
                            fn_80019638(node_of(b)->owner, node_of(b)->garrison[j], u->unk14, u->unk15);
                        }
                    }
                }
            }
            fn_80019CE0();
        }
    }
    if (g->mode != 3 && g->mode != 4 && g->mode != 9 && g->mode != 0x3E7) {
        fn_80016B04();
    }
    spark_a_update();
    spark_b_update();
    spark_c_update();
    dust_update();
}

void fn_800240F0(void)
{
}

void fn_80024008(void)
{
    MapScene* g = &g_map;
    int i;

    if (TestBit(g->flags, 0) == 0) {
        g->second += 2;
        if (g->second >= 0x3C) {
            g->second = 0;
            g->minute += 1;
            if (g->minute >= 0x3C) {
                g->minute = 0;
                g->hour += 1;
                if (g->hour >= 0x18) {
                    g->hour = 0;
                    g->day += 1;
                    for (i = 0; i < g->player_units; i++) {
                        fn_800168E0(0, i, 1);
                    }
                }
            }
        }
        if ((u32) g->time_left != 0) {
            g->time_left -= 1;
        }
    }
}

/* @@BLOCK_8002066C@@ fn_8002066C and its file-scope helpers go below this line. */

void fn_800205C4(u16 target);
int fn_8001B8FC(u8 type);

/* The mission script interpreter: arguments of the current command (HubCmd.arg) as a byte or a halfword at the command offset o. */
#define CB_066c(o) (cmd->arg.b[(o) - 2])
#define CW_066c(o) (cmd->arg.w[((o) - 2) / 2])
#define CS_066c(o) (((s16*) cmd->arg.w)[((o) - 2) / 2])
#define CU_066c (g_map_units[CB_066c(2)][CB_066c(3)])
#define CSLOT_066c ((ArmySlot*) CU_066c.data)
#define NODE_066c(i) ((MapNode*) g_map_units[2][(i)].data)

/* The scene state of the battle trigger: the player unit P and the enemy unit E start an engagement at base N (0xFF = in the field). */
#define ENGAGE_066c(P, E, N)                                  \
    g->sel_player = (P);                                      \
    g->sel_enemy = (E);                                       \
    g->sel_node = (N);                                        \
    lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;       \
    g->pointer.flags &= ~0x400;                               \
    g_map_camera.cycle_index = 0;                             \
    g_map_camera.timer = 0xF;                                 \
    fn_80014950();                                            \
    fn_8001068C();                                            \
    g->sel_state &= ~1;                                       \
    fn_80013C84();                                            \
    g->stat_flags &= ~1;                                      \
    fn_8000F748();                                            \
    g->info_state &= ~1;                                      \
    fn_8000E210();                                            \
    g->menu_state &= ~1;

/* Executes the command the script context points at, one step per frame (the jump targets are script offsets; fn_800205C4 takes one,
 * 0xFFFF = return). The opcode is fn_8002B758's: the opcode byte, -1 for a skipped command, 0x4C6B for the end of the script. */
void fn_8002066C(void)
{
    MapScene* g = &g_map;
    MissionScript* script;
    HubScript* ctx;
    HubCmd* cmd;
    int op;

    script = fn_8002B848();
    ctx = hub_get_script();
    op = fn_8002B758((MapScriptCtx*) ctx);
    fn_8002D298(0x19, 0xC, fn_800A6DAC());
    g->unk1088 &= ~1;
    switch (op) {
    case 0x4C6B:
        cmd = ctx->cmd;
        if (ctx->mode < 4) {
            ctx->mode = cmd->arg.w[0];
        }
        ctx->pc++;
        return;
    case 12: {
        Vec scale_a = { 2.0f, 2.0f, 2.0f };
        Vec scale_b = { 5.0f, 5.0f, 5.0f };
        int i;

        cmd = ctx->cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            fn_800D378C(CW_066c(4) + CW_066c(2) * 10000);
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if (fn_800D02FC() == 0) {
            g->flags |= 0x40000000;
            for (i = 0; i < 8; i++) {
                if (TestBit(g_map_units[2][i].flags, 0)) {
                    model_set_pos(i + 0x1E, (Vec*) &g_map_units[2][i].x);
                    model_set_rot(i + 0x1E, (Vec*) &g_map_units[2][i].unk38);
                    model_set_scale(i + 0x1E, &scale_a);
                }
            }
            model_set_scale(0x27, &scale_b);
            ctx->pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            return;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
    case 13:
        cmd = ctx->cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            g->fade_r = g->fade_g = g->fade_b = 0;
            g->fade_step = GAME_DIV(0x80, (int) CB_066c(3));
            if (CB_066c(2) == 0) {
                g->fade_flags |= 1;
                g->fade_flags |= 0x8000;
            } else {
                g->fade_flags |= 0x4000;
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
        } else {
            u8 t = CB_066c(2);
            if ((t == 0 && g->fade_a == 0x80) || (t == 1 && g->fade_a == 0)) {
                fn_800A6D98(fn_800A6DAC() & ~0x80);
                ctx->pc++;
            }
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    case 14:
        cmd = ctx->cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            g->fade_r = g->fade_g = g->fade_b = 0x80;
            g->fade_step = GAME_DIV(0x80, (int) CB_066c(3));
            if (CB_066c(2) == 0) {
                g->fade_flags |= 1;
                g->fade_flags |= 0x8000;
            } else {
                g->fade_flags |= 0x4000;
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
        } else {
            u8 t = CB_066c(2);
            if ((t == 0 && g->fade_a == 0x80) || (t == 1 && g->fade_a == 0)) {
                fn_800A6D98(fn_800A6DAC() & ~0x80);
                ctx->pc++;
            }
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    case 15:
        ctx->pc++;
        return;
    case 16:
        ctx->pc++;
        return;
    case 17:
        ctx->pc++;
        return;
    case 18:
        cmd = ctx->cmd;
        ctx->flag[CB_066c(2)] = HSD_Rand() % (CB_066c(3) + 1);
        ctx->pc++;
        return;
    case 19: {
        int now;
        int sub;
        int left;

        cmd = ctx->cmd;
        g->second = 0;
        now = g->day * 0xA8C0 + (g->hour * 0x708 + g->minute * 0x1E);
        sub = CB_066c(2) * 0xA8C0 + (CB_066c(3) * 0x708 + CB_066c(4) * 0x1E);
        g->day = (now - sub) / 43200;
        g->hour = ((now - sub) % 43200) / 1800;
        g->minute = ((now - sub) % 1800) / 30;
        left = g->end_day * 0xA8C0 + (g->end_hour * 0x708 + g->end_minute * 0x1E);
        g->time_left = left;
        left = left - (g->day * 0xA8C0 + (g->hour * 0x708 + g->minute * 0x1E));
        g->time_left = left;
        g->time_total = left;
        ctx->pc++;
        return;
    }
    case 20: {
        ArmySlot* slot;
        f32 frac;
        int i;

        cmd = ctx->cmd;
        slot = fn_800A67E8(CB_066c(2), CB_066c(3));
        frac = (f32) CB_066c(4) / 100.0f;
        if (slot != NULL) {
            for (i = 0; i < 3; i++) {
                if (slot->monster[i].id != MONSTER_NONE) {
                    u16 hp = slot->monster[i].stats.hp;
                    int dmg = (s32) ((f32) slot->monster[i].stats.hp_max * frac);
                    if (hp > (u16) dmg) {
                        slot->monster[i].stats.hp = hp - dmg;
                    } else {
                        slot->monster[i].stats.hp = 1;
                    }
                }
            }
        }
        ctx->pc++;
        return;
    }
    case 21: {
        MapNode* node;
        ArmySlot* slot;
        f32 frac;
        int i;
        int k;

        cmd = ctx->cmd;
        i = 0;
        node = (MapNode*) g_map_units[2][CB_066c(2)].data;
        frac = (f32) CB_066c(3) / 100.0f;
        while (i < node->garrison_count) {
            slot = fn_800A67E8(node->owner, node->garrison[i]);
            if (slot != NULL) {
                for (k = 0; k < 3; k++) {
                    if (slot->monster[k].id != MONSTER_NONE) {
                        u16 hp = slot->monster[k].stats.hp;
                        int dmg = (s32) ((f32) slot->monster[k].stats.hp_max * frac);
                        if (hp > (u16) dmg) {
                            slot->monster[k].stats.hp = hp - dmg;
                        } else {
                            slot->monster[k].stats.hp = 1;
                        }
                    }
                }
            }
            i++;
        }
        ctx->pc++;
        return;
    }
    case 22: {
        int kind;

        cmd = ctx->cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            if (CB_066c(5) == 0) {
                kind = 5;
            } else if (CB_066c(5) == 1) {
                kind = 1;
            }
            fn_800D00D8(CB_066c(4), CW_066c(2), kind, CW_066c(6), 1);
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if ((CW_066c(2) == 0xFFFF && fn_800CFFE8(-1) == 0) || (CW_066c(2) != 0xFFFF && fn_800CFFBC() == 0)) {
            ctx->pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            return;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
    case 23:
        cmd = ctx->cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            fn_800A6D98(fn_800A6DAC() | 0x80);
            g_map_camera.timer = CB_066c(9);
            g->flags |= 0x01000000;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
        } else {
            fn_8002CC8C((Vec*) g_map_camera.focus, (Vec*) &g_map_units[2][CB_066c(8)].x, (s32*) &g_map_camera.timer);
        }
        if (g_map_camera.timer == 0) {
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            g->flags &= ~0x01000000;
            ctx->pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    case 24: {
        Vec target;

        cmd = ctx->cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            fn_800A6D98(fn_800A6DAC() | 0x80);
            g_map_camera.timer = CB_066c(0xE);
            g->flags |= 0x01000000;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
        } else {
            target.x = (f32) CS_066c(2);
            target.y = (f32) CS_066c(4);
            target.z = (f32) CS_066c(6);
            fn_8002CC8C((Vec*) g_map_camera.focus, &target, (s32*) &g_map_camera.timer);
        }
        if (g_map_camera.timer == 0) {
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            g->flags &= ~0x01000000;
            ctx->pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
    case 25:
        cmd = ctx->cmd;
        if (CW_066c(2) == 0) {
            if (dvd_request_find(3, 1) == 0) {
                ctx->pc++;
            }
        } else {
            if (!(fn_800A6DAC() & 0x80)) {
                fn_800A6D98(fn_800A6DAC() | 0x80);
                ctx->wait = CW_066c(2);
            }
            if (ctx->wait != 0) {
                ctx->wait--;
            } else {
                fn_800A6D98(fn_800A6DAC() & ~0x80);
                ctx->pc++;
            }
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    case 26:
        cmd = ctx->cmd;
        if (TestBit(g->popup[0].flags, 0) == 0) {
            g->popup[0].flags |= 1;
            g->popup[0].flags |= 0x4000;
            g->popup[0].mode = CW_066c(2);
            fn_800A6D98(fn_800A6DAC() | 0x80);
            ctx->wait = 10;
        }
        if (ctx->wait != 0) {
            ctx->wait--;
        } else {
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            fn_800A6D98(fn_800A6DAC() | 0x100);
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    case 27:
        cmd = ctx->cmd;
        if (ctx->mode == 3) {
            fn_800A6D98(fn_800A6DAC() | 4);
            lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
        }
        ctx->pc = fn_8002B7C8(CW_066c(2));
        return;
    case 28:
        cmd = ctx->cmd;
        ctx->flag[CB_066c(2)] = CB_066c(3);
        ctx->pc++;
        return;
    case 29: {
        int i;

        cmd = ctx->cmd;
        if (CB_066c(3) > 6) {
            ((MapNode*) g_map_units[2][CB_066c(2)].data)->facility[0] = 0;
        } else {
            ((MapNode*) g_map_units[2][CB_066c(2)].data)->facility[0] = CB_066c(3) + 1;
        }
        if (CB_066c(4) > 6) {
            ((MapNode*) g_map_units[2][CB_066c(2)].data)->facility[1] = 0;
        } else {
            ((MapNode*) g_map_units[2][CB_066c(2)].data)->facility[1] = CB_066c(4) + 1;
        }
        for (i = 0; i < 2; i++) {
            u8 k = ((MapNode*) g_map_units[2][CB_066c(2)].data)->facility[i];
            if (k == 1 || k == 2) {
                ((MapNode*) g_map_units[2][CB_066c(2)].data)->timer[i] = HSD_Rand() % 3600;
            }
        }
        ctx->pc++;
        return;
    }
    case 30:
        g->flags &= ~0x800;
        if (g->mode == 9) {
            if (g->engage_frame < 0x5A) {
                if (ctx->sp != 0) {
                    ctx->sp--;
                }
                ctx->pc = fn_8002B7C8(ctx->stack[ctx->sp]);
                return;
            }
            fn_800A6D98(fn_800A6DAC() | 0x400);
            return;
        }
        if (ctx->sp != 0) {
            ctx->sp--;
        }
        ctx->pc = fn_8002B7C8(ctx->stack[ctx->sp]);
        return;
    case 31:
        g->flags &= ~0x800;
        if (g->mode == 9) {
            if (g->engage_frame < 0x5A) {
                ctx->sp = 0;
                ctx->pc = fn_8002B7C8(ctx->stack[ctx->sp]);
                return;
            }
            fn_800A6D98(fn_800A6DAC() | 0x400);
            return;
        }
        ctx->sp = 0;
        ctx->pc = fn_8002B7C8(ctx->stack[ctx->sp]);
        return;
    case 32: {
        int i;

        cmd = ctx->cmd;
        if (g->mode != 9) {
            for (i = 0; i < g->player_units; i++) {
                Formation* f;
                u8 id;

                id = ((ArmySlot*) g_map_units[0][i].data)->id;
                f = fn_800A6A88(id >> 4, id & 0xF);
                if (f != NULL && TestBit(g_map_units[0][i].flags, 0) && f->marshal == CB_066c(3)) {
                    g->mode = MAPMODE_ENGAGE;
                    g->unk8 = 0;
                    g->phase = 0;
                    ENGAGE_066c(i, CB_066c(5), 0xFF)
                    g_map_units[1][CB_066c(5)].x = script->placement[8 + CB_066c(5)].x;
                    g_map_units[1][CB_066c(5)].z = script->placement[8 + CB_066c(5)].z;
                    fn_8001B768((Vec*) &g_map_units[1][CB_066c(5)].x);
                    g->unk48[0] = g_map_units[0][i].x;
                    g->unk48[2] = g_map_units[0][i].z;
                    g->unk74 = fn_8001B768((Vec*) g->unk48);
                    fn_800A6D98(fn_800A6DAC() | 0x400);
                    return;
                }
            }
            ctx->pc++;
            return;
        }
        if (g->engage_frame == 0x64) {
            if (fn_800AE69C() == 0) {
                if (CW_066c(6) != 0) {
                    g->flags |= 0x800;
                    fn_800205C4(CW_066c(6));
                    return;
                }
                ctx->pc++;
                return;
            }
            if (CW_066c(8) != 0) {
                fn_800205C4(CW_066c(8));
                return;
            }
            ctx->pc++;
            return;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
    case 33: {
        Vec p;
        int i;

        cmd = ctx->cmd;
        p.x = (f32) CS_066c(2);
        p.z = (f32) CS_066c(4);
        fn_8001B768(&p);
        if (g->mode != 9) {
            for (i = 0; i < g->player_units; i++) {
                f32 reach;

                if (TestBit(g_map_units[0][i].flags, 0)) {
                    reach = (f32) CW_066c(6) + g_map_units[0][i].radius;
                    if (fn_8002D0E4((Vec*) &g_map_units[0][i].x, &p) <= reach) {
                        g->mode = MAPMODE_ENGAGE;
                        g->unk8 = 0;
                        g->phase = 0;
                        ENGAGE_066c(i, CB_066c(0xA), 0xFF)
                        g_map_units[1][CB_066c(0xA)].pos = p;
                        g->unk48[0] = g_map_units[0][i].x;
                        g->unk48[2] = g_map_units[0][i].z;
                        g->unk74 = fn_8001B768((Vec*) g->unk48);
                        if (CB_066c(0xB) != 0xFF) {
                            g->unk74 = CB_066c(0xB);
                        }
                        fn_800A6D98(fn_800A6DAC() | 0x400);
                        return;
                    }
                }
            }
            ctx->pc++;
            return;
        }
        if (g->engage_frame == 0x64) {
            if (fn_800AE69C() == 0) {
                if (CW_066c(0xC) != 0) {
                    g->flags |= 0x800;
                    fn_800205C4(CW_066c(0xC));
                    return;
                }
                ctx->pc++;
                return;
            }
            if (CW_066c(0xE) != 0) {
                fn_800205C4(CW_066c(0xE));
                return;
            }
            ctx->pc++;
            return;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
    case 34:
        cmd = ctx->cmd;
        if (g->mode != 9) {
            u8 first = ((MapNode*) g_map_units[2][CB_066c(2)].data)->garrison[0];

            if (first != 0xFF) {
                g->unk8 = 0;
                g->mode = MAPMODE_ENGAGE;
                g->phase = 0;
                ENGAGE_066c(first, CB_066c(4), CB_066c(2))
                g->unk48[0] = g_map_units[2][CB_066c(2)].x;
                g->unk48[2] = g_map_units[2][CB_066c(2)].z;
                fn_8001B768((Vec*) g->unk48);
                g->unk74 = fn_8001B8FC(((MapNode*) g_map_units[2][CB_066c(2)].data)->type);
                fn_800A6D98(fn_800A6DAC() | 0x400);
                return;
            }
            ctx->pc++;
            return;
        }
        if (g->engage_frame == 0x64) {
            if (fn_800AE69C() == 0) {
                if (CW_066c(6) != 0) {
                    g->flags |= 0x800;
                    fn_800205C4(CW_066c(6));
                    return;
                }
                ctx->pc++;
                return;
            }
            if (CW_066c(8) != 0) {
                fn_800205C4(CW_066c(8));
                return;
            }
            ctx->pc++;
            return;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    case 35:
        cmd = ctx->cmd;
        if (CB_066c(4) == 0) {
            fn_800A66F4(CB_066c(5), fn_800A58D4(CW_066c(2)), fn_800A6C94(0, CW_066c(2)));
            fn_800A7770(0, CW_066c(2), 1);
            if (CB_066c(6) != 0) {
                g->popup[1].flags |= 1;
                g->flags |= 1;
                lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
                g->popup[1].flags |= 0x4000;
                g->popup[1].mode = 0;
                g->popup[1].value = CW_066c(2);
                fn_800A6D98(fn_800A6DAC() | 0x400);
            }
        } else if (CB_066c(4) == 1) {
            fn_800A6EBC(CW_066c(2));
        } else {
            fn_800A7DD8(CW_066c(2));
        }
        ctx->pc++;
        return;
    case 36:
        cmd = ctx->cmd;
        if (CB_066c(2) == 0) {
            fn_800A7228(0, CB_066c(3), 8);
            fn_800A75D8(0, CB_066c(3), 0);
        } else {
            int i = 0;
            do {
                Formation* f = fn_800A6A88(0, i);
                if (f->monster[0] == CB_066c(3)) {
                    f->monster[0] = MONSTER_NONE;
                }
                if (f->monster[1] == CB_066c(3)) {
                    f->monster[1] = MONSTER_NONE;
                }
                if (f->monster[2] == CB_066c(3)) {
                    f->monster[2] = MONSTER_NONE;
                }
                i++;
            } while (i < 0xA);
            fn_800A73AC(0, CB_066c(3), 0xA);
            fn_800A7770(0, CB_066c(3), 0);
        }
        ctx->pc++;
        return;
    case 39:
        cmd = ctx->cmd;
        g->mode = MAPMODE_END;
        if (CB_066c(2) == 0) {
            g->flags |= 0x1000;
        } else {
            if (TestBit(g->popup[0].flags, 0) == 0) {
                int i;
                u16 spent;

                snd_play(0x1037);
                if (!(g->story == 0 && (g->mission == 6 || g->mission == 9 || g->mission == 0x15))
                    && !(g->story == 1 && (g->mission == 2 || (u32) (g->mission - 8) <= 1U || g->mission == 0xF || g->mission == 0x14))
                    && !(g->story == 2 && g->mission == 9)) {
                    snd_play(0x8704);
                    snd_play(0x8705);
                }
                g->popup[0].flags |= 1;
                g->popup[0].mode = 1;
                g->flags |= 0x20000000;
                g->popup[0].flags |= 0x4000;
                g->popup[0].value = script->node[7].unkB[5] * 10;
                spent = fn_80016A48();
                if (g->popup[0].value > spent) {
                    g->popup[0].value = g->popup[0].value - spent;
                } else {
                    g->popup[0].value = 0;
                }
                g->gold = g->gold + g->popup[0].value;
                for (i = 0; i < 3; i++) {
                    g->popup[0].id[i] = script->pad99[i];
                    if (g->popup[0].id[i] != 0xFF) {
                        fn_800A6EBC(g->popup[0].id[i]);
                    }
                }
                fn_800A6D98(fn_800A6DAC() | 0x80);
                ctx->wait = 10;
            }
            if (ctx->wait != 0) {
                ctx->wait--;
            } else {
                fn_800A6D98(fn_800A6DAC() & ~0x80);
                fn_800A6D98(fn_800A6DAC() | 0x100);
            }
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    case 40:
        cmd = ctx->cmd;
        if (CB_066c(2) != 0) {
            lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
            g->unk8 = 0;
            g->phase = 0;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
            g_map_camera.timer = 0xF;
            fn_80014950();
            fn_8001068C();
            g->sel_state &= ~1;
            fn_80013C84();
            g->stat_flags &= ~1;
            fn_8000F748();
            g->info_state &= ~1;
            fn_8000E210();
            g->menu_state &= ~1;
            if (TestBit(g->flags, 0xB) == 0) {
                g->mode = 3;
            }
            fn_800D34AC(-1);
        } else {
            fn_80014950();
            g->radar_alpha = 0;
            g->unk5F0 |= 1;
            if (TestBit(g->flags, 0xB) == 0) {
                g->mode = 0;
                lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
            }
            fn_800D3480();
        }
        ctx->pc++;
        return;
    case 41: {
        int i;

        cmd = ctx->cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            Formation* f;
            ArmySlot* slot;

            f = fn_800A6AE8(1, CB_066c(3), CB_066c(5), CB_066c(7), CB_066c(0xC), CB_066c(0x11));
            slot = fn_800A69F4(1, CB_066c(3), CB_066c(3), 1);
            if (f != NULL && slot != NULL) {
                g_map_units[1][CB_066c(3)].flags = 0;
                g_map_units[1][CB_066c(3)].data = slot;
                g_map_units[1][CB_066c(3)].id = f->marshal;
                asset_load(5, f->marshal, f->marshal);
                for (i = 0; i < 3; i++) {
                    asset_load(1, slot->monster[i].id, fn_800A5580(slot->monster[i].id));
                }
                model_load(CB_066c(3) + 8, fn_800A5580(slot->monster[0].id));
                fn_800A5C28(CB_066c(4), slot->marshal_def, slot->marshal_rec);
                if (CB_066c(7) == 0xFF) {
                    CB_066c(7) = MONSTER_NONE;
                } else {
                    const SkillDef* sk;

                    fn_800A66F4(CB_066c(6), slot->monster[0].def, slot->monster[0].roster);
                    slot->monster[0].roster->skill[0].id = CB_066c(8);
                    sk = fn_800A5660(CB_066c(8));
                    slot->monster[0].roster->skill[0].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[0].roster->skill[1].id = CB_066c(9);
                    sk = fn_800A5660(CB_066c(9));
                    slot->monster[0].roster->skill[1].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[0].roster->skill[2].id = CB_066c(0xA);
                    sk = fn_800A5660(CB_066c(0xA));
                    slot->monster[0].roster->skill[2].uses = sk != NULL ? sk->max_uses : 0;
                }
                if (CB_066c(0xC) == 0xFF) {
                    CB_066c(0xC) = MONSTER_NONE;
                } else {
                    const SkillDef* sk;

                    fn_800A66F4(CB_066c(0xB), slot->monster[1].def, slot->monster[1].roster);
                    slot->monster[1].roster->skill[0].id = CB_066c(0xD);
                    sk = fn_800A5660(CB_066c(0xD));
                    slot->monster[1].roster->skill[0].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[1].roster->skill[1].id = CB_066c(0xE);
                    sk = fn_800A5660(CB_066c(0xE));
                    slot->monster[1].roster->skill[1].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[1].roster->skill[2].id = CB_066c(0xF);
                    sk = fn_800A5660(CB_066c(0xF));
                    slot->monster[1].roster->skill[2].uses = sk != NULL ? sk->max_uses : 0;
                }
                if (CB_066c(0x11) == 0xFF) {
                    CB_066c(0x11) = MONSTER_NONE;
                } else {
                    const SkillDef* sk;

                    fn_800A66F4(CB_066c(0x10), slot->monster[2].def, slot->monster[2].roster);
                    slot->monster[2].stats.level = CB_066c(0x10);
                    slot->monster[2].roster->skill[0].id = CB_066c(0x12);
                    sk = fn_800A5660(CB_066c(0x12));
                    slot->monster[2].roster->skill[0].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[2].roster->skill[1].id = CB_066c(0x13);
                    sk = fn_800A5660(CB_066c(0x13));
                    slot->monster[2].roster->skill[1].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[2].roster->skill[2].id = CB_066c(0x14);
                    sk = fn_800A5660(CB_066c(0x14));
                    slot->monster[2].roster->skill[2].uses = sk != NULL ? sk->max_uses : 0;
                }
            }
            fn_800A69F4(1, CB_066c(3), CB_066c(3), 1);
            fn_800A6D98(fn_800A6DAC() | 0x80);
            return;
        }
        if (dvd_request_find(3, 1) == 0) {
            ctx->pc++;
            ctx->pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            return;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
    case 42: {
        Formation* f;
        ArmySlot* slot;
        int i;

        cmd = ctx->cmd;
        f = fn_800A6A88(CB_066c(2), CB_066c(4));
        if (!(fn_800A6DAC() & 0x80)) {
            fn_800A7DD8(CB_066c(4));
            slot = fn_800A69F4(CB_066c(2), CB_066c(3), CB_066c(4), 1);
            if (f != NULL && slot != NULL) {
                g_map_units[0][CB_066c(3)].data = slot;
                asset_load(5, f->marshal, f->marshal);
                for (i = 0; i < 3; i++) {
                    asset_load(1, slot->monster[i].id, fn_800A5580(slot->monster[i].id));
                }
                for (i = 0; i < 3; i++) {
                    if (slot->monster[i].id != MONSTER_NONE) {
                        model_load(CB_066c(3), fn_800A5580(slot->monster[i].id));
                        break;
                    }
                }
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
            return;
        }
        if (dvd_request_find(3, 1) == 0 && dvd_request_find(0, 1) == 0) {
            ctx->pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            return;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
    case 43:
        cmd = ctx->cmd;
        if (CB_066c(4) == 0) {
            u16 id = CW_066c(2);
            asset_load(5, id, id);
        } else {
            asset_load(1, CW_066c(2), fn_800A5580(CW_066c(2)));
        }
        ctx->pc++;
        return;
    case 44:
        cmd = ctx->cmd;
        g_map_units[CB_066c(2)][CB_066c(3)].flags |= 1;
        if (CB_066c(2) == 0) {
            g->player_units++;
        } else {
            g->enemy_units++;
        }
        ctx->pc++;
        return;
    case 45: {
        u32 col[3] = { 0x10801020, 0x80101020, 0x80601020 };
        int found_idx;
        int found;
        int i;
        Formation* f;
        int id;
        MapNode* n;

        cmd = ctx->cmd;
        found_idx = 0;
        found = 0;
        id = CSLOT_066c->id;
        f = fn_800A6A88(id >> 4, id & 0xF);
        if (f != NULL) {
            CU_066c.id = f->marshal;
        }
        if (CB_066c(4) == 0) {
            if (TestBit(CU_066c.flags, 0)) {
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.base = CB_066c(5);
                fn_80017A6C(CB_066c(2), CB_066c(3));
                CU_066c.flags &= ~2;
            } else {
                CU_066c.flags &= ~1;
                CU_066c.flags &= ~2;
                fn_80096FB8(CB_066c(3) + CB_066c(2) * 8, 0);
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.x = g_map_units[2][CB_066c(5)].x;
                CU_066c.y = g_map_units[2][CB_066c(5)].y;
                CU_066c.z = g_map_units[2][CB_066c(5)].z;
                if (CU_066c.base != 0xFF) {
                    for (i = 0; i < NODE_066c(CU_066c.base)->garrison_count; i++) {
                        if (NODE_066c(CU_066c.base)->garrison[i] == CB_066c(3)) {
                            found_idx = i;
                            found = 1;
                        }
                        if (found == 1 && i >= found_idx && i < 7) {
                            NODE_066c(CU_066c.base)->garrison[i] = NODE_066c(CU_066c.base)->garrison[i + 1];
                        }
                        if (i == 7) {
                            NODE_066c(CU_066c.base)->garrison[i] = 0xFF;
                        }
                    }
                    NODE_066c(CU_066c.base)->garrison_count--;
                }
                CU_066c.base = CB_066c(5);
                n = NODE_066c(CU_066c.base);
                n->garrison[n->garrison_count] = CB_066c(3);
                NODE_066c(CU_066c.base)->garrison_count++;
            }
        } else {
            if (TestBit(CU_066c.flags, 0) == 0) {
                CU_066c.flags |= 1;
                CU_066c.flags &= ~2;
                fn_80096B14(CB_066c(3) + CB_066c(2) * 8, 0);
                model_set_default_set(CB_066c(3) + CB_066c(2) * 8, 0);
                CU_066c.x = (f32) CS_066c(6);
                CU_066c.z = (f32) CS_066c(8);
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.target_x = g_map_units[CB_066c(0xA)][CB_066c(0xB)].x;
                CU_066c.target_y = g_map_units[CB_066c(0xA)][CB_066c(0xB)].y;
                CU_066c.target_z = g_map_units[CB_066c(0xA)][CB_066c(0xB)].z;
                CU_066c.flags |= 4;
                CU_066c.unk1A = fn_8001B768((Vec*) &CU_066c.x);
                CU_066c.y = CU_066c.y + CU_066c.unk20;
                model_set_pos(CB_066c(3) + CB_066c(2) * 8, (Vec*) &CU_066c.x);
                fn_80096FB8(CB_066c(3) + CB_066c(2) * 8, 1);
                if (CU_066c.base != 0xFF) {
                    for (i = 0; i < NODE_066c(CU_066c.base)->garrison_count; i++) {
                        if (NODE_066c(CU_066c.base)->garrison[i] == CB_066c(3)) {
                            found_idx = i;
                            found = 1;
                        }
                        if (found == 1 && i >= found_idx && i < 7) {
                            NODE_066c(CU_066c.base)->garrison[i] = NODE_066c(CU_066c.base)->garrison[i + 1];
                        }
                        if (i == 7) {
                            NODE_066c(CU_066c.base)->garrison[i] = 0xFF;
                        }
                    }
                    NODE_066c(CU_066c.base)->garrison_count--;
                }
                CU_066c.base = 0xFF;
            } else {
                CU_066c.flags |= 1;
                CU_066c.x = (f32) CS_066c(6);
                CU_066c.z = (f32) CS_066c(8);
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.target_x = g_map_units[CB_066c(0xA)][CB_066c(0xB)].x;
                CU_066c.target_y = g_map_units[CB_066c(0xA)][CB_066c(0xB)].y;
                CU_066c.target_z = g_map_units[CB_066c(0xA)][CB_066c(0xB)].z;
                CU_066c.flags |= 4;
                CU_066c.unk1A = fn_8001B768((Vec*) &CU_066c.x);
                CU_066c.y = CU_066c.y + CU_066c.unk20;
                model_set_pos(CB_066c(3) + CB_066c(2) * 8, (Vec*) &CU_066c.x);
                fn_80096FB8(CB_066c(3) + CB_066c(2) * 8, 1);
            }
        }
        CU_066c.unkBC = 0;
        CU_066c.unkC0 = 0;
        CU_066c.unkC5 = 0x24;
        CU_066c.unkC4 = 0;
        CU_066c.ring_color = col[CB_066c(2)];
        CU_066c.ring_radius = CU_066c.radius;
        for (i = 0; i < 0x20; i++) {
            int ang = (int) (32768.0f * (0.2026834f * (f32) i) / 3.1415927f);
            CU_066c.ring[i].x = CU_066c.ring_radius * fn_800A99F4(ang);
            CU_066c.ring[i].z = CU_066c.ring_radius * fn_800A99F4(ang + 0x4000);
            CU_066c.ring[i].y = 0.0f;
        }
        CU_066c.ring_pulse = 0.5f;
        ctx->pc++;
        return;
    }
    case 46:
        cmd = ctx->cmd;
        CU_066c.flags = 0;
        CU_066c.data = NULL;
        CU_066c.id = 0;
        CU_066c.x = 0.0f;
        CU_066c.y = 0.0f;
        CU_066c.z = 0.0f;
        CU_066c.target_x = 0.0f;
        CU_066c.target_y = 0.0f;
        CU_066c.target_z = 0.0f;
        fn_80096FB8(CB_066c(3) + CB_066c(2) * 8, 0);
        if (CB_066c(2) == 0) {
            g->player_units--;
        } else {
            g->enemy_units--;
        }
        ctx->pc++;
        return;
    case 47:
        cmd = ctx->cmd;
        g_map_units[1][CB_066c(2)].ai_kind = CB_066c(3);
        g_map_units[1][CB_066c(2)].ai_state = CB_066c(4);
        g_map_units[1][CB_066c(2)].ai_target = CB_066c(5);
        ctx->pc++;
        return;
    case 48:
        cmd = ctx->cmd;
        if (g->hour == 0 && g->minute == 0 && g->second == 0) {
            if (CW_066c(2) != 0) {
                fn_800205C4(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            fn_800205C4(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case 49:
        cmd = ctx->cmd;
        if (g->day == g->end_day && g->hour == g->end_hour && g->minute == g->end_minute) {
            if (CW_066c(2) != 0) {
                fn_800205C4(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            fn_800205C4(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case 50:
        cmd = ctx->cmd;
        if (NODE_066c(CB_066c(2))->owner == CB_066c(3)) {
            if (CW_066c(4) != 0) {
                fn_800205C4(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            fn_800205C4(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case 51:
        cmd = ctx->cmd;
        if (g->mode == 9 && g->sel_node == CB_066c(6)) {
            if (CW_066c(2) != 0) {
                g->flags |= 0x800;
                fn_800205C4(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            fn_800205C4(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case 52:
        cmd = ctx->cmd;
        if (ctx->flag[CB_066c(2)] == CB_066c(3)) {
            if (CW_066c(4) != 0) {
                fn_800205C4(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            fn_800205C4(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case 53:
        cmd = ctx->cmd;
        if (g->mode == 9) {
            Formation* f;
            u8 id;

            id = ((ArmySlot*) g_map_units[0][g->sel_player].data)->id;
            f = fn_800A6A88(id >> 4, id & 0xF);
            if (f != NULL && (f->marshal == CB_066c(3) || CB_066c(3) == 0xFF) && (g->sel_enemy == CB_066c(5) || CB_066c(5) == 0xFF)) {
                if (CW_066c(6) != 0) {
                    g->flags |= 0x800;
                    fn_800205C4(CW_066c(6));
                    return;
                }
                ctx->pc++;
                return;
            }
        }
        if (CW_066c(8) != 0) {
            fn_800205C4(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    case 54: {
        Vec p;
        int s;
        int i;

        cmd = ctx->cmd;
        p.x = (f32) CS_066c(2);
        p.z = (f32) CS_066c(4);
        fn_8001B768(&p);
        for (s = 0; s < 2; s++) {
            for (i = 0; i < 8; i++) {
                if (TestBit(g_map_units[s][i].flags, 0)) {
                    Formation* f;
                    u8 id;

                    id = ((ArmySlot*) g_map_units[s][i].data)->id;
                    f = fn_800A6A88(id >> 4, id & 0xF);
                    if (f != NULL && s == CB_066c(8) && (CB_066c(9) == 0xFF || CB_066c(9) == f->marshal)) {
                        f32 reach = (f32) CW_066c(6) + g_map_units[s][i].radius;
                        if (fn_8002D0E4((Vec*) &g_map_units[s][i].x, &p) <= reach) {
                            if (CW_066c(0xA) != 0) {
                                fn_800205C4(CW_066c(0xA));
                                return;
                            }
                            ctx->pc++;
                        }
                    }
                }
            }
        }
        if (CW_066c(0xC) != 0) {
            fn_800205C4(CW_066c(0xC));
            return;
        }
        ctx->pc++;
        return;
    }
    case 55: {
        MapNode* n;

        cmd = ctx->cmd;
        n = NODE_066c(CB_066c(4));
        if (n->owner == CB_066c(2)
            && (n->garrison[0] == CB_066c(3) || n->garrison[1] == CB_066c(3) || n->garrison[2] == CB_066c(3) || n->garrison[3] == CB_066c(3)
                || n->garrison[4] == CB_066c(3) || n->garrison[5] == CB_066c(3) || n->garrison[6] == CB_066c(3) || n->garrison[7] == CB_066c(3))) {
            if (CW_066c(6) != 0) {
                fn_800205C4(CW_066c(6));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(8) != 0) {
            fn_800205C4(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    }
    case 56: {
        s32 counts[3] = { 0, 0, 0 };
        int i;

        cmd = ctx->cmd;
        for (i = 0; i < g->node_count; i++) {
            if (NODE_066c(i)->owner == 0) {
                counts[0]++;
            } else if (NODE_066c(i)->owner == 1) {
                counts[1]++;
            } else if (NODE_066c(i)->owner == 2) {
                counts[2]++;
            }
        }
        if (CB_066c(3) == counts[CB_066c(2)]) {
            if (CW_066c(4) != 0) {
                fn_800205C4(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            fn_800205C4(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    }
    case 57:
        cmd = ctx->cmd;
        if ((CB_066c(2) == 0xF || CB_066c(2) == g->day) && CB_066c(3) == g->hour && CB_066c(4) == g->minute) {
            if (CW_066c(6) != 0) {
                fn_800205C4(CW_066c(6));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(8) != 0) {
            fn_800205C4(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    case 58:
        cmd = ctx->cmd;
        if (fn_800A76B8(0, CB_066c(2)) != 0) {
            if (CW_066c(4) != 0) {
                fn_800205C4(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            fn_800205C4(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case 59:
        cmd = ctx->cmd;
        if (fn_800A7814(0, CW_066c(2)) != 0) {
            if (CW_066c(4) != 0) {
                fn_800205C4(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            fn_800205C4(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case 60: {
        int i;

        cmd = ctx->cmd;
        if (CB_066c(2) == 0) {
            for (i = 0; i < g->player_units; i++) {
                Formation* f;
                u8 id;

                id = ((ArmySlot*) g_map_units[0][i].data)->id;
                f = fn_800A6A88(id >> 4, id & 0xF);
                if (f != NULL && CB_066c(3) == f->marshal && TestBit(g_map_units[CB_066c(2)][i].flags, 4) != 0) {
                    if (CW_066c(4) != 0) {
                        fn_800205C4(CW_066c(4));
                        return;
                    }
                    ctx->pc++;
                    return;
                }
            }
            if (CW_066c(6) != 0) {
                fn_800205C4(CW_066c(6));
                return;
            }
            ctx->pc++;
            return;
        }
        if (TestBit(g_map_units[CB_066c(2)][CB_066c(3)].flags, 4) != 0) {
            if (CW_066c(4) != 0) {
                fn_800205C4(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            fn_800205C4(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    }
    case 61: {
        int i;

        cmd = ctx->cmd;
        for (i = 0; i < g->player_units; i++) {
            Formation* f;
            u8 id;

            id = ((ArmySlot*) g_map_units[0][i].data)->id;
            f = fn_800A6A88(id >> 4, id & 0xF);
            if (f != NULL && CW_066c(2) == f->marshal
                && (CW_066c(4) == ((ArmySlot*) g_map_units[0][i].data)->monster[0].id || CW_066c(4) == ((ArmySlot*) g_map_units[0][i].data)->monster[1].id
                    || CW_066c(4) == ((ArmySlot*) g_map_units[0][i].data)->monster[2].id)
                && CW_066c(6) != 0) {
                fn_800205C4(CW_066c(6));
                break;
            }
        }
        if (CW_066c(8) != 0) {
            fn_800205C4(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    }
    case 62:
        cmd = ctx->cmd;
        if (TestBit(g->unk90, 0xB) != 0) {
            g->unk90 &= ~0x800;
            if (CW_066c(2) != 0) {
                fn_800205C4(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            fn_800205C4(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case 63:
        cmd = ctx->cmd;
        if (fn_800A6D1C() != 0) {
            if (CW_066c(4) != 0) {
                fn_800205C4(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(2) != 0) {
            fn_800205C4(CW_066c(2));
            return;
        }
        ctx->pc++;
        return;
    case 64:
        snd_play(ctx->cmd->arg.w[0]);
        ctx->pc++;
        return;
    case 65: {
        int i;

        cmd = ctx->cmd;
        if (g_map_units[CB_066c(2)][CB_066c(3)].data != NULL && g_map_units[CB_066c(4)][CB_066c(5)].data != NULL) {
            for (i = 0; i < 3; i++) {
                ((ArmySlot*) g_map_units[CB_066c(4)][CB_066c(5)].data)->monster[i].stats.hp =
                    ((ArmySlot*) g_map_units[CB_066c(2)][CB_066c(3)].data)->monster[i].stats.hp;
                if (((ArmySlot*) g_map_units[CB_066c(4)][CB_066c(5)].data)->monster[i].stats.hp
                    > ((ArmySlot*) g_map_units[CB_066c(4)][CB_066c(5)].data)->monster[i].stats.hp_max) {
                    ((ArmySlot*) g_map_units[CB_066c(4)][CB_066c(5)].data)->monster[i].stats.hp =
                        ((ArmySlot*) g_map_units[CB_066c(4)][CB_066c(5)].data)->monster[i].stats.hp_max;
                }
            }
        }
        ctx->pc++;
        return;
    }
    case -1:
        if (ctx->mode == 4) {
            ctx->pc = ctx->entry_b;
        } else {
            ctx->pc++;
        }
        g->flags &= ~0x800;
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    default:
        fn_800A6D98(fn_800A6DAC() | 0x400);
        return;
    }
}

/* @@BLOCK_8001CFEC@@ fn_800205C4 and fn_8001CFEC (and their file-scope helpers) go below this line, highest address first. */

/* Script call/return of the map scene's command interpreter (fn_8002066C): 0xFFFF pops the return stack and resumes there, any other
 * offset pushes the command after the current one and jumps to `target`. */
void fn_800205C4(u16 target)
{
    HubScript* ctx = hub_get_script();

    if (target == 0xFFFF) {
        if (ctx->sp != 0) {
            ctx->sp--;
        }
        ctx->pc = fn_8002B7C8(ctx->stack[ctx->sp]);
        return;
    }
    ctx->stack[ctx->sp] = fn_8002B7DC(ctx->pc + 1);
    ctx->sp++;
    ctx->pc = fn_8002B7C8(target);
}

/* ---- fn_8001CFEC (map scene input handler): macros and helpers used only by this block ---- */


/* pad 0 button test: kind 1 = pressed this frame, 2 = repeating (stick/d-pad edges), 0 = held */
#define PAD_cfec(kind, bits) game_pad_query(0, (kind), (bits))

/* The pad snapshot of the map scene is cleared while a window owns the input. */
#define PAD_CLEAR_cfec()                                                                                           \
    do {                                                                                                           \
        g_map_pad.stick_x = g_map_pad.stick_y = g_map_pad.cstick_x = g_map_pad.cstick_y = 0;                       \
        g_map_pad.analog_l = g_map_pad.analog_r = 0;                                                               \
    } while (0)

/* Jump a HudFrame cursor to its target rectangle (the x..h values become the j values) and tell the HUD to redraw. */
#define FRAME_SNAP_cfec(f)                                                                                         \
    do {                                                                                                           \
        (f).flags |= 2;                                                                                            \
        (f).ix = (f).jx;                                                                                           \
        (f).iy = (f).jy;                                                                                           \
        (f).iw = (f).jw;                                                                                           \
        (f).ih = (f).jh;                                                                                           \
    } while (0)

/* The id of the tip monster of the selected unit (the status pages index the monsters from the start of the slot). */
#define MON_ID_cfec() (mon = (HudMonView*) ((u8*) g_map_units[0][g->unk31].data + fn_8002CD64(g->tip_mon) * sizeof(ArmySlotMonster)), mon->m.id)

/* The base the menu is opened at, as the node record. */
#define MENU_NODE_cfec() ((MapNode*) g_map_units[2][g->menu_base].data)

void fn_8001CFEC(void)
{
    MapScene* g = &g_map;
    HubScript* ctx = hub_get_script();
    f32 speed[5] = { 0.75f, 0.6f, 0.5f, 0.4f, 0.25f };
    ArmySlot* slot;
    s8 step;
    int i;
    HudMonView* mon;
    MapNode* nd;
    u8 gunit;
    int row;

    if (TestBit(g->flags2, 0)) {
        step = game_pad_get_stick(0, 1);
        if (step > 0) {
            if (g->unk1244[3] == 0xFF) {
                step = 0;
            } else {
                step = 1;
            }
        } else if (step < 0) {
            if (g->unk1244[3] == 0) {
                step = 0;
            } else {
                step = -1;
            }
        }
        g->unk1244[3] += step;
    }
    slot = fn_800A67E8(0, g->hover_unit);
    if (g->mode == 0x3E7 && PAD_cfec(1, 0x100) != 0 && g->hover_count == 1 && g->hover_side == 0) {
        if (TestBit(g_map_units[0][g->hover_unit].flags, 1)) {
            g_map_units[0][g->hover_unit].flags &= ~2;
            fn_80096B14(g->hover_unit, 0);
            model_set_default_set(g->hover_unit, 0);
        } else {
            g_map_units[0][g->hover_unit].flags |= 2;
            fn_80096B14(g->hover_unit, 4);
            model_set_default_set(g->hover_unit, 4);
            g_map_units[0][g->hover_unit].target_z = 0.1f * (f32) ((HSD_Rand() * 2) % 25600 - 0x3200);
            g_map_units[0][g->hover_unit].target_x = 0.1f * (f32) ((HSD_Rand() * 2) % 25600 - 0x3200);
            g_map_units[0][g->hover_unit].flags |= 4;
            g_map_units[0][g->hover_unit].speed_class = slot->monster[0].stats.speed;
        }
    }
    if (g->unk8 == 0) {
        if (PAD_cfec(1, 8) != 0 || PAD_cfec(1, 4) != 0 || PAD_cfec(1, 1) != 0 || PAD_cfec(1, 2) != 0 || PAD_cfec(1, 0x10000) != 0
            || PAD_cfec(1, 0x20000) != 0 || PAD_cfec(1, 0x40000) != 0 || PAD_cfec(1, 0x80000) != 0 || PAD_cfec(1, 0x100) != 0
            || PAD_cfec(1, 0x200) != 0 || PAD_cfec(1, 0x400) != 0 || PAD_cfec(1, 0x800) != 0 || PAD_cfec(1, 0x10) != 0
            || PAD_cfec(1, 0x40) != 0 || PAD_cfec(1, 0x20) != 0 || PAD_cfec(1, 0x1000) != 0 || PAD_cfec(2, 8) != 0
            || PAD_cfec(2, 4) != 0 || PAD_cfec(2, 1) != 0 || PAD_cfec(2, 2) != 0 || PAD_cfec(2, 0x10000) != 0
            || PAD_cfec(2, 0x20000) != 0 || PAD_cfec(2, 0x40000) != 0 || PAD_cfec(2, 0x80000) != 0) {
            lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
        }
        switch (g->mode) {
        case 0:
            if (g->phase == 0 && fn_80026718(&g->unk44) != 0) {
                if (g->story == 0) {
                    snd_play(0x9021);
                } else if (g->story == 1) {
                    snd_play(0x902B);
                } else if (g->story == 2) {
                    snd_play(0x903A);
                }
                g->unk44 = 0;
                g->gold += 0x23D;
            }
            /* tip window of a marshal's skill rows: up and down */
            if ((PAD_cfec(2, 8) != 0 || PAD_cfec(2, 0x10000) != 0) && (g->phase == 0xC || g->phase == 0x15 || g->phase == 0x16)) {
                snd_play(0x9006);
                FRAME_SNAP_cfec(g->info_cursor);
                g->unk8++;
                g->tip_skill--;
                if (g->tip_skill == 0xFF) {
                    g->tip_skill = 2;
                }
                goto done_cfec;
            }
            if ((PAD_cfec(2, 4) != 0 || PAD_cfec(2, 0x20000) != 0) && (g->phase == 0xC || g->phase == 0x15 || g->phase == 0x16)) {
                snd_play(0x9006);
                FRAME_SNAP_cfec(g->info_cursor);
                g->unk8++;
                g->tip_skill++;
                if (g->tip_skill == 3) {
                    g->tip_skill = 0;
                }
                goto done_cfec;
            }
            /* left and right: the monster of the tip window or of the skill page */
            if (PAD_cfec(2, 1) != 0 || PAD_cfec(2, 0x40000) != 0) {
                if (g->phase == 0xB) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->tip_mon--;
                    if (g->tip_mon == 0xFF) {
                        g->tip_mon = 2;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0xD) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->info_mon--;
                    if (g->info_mon == 0xFF) {
                        g->info_mon = 2;
                    }
                    goto done_cfec;
                }
            }
            if (PAD_cfec(2, 2) != 0 || PAD_cfec(2, 0x80000) != 0) {
                if (g->phase == 0xB) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->tip_mon++;
                    if (g->tip_mon == 3) {
                        g->tip_mon = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0xD) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->info_mon++;
                    if (g->info_mon == 3) {
                        g->info_mon = 0;
                    }
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, 0x40) != 0 && g->phase == 0xB) {
                snd_play(0x9004);
                g->info_kind--;
                if (g->info_kind == 0xFF) {
                    g->info_kind = 2;
                }
                goto done_cfec;
            }
            if (PAD_cfec(1, 0x20) != 0 && g->phase == 0xB) {
                snd_play(0x9004);
                g->info_kind++;
                if (g->info_kind == 3) {
                    g->info_kind = 0;
                }
                goto done_cfec;
            }
            if (PAD_cfec(0, 0x400) != 0 && g->phase == 0) {
                if (TestBit(g->pointer.flags, 8)) {
                    g->pointer.margin = g->pointer.margin - 4.0f;
                    if (g->pointer.margin < 4.0f) {
                        g->pointer.margin = 4.0f;
                        g->pointer.flags &= ~0x100;
                        goto done_cfec;
                    }
                } else {
                    g->pointer.margin = g->pointer.margin + 4.0f;
                    if (g->pointer.margin > 60.0f) {
                        g->pointer.margin = 60.0f;
                        g->pointer.flags |= 0x100;
                        goto done_cfec;
                    }
                }
            }
            /* B button */
            if (PAD_cfec(1, 0x200) != 0) {
                if (g->phase == 1) {
                    snd_play(0x9001);
                    g->phase = 0;
                    goto done_cfec;
                }
                if (g->phase == 10) {
                    snd_play(0x9001);
                    g->phase = 0;
                    g->info_state |= 0x8000;
                    g->unk8++;
                    g->pointer.flags &= ~0x400;
                    g_map_camera.timer = 0;
                    g_map_camera.cycle_index = 0;
                    goto done_cfec;
                }
                if (g->phase == 11) {
                    snd_play(0x9001);
                    g->phase = 10;
                    g->tip_mon = 1;
                    goto done_cfec;
                }
                if (g->phase == 12) {
                    snd_play(0x9001);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->phase = 11;
                    goto done_cfec;
                }
                if (g->phase == 13) {
                    snd_play(0x9001);
                    g->info_flags = 0;
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->phase = 12;
                    goto done_cfec;
                }
                if (g->phase == 21) {
                    snd_play(0x9001);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->phase = 11;
                    goto done_cfec;
                }
                if (g->phase == 22) {
                    snd_play(0x9001);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->phase = 11;
                    goto done_cfec;
                }
            }
            /* Y button */
            if (PAD_cfec(1, 0x800) != 0) {
                if (g->phase == 0) {
                    PAD_CLEAR_cfec();
                    if (g->hover_count == 1 && g->hover_side == 2) {
                        snd_play(0x9002);
                        g->menu_state |= 1;
                        g->menu_state |= 0x400;
                        g->unk8++;
                        if (TestBit(g->unk5F0, 0)) {
                            g->unk5F0 |= 0x8000;
                        }
                        g->menu_base = g->hover_unit;
                        g->unk30 = g->hover_side;
                        g->unk31 = g->hover_unit;
                        g->mode = 2;
                        goto done_cfec;
                    }
                    if (g->hover_count == 1 && (g->hover_side == 0 || g->hover_side == 1)) {
                        if (!TestBit(g_map_units[g->hover_side][g->hover_unit].flags, 3)) {
                            snd_play(0x9002);
                            g->info_state |= 1;
                            g->unk30 = g->hover_side;
                            g->unk31 = g->hover_unit;
                            g->pointer.flags |= 0x400;
                            g_map_camera.timer = 5;
                            g_map_camera.cycle_index = g->hover_unit + g->hover_side * 8 + 1;
                            g->info_state |= 0x4000;
                            g->unk8++;
                            g->phase = 0xA;
                        } else {
                            snd_play(0x900A);
                        }
                        goto done_cfec;
                    }
                } else if (g->phase == 0xA) {
                    snd_play(0x9002);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->phase = 0xB;
                    goto done_cfec;
                }
            }
            /* A button */
            if (PAD_cfec(1, 0x100) == 0) {
                goto done_cfec;
            }
            if (g->phase == 0) {
                PAD_CLEAR_cfec();
                if (g->hover_count == 1 && g->hover_side == 0) {
                    if (!TestBit(g_map_units[g->hover_side][g->hover_unit].flags, 3)) {
                        snd_play(0x9002);
                        g->phase = 1;
                        g->unk30 = g->hover_side;
                        g->unk31 = g->hover_unit;
                        g->focus_pos = g_map_units[0][g->hover_unit].pos;
                        if (TestBit(g_map_units[0][g->hover_unit].flags, 1)) {
                            g_map_units[0][g->unk31].flags &= ~2;
                            fn_80096B14(g->unk31, 0);
                            model_set_default_set(g->unk31, 0);
                        }
                    } else {
                        snd_play(0x900A);
                    }
                    goto done_cfec;
                }
                if (g->hover_count == 1 && g->hover_side == 1) {
                    if (!TestBit(g_map_units[g->hover_side][g->hover_unit].flags, 3)) {
                        snd_play(0x9002);
                        g->info_state |= 1;
                        g->unk30 = g->hover_side;
                        g->unk31 = g->hover_unit;
                        g->pointer.flags |= 0x400;
                        g_map_camera.timer = 5;
                        g_map_camera.cycle_index = g->hover_unit + g->hover_side * 8 + 1;
                        g->info_state |= 0x4000;
                        g->unk8++;
                        g->phase = 0xA;
                    } else {
                        snd_play(0x900A);
                    }
                    goto done_cfec;
                }
                if (g->hover_count == 1 && g->hover_side == 2) {
                    snd_play(0x9002);
                    g->menu_state |= 1;
                    g->menu_state |= 0x400;
                    g->unk8++;
                    if (TestBit(g->unk5F0, 0)) {
                        g->unk5F0 |= 0x8000;
                    }
                    g->menu_base = g->hover_unit;
                    g->unk30 = g->hover_side;
                    g->unk31 = g->hover_unit;
                    g->mode = 2;
                    goto done_cfec;
                }
            } else if (g->phase == 1) {
                snd_play(0x9002);
                g_map_units[0][g->unk31].flags |= 2;
                fn_80096B14(g->unk31, 4);
                model_set_default_set(g->unk31, 4);
                g->phase = 0;
                g_map_units[0][g->unk31].unk11 = 0xFF;
                g_map_units[0][g->unk31].target_z = g->pointer.dest.z;
                g_map_units[0][g->unk31].target_x = g->pointer.dest.x;
                g_map_units[0][g->unk31].unk28 = 1.0f;
                g_map_units[0][g->unk31].flags |= 4;
                goto done_cfec;
            } else if (g->phase == 0xB) {
                if (g->info_kind == 2 && g->unk30 == 0) {
                    if (MON_ID_cfec() != MONSTER_NONE) {
                        snd_play(0x9002);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->unk8++;
                        g->phase = 0xC;
                    } else {
                        snd_play(0x900A);
                    }
                } else if (g->info_kind == 0 && g->unk30 == 0) {
                    if (MON_ID_cfec() != MONSTER_NONE) {
                        snd_play(0x9002);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->unk8++;
                        g->phase = 0x15;
                    } else {
                        snd_play(0x900A);
                    }
                } else if (g->info_kind == 1 && g->unk30 == 0) {
                    if (MON_ID_cfec() != MONSTER_NONE) {
                        snd_play(0x9002);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->unk8++;
                        g->phase = 0x16;
                    } else {
                        snd_play(0x900A);
                    }
                }
            } else if (g->phase == 0xC) {
                if (fn_80009274(g->unk31, g->tip_mon, g->tip_skill) != 0) {
                    if (fn_800091B0(g->unk31, g->tip_mon, g->tip_skill) == 1) {
                        snd_play(0x9002);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->unk8++;
                        g->info_flags |= 1 << g->tip_skill;
                        g->phase = 0xD;
                    } else if (fn_800091B0(g->unk31, g->tip_mon, g->tip_skill) == 2) {
                        snd_play(0x900B);
                        g->info_flags |= 1 << g->tip_skill;
                        fn_80008F64(g->unk31, g->tip_mon, g->tip_skill, g->info_mon);
                        g->phase = 0xE;
                        g->info_timer = 0x1E;
                    }
                } else {
                    snd_play(0x900A);
                }
            } else if (g->phase == 0xD) {
                if (fn_80008F64(g->unk31, g->tip_mon, g->tip_skill, g->info_mon) == 1) {
                    snd_play(0x900B);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->unk8++;
                    g->phase = 0xE;
                    g->info_timer = 0x1E;
                } else {
                    snd_play(0x900A);
                }
            }
            goto done_cfec;
        case 1:
            if ((PAD_cfec(2, 8) != 0 || PAD_cfec(2, 0x10000) != 0) && g->phase != 0xB) {
                snd_play(0x9006);
                g->sel_unit--;
                if (g->sel_unit == 0xFF) {
                    g->sel_unit = g->sel_last;
                }
                goto done_cfec;
            }
            if ((PAD_cfec(2, 4) != 0 || PAD_cfec(2, 0x20000) != 0) && g->phase != 0xB) {
                snd_play(0x9006);
                g->sel_unit++;
                if (g->sel_unit == g->sel_last + 1) {
                    g->sel_unit = 0;
                }
                goto done_cfec;
            }
            if (PAD_cfec(2, 1) != 0 || PAD_cfec(2, 0x40000) != 0) {
                if (g->phase == 0xB) {
                    snd_play(0x9006);
                    g->stat_mon--;
                    if (g->stat_mon == 0xFF) {
                        g->stat_mon = 2;
                    }
                } else {
                    snd_play(0x9006);
                    g->sel_unit = 0;
                    g->sel_side--;
                    if (g->sel_side == 0xFF) {
                        g->sel_side = 2;
                    }
                }
                goto done_cfec;
            }
            if (PAD_cfec(2, 2) != 0 || PAD_cfec(2, 0x80000) != 0) {
                if (g->phase == 0xB) {
                    snd_play(0x9006);
                    g->stat_mon++;
                    if (g->stat_mon == 3) {
                        g->stat_mon = 0;
                    }
                } else {
                    snd_play(0x9006);
                    g->sel_unit = 0;
                    g->sel_side++;
                    if (g->sel_side == 3) {
                        g->sel_side = 0;
                    }
                }
                goto done_cfec;
            }
            if (PAD_cfec(1, 0x100) != 0) {
                if (g->phase == 0 || g->phase == 1) {
                    if (g->sel_side == 0 && !TestBit(g_map_units[g->sel_side][g->sel_unit].flags, 4)) {
                        snd_play(0x9002);
                        g->phase = 2;
                        if (g->sel_count == 0) {
                            g->sel_state |= 0x100000;
                            g->sel_drag.x = 62.0f;
                            g->sel_drag.w = 128.0f;
                            g->sel_drag.h = 96.0f;
                            g->sel_queue[0] = g->sel_unit;
                            g_map_units[0][g->sel_unit].flags |= 0x200;
                            g->unk8++;
                        }
                        g->sel_side = 2;
                        g->sel_unit = 0;
                    } else {
                        snd_play(0x900A);
                    }
                } else if (g->phase == 2) {
                    snd_play(0x9002);
                    g->phase = 0;
                    fn_80019AAC();
                }
                goto done_cfec;
            }
            if (g->sel_side == 0 && PAD_cfec(1, 0x400) != 0 && (g->phase == 0 || g->phase == 1)) {
                if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, 4)) {
                    if (!TestBit(g_map_units[0][g->sel_unit].flags, 9)) {
                        if (g->sel_count < 8) {
                            snd_play(0x9003);
                            g->phase = 1;
                            g->sel_state |= 0x100000;
                            g->sel_drag.x = 62.0f;
                            g->sel_drag.w = 128.0f;
                            g->sel_drag.h = 96.0f;
                            for (i = 7; i > 0; i--) {
                                g->sel_queue[i] = g->sel_queue[i - 1];
                            }
                            g->sel_queue[0] = g->sel_unit;
                            g->unk8++;
                            g_map_units[0][g->sel_unit].flags |= 0x200;
                            goto done_cfec;
                        }
                    } else {
                        if (g->sel_count == 1) {
                            snd_play(0x9003);
                            g->phase = 0;
                        }
                        g->sel_state |= 0x200000;
                        g->sel_drag.x = 205.0f;
                        g->sel_drag.w = 80.0f;
                        g->sel_drag.h = 60.0f;
                        g->unk8++;
                        goto done_cfec;
                    }
                } else {
                    snd_play(0x900A);
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, 0x200) != 0) {
                if (g->phase == 2) {
                    snd_play(0x9001);
                    if (g->sel_count != 0) {
                        g->sel_state |= 0x200000;
                        g->sel_drag.x = 205.0f;
                        g->sel_drag.w = 80.0f;
                        g->sel_drag.h = 60.0f;
                        g->unk8++;
                    }
                    g->phase = 0;
                }
                if (g->phase == 0xA) {
                    snd_play(0x9001);
                    g->unk8++;
                    g->unk5F0 |= 0x400;
                    g->phase = 0;
                    g->stat_flags |= 0x2000;
                    g->unk5F0 |= 1;
                    g->unk8++;
                }
                if (g->phase == 0xB) {
                    snd_play(0x9001);
                    g->phase = 0xA;
                }
                goto done_cfec;
            }
            if (PAD_cfec(1, 0x800) != 0) {
                int ph = g->phase;
                if (ph == 0xA && g->sel_side != 2) {
                    snd_play(0x9002);
                    g->phase = 0xB;
                    goto done_cfec;
                }
                if (((u32) ph <= 1 || ph == 2) && TestBit(g->unk5F0, 0)) {
                    snd_play(0x9002);
                    g->unk8++;
                    g->phase = 0xA;
                    g->stat_flags |= 0x1000;
                    g->unk5F0 |= 0x800;
                    g->unk8++;
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, 0x40) != 0) {
                if (g->phase == 0) {
                    g_map_camera.timer = 0;
                    g->pointer.flags &= ~0x400;
                    g_map_camera.cycle_index = 0;
                    goto done_cfec;
                }
                if (g->phase == 0xB) {
                    snd_play(0x9004);
                    g->stat_side--;
                    if (g->stat_side == 0xFF) {
                        g->stat_side = 2;
                    }
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, 0x20) != 0) {
                if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, 4) && g->phase == 0) {
                    g_map_camera.timer = 0x1E;
                    g->pointer.flags |= 0x400;
                    g_map_camera.cycle_index = g->sel_unit + g->sel_side * 8 + 1;
                } else if (g->phase == 0xB) {
                    snd_play(0x9004);
                    g->stat_side++;
                    if (g->stat_side == 3) {
                        g->stat_side = 0;
                    }
                }
            }
            goto done_cfec;
        case 2:
            /* up */
            if (PAD_cfec(2, 8) != 0 || PAD_cfec(2, 0x10000) != 0) {
                if (g->phase == 0 && MENU_NODE_cfec()->owner == 0) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_kind--;
                    if (g->menu_kind == 0xFF) {
                        g->menu_kind = 4;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0xA || g->phase == 0x1E || g->phase == 0x32) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    if (g->menu_slot > 3) {
                        g->menu_slot = g->menu_slot - 4;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x14) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_slot--;
                    if (g->menu_slot == 0xFF) {
                        g->menu_slot = 6;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x20 || g->phase == 0x28) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->unkC47--;
                    if (g->unkC47 == 0xFF) {
                        g->unkC47 = 2;
                    }
                    goto done_cfec;
                }
            }
            /* down */
            if (PAD_cfec(2, 4) != 0 || PAD_cfec(2, 0x20000) != 0) {
                if (g->phase == 0 && MENU_NODE_cfec()->owner == 0) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_kind++;
                    if (g->menu_kind > 4) {
                        g->menu_kind = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0xA || g->phase == 0x1E || g->phase == 0x32) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    if (g->menu_slot < 4) {
                        int t = g->menu_slot + 4;
                        if (t <= (u8) (MENU_NODE_cfec()->garrison_count - 1)) {
                            g->menu_slot = t;
                        }
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x14) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_slot++;
                    if (g->menu_slot > 6) {
                        g->menu_slot = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x20 || g->phase == 0x28) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->unkC47++;
                    if (g->unkC47 > 2) {
                        g->unkC47 = 0;
                    }
                    goto done_cfec;
                }
            }
            /* left */
            if (PAD_cfec(2, 1) != 0 || PAD_cfec(2, 0x40000) != 0) {
                if (g->phase == 0xA || g->phase == 0x1E || g->phase == 0x32) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_slot--;
                    if (g->menu_slot == 0xFF) {
                        g->menu_slot = MENU_NODE_cfec()->garrison_count - 1;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x14) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->unkC47--;
                    if (g->unkC47 == 0xFF) {
                        g->unkC47 = 1;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x1F || g->phase == 0x33) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_mon--;
                    if (g->menu_mon == 0xFF) {
                        g->menu_mon = 2;
                    }
                    goto done_cfec;
                }
            }
            /* right */
            if (PAD_cfec(2, 2) != 0 || PAD_cfec(2, 0x80000) != 0) {
                if (g->phase == 0xA || g->phase == 0x1E || g->phase == 0x32) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_slot++;
                    if (g->menu_slot > (u8) (MENU_NODE_cfec()->garrison_count - 1)) {
                        g->menu_slot = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x14) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->unkC47++;
                    if (g->unkC47 > 1) {
                        g->unkC47 = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x1F || g->phase == 0x33) {
                    snd_play(0x9006);
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->menu_mon++;
                    if (g->menu_mon > 2) {
                        g->menu_mon = 0;
                    }
                    goto done_cfec;
                }
            }
            /* A button */
            if (PAD_cfec(1, 0x100) != 0) {
                if (g->phase == 0) {
                    MapNode* node = MENU_NODE_cfec();
                    if (node->owner == 0) {
                        if (g->menu_kind == 0) {
                            if (node->garrison_count != 0) {
                                snd_play(0x9002);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = 0xA;
                            } else {
                                snd_play(0x900A);
                            }
                        } else if (g->menu_kind == 1) {
                            if (node->garrison_count != 0 && g->mission != 0) {
                                snd_play(0x9002);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = 0x14;
                            } else {
                                snd_play(0x900A);
                            }
                        } else if (g->menu_kind == 2) {
                            if (node->garrison_count != 0 && (node->facility[0] == 7 || node->facility[1] == 7)) {
                                snd_play(0x9002);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = 0x1E;
                            } else {
                                snd_play(0x900A);
                            }
                        } else if (g->menu_kind == 3) {
                            if (node->garrison_count != 0 && (node->event != 0 || node->facility[0] == 6 || node->facility[1] == 6)) {
                                snd_play(0x9002);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = 0x28;
                            } else {
                                snd_play(0x900A);
                            }
                        } else if (g->menu_kind == 4) {
                            if (node->garrison_count != 0 && (node->facility[0] == 4 || node->facility[1] == 4)) {
                                snd_play(0x9002);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = 0x32;
                            } else {
                                snd_play(0x900A);
                            }
                        }
                        goto done_cfec;
                    }
                }
                if (g->phase == 0xA) {
                    nd = MENU_NODE_cfec();
                    gunit = nd->garrison[g->menu_slot];
                    if (TestBit(g_map_units[0][gunit].flags, 5)) {
                        g_map_units[0][gunit].flags &= ~0x20;
                    }
                    snd_play(0x9002);
                    g->menu_alpha_a = 0;
                    g->phase = 0xB;
                    g->focus_pos = g_map_units[2][g->menu_base].pos;
                    goto done_cfec;
                }
                if (g->phase == 0xB) {
                    nd = MENU_NODE_cfec();
                    gunit = nd->garrison[g->menu_slot];
                    snd_play(0x9002);
                    fn_80019C14(gunit);
                    g->phase = 0xA;
                    PAD_CLEAR_cfec();
                    goto done_cfec;
                }
                if (g->phase == 0x14) {
                    if (fn_8000932C() != 0) {
                        snd_play(0x9002);
                        g->menu_alpha_a = 0;
                        g->phase = 0x16;
                    } else {
                        snd_play(0x900A);
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x16) {
                    snd_play(0x9020);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = 0x1D;
                    goto done_cfec;
                }
                if (g->phase == 0x1D) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->menu_alpha_a = 0;
                    g->phase = 0;
                    goto done_cfec;
                }
                if (g->phase == 0x1E) {
                    snd_play(0x9002);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x1F;
                    goto done_cfec;
                }
                if (g->phase == 0x1F) {
                    snd_play(0x9002);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x20;
                    goto done_cfec;
                }
                if (g->phase == 0x20) {
                    if (TestBit(g->menu_flags, g->unkC47) != 0 || fn_80008E58(g->unkC47) != 0) {
                        snd_play(0x9002);
                        g->menu_alpha_a = 0;
                        g->menu_flags |= 1 << g->unkC47;
                        g->phase = 0x21;
                    } else {
                        snd_play(0x900A);
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x21) {
                    snd_play(0x901E);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = 0x27;
                    goto done_cfec;
                }
                if (g->phase == 0x27) {
                    snd_play(0x9001);
                    g->menu_flags = 0;
                    g->menu_state |= 0x100000;
                    g->phase = 0;
                    goto done_cfec;
                }
                if (g->phase == 0x28) {
                    if (TestBit(g->menu_flags, g->unkC47) != 0 || fn_80008D10(g->unkC47) != 0) {
                        snd_play(0x9002);
                        g->menu_flags |= 1 << g->unkC47;
                        g->menu_alpha_a = 0;
                        FRAME_SNAP_cfec(g->cursor);
                        g->unk8++;
                        g->phase = 0x29;
                    } else {
                        snd_play(0x900A);
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x29) {
                    snd_play(0x901F);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = 0x31;
                    goto done_cfec;
                }
                if (g->phase == 0x31) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->menu_state |= 0x8000000;
                    g->phase = 0x28;
                    goto done_cfec;
                }
                if (g->phase == 0x32) {
                    snd_play(0x9002);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x33;
                    goto done_cfec;
                }
                if (g->phase == 0x33) {
                    if (TestBit(g->menu_flags, g->menu_mon) != 0 || fn_80008C50(g->menu_mon) != 0) {
                        snd_play(0x9002);
                        g->menu_alpha_a = 0;
                        g->menu_flags |= 1 << g->menu_mon;
                        g->phase = 0x34;
                    } else {
                        snd_play(0x900A);
                    }
                    goto done_cfec;
                }
                if (g->phase == 0x34) {
                    snd_play(0x900B);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = 0x3B;
                    goto done_cfec;
                }
                if (g->phase == 0x3B) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    g->menu_state |= 0x100000;
                    g->phase = 0;
                    goto done_cfec;
                }
            }
            /* B button */
            if (PAD_cfec(1, 0x200) != 0) {
                if (g->phase == 0) {
                    snd_play(0x9001);
                    g->mode = 0;
                    g->menu_state |= 0x800;
                    g->unk8++;
                } else if (g->phase == 0xB) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    PAD_CLEAR_cfec();
                    g->menu_state |= 0x100000;
                    g->phase = 0xA;
                } else if (g->phase == 0xA) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = 0;
                } else if (g->phase == 0x14) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = 0;
                } else if (g->phase == 0x16) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->phase = 0x14;
                } else if (g->phase == 0x1E) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = 0;
                } else if (g->phase == 0x1F) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x1E;
                } else if (g->phase == 0x20) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x1F;
                } else if (g->phase == 0x21) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x20;
                } else if (g->phase == 0x28) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    g->menu_state |= 0x100000;
                    g->phase = 0;
                } else if (g->phase == 0x29) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x28;
                } else if (g->phase == 0x32) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = 0;
                } else if (g->phase == 0x33) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->unk8++;
                    g->phase = 0x32;
                } else if (g->phase == 0x34) {
                    snd_play(0x9001);
                    g->menu_alpha_a = 0;
                    g->phase = 0x33;
                }
            }
            goto done_cfec;
        case 3:
            PAD_CLEAR_cfec();
            if ((fn_800A6DAC() & 0x100) != 0 && PAD_cfec(1, 0x100) != 0 && TestBit(g->popup[0].flags, 0)) {
                g->popup[0].flags |= 0x8000;
                fn_800A6D98(fn_800A6DAC() & ~0x100);
                ctx->pc++;
            }
            goto done_cfec;
        case 4:
            if ((fn_800A6DAC() & 0x100) != 0 && PAD_cfec(1, 0x100) != 0) {
                if ((u32) g->popup[0].timer > 0x50) {
                    if (!((g->story == 0 && (g->mission == 6 || g->mission == 9 || g->mission == 0x15))
                          || (g->story == 1 && (g->mission == 2 || (u32) (g->mission - 8) <= 1 || g->mission == 0xF || g->mission == 0x14))
                          || (g->story == 2 && g->mission == 9))) {
                        snd_fade(0x8704, 0x12C, 0, 0x8000);
                        snd_fade(0x8705, 0x12C, 0, 0x8000);
                    }
                    g->flags |= 0x1000;
                } else {
                    g->popup[0].timer = 0x50;
                }
            }
            goto done_cfec;
        case 9:
            PAD_CLEAR_cfec();
            goto done_cfec;
        }
    }
done_cfec:
    if (PAD_cfec(1, 0x400) != 0 && g->mode == 2) {
        if (g->phase == 0x20) {
            if (TestBit(g->menu_flags, g->unkC47)) {
                snd_play(0x9003);
                g->menu_flags &= ~(1 << g->unkC47);
            } else if (fn_80008E58(g->unkC47) != 0) {
                snd_play(0x9003);
                g->menu_flags |= 1 << g->unkC47;
            } else {
                snd_play(0x900A);
            }
        }
        if (g->phase == 0x28) {
            if (TestBit(g->menu_flags, g->unkC47)) {
                snd_play(0x9003);
                g->menu_flags &= ~(1 << g->unkC47);
            } else if (fn_80008D10(g->unkC47) != 0) {
                snd_play(0x9003);
                g->menu_flags |= 1 << g->unkC47;
            } else {
                snd_play(0x900A);
            }
        }
        if (g->phase == 0x33) {
            if (TestBit(g->menu_flags, g->menu_mon)) {
                snd_play(0x9003);
                g->menu_flags &= ~(1 << g->menu_mon);
            } else if (fn_80008C50(g->menu_mon) != 0) {
                snd_play(0x9003);
                g->menu_flags |= 1 << g->menu_mon;
            } else {
                snd_play(0x900A);
            }
        }
    }
    if (g->unk8 == 0) {
        hub_get_script();
        if (PAD_cfec(1, 0x1000) != 0) {
            if (TestBit(g->flags, 1)) {
                g->flags &= ~2;
            } else {
                g->flags |= 2;
            }
        }
        if (PAD_cfec(1, 0x10) != 0) {
            if (g->mode == 0) {
                PAD_CLEAR_cfec();
                if (g->phase == 0) {
                    g->stat_flags |= 1;
                    g->stat_flags |= 0x400;
                    g->unk8++;
                    if (TestBit(g->unk5F0, 0)) {
                        g->unk5F0 |= 0x1000;
                        g->unk8++;
                    }
                    g->sel_state |= 1;
                    g->mode = 1;
                    g->sel_state |= 0x4000;
                    g->unk8++;
                    g->sel_state |= 0x1000;
                    g->unk8++;
                }
            } else if (g->mode == 1) {
                if (TestBit(g->unk5F0, 0)) {
                    g->unk8++;
                    g->unk5F0 |= 0x2000;
                    g->stat_flags |= 0x800;
                    g->unk8++;
                } else {
                    g->phase = 0;
                    g->stat_flags |= 0x200;
                    g->unk8++;
                }
                g->sel_state |= 0x8000;
                g->mode = 0;
                g->unk8++;
                g->sel_state |= 0x2000;
                g->unk8++;
            }
        }
    }
    if ((g->mode == 0 && g->phase < 0xA) || (g->mode == 2 && g->phase == 0xB)) {
        g_map_pad.stick_x = game_pad_get_stick(0, 0);
        g_map_pad.stick_y = game_pad_get_stick(0, 1);
        g_map_pad.cstick_x = game_pad_get_stick(0, 2);
        g_map_pad.cstick_y = game_pad_get_stick(0, 3);
        g_map_pad.analog_l = game_pad_get_analog(0, 2);
        g_map_pad.analog_r = game_pad_get_analog(0, 3);
    } else if (g->mode == 0x3E7) {
        g_map_pad.cstick_x = game_pad_get_stick(0, 2);
        g_map_pad.cstick_y = game_pad_get_stick(0, 3);
        g_map_pad.analog_l = game_pad_get_analog(0, 2);
        g_map_pad.analog_r = game_pad_get_analog(0, 3);
    }
}

/* @@BLOCK_8001B0B4@@ fn_8001B0B4..fn_8001C97C and their file-scope helpers go below this line, highest address first. */

#include <game/fog.h>
void* fn_8002B888(void);
double fmod(double x, double y);

/* Map camera input: L/R-style cycle requests step the camera through the units (0..0x18: player units, enemy units, bases) and
 * highlight the unit it is on, the pointer follows the cycled unit while the pointer flag is set, and the C stick turns the camera
 * (yaw, pitch) while the analog triggers zoom it. Finally the camera interest and eye are read back. */
void fn_8001C97C(void)
{
    MapCamera* c = &g_map_camera;
    MapScene* g = &g_map;
    int s;
    int i;
    int idx;
    int u;

    if (TestBit(g_map_camera.flags, 10)) {
        g_map_camera.timer = 0x1E;
        g_map_camera.cycle_index++;
        if (g_map_camera.cycle_index > 0x18) {
            g_map_camera.cycle_index = 0;
            g->pointer.flags = g->pointer.flags & ~0x400;
        }
        if (g_map_camera.cycle_index > 0x10) {
            g_map_camera.distance = 400.0f;
        } else {
            g_map_camera.distance = 300.0f;
        }
        idx = g_map_camera.cycle_index - 1;
        g_map_camera.flags = g_map_camera.flags & ~0x400;
        u = idx % 8;
        for (s = 0; s < 3; s++) {
            for (i = 0; i < 8; i++) {
                if (s == idx / 8 && i == u) {
                    g_map_units[s][i].flags |= 0x400;
                } else {
                    g_map_units[s][i].flags = g_map_units[s][i].flags & ~0x400;
                }
            }
        }
    }
    if (TestBit(g_map_camera.flags, 11)) {
        g_map_camera.timer = 0x1E;
        if (g_map_camera.cycle_index == 0) {
            g_map_camera.cycle_index = 0x18;
        } else {
            g_map_camera.cycle_index = g_map_camera.cycle_index - 1;
        }
        if (g_map_camera.cycle_index == 0) {
            g->pointer.flags = g->pointer.flags & ~0x400;
        }
        if (g_map_camera.cycle_index > 0x10) {
            g_map_camera.distance = 400.0f;
        } else {
            g_map_camera.distance = 300.0f;
        }
        idx = g_map_camera.cycle_index - 1;
        g_map_camera.flags = g_map_camera.flags & ~0x800;
        u = idx % 8;
        for (s = 0; s < 3; s++) {
            for (i = 0; i < 8; i++) {
                if (s == idx / 8 && i == u) {
                    g_map_units[s][i].flags |= 0x400;
                } else {
                    g_map_units[s][i].flags = g_map_units[s][i].flags & ~0x400;
                }
            }
        }
    }
    if (TestBit(g->pointer.flags, 10)) {
        idx = c->cycle_index - 1;
        if (idx / 8 == 2) {
            fn_8002CC8C((Vec*) c->focus, (Vec*) &g_map_units[idx / 8][idx % 8].x, (s32*) &c->timer);
        } else if (TestBit(g_map_units[idx / 8][idx % 8].flags, 0)) {
            fn_8002CC8C((Vec*) c->focus, &g_map_units[(c->cycle_index - 1) / 8][(c->cycle_index - 1) % 8].head, (s32*) &c->timer);
        } else {
            fn_8002CC8C((Vec*) c->focus, (Vec*) &g_map_units[(c->cycle_index - 1) / 8][(c->cycle_index - 1) % 8].x, (s32*) &c->timer);
        }
        if (g->unk4 % 30 < 20) {
            TestBit(g->flags2, 0);
        }
    }
    if (g_map_pad.cstick_x != 0) {
        g_map_camera.yaw = 0.002f * (f32) g_map_pad.cstick_x + g_map_camera.yaw;
    }
    if (g_map_pad.cstick_y != 0) {
        g_map_camera.pitch = 0.0025f * (f32) g_map_pad.cstick_y + g_map_camera.pitch;
        if (g_map_camera.pitch < -1.4f) {
            g_map_camera.pitch = -1.4f;
        }
        if (g_map_camera.pitch > -0.1f) {
            g_map_camera.pitch = -0.1f;
        }
    }
    if (g_map_pad.analog_l != 0 || g_map_pad.analog_r != 0) {
        g_map_camera.distance = 0.1f * (f32) (g_map_pad.analog_r - g_map_pad.analog_l) + g_map_camera.distance;
        if (g_map_camera.distance < 100.0f) {
            g_map_camera.distance = 100.0f;
        }
        if (g_map_camera.distance > 700.0f) {
            g_map_camera.distance = 700.0f;
        }
    }
    TestBit(g->flags2, 0);
    cam_get_interest(0, (Vec*) g_map_camera.offset);
    cam_get_eye(0, (Vec*) g_map_camera.eye);
}

/* Per-frame update of the map camera: moves the focus toward the pointer (at most 25 units a frame), keeps it on the ground,
 * puts the eye at distance `distance` behind it (rotated by pitch and yaw), keeps the eye inside the map and above the ground. */
void fn_8001C74C(void)
{
    MapScene* g = &g_map;
    Mtx m;
    Vec rot;
    Vec dir;
    Vec out;
    Vec eye;
    f32 mag;
    f32 k;

    dir.x = 0.0f;
    dir.y = g_map_camera.distance;
    dir.z = 0.0f;
    rot.x = g_map_camera.pitch;
    rot.y = g_map_camera.yaw;
    rot.z = 0.0f;
    math_mtx_euler(m, &rot);
    PSMTXMultVec(m, &dir, &out);
    if (TestBit(g->pointer.flags, 20)) {
        mag = PSVECMag(&g->pointer.delta);
        if (mag <= 25.0f) {
            g_map_camera.focus[0] = g_map_camera.focus[0] + g->pointer.delta.x;
            g_map_camera.focus[2] = g_map_camera.focus[2] + g->pointer.delta.z;
        } else {
            k = 25.0f / mag;
            g_map_camera.focus[0] = g->pointer.delta.x * k + g_map_camera.focus[0];
            g_map_camera.focus[2] = g->pointer.delta.z * k + g_map_camera.focus[2];
        }
        g->pointer.flags = g->pointer.flags & ~0x100000;
    }
    g_map_camera.offset[0] = g_map_camera.focus[0];
    g_map_camera.offset[2] = g_map_camera.focus[2];
    fn_8001B768((Vec*) g_map_camera.offset);
    cam_set_interest(0, (Vec*) g_map_camera.offset);
    g_map_camera.eye[0] = out.x + g_map_camera.offset[0];
    g_map_camera.eye[1] = out.y + g_map_camera.offset[1];
    g_map_camera.eye[2] = out.z + g_map_camera.offset[2];
    if (g_map_camera.eye[0] > 1440.0f) {
        g_map_camera.eye[0] = 1440.0f;
    }
    if (g_map_camera.eye[0] < -1440.0f) {
        g_map_camera.eye[0] = -1440.0f;
    }
    if (g_map_camera.eye[2] > 1440.0f) {
        g_map_camera.eye[2] = 1440.0f;
    }
    if (g_map_camera.eye[2] < -1440.0f) {
        g_map_camera.eye[2] = -1440.0f;
    }
    eye = *(Vec*) g_map_camera.eye;
    fn_8001B768(&eye);
    if (g_map_camera.eye[1] < 1.0f + eye.y) {
        g_map_camera.eye[1] = 1.0f + eye.y;
    }
    cam_set_eye(0, (Vec*) g_map_camera.eye);
}

void fn_8001C464(void)
{
    MapScene* g = &g_map;
    u8* kb = (u8*) g_map_light_keys; /* x64-safe: MapLightKey/MapLightDesc are pointer-free */
    MapLightKey* kp = g_map_light_keys[0];
    MapLightState* l = g_map_lights;
    MapLightDesc* dd = g_map_light_descs;
    MapLightKey* kk;
    u8 hour = g->hour;
    int off = 0;
    int slot;
    int i;
    int k;

    for (i = 0; i < 3; i++) {
        kk = kp;
        for (k = 0; k < 3; k++) {
            if (hour >= kk->time[0] && hour < kk->time[2]) {
                l->key = k;
                break;
            }
            l->key = 2;
            kk += 3;
        }
        kp++;
        l->time[0] = kb[l->key * 0x60 + off + 9];
        l->time[1] = kb[l->key * 0x60 + off + 0xA];
        l->time[2] = kb[l->key * 0x60 + off + 0xB];
        l->flags = *(s32*) (kb + l->key * 0x60 + off + 0xC);
        l->rgbf[0] = kb[l->key * 0x60 + off + 0x10];
        l->rgbf[1] = kb[l->key * 0x60 + off + 0x11];
        l->rgbf[2] = kb[l->key * 0x60 + off + 0x12];
        l->rgb_step[0] = l->rgb_step[1] = l->rgb_step[2] = l->pos_step[0] = l->pos_step[1] = l->pos_step[2] = 0.0f;
        l->pos[0] = *(f32*) (kb + l->key * 0x60 + off + 0x14);
        l->pos[1] = *(f32*) (kb + l->key * 0x60 + off + 0x18);
        l->pos[2] = *(f32*) (kb + l->key * 0x60 + off + 0x1C);
        off += 0x20;
        l->desc.ref_br = *(f32*) ((u8*) dd + l->key * 0xC);
        l->desc.ref_dist = *(f32*) ((u8*) dd + l->key * 0xC + 4);
        l->desc.dist_func = *(u32*) ((u8*) dd + l->key * 0xC + 8);
        l++;
    }
    fn_800A4A68(0, g_map_lights[0].flags, (GXColor*) g_map_lights[0].rgb);
    fn_800A48BC(1, g_map_lights[1].flags, (GXColor*) g_map_lights[1].rgb, (Vec3*) g_map_lights[1].pos);
    fn_800A46E4(2, g_map_lights[2].flags, (GXColor*) g_map_lights[2].rgb, (Vec3*) g_map_lights[2].pos, (HSD_LightPointDesc*) &g_map_lights[2].desc);
    for (slot = 4; slot < 8; slot++) {
        fn_800A4B94(slot);
    }
}

#define KEYB_b0b4 ((u8*) g_map_light_keys)
/* Same as fn_8001BB30 for the first three lights of the map (ambient, directional, point): the key the light runs through is
 * picked by the clock, its colour, position and the point light parameters step toward the following key during the last
 * hours of a key, and finally the three lights are rebuilt and the other five slots removed. */
void fn_8001BE54(void)
{
    MapScene* g = &g_map;
    int j;
    int off;
    int next;
    int slot;
    MapLightKey* nk;
    MapLightDesc* nd;

    for (j = 0, off = 0; j < 3; j++, off += 0x20) {
        next = g_map_lights[j].key;
        next = (next + 1) & ~(((s32) ~((next - 2) | (2 - next))) >> 31);
        if (g->hour == g_map_lights[j].time[2] && g->minute == 0) {
            g_map_lights[j].key = next;
            next++;
            g_map_lights[j].time[0] = KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 9];
            g_map_lights[j].time[1] = KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0xA];
            g_map_lights[j].time[2] = KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0xB];
        }
        if (g->hour == g_map_lights[j].time[0] && g->minute == 0) {
            g_map_lights[j].rgbf[0] = KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x10];
            g_map_lights[j].rgbf[1] = KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x11];
            g_map_lights[j].rgbf[2] = KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x12];
            g_map_lights[j].rgb_step[0] = g_map_lights[j].rgb_step[1] = g_map_lights[j].rgb_step[2] = g_map_lights[j].pos_step[0] =
                g_map_lights[j].pos_step[1] = g_map_lights[j].pos_step[2] = g_map_lights[j].desc_step[0] = g_map_lights[j].desc_step[1] = 0.0f;
            g_map_lights[j].pos[0] = *(f32*) &KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x14];
            g_map_lights[j].pos[1] = *(f32*) &KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x18];
            g_map_lights[j].pos[2] = *(f32*) &KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x1C];
            g_map_lights[j].desc.ref_br = g_map_light_descs[g_map_lights[j].key].ref_br;
            g_map_lights[j].desc.ref_dist = g_map_light_descs[g_map_lights[j].key].ref_dist;
            g_map_lights[j].desc.dist_func = g_map_light_descs[g_map_lights[j].key].dist_func;
        }
        if (g->hour == g_map_lights[j].time[2] - g_map_lights[j].time[1] && g->minute == 0) {
            nk = (MapLightKey*) ((u8*) g_map_light_keys + next * 0x60 + off);
            nd = &g_map_light_descs[next];
            g_map_lights[j].rgb_step[0] = ((f32) nk->rgb[0] - (f32) KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x10])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].rgb_step[1] = ((f32) nk->rgb[1] - (f32) KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x11])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].rgb_step[2] = ((f32) nk->rgb[2] - (f32) KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x12])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].pos_step[0] = (nk->pos[0] - *(f32*) &KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x14])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].pos_step[1] = (nk->pos[1] - *(f32*) &KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x18])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].pos_step[2] = (nk->pos[2] - *(f32*) &KEYB_b0b4[g_map_lights[j].key * 0x60 + off + 0x1C])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].desc_step[0] = (nd->ref_br - g_map_light_descs[g_map_lights[j].key].ref_br)
                                           / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].desc_step[1] = (nd->ref_dist - g_map_light_descs[g_map_lights[j].key].ref_dist)
                                           / (f32) (g_map_lights[j].time[1] * 0x708);
        }
        g_map_lights[j].rgbf[0] = g_map_lights[j].rgbf[0] + g_map_lights[j].rgb_step[0];
        g_map_lights[j].rgbf[1] = g_map_lights[j].rgbf[1] + g_map_lights[j].rgb_step[1];
        g_map_lights[j].rgbf[2] = g_map_lights[j].rgbf[2] + g_map_lights[j].rgb_step[2];
        g_map_lights[j].rgb[0] = (u8) g_map_lights[j].rgbf[0];
        g_map_lights[j].rgb[1] = (u8) g_map_lights[j].rgbf[1];
        g_map_lights[j].rgb[2] = (u8) g_map_lights[j].rgbf[2];
        g_map_lights[j].pos[0] = g_map_lights[j].pos[0] + g_map_lights[j].pos_step[0];
        g_map_lights[j].pos[1] = g_map_lights[j].pos[1] + g_map_lights[j].pos_step[1];
        g_map_lights[j].pos[2] = g_map_lights[j].pos[2] + g_map_lights[j].pos_step[2];
        g_map_lights[j].desc.ref_br = g_map_lights[j].desc.ref_br + g_map_lights[j].desc_step[0];
        g_map_lights[j].desc.ref_dist = g_map_lights[j].desc.ref_dist + g_map_lights[j].desc_step[1];
    }
    fn_800A4A68(0, g_map_lights[0].flags, (GXColor*) g_map_lights[0].rgb);
    fn_800A48BC(1, g_map_lights[1].flags, (GXColor*) g_map_lights[1].rgb, (Vec3*) g_map_lights[1].pos);
    fn_800A46E4(2, g_map_lights[2].flags, (GXColor*) g_map_lights[2].rgb, (Vec3*) g_map_lights[2].pos, (HSD_LightPointDesc*) &g_map_lights[2].desc);
    for (slot = 4; slot < 8; slot++) {
        fn_800A4B94(slot);
    }
}

/* Advances the fog of the map with the game clock: at the hour a key ends the next one becomes current, at the hour a key
 * starts its colour and fog distance are set from it, and during the last hours of a key they step toward the following key. */
void fn_8001BB30(void)
{
    MapScene* g = &g_map;
    int next = (g_map_fog.key + 1) & ~(((s32) ~((g_map_fog.key - 2) | (2 - g_map_fog.key))) >> 31);

    if (g->hour == g_map_fog.time[2] && g->minute == 0) {
        g_map_fog.key = next;
        g_map_fog.time[0] = g_map_fog_keys[g_map_fog.key].time[0];
        g_map_fog.time[1] = g_map_fog_keys[g_map_fog.key].time[1];
        g_map_fog.time[2] = g_map_fog_keys[g_map_fog.key].time[2];
        next++;
    }
    if (g->hour == g_map_fog.time[0] && g->minute == 0) {
        g_map_fog.rgbf[0] = g_map_fog_keys[g_map_fog.key].rgb[0];
        g_map_fog.rgbf[1] = g_map_fog_keys[g_map_fog.key].rgb[1];
        g_map_fog.rgbf[2] = g_map_fog_keys[g_map_fog.key].rgb[2];
        g_map_fog.rgb_step[0] = g_map_fog.rgb_step[1] = g_map_fog.rgb_step[2] = g_map_fog.end_step = 0.0f;
        g_map_fog.end = g_map_fog_keys[g_map_fog.key].end;
    }
    if (g->hour == g_map_fog.time[2] - g_map_fog.time[1] && g->minute == 0) {
        g_map_fog.rgb_step[0] = ((f32) g_map_fog_keys[next].rgb[0] - (f32) g_map_fog_keys[g_map_fog.key].rgb[0])
                                / (f32) (g_map_fog.time[1] * 0x708);
        g_map_fog.rgb_step[1] = ((f32) g_map_fog_keys[next].rgb[1] - (f32) g_map_fog_keys[g_map_fog.key].rgb[1])
                                / (f32) (g_map_fog.time[1] * 0x708);
        g_map_fog.rgb_step[2] = ((f32) g_map_fog_keys[next].rgb[2] - (f32) g_map_fog_keys[g_map_fog.key].rgb[2])
                                / (f32) (g_map_fog.time[1] * 0x708);
        g_map_fog.end_step = (g_map_fog_keys[next].end - g_map_fog_keys[g_map_fog.key].end) / (f32) (g_map_fog.time[1] * 0x708);
    }
    g_map_fog.rgbf[0] = g_map_fog.rgbf[0] + g_map_fog.rgb_step[0];
    g_map_fog.rgbf[1] = g_map_fog.rgbf[1] + g_map_fog.rgb_step[1];
    g_map_fog.rgbf[2] = g_map_fog.rgbf[2] + g_map_fog.rgb_step[2];
    g_map_fog.rgb[0] = (u8) g_map_fog.rgbf[0];
    g_map_fog.rgb[1] = (u8) g_map_fog.rgbf[1];
    g_map_fog.rgb[2] = (u8) g_map_fog.rgbf[2];
    g_map_fog.end = g_map_fog.end + g_map_fog.end_step;
    fog_set_simple(g_map_fog.type, (GXColor*) g_map_fog.rgb, g_map_fog.start, g_map_fog.end);
}

/* Unpacks the environment of the stage (fog and the first three lights of each of its three stories) into the keys the map blends
 * between as the game clock runs; the time triples are {hour the key starts, hours its blend takes, hour of the next key}. */
void fn_8001B968(void)
{
    u8 times[9] = { 7, 1, 0x11, 0x11, 1, 0x13, 0x13, 2, 7 };
    const StageDef* rec = fn_800A5900(g_map.stage);
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        g_map_fog_keys[i].time[0] = times[i * 3 + 0];
        g_map_fog_keys[i].time[1] = times[i * 3 + 1];
        g_map_fog_keys[i].time[2] = times[i * 3 + 2];
        g_map_fog_keys[i].type = rec->env[i].fog_type;
        g_map_fog_keys[i].start = rec->env[i].fog_start;
        g_map_fog_keys[i].end = rec->env[i].fog_end;
        g_map_fog_keys[i].rgb[0] = rec->env[i].fog_color.r;
        g_map_fog_keys[i].rgb[1] = rec->env[i].fog_color.g;
        g_map_fog_keys[i].rgb[2] = rec->env[i].fog_color.b;
        for (j = 0; j < 3; j++) {
            g_map_light_keys[i][j].time[0] = times[i * 3 + 0];
            g_map_light_keys[i][j].time[1] = times[i * 3 + 1];
            g_map_light_keys[i][j].time[2] = times[i * 3 + 2];
            g_map_light_keys[i][j].flags = 0;
            if (rec->env[i].light[j].flags & 1) {
                g_map_light_keys[i][j].flags |= 4;
            }
            if (rec->env[i].light[j].flags & 2) {
                g_map_light_keys[i][j].flags |= 8;
            }
            if (rec->env[i].light[j].flags & 4) {
                g_map_light_keys[i][j].flags |= 0x10;
            }
            g_map_light_keys[i][j].rgb[0] = rec->env[i].light[j].color.r;
            g_map_light_keys[i][j].rgb[1] = rec->env[i].light[j].color.g;
            g_map_light_keys[i][j].rgb[2] = rec->env[i].light[j].color.b;
            g_map_light_keys[i][j].pos[0] = rec->env[i].light[j].pos.x;
            g_map_light_keys[i][j].pos[1] = rec->env[i].light[j].pos.y;
            g_map_light_keys[i][j].pos[2] = rec->env[i].light[j].pos.z;
            if (j == 2) {
                g_map_light_descs[i].ref_br = ((const HSD_LightPointDesc*) rec->env[i].light[j].desc)->ref_br;
                g_map_light_descs[i].ref_dist = ((const HSD_LightPointDesc*) rec->env[i].light[j].desc)->ref_dist;
                g_map_light_descs[i].dist_func = ((const HSD_LightPointDesc*) rec->env[i].light[j].desc)->dist_func;
            }
        }
    }
}

/* Maps a terrain id to the sound/effect kind of the spark emitters: 0 -> 13, 1 -> 7, 2 -> 6, 3 -> 11, 4 -> 8, 5 -> 9, 6 -> 12, 8 -> 10, else 14. */
int fn_8001B8FC(u8 terrain)
{
    switch (terrain) {
    case 0:
        return 0xD;
    case 1:
        return 7;
    case 2:
        return 6;
    case 3:
        return 0xB;
    case 4:
        return 8;
    case 5:
        return 9;
    case 6:
        return 0xC;
    case 8:
        return 0xA;
    default:
        return 0xE;
    }
}

/* Terrain at a map position: returns the terrain id of the 32 unit cell the point is in and stores the ground height in pos->y,
 * interpolated over the triangle of the cell the point is in. The height grid has 91 x 91 floats (row stride 0x16C) and the id grid
 * 90 x 90 bytes at +0x8164 of the terrain block (fn_8002B888). Terrain 0x11 (water) is reported as 3 with the height 0.1. */
u8 fn_8001B768(Vec* pos)
{
    u8* t = fn_8002B888();
    int gz = (int) ((1440.0f + pos->z) / 32.0f);
    int gx = (int) ((1440.0f + pos->x) / 32.0f);
    u8 id;
    f32 fx;
    f32 fz;
    f32 h0;
    f32 h1;
    f32 h2;
    f32 wa;
    f32 wb;
    f32 d1;
    f32 d2;
    f32 (*g)[91];

    if (gz < 0) {
        gz = 0;
    }
    if (gx < 0) {
        gx = 0;
    }
    if (gz > 0x59) {
        gz = 0x59;
    }
    if (gx > 0x59) {
        gx = 0x59;
    }
    id = (t + 0x8164 + gz * 90)[gx];
    fx = (f32) fmod(1440.0f + pos->x, 32.0);
    fz = (f32) fmod(1440.0f + pos->z, 32.0);
    g = (f32(*)[91]) t;
    if (fz >= fx) {
        wa = (32.0f - fz) / 32.0f;
        wb = fx / 32.0f;
        h0 = g[gz + 1][gx];
        h1 = g[gz][gx];
        h2 = g[gz + 1][gx + 1];
    } else {
        wa = fz / 32.0f;
        wb = (32.0f - fx) / 32.0f;
        h0 = g[gz][gx + 1];
        h1 = g[gz + 1][gx + 1];
        h2 = g[gz][gx];
    }
    d1 = wa * (h1 - h0);
    d2 = wb * (h2 - h0);
    pos->y = h0 + (d1 + d2);
    if (id == 0x11) {
        id = 3;
        pos->y = 0.1f;
    }
    return id;
}

/* Clears the six rows (icon, glyph count, message) of the hidden menu panel. Near miss: the target loads the panel index first and
 * folds the low half of its address into the lwz. */
void fn_8001B6FC(void)
{
    HudPanel* p = &lbl_80190CF4[1 - lbl_80190DA4];
    int i;

    for (i = 0; i < 6; i++) {
        p->icon[i] = 0;
        p->len[i] = 0;
        p->msg[i] = 0;
    }
}

/* Builds row `row` of the hidden panel; once both panels agree on that row, marks it as slid in on both. */
void fn_8001B638(int row, int icon, u16 msg)
{
    fn_8002BBE4(&lbl_80190CF4[1 - lbl_80190DA4], row, icon, msg);
    if (lbl_80190CF4[0].len[row] == lbl_80190CF4[1].len[row] && lbl_80190CF4[0].icon[row] == lbl_80190CF4[1].icon[row]
        && lbl_80190CF4[0].msg[row] == lbl_80190CF4[1].msg[row]) {
        lbl_80190CF4[0].flags |= 1 << (row + 20);
        lbl_80190CF4[1].flags |= 1 << (row + 20);
    }
}

/* Draws the two menu panels of the unit info window: steps the alpha of the visible one up and of the hidden one down (clearing the
 * slide flags of a panel once its fade is done), then draws the rows of the hidden panel (fading out) and of the visible one. */
void fn_8001B0B4(void)
{
    int i;
    u8 alpha;
    GXColor color;

    if (fn_8002CC58(&lbl_80190CF4[lbl_80190DA4].alpha, 0x80, 0x10) == 0) {
        lbl_80190CF4[lbl_80190DA4].flags &= ~0x100000;
        lbl_80190CF4[lbl_80190DA4].flags &= ~0x200000;
        lbl_80190CF4[lbl_80190DA4].flags &= ~0x400000;
        lbl_80190CF4[lbl_80190DA4].flags &= ~0x800000;
        lbl_80190CF4[lbl_80190DA4].flags &= ~0x1000000;
        lbl_80190CF4[lbl_80190DA4].flags &= ~0x2000000;
    }
    if (fn_8002CBC8(&lbl_80190CF4[1 - lbl_80190DA4].alpha, 0, 0x10) == 0) {
        lbl_80190CF4[1 - lbl_80190DA4].flags &= ~0x100000;
        lbl_80190CF4[1 - lbl_80190DA4].flags &= ~0x200000;
        lbl_80190CF4[1 - lbl_80190DA4].flags &= ~0x400000;
        lbl_80190CF4[1 - lbl_80190DA4].flags &= ~0x800000;
        lbl_80190CF4[1 - lbl_80190DA4].flags &= ~0x1000000;
        lbl_80190CF4[1 - lbl_80190DA4].flags &= ~0x2000000;
        lbl_80190CF4[1 - lbl_80190DA4].flags &= ~1;
    }
    if (TestBit(lbl_80190CF4[1 - lbl_80190DA4].flags, 0)) {
        for (i = 0; i < 6; i++) {
            if (lbl_80190CF4[1 - lbl_80190DA4].len[i] != 0 && !TestBit(lbl_80190CF4[1 - lbl_80190DA4].flags, i + 0x14)) {
                fn_800ACB0C(0, (f32) lbl_80190CF4[1 - lbl_80190DA4].x, (f32) (lbl_80190CF4[1 - lbl_80190DA4].y + i * 0x20),
                            (f32) (lbl_80190CF4[1 - lbl_80190DA4].len[i] * 0xC + 0x38), 32.0f, lbl_80190CF4[1 - lbl_80190DA4].alpha);
                fn_8002C8CC(lbl_80190CF4[1 - lbl_80190DA4].x + 0x28, lbl_80190CF4[1 - lbl_80190DA4].y + i * 0x20 + 4, 6, 0x18,
                            (GXColor*) lbl_80190CF4[1 - lbl_80190DA4].rgb, lbl_80190CF4[1 - lbl_80190DA4].msg[i]);
                fn_800ABB84(lbl_80190CF4[1 - lbl_80190DA4].icon[i], (f32) (lbl_80190CF4[1 - lbl_80190DA4].x + 0x10),
                            (f32) (lbl_80190CF4[1 - lbl_80190DA4].y + i * 0x20 + 0x10), 32.0f, 32.0f,
                            lbl_80190CF4[1 - lbl_80190DA4].alpha);
            }
        }
    }
    if (TestBit(lbl_80190CF4[lbl_80190DA4].flags, 0)) {
        for (i = 0; i < 6; i++) {
            if (lbl_80190CF4[lbl_80190DA4].len[i] != 0) {
                if (TestBit(lbl_80190CF4[lbl_80190DA4].flags, i + 0x14)) {
                    alpha = 0x80;
                } else {
                    alpha = lbl_80190CF4[lbl_80190DA4].alpha;
                }
                fn_800ACB0C(0, (f32) lbl_80190CF4[lbl_80190DA4].x, (f32) (lbl_80190CF4[lbl_80190DA4].y + i * 0x20),
                            (f32) (lbl_80190CF4[lbl_80190DA4].len[i] * 0xC + 0x38), 32.0f, alpha);
                color = *(GXColor*) lbl_80190CF4[lbl_80190DA4].rgb;
                color.a = alpha;
                fn_8002C8CC(lbl_80190CF4[lbl_80190DA4].x + 0x28, lbl_80190CF4[lbl_80190DA4].y + i * 0x20 + 4, 6, 0x18, &color,
                            lbl_80190CF4[lbl_80190DA4].msg[i]);
                fn_800ABB84(lbl_80190CF4[lbl_80190DA4].icon[i], (f32) (lbl_80190CF4[lbl_80190DA4].x + 0x10),
                            (f32) (lbl_80190CF4[lbl_80190DA4].y + i * 0x20 + 0x10), 32.0f, 32.0f, alpha);
            }
        }
    }
}

/* Starts the map scene's mission: sets up the script context (start command, mission clock from the script header, facility prices),
 * builds the bases and units, shows their models and initialises the unit rings. */
void fn_8001AE84(void)
{
    HubScript* ctx = hub_get_script();
    MissionScript* script = fn_8002B848();
    int s;
    int i;
    int k;

    ctx->entry_b = fn_8002B7C8(script->start_cmd);
    ctx->mode = 3;
    ctx->sp = 0;
    ctx->pc = ctx->entry_b - 3;
    ctx->cmd = (HubCmd*) fn_8002B818(ctx->pc);
    fn_800A6D98(fn_800A6DAC() | 1);
    for (k = 0; k < 16; k++) {
        ctx->flag[k] = 0;
    }
    g_map.day = script->header.start_day;
    g_map.hour = script->header.start_hour;
    g_map.minute = script->header.start_minute;
    g_map.second = 0;
    g_map.end_day = script->header.end_day;
    g_map.end_hour = script->header.end_hour;
    g_map.end_minute = script->header.end_minute;
    g_map.unk36[0] = script->header.value10[0] * 10;
    g_map.unk36[1] = script->header.value10[1] * 10;
    g_map.unk36[2] = script->header.value10[2] * 10;
    g_map.unk36[3] = script->header.value10[3] * 10;
    g_map.unk36[4] = script->header.value10[4] * 10;
    g_map.unk36[5] = script->header.value10[5] * 10;
    g_map.unk36[6] = script->header.value10[6] * 10;
    fn_8001AAF0();
    fn_8001A27C();
    for (s = 0; s < 3; s++) {
        for (i = 0; i < 8; i++) {
            if (s == 2) {
                fn_80096FB8(i + 0x1E, 1);
                model_set_pos(i + 0x1E, (Vec*) &g_map_units[2][i].x);
                model_set_rot(i + 0x1E, (Vec*) &g_map_units[2][i].unk38);
            } else if (TestBit(g_map_units[s][i].flags, 0)) {
                fn_80096FB8(s * 8 + i, 1);
                model_set_pos(s * 8 + i, (Vec*) &g_map_units[s][i].x);
                g_map_units[s][i].heading = atan2(g_map_units[s][i].vel_x, g_map_units[s][i].vel_z);
                model_set_rot(s * 8 + i, (Vec*) &g_map_units[s][i].unk38);
            } else {
                fn_80096FB8(s * 8 + i, 0);
            }
        }
    }
    fn_800164C0();
}

/* Builds the eight base records of the mission from the static stage geometry and the node records of the script: position, owner, kind,
 * facilities, price, whether the event fires, the three skills on sale. Also finds the two headquarters. */
void fn_8001AAF0(void)
{
    MissionScript* script = fn_8002B848();
    MapScene* g = &g_map;
    MapStageNode* row;
    ScriptNode* sn;
    const SkillDef* sk;
    int i;
    int k;

    g_map.player_node_mask = 0;
    for (i = 0; i < 8; i++) {
        row = &lbl_80181540[g->stage][i];
        sn = &script->node[i];
        g_map_nodes.node[i].z = 2.0f * row->z;
        g_map_nodes.node[i].x = 2.0f * row->x;
        g_map_nodes.node[i].y = row->y;
        g_map_nodes.node[i].radius = row->radius;
        g_map_nodes.node[i].unkC = row->heading;
        g_map_nodes.node[i].type = row->type;
        g_map_nodes.node[i].owner = sn->owner;
        if (g_map_nodes.node[i].owner == 0) {
            g->player_node_mask |= 1 << i;
        }
        g_map_nodes.node[i].unk11 = sn->unk1;
        g_map_nodes.node[i].kind = sn->kind;
        g_map_nodes.node[i].facility_a = sn->facility_a;
        g_map_nodes.node[i].facility_b = sn->facility_b;
        if (g_map_nodes.node[i].facility_a == 0xFF) {
            g_map_nodes.node[i].facility_a = 0;
        }
        if (g_map_nodes.node[i].facility_b == 0xFF) {
            g_map_nodes.node[i].facility_b = 0;
        }
        if (g_map_nodes.node[i].facility_a == 1 || g_map_nodes.node[i].facility_a == 2) {
            g_map_nodes.node[i].timer[0] = 0;
        }
        if (g_map_nodes.node[i].facility_b == 1 || g_map_nodes.node[i].facility_b == 2) {
            g_map_nodes.node[i].timer[1] = 0;
        }
        g_map_nodes.node[i].garrison[0] = 0xFF;
        g_map_nodes.node[i].garrison[1] = 0xFF;
        g_map_nodes.node[i].garrison[2] = 0xFF;
        g_map_nodes.node[i].garrison[3] = 0xFF;
        g_map_nodes.node[i].garrison[4] = 0xFF;
        g_map_nodes.node[i].garrison[5] = 0xFF;
        g_map_nodes.node[i].garrison[6] = 0xFF;
        g_map_nodes.node[i].garrison[7] = 0xFF;
        g_map_nodes.node[i].garrison_count = 0;
        g_map_nodes.node[i].value = sn->value10 * 10;
        g_map_nodes.node[i].unk24 = sn->unk6;
        g_map_nodes.node[i].chance = sn->chance;
        if (g_map_nodes.node[i].facility_a == 6 || g_map_nodes.node[i].facility_b == 6
            || HSD_Rand() % 101 <= g_map_nodes.node[i].chance) {
            g_map_nodes.node[i].event = 1;
        } else {
            g_map_nodes.node[i].event = 0;
        }
        for (k = 0; k < 3; k++) {
            g_map_nodes.node[i].shop[k].skill = sn->shop[k];
            g_map_nodes.node[i].shop[k].state = 0xFF;
            sk = fn_800A5660(g_map_nodes.node[i].shop[k].skill);
            if (sk != NULL) {
                g_map_nodes.node[i].shop[k].price = sk->price;
            } else {
                g_map_nodes.node[i].shop[k].price = 0;
            }
        }
    }
    g->hq_player = 0xFF;
    g->hq_enemy = 0xFF;
    for (i = 0; i < 8; i++) {
        if (g_map_nodes.node[i].kind == 1) {
            if (g_map_nodes.node[i].owner == 0) {
                g->hq_player = i;
            } else if (g_map_nodes.node[i].owner == 1) {
                g->hq_enemy = i;
            }
        }
    }
}

/* Builds the units and bases of the map from the mission script: clears all 24 map objects, sets up the eight bases from the node records,
 * then creates a unit for every live army slot of both sides, either garrisoned in a base or standing on the map at its start position
 * with the heading toward the map centre. Counts the units of each side into player_units and enemy_units. */
void fn_8001A27C(void)
{
    MissionScript* script = fn_8002B848();
    f32 speed[5] = { 0.75f, 0.6f, 0.5f, 0.4f, 0.25f };
    int first_empty[2];
    int skipped[2];
    MapUnit* row;
    ArmySlot* a;
    Formation* fm;
    ScriptPlacement* pl;
    f32 dx;
    f32 dz;
    f32 len;
    int cnt;
    int found;
    int m;
    int k;
    int j;
    u8 s;
    s8 i;
    int n;
    u8 slot;
    u8 sb;

    n = 0;
    do {
        fn_80096FB8(n, 0);
        n++;
    } while (n < 0x14);
    for (k = 0; k < 3; k++) {
        if (k != 2) {
            for (j = 0; j < 8; j++) {
                g_map_units[k][j].flags = 0;
                g_map_units[k][j].flags2 = 0;
                g_map_units[k][j].unk8 = 0;
                g_map_units[k][j].base = 0xFF;
                g_map_units[k][j].timer = 0;
                g_map_units[k][j].data = NULL;
            }
        } else {
            for (j = 0; j < 8; j++) {
                g_map_units[k][j].flags = 0;
                g_map_units[k][j].flags2 = 0;
                g_map_units[k][j].unk8 = 0;
                g_map_units[k][j].base = 0xFF;
                g_map_units[k][j].timer = 0;
            }
        }
    }
    g_map.node_count = 8;
    found = 0;
    for (i = 0; i < 8; i++) {
        g_map_units[2][i].data = &g_map_nodes.node[i];
        g_map_units[2][i].flags = 0;
        g_map_units[2][i].flags2 = 0;
        g_map_units[2][i].hilite = 0;
        g_map_units[2][i].z = ((MapNode*) g_map_units[2][i].data)->z;
        g_map_units[2][i].x = ((MapNode*) g_map_units[2][i].data)->x;
        g_map_units[2][i].y = ((MapNode*) g_map_units[2][i].data)->y;
        g_map_units[2][i].radius = 10.0f * (f32) ((MapNode*) g_map_units[2][i].data)->radius;
        g_map_units[2][i].heading = 3.1415927f * (f32) g_map_nodes.node[i].unkC / 180.0f;
        if (((MapNode*) g_map_units[2][i].data)->type == 0xFF) {
            if (found == 0) {
                g_map.node_count = i;
                found++;
            }
        } else {
            g_map_units[2][i].flags |= 1;
            fn_80096FB8(i + 0x1E, 1);
            model_set_pos(i + 0x1E, (Vec*) &g_map_units[2][i].x);
            model_set_rot(i + 0x1E, (Vec*) &g_map_units[2][i].unk38);
        }
    }
    cnt = 0;
    first_empty[1] = 8;
    s = 0;
    first_empty[0] = 8;
    skipped[1] = 0;
    skipped[0] = 0;
    row = &g_map_units[0][0];
    sb = 0;
    do {
        for (i = 0; i < 8; i++) {
            slot = sb + i;
            a = fn_800A67E8(s, i);
            row[i].data = a;
            if (a == NULL) {
                if (cnt == s) {
                    cnt++;
                    first_empty[s] = i;
                }
            } else {
                fm = fn_800A6A88(a->id >> 4, a->id & 0xF);
                if (fm == NULL) {
                    if (cnt == s) {
                        cnt++;
                        first_empty[s] = i;
                    }
                } else {
                    row[i].id = fm->marshal;
                    row[i].flags = 0;
                    row[i].flags2 = 0;
                    row[i].hilite = 0;
                    row[i].base = 0xFF;
                    row[i].radius = 0.0f;
                    row[i].z = 0.0f;
                    row[i].x = 0.0f;
                    row[i].target_z = 0.0f;
                    row[i].target_x = 0.0f;
                    row[i].move_kind = 0;
                    row[i].speed_class = 0;
                    row[i].vel_y = 0.0f;
                    row[i].vel_x = 0.0f;
                    row[i].vel_z = 0.0f;
                    row[i].heading = 0.0f;
                    if ((a->id & 0xF) >= 10) {
                        if (cnt == s) {
                            cnt++;
                            first_empty[s] = i;
                        }
                    } else if (fm->marshal >= 0x39) {
                        if (cnt == s) {
                            cnt++;
                            first_empty[s] = i;
                        }
                    } else {
                        m = 0;
                        if (MON_IS_ROSTER(a->monster[0].id)) {
                            m = 0;
                        } else if (MON_IS_ROSTER(a->monster[1].id)) {
                            m = 1;
                        } else if (MON_IS_ROSTER(a->monster[2].id)) {
                            m = 2;
                        }
                        if (s == 0) {
                            fn_800168E0(0, i, 1);
                        }
                        pl = &script->placement[sb + i];
                        row[i].radius = 10.0f * (f32) (a->monster[m].def->size_class >> 4);
                        if (pl->mode == 0) {
                            row[i].target_z = 2.0f + g_map_units[2][pl->base].z;
                            row[i].target_x = g_map_units[2][pl->base].x;
                            row[i].base = pl->base;
                            row[i].move_kind = a->monster[m].stats.move_kind;
                            row[i].speed_class = a->monster[m].stats.speed;
                            node_of(&g_map_units[2][pl->base])->garrison[node_of(&g_map_units[2][pl->base])->garrison_count] = i;
                            node_of(&g_map_units[2][pl->base])->garrison_count++;
                            model_set_default_set(slot, 4);
                            row[i].flags &= ~1;
                            fn_80096FB8(slot, 0);
                            row[i].z = g_map_units[2][pl->base].z;
                            row[i].x = g_map_units[2][pl->base].x;
                            row[i].y = g_map_units[2][pl->base].y;
                            model_set_pos(slot, (Vec*) &row[i].x);
                        } else {
                            if (pl->mode == 1) {
                                row[i].flags |= 1;
                            } else {
                                skipped[s]++;
                            }
                            row[i].z = pl->z;
                            row[i].x = pl->x;
                            row[i].target_z = 0.0f;
                            row[i].target_x = 0.0f;
                            row[i].move_kind = a->monster[m].stats.move_kind;
                            row[i].speed_class = a->monster[m].stats.speed;
                            dz = row[i].target_z - row[i].z;
                            dx = row[i].target_x - row[i].x;
                            len = sqrtf(dx * dx + dz * dz);
                            row[i].vel_y = 0.0f;
                            row[i].vel_x = dx / len * speed[row[i].speed_class];
                            row[i].vel_z = dz / len * speed[row[i].speed_class];
                            row[i].target_z = row[i].z;
                            row[i].target_x = row[i].x;
                            row[i].heading = atan2(row[i].vel_x, row[i].vel_z);
                            model_set_pos(slot, (Vec*) &row[i].x);
                            model_set_rot(slot, (Vec*) &row[i].unk38);
                            fn_80096FB8(slot, 1);
                            if (s == 0) {
                                row[i].flags &= ~2;
                                model_set_default_set(slot, 0);
                                row[i].unk1A = fn_8001B768((Vec*) &row[i].x);
                            } else {
                                row[i].flags |= 2;
                                model_set_default_set(slot, 4);
                            }
                        }
                    }
                }
            }
        }
        if (cnt == s) {
            cnt++;
        }
        s++;
        sb += 8;
        row += 8;
    } while (s < 2);
    g_map.player_units = first_empty[0] - skipped[0];
    g_map.enemy_units = first_empty[1] - skipped[1];
}

/* Per-frame upkeep of the units: a defeated unit counts down and then reappears in its headquarters with half HP; a unit resting in a base
 * heals every few game seconds (more with the right facility or marshal); the move-wait timer counts down. */
void fn_80019CE0(void)
{
    MapScene* g = &g_map;
    ArmySlot* a;
    u8 n;
    int s;
    int i;
    int k;
    int slot;

    for (s = 0; s < 2; s++) {
        if (s == 0) {
            n = g->player_units;
        } else {
            n = g->enemy_units;
        }
        for (i = 0; i < n; i++) {
            slot = s * 8 + i;
            if (TestBit(g_map_units[s][i].flags, 4)) {
                if (g_map_units[s][i].unk8 != 0) {
                    g_map_units[s][i].unk8--;
                } else if (s == 0 && g->hq_player != 0xFF) {
                    if (node_of(&g_map_units[2][g->hq_player])->owner == 0) {
                        g_map_units[s][i].base = g->hq_player;
                        BASE_NODE(&g_map_units[s][i])->garrison[BASE_NODE(&g_map_units[s][i])->garrison_count] = i;
                        BASE_NODE(&g_map_units[s][i])->garrison_count++;
                        g_map_units[s][i].z = g_map_units[2][g_map_units[s][i].base].z;
                        g_map_units[s][i].x = g_map_units[2][g_map_units[s][i].base].x;
                        g_map_units[s][i].y = g_map_units[2][g_map_units[s][i].base].y;
                        g_map_units[s][i].target_z = g_map_units[2][g_map_units[s][i].base].z;
                        g_map_units[s][i].target_x = g_map_units[2][g_map_units[s][i].base].x;
                        g_map_units[s][i].target_y = g_map_units[2][g_map_units[s][i].base].y;
                        model_set_default_set(slot, 4);
                        g_map_units[s][i].flags &= ~1;
                        fn_80096FB8(slot, 0);
                        a = (ArmySlot*) g_map_units[s][i].data;
                        if (MON_IS_ROSTER(a->monster[0].id)) {
                            a->monster[0].stats.hp = (u32) a->monster[0].stats.hp_max >> 1;
                        }
                        a = (ArmySlot*) g_map_units[s][i].data;
                        if (MON_IS_ROSTER(a->monster[1].id)) {
                            a->monster[1].stats.hp = (u32) a->monster[1].stats.hp_max >> 1;
                        }
                        a = (ArmySlot*) g_map_units[s][i].data;
                        if (MON_IS_ROSTER(a->monster[2].id)) {
                            a->monster[2].stats.hp = (u32) a->monster[2].stats.hp_max >> 1;
                        }
                        g_map_units[s][i].flags &= ~0x10;
                    }
                } else if (s == 1 && g->hq_enemy != 0xFF && node_of(&g_map_units[2][g->hq_enemy])->owner == 1) {
                    g_map_units[s][i].base = g->hq_enemy;
                    BASE_NODE(&g_map_units[s][i])->garrison[BASE_NODE(&g_map_units[s][i])->garrison_count] = i;
                    BASE_NODE(&g_map_units[s][i])->garrison_count++;
                    g_map_units[s][i].z = g_map_units[2][g_map_units[s][i].base].z;
                    g_map_units[s][i].x = g_map_units[2][g_map_units[s][i].base].x;
                    g_map_units[s][i].y = g_map_units[2][g_map_units[s][i].base].y;
                    g_map_units[s][i].target_z = g_map_units[2][g_map_units[s][i].base].z;
                    g_map_units[s][i].target_x = g_map_units[2][g_map_units[s][i].base].x;
                    g_map_units[s][i].target_y = g_map_units[2][g_map_units[s][i].base].y;
                    model_set_default_set(slot, 4);
                    g_map_units[s][i].flags &= ~1;
                    fn_80096FB8(slot, 0);
                    a = (ArmySlot*) g_map_units[s][i].data;
                    if (MON_IS_ROSTER(a->monster[0].id)) {
                        a->monster[0].stats.hp = (u32) a->monster[0].stats.hp_max >> 1;
                    }
                    a = (ArmySlot*) g_map_units[s][i].data;
                    if (MON_IS_ROSTER(a->monster[1].id)) {
                        a->monster[1].stats.hp = (u32) a->monster[1].stats.hp_max >> 1;
                    }
                    a = (ArmySlot*) g_map_units[s][i].data;
                    if (MON_IS_ROSTER(a->monster[2].id)) {
                        a->monster[2].stats.hp = (u32) a->monster[2].stats.hp_max >> 1;
                    }
                    g_map_units[s][i].flags &= ~0x10;
                }
            } else {
                if (!TestBit(g_map_units[s][i].flags, 0) && !TestBit(g_map_units[s][i].flags, 4)
                    && ((BASE_NODE(&g_map_units[s][i])->unk11 != 5 && g->second == 0)
                        || (s == 0 && BASE_NODE(&g_map_units[s][i])->unk11 == 0 && g->second == 0x10)
                        || (s == 0 && BASE_NODE(&g_map_units[s][i])->unk11 == 5 && g->minute % 2 == 0 && g->second == 0)
                        || (s == 1 && BASE_NODE(&g_map_units[s][i])->unk11 == 5 && g->second == 0x10)
                        || (s == 1 && BASE_NODE(&g_map_units[s][i])->unk11 == 0 && g->minute % 2 == 0 && g->second == 0))) {
                    for (k = 0; k < 3; k++) {
                        a = (ArmySlot*) g_map_units[s][i].data;
                        if (MON_IS_ROSTER(a->monster[k].id) && a->monster[k].stats.hp != 0) {
                            a->monster[k].stats.hp++;
                            if (BASE_NODE(&g_map_units[s][i])->facility_a == 4) {
                                a->monster[k].stats.hp += 2;
                            }
                            if (BASE_NODE(&g_map_units[s][i])->facility_b == 4) {
                                a->monster[k].stats.hp += 2;
                            }
                            if (((ArmySlot*) g_map_units[s][i].data)->marshal_def->ability == 3) {
                                a->monster[k].stats.hp += 1;
                            }
                            if (a->monster[k].stats.hp > a->monster[k].stats.hp_max) {
                                a->monster[k].stats.hp = a->monster[k].stats.hp_max;
                            }
                        }
                    }
                }
                if (g_map_units[s][i].timer != 0) {
                    g_map_units[s][i].timer--;
                }
            }
        }
    }
}

/* Sends player unit `unit` to the pointer destination. */
void fn_80019C14(u8 unit)
{
    MapUnit* u = &g_map_units[0][unit];

    u->flags |= 2;
    *(Vec*) &u->target_x = g_map.pointer.dest;
    u->unk28 = 1.0f;
    fn_80096B14(unit, 4);
    model_set_default_set(unit, 4);
    u->flags |= 4;
    if (!TestBit(u->flags, 0)) {
        u->unk14 = 0xFF;
        u->unk15 = 0xFF;
        u->flags |= 0x20;
    }
}

/* Sends the units queued in the selection panel (sel_queue) to the position of the selected unit or base, then clears the queue marks. */
void fn_80019AAC(void)
{
    MapScene* g = &g_map;
    MapUnit* q;
    int i;

    for (i = g->sel_count - 1; i > -1; i--) {
        q = &g_map_units[0][g->sel_queue[i]];
        q->flags |= 2;
        *(Vec*) &q->target_x = *(Vec*) &g_map_units[g->sel_side][g->sel_unit].x;
        q->unk28 = g_map_units[g->sel_side][g->sel_unit].radius;
        fn_80096B14(g->sel_queue[i], 4);
        model_set_default_set(g->sel_queue[i], 4);
        q->flags |= 4;
        if (!TestBit(q->flags, 0)) {
            q->unk14 = g->sel_side;
            q->unk15 = g->sel_unit;
            q->flags |= 0x20;
        }
    }
    g->sel_count = 0;
    for (i = 0; i < 8; i++) {
        g_map_units[0][i].flags &= ~0x200;
    }
    g->sel_side = 0;
    g->sel_unit = 0;
}

/* Sends unit `unit` of group `side` out of the base it is in: finds the spot in front of the base (toward the target, or toward the
 * unit's own target when none is given) that is free of other units, puts the unit there and removes it from the garrison list.
 * Returns 1 when it left, 0 when there is no room (or when the map is in a state where it must not move). */
int fn_80019638(u8 side, u8 unit, u8 tkind, u8 tidx)
{
    MapUnit* u = &g_map_units[side][unit];
    MapUnit* b;
    MapUnit* t;
    int found = 0;
    int pos = 0;
    Vec spawn;
    u8 slot;
    int i;
    int j;

    if (side == 0 && g_map.mode == 2
        && (g_map.phase == 0xA || g_map.phase == 0xB || (g_map.phase >= 0x1E && g_map.phase <= 0x27)
            || (g_map.phase >= 0x32 && g_map.phase <= 0x3B))) {
        return 0;
    }
    spawn = *(Vec*) &u->x;
    if (tkind == 0xFF || tidx == 0xFF) {
        b = &g_map_units[2][u->base];
        fn_8002CF28((Vec*) &u->target_x, (Vec*) &b->x, &spawn, 1.0f + (b->radius + u->radius));
    } else {
        b = &g_map_units[2][u->base];
        fn_8002CF28((Vec*) &g_map_units[tkind][tidx].x, (Vec*) &b->x, &spawn, 1.0f + (b->radius + u->radius));
    }
    if (fn_8001B768(&spawn) == 0x63) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            if (TestBit(g_map_units[i][j].flags, 0)
                && fn_8002D0E4(&spawn, (Vec*) &g_map_units[i][j].x) < 20.0f + (2.0f * u->radius + g_map_units[i][j].radius)) {
                return 0;
            }
        }
    }
    if (u->data != NULL) {
        u->flags |= 1;
        slot = unit + side * 8;
        u->flags |= 2;
        fn_80096B14(slot, 4);
        model_set_default_set(slot, 4);
        if (tkind == 0xFF || tidx == 0xFF) {
            b = &g_map_units[2][u->base];
            fn_8002CF28((Vec*) &u->target_x, (Vec*) &b->x, (Vec*) &u->x, 1.0f + (b->radius + u->radius));
            u->flags |= 4;
            u->unk11 = 0xFF;
            u->unk12 = 0xFF;
            u->unk28 = 1.0f;
        } else {
            b = &g_map_units[2][u->base];
            t = &g_map_units[tkind][tidx];
            fn_8002CF28((Vec*) &t->x, (Vec*) &b->x, (Vec*) &u->x, 1.0f + (b->radius + u->radius));
            u->flags |= 4;
            u->target_x = t->x;
            u->target_z = t->z;
            u->unk11 = tkind;
            u->unk12 = tidx;
            if (u->unk11 == 2) {
                u->unk28 = t->radius;
            } else {
                u->unk28 = 0.0f;
            }
        }
        u->unk1A = fn_8001B768((Vec*) &u->x);
        u->y = u->y + u->unk20;
        model_set_pos(slot, (Vec*) &u->x);
        fn_80096FB8(slot, 1);
        for (j = 0; j < BASE_NODE(u)->garrison_count; j++) {
            if (BASE_NODE(u)->garrison[j] == unit) {
                pos = j;
                found = 1;
            }
            if (found == 1 && j >= pos && j < 7) {
                BASE_NODE(u)->garrison[j] = BASE_NODE(u)->garrison[j + 1];
            }
            if (j == 7) {
                BASE_NODE(u)->garrison[j] = 0xFF;
            }
        }
        BASE_NODE(u)->garrison_count--;
        u->base = 0xFF;
        u->flags &= ~0x20;
        return 1;
    }
    return 0;
}

/* The AI of the enemy units: a unit that is on the map and moving picks its next target by its behaviour type (0 walks to a fixed base,
 * 1 attacks the nearest player base or unit, 2 mixes both); a unit that sits in a base decides whether to leave it. */
void fn_80018F50(void)
{
    MapUnit* u;
    MapUnit* bases = &g_map_units[2][0];
    f32 best;
    f32 d;
    int idx;
    int k;
    int i;

    for (i = 0; i < g_map.enemy_units; i++) {
        u = &g_map_units[1][i];
        if (!TestBit(g_map_units[1][i].flags, 4)) {
            if (TestBit(g_map_units[1][i].flags, 0)) {
                if (TestBit(g_map_units[1][i].flags, 1)) {
                    switch (u->ai_kind) {
                    case 0:
                        if (u->ai_state == 0) {
                            set_target(u, &bases[u->ai_target], 2, u->ai_target);
                        } else {
                            g_map_units[1][i].flags &= ~2;
                        }
                        break;
                    case 1:
                        best = 10000.0f;
                        idx = 0;
                        if (u->ai_state == 0) {
                            for (k = 0; k < g_map.node_count; k++) {
                                if (node_of(&g_map_units[2][k])->owner == 0) {
                                    d = fn_8002D0E4((Vec*) &u->x, (Vec*) &g_map_units[2][k].x);
                                    if (best > d) {
                                        best = d;
                                        idx = k;
                                    }
                                }
                            }
                            if (idx < g_map.node_count) {
                                set_target(u, &bases[(u8) idx], 2, idx);
                            }
                        } else {
                            for (k = 0; k < g_map.player_units; k++) {
                                if (TestBit(g_map_units[0][k].flags, 0)) {
                                    d = fn_8002D0E4((Vec*) &u->x, (Vec*) &g_map_units[0][k].x);
                                    if (best > d) {
                                        best = d;
                                        idx = k;
                                    }
                                }
                            }
                            if (idx < g_map.player_units) {
                                set_target(u, &g_map_units[0][(u8) idx], 0, idx);
                            }
                        }
                        break;
                    case 2:
                        best = 10000.0f;
                        idx = 0;
                        if (u->ai_state == 0) {
                            if (node_of(&g_map_units[2][u->ai_target])->owner != 2) {
                                set_target(u, &bases[u->ai_target], 2, u->ai_target);
                            } else {
                                for (k = 0; k < g_map.node_count; k++) {
                                    if (node_of(&g_map_units[2][k])->owner == 0) {
                                        d = fn_8002D0E4((Vec*) &u->x, (Vec*) &g_map_units[2][k].x);
                                        if (best > d) {
                                            best = d;
                                            idx = k;
                                        }
                                    }
                                }
                                if (idx < g_map.node_count) {
                                    u->ai_target = idx;
                                    set_target(u, &bases[(u8) idx], 2, idx);
                                }
                            }
                        } else if (!TestBit(g_map_units[0][u->ai_target].flags, 4)) {
                            set_target(u, &g_map_units[0][u->ai_target], 0, u->ai_target);
                        }
                        break;
                    }
                }
            } else {
                switch (u->ai_kind) {
                case 0:
                    if (u->ai_state == 0 && u->ai_target != u->base) {
                        fn_80019638(1, i, 2, u->ai_target);
                    }
                    break;
                case 1:
                    best = 10000.0f;
                    idx = 0;
                    if (u->ai_state == 0) {
                        if (node_of(&g_map_units[2][u->base])->garrison_count > 1 && node_of(&g_map_units[2][u->ai_target])->owner != 2) {
                            for (k = 0; k < g_map.node_count; k++) {
                                if (node_of(&g_map_units[2][k])->owner == 0) {
                                    d = fn_8002D0E4((Vec*) &u->x, (Vec*) &g_map_units[2][k].x);
                                    if (best > d) {
                                        best = d;
                                        idx = k;
                                    }
                                }
                            }
                            if (idx < g_map.node_count) {
                                u->ai_target = idx;
                                fn_80019638(1, i, 2, idx);
                            }
                        }
                    } else if (TestBit(g_map_units[1][i].flags, 0)) {
                        fn_80019638(1, i, 0, u->ai_target);
                    }
                    break;
                case 2:
                    best = 10000.0f;
                    k = 0;
                    if (u->ai_state == 0) {
                        if (u->ai_target != u->base) {
                            if (node_of(&g_map_units[2][u->ai_target])->owner != 2) {
                                fn_80019638(1, i, 2, u->ai_target);
                            }
                        } else {
                            for (idx = 0; idx < g_map.node_count; idx++) {
                                if (node_of(&g_map_units[2][idx])->owner == 0) {
                                    d = fn_8002D0E4((Vec*) &u->x, (Vec*) &g_map_units[2][idx].x);
                                    if (best > d) {
                                        best = d;
                                        k = idx;
                                    }
                                }
                            }
                            if (k < g_map.node_count) {
                                u->ai_target = k;
                                fn_80019638(1, i, 2, k);
                            }
                        }
                    } else if (TestBit(g_map_units[0][u->ai_target].flags, 0)) {
                        fn_80019638(1, i, 0, u->ai_target);
                    }
                    break;
                }
            }
        }
    }
}

/* Per-frame movement of every unit on the map: steers toward the target at the speed of its class, avoids the other units and the map
 * border (trying a sidestep either way), enters or attacks bases, and starts engagements. */
void fn_80018318(void)
{
    MapScene* g = &g_map;
    HubScript* ctx = hub_get_script();
    f32 speed[5] = { 0.75f, 0.6f, 0.5f, 0.4f, 0.25f };
    u32 col[3] = { 0x10801020, 0x80101020, 0x80601020 };
    f32 dx;
    f32 dz;
    f32 len;
    int s;
    int i;
    int k;

    if (TestBit(g->flags, 0x1F)) {
        for (s = 0; s < 2; s++) {
            for (i = 0; i < 8; i++) {
                if (TestBit(g_map_units[s][i].flags, 0)) {
                    if (TestBit(g_map_units[s][i].flags, 1)) {
                        model_set_default_set(s * 8 + i, 4);
                    } else {
                        model_set_default_set(s * 8 + i, 0);
                    }
                } else {
                    model_set_default_set(s * 8 + i, 4);
                }
            }
        }
        g->flags &= 0x7FFFFFFF;
    }
    for (s = 0; s < 3; s++) {
        for (i = 0; i < 8; i++) {
            if (s == 2) {
                if (TestBit(g_map_units[s][i].flags, 0)) {
                    if (fn_8002CD8C((Vec*) &g_map_units[s][i].x, g_map_units[s][i].radius) != 0) {
                        fn_80096FB8(i + 0x1E, 1);
                    } else {
                        fn_80096FB8(i + 0x1E, 0);
                    }
                }
                continue;
            }
            if (!TestBit(g_map_units[s][i].flags, 0)) {
                continue;
            }
            if (TestBit(g_map_units[s][i].flags, 2)) {
                dz = g_map_units[s][i].target_z - g_map_units[s][i].z;
                dx = g_map_units[s][i].target_x - g_map_units[s][i].x;
                len = sqrtf(dx * dx + dz * dz);
                if (len != 0.0f) {
                    g_map_units[s][i].vel_y = 0.0f;
                    g_map_units[s][i].vel_x = dx / len * speed[g_map_units[s][i].speed_class];
                    g_map_units[s][i].vel_z = dz / len * speed[g_map_units[s][i].speed_class];
                    g_map_units[s][i].heading = atan2(g_map_units[s][i].vel_x, g_map_units[s][i].vel_z);
                }
                model_set_rot(s * 8 + i, (Vec*) &g_map_units[s][i].unk38);
                g_map_units[s][i].flags &= ~4;
            }
            if (TestBit(g_map_units[s][i].flags, 1) && g_map_units[s][i].timer == 0) {
                if (g->mode != 9 && g->mode != 4 && g->mode != 3 && (s32) ctx->pc == ctx->entry_b) {
                    if (!move_blocked(&g_map_units[s][i], s * 8 + i, s, i)) {
                        g_map_units[s][i].z += g_map_units[s][i].vel_z;
                        g_map_units[s][i].x += g_map_units[s][i].vel_x;
                        if (move_blocked(&g_map_units[s][i], s * 8 + i, s, i)) {
                            g_map_units[s][i].z -= g_map_units[s][i].vel_z;
                            g_map_units[s][i].x -= g_map_units[s][i].vel_x;
                            if (s % 2 == 0) {
                                g_map_units[s][i].z -= g_map_units[s][i].vel_x;
                                g_map_units[s][i].x += g_map_units[s][i].vel_z;
                                if (move_blocked(&g_map_units[s][i], s * 8 + i, s, i)) {
                                    g_map_units[s][i].z += g_map_units[s][i].vel_x;
                                    g_map_units[s][i].x -= g_map_units[s][i].vel_z;
                                } else {
                                    g_map_units[s][i].flags |= 4;
                                }
                            } else {
                                g_map_units[s][i].z += g_map_units[s][i].vel_x;
                                g_map_units[s][i].x -= g_map_units[s][i].vel_z;
                                if (move_blocked(&g_map_units[s][i], s * 8 + i, s, i)) {
                                    g_map_units[s][i].z -= g_map_units[s][i].vel_x;
                                    g_map_units[s][i].x += g_map_units[s][i].vel_z;
                                } else {
                                    g_map_units[s][i].flags |= 4;
                                }
                            }
                        } else {
                            g_map_units[s][i].flags |= 4;
                        }
                    } else {
                        g_map_units[s][i].z += g_map_units[s][i].vel_z;
                        g_map_units[s][i].x += g_map_units[s][i].vel_x;
                        g_map_units[s][i].flags |= 4;
                    }
                    if ((g_map_units[s][i].unk11 == 2 || g_map_units[s][i].unk11 == 0xFF) && fn_8002CFE0((Vec*) &g_map_units[s][i].x, (Vec*) &g_map_units[s][i].target_x, g_map_units[s][i].radius, g_map_units[s][i].unk28) != 0) {
                        g_map_units[s][i].flags &= ~2;
                        fn_80096B14(s * 8 + i, 0);
                        model_set_default_set(s * 8 + i, 0);
                    }
                    for (k = 0; k < g->node_count; k++) {
                        if (fn_8002CFE0((Vec*) &g_map_units[s][i].x, (Vec*) &g_map_units[2][k].x, g_map_units[s][i].radius, g_map_units[2][k].radius) != 0) {
                            g_map_units[s][i].flags &= ~2;
                            g_map_units[s][i].flags |= 8;
                            g_map_units[s][i].base = k;
                            fn_80096B14(s * 8 + i, 0);
                            model_set_default_set(s * 8 + i, 0);
                            break;
                        }
                    }
                    bounds_fail(&g_map_units[s][i], s * 8 + i);
                }
                g_map_units[s][i].unk1A = fn_8001B768((Vec*) &g_map_units[s][i].x);
                g_map_units[s][i].y += g_map_units[s][i].unk20;
                if (g_map_units[s][i].unk1A == 0x63) {
                    g_map_units[s][i].z -= g_map_units[s][i].vel_z;
                    g_map_units[s][i].unk1A = fn_8001B768((Vec*) &g_map_units[s][i].x);
                    if (g_map_units[s][i].unk1A == 0x63) {
                        g_map_units[s][i].z += g_map_units[s][i].vel_z;
                        g_map_units[s][i].x -= g_map_units[s][i].vel_x;
                        g_map_units[s][i].unk1A = fn_8001B768((Vec*) &g_map_units[s][i].x);
                        if (g_map_units[s][i].unk1A == 0x63) {
                            g_map_units[s][i].z -= g_map_units[s][i].vel_z;
                            g_map_units[s][i].flags &= ~2;
                            fn_80096B14(s * 8 + i, 0);
                            model_set_default_set(s * 8 + i, 0);
                        }
                    }
                    g_map_units[s][i].flags |= 4;
                }
                model_set_pos(s * 8 + i, (Vec*) &g_map_units[s][i].x);
                goto check_attack;
            }
            if (g->mode != 3 && g->mode != 4 && g->mode != 9 && (s32) ctx->pc == ctx->entry_b && TestBit(g_map_units[s][i].flags, 3)
                && fn_80017B94(s, i) != 0) {
                g_map_units[s][i].flags &= ~8;
            } else {
            check_attack:
                if (g->mode != 3 && g->mode != 4 && g->mode != 9 && (s32) ctx->pc == ctx->entry_b && s == 0 && fn_80018070(i) != 0) {
                }
            }
        }
    }
}

/* Checks whether player unit `unit` touches a live enemy unit: if so the engagement is staged (selection, windows and camera set up). */
int fn_80018070(int unit)
{
    MapScene* g = &g_map;
    int i;

    for (i = 0; i < g->enemy_units; i++) {
        if ((g_map_units[0][unit].timer == 0 || g_map_units[1][i].timer == 0) && !TestBit(g_map_units[1][i].flags, 4)
            && TestBit(g_map_units[1][i].flags, 0)
            && fn_8002CFE0((Vec*) &g_map_units[0][unit].x, (Vec*) &g_map_units[1][i].x, g_map_units[0][unit].radius,
                           g_map_units[1][i].radius)
                   != 0) {
            g->unk8 = 0;
            g->mode = MAPMODE_ENGAGE;
            g->phase = 0;
            g->sel_player = unit;
            g->sel_enemy = i;
            g->sel_node = 0xFF;
            lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
            g_map_camera.timer = 0xF;
            fn_80014950();
            fn_8001068C();
            g->sel_state &= ~1;
            fn_80013C84();
            g->stat_flags &= ~1;
            g_map.info_state = 0;
            g_map.info_timer = 0;
            g_map.info_flags = 0;
            g_map.info_kind = 2;
            g_map.tip_mon = 1;
            g_map.tip_skill = 0;
            g_map.info_mon = 1;
            g_map.info_alpha = 0;
            g_map.info_x = 0x10;
            g_map.info_y = 0x10;
            g_map.info_w = 0x118;
            g_map.info_h = 0x1C0;
            g_map.tip_x = 0x130;
            g_map.tip_y = 0x58;
            g_map.tip_w = 0x140;
            g_map.tip_h = 0x9C;
            g_map.tip_alpha = 0;
            fn_80029CB4(&g_map.info_cursor, 0x76, 0x15E, 0x4C, 0x4C);
            g_map.info_cursor.trail.blend = 1;
            g->info_state &= ~1;
            fn_8000E210();
            g->menu_state &= ~1;
            if (TestBit(g_map_units[0][unit].flags, 1)) {
                if (TestBit(g_map_units[1][i].flags, 1)) {
                    fn_8002D088((Vec*) &g_map_units[0][unit].x, (Vec*) &g_map_units[1][i].x, (Vec*) g->unk48);
                    g->unk74 = fn_8001B768((Vec*) g->unk48);
                } else {
                    g->unk48[0] = g_map_units[1][i].x;
                    g->unk48[2] = g_map_units[1][i].z;
                    g->unk74 = fn_8001B768((Vec*) g->unk48);
                }
            } else {
                g->unk48[0] = g_map_units[0][unit].x;
                g->unk48[2] = g_map_units[0][unit].z;
                g->unk74 = fn_8001B768((Vec*) g->unk48);
            }
            return 1;
        }
    }
    return 0;
}

/* A unit of group `side` has reached the base it was heading to. Own base: it moves into the garrison. Enemy base with a garrison: the
 * engagement is staged (selection, info window and camera set up, the unit's mode chosen by the terrain). Empty enemy base: it is captured. */
int fn_80017B94(int side, int unit)
{
    MapScene* g = &g_map;
    u32 col[3] = { 0x10801020, 0x80101020, 0x80601020 };
    MapNode* node;
    int fac = 0;
    int slot;
    int v;

    if (g_map_units[side][unit].timer == 0 && g_map_units[side][unit].dust_alpha == 0) {
        node = BASE_NODE(&g_map_units[side][unit]);
        if (node->owner == side) {
            slot = unit + side * 8;
            node->garrison[node->garrison_count] = unit;
            BASE_NODE(&g_map_units[side][unit])->garrison_count++;
            g_map_units[side][unit].z = g_map_units[2][g_map_units[side][unit].base].z;
            g_map_units[side][unit].x = g_map_units[2][g_map_units[side][unit].base].x;
            g_map_units[side][unit].y = g_map_units[2][g_map_units[side][unit].base].y;
            g_map_units[side][unit].target_z = g_map_units[2][g_map_units[side][unit].base].z;
            g_map_units[side][unit].target_x = g_map_units[2][g_map_units[side][unit].base].x;
            g_map_units[side][unit].target_y = g_map_units[2][g_map_units[side][unit].base].y;
            model_set_default_set(slot, 4);
            g_map_units[side][unit].flags &= ~1;
            fn_80096FB8(slot, 0);
        } else if (node->garrison_count != 0) {
            g->unk8 = 0;
            g->mode = MAPMODE_ENGAGE;
            g->phase = 0;
            if (side == 0) {
                g->sel_player = unit;
                {
                    MapNode* n = BASE_NODE(&g_map_units[side][unit]);
                    g->sel_enemy = n->garrison[n->garrison_count - 1];
                }
            } else {
                {
                    MapNode* n = BASE_NODE(&g_map_units[side][unit]);
                    g->sel_player = n->garrison[n->garrison_count - 1];
                }
                g->sel_enemy = unit;
            }
            g->sel_node = g_map_units[side][unit].base;
            node = BASE_NODE(&g_map_units[side][unit]);
            if (node->facility_a == 3 || node->facility_b == 3) {
                fac = 1;
            }
            fn_800A70B8(node->type | (((1 - side) << 4) | (fac << 5)));
            g->pointer.flags &= ~0x400;
            lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
            g_map_camera.cycle_index = 0;
            g_map_camera.timer = 0xF;
            fn_80014950();
            fn_8001068C();
            g->sel_state &= ~1;
            fn_80013C84();
            g->stat_flags &= ~1;
            g_map.info_state = 0;
            g_map.info_timer = 0;
            g_map.info_flags = 0;
            g_map.info_kind = 2;
            g_map.tip_mon = 1;
            g_map.tip_skill = 0;
            g_map.info_mon = 1;
            g_map.info_alpha = 0;
            g_map.info_x = 0x10;
            g_map.info_y = 0x10;
            g_map.info_w = 0x118;
            g_map.info_h = 0x1C0;
            g_map.tip_x = 0x130;
            g_map.tip_y = 0x58;
            g_map.tip_w = 0x140;
            g_map.tip_h = 0x9C;
            g_map.tip_alpha = 0;
            fn_80029CB4(&g_map.info_cursor, 0x76, 0x15E, 0x4C, 0x4C);
            g_map.info_cursor.trail.blend = 1;
            g->info_state &= ~1;
            fn_8000E210();
            g->menu_state &= ~1;
            g->unk48[0] = g_map_units[2][g_map_units[side][unit].base].x;
            g->unk48[2] = g_map_units[2][g_map_units[side][unit].base].z;
            fn_8001B768((Vec*) g->unk48);
            switch (BASE_NODE(&g_map_units[side][unit])->type) {
            case 0:
                v = 0xD;
                break;
            case 1:
                v = 7;
                break;
            case 2:
                v = 6;
                break;
            case 3:
                v = 0xB;
                break;
            case 4:
                v = 8;
                break;
            case 5:
                v = 9;
                break;
            case 6:
                v = 0xC;
                break;
            case 8:
                v = 0xA;
                break;
            default:
                v = 0xE;
                break;
            }
            g->unk74 = v;
        } else {
            node->owner = side;
            slot = unit + side * 8;
            g_map_units[2][g_map_units[side][unit].base].ring_color = col[side];
            {
                MapNode* n = BASE_NODE(&g_map_units[side][unit]);
                n->garrison[n->garrison_count] = unit;
            }
            BASE_NODE(&g_map_units[side][unit])->garrison_count++;
            g_map_units[side][unit].z = g_map_units[2][g_map_units[side][unit].base].z;
            g_map_units[side][unit].x = g_map_units[2][g_map_units[side][unit].base].x;
            g_map_units[side][unit].y = g_map_units[2][g_map_units[side][unit].base].y;
            g_map_units[side][unit].target_z = g_map_units[2][g_map_units[side][unit].base].z;
            g_map_units[side][unit].target_x = g_map_units[2][g_map_units[side][unit].base].x;
            g_map_units[side][unit].target_y = g_map_units[2][g_map_units[side][unit].base].y;
            model_set_default_set(slot, 4);
            g_map_units[side][unit].flags &= ~1;
            fn_80096FB8(slot, 0);
            fn_800178B8(side, g_map_units[side][unit].base);
        }
        return 1;
    }
    return 0;
}

/* A unit that reached its base moves into it: it is added to the garrison list, put on the base position and hidden. */
int fn_80017A6C(int side, int unit)
{
    int slot = unit + side * 8;

    {
        MapNode* n = BASE_NODE(&g_map_units[side][unit]);
        n->garrison[n->garrison_count] = unit;
    }
    BASE_NODE(&g_map_units[side][unit])->garrison_count++;
    g_map_units[side][unit].z = g_map_units[2][g_map_units[side][unit].base].z;
    g_map_units[side][unit].x = g_map_units[2][g_map_units[side][unit].base].x;
    g_map_units[side][unit].y = g_map_units[2][g_map_units[side][unit].base].y;
    g_map_units[side][unit].target_z = g_map_units[2][g_map_units[side][unit].base].z;
    g_map_units[side][unit].target_x = g_map_units[2][g_map_units[side][unit].base].x;
    g_map_units[side][unit].target_y = g_map_units[2][g_map_units[side][unit].base].y;
    model_set_default_set(slot, 4);
    g_map_units[side][unit].flags &= ~1;
    fn_80096FB8(slot, 0);
    return 1;
}

/* An event at base `base` (kind 1: it can't be taken, otherwise the base is captured and its gold and skill prize are paid out,
 * or the prize was already taken): opens message window 1. Returns 1 when the prize was paid out. */
int fn_800178B8(int kind, int base)
{
    MapScene* g = &g_map;

    if (kind == 1) {
        snd_play(0x9008);
        g->popup[1].flags |= 1;
        g->flags |= 1;
        lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
        g->popup[1].flags |= 0x4000;
        g->popup[1].mode = 3;
        g->popup[1].id[2] = base;
        return 0;
    }
    if (!TestBit(g->player_node_mask, base)) {
        snd_play(0x9007);
        g->popup[1].flags |= 1;
        g->flags |= 1;
        lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
        g->popup[1].flags |= 0x4000;
        g->popup[1].mode = 1;
        g->popup[1].value = g_map_nodes.node[base].value;
        g->gold += g_map_nodes.node[base].value;
        g->popup[1].id[0] = g_map_nodes.node[base].unk24;
        if (g_map_nodes.node[base].unk24 < 0x3D) {
            fn_800A6EBC(g_map_nodes.node[base].unk24);
        }
        g->popup[1].id[2] = base;
        g->player_node_mask |= 1 << base;
        return 1;
    }
    snd_play(0x9007);
    g->popup[1].flags |= 1;
    g->flags |= 1;
    lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
    g->popup[1].flags |= 0x4000;
    g->popup[1].mode = 2;
    g->popup[1].id[2] = base;
    return 0;
}

/* Draws a marker (and text) over a unit or base on the screen. mode 0 is the plain flag, 1 blinks. */
void fn_80017780(int mode, u8 side, u8 unit, const char* text)
{
    MapUnit* u;
    Vec screen;
    u32 frame;
    int icon;

    frame = sys_frame_count_get();
    u = &g_map_units[side][unit];
    fn_8002D188(&u->head, &screen);
    if (TestBit(u->flags, 0)) {
        if (mode == 0) {
            icon = 0x3C;
        } else if (mode == 1) {
            if (frame % 10 < 5) {
                icon = 0x2A;
            } else {
                icon = 0x32;
            }
        }
        fn_800ABB84(icon, (320.0f + screen.x) - 12.0f, (240.0f - screen.y) - 12.0f, 24.0f, 24.0f, 0x80);
        fn_800AC410(0, 0x80, text, 320.0f + screen.x, 240.0f - screen.y, 18.0f, 18.0f, 4.0f);
    }
}

/* Finds the units and bases under the pointer (the ones within its radius), fades their highlight in and out, tints the unit models
 * and records which one is pointed at; alpha limits and steps come from the caller. */
void fn_800174AC(u8 hi, u8 lo, u8 out_step, u8 step)
{
    MapScene* g = &g_map;
    GXColor c = { 0, 0, 0, 0 };
    f32 f;
    f32 r;
    f32 gr;
    f32 b;
    int s;
    int i;

    g->prev_side = g->hover_side;
    g->prev_unit = g->hover_unit;
    g->prev_count = g->hover_count;
    g->hover_side = 0;
    g->hover_unit = 0;
    g->hover_count = 0;
    for (s = 0; s < 3; s++) {
        for (i = 0; i < 8; i++) {
            if (TestBit(g_map_units[s][i].flags, 0)) {
                f = (f32) g_map_units[s][i].hilite * 0.0078125f;
                if (s == 0) {
                    r = 32.0f * f;
                    gr = 128.0f * f;
                    b = 16.0f * f;
                } else if (s == 1) {
                    gr = 16.0f * f;
                    r = 128.0f * f;
                    b = gr;
                } else {
                    r = 128.0f * f;
                    gr = 96.0f * f;
                    b = 16.0f * f;
                }
                c.r = (int) r;
                c.g = (int) gr;
                c.b = (int) b;
                if (s == 2) {
                    model_set_color_b(i + 0x1E, 1, &c);
                } else {
                    model_set_color_b(s * 8 + i, 1, &c);
                }
                if (fn_8002CFE0((Vec*) &g->pointer.pos, (Vec*) &g_map_units[s][i].x, g->pointer.margin, g_map_units[s][i].radius) != 0) {
                    if (!TestBit(g_map_units[s][i].flags, 11)) {
                        g_map_units[s][i].flags |= 0x800;
                    } else if (!TestBit(g_map_units[s][i].flags, 12)) {
                        if (fn_8002CBC8(&g_map_units[s][i].hilite, lo, step) == 0) {
                            g_map_units[s][i].flags |= 0x1000;
                        }
                    } else if (fn_8002CC58(&g_map_units[s][i].hilite, hi, step) == 0) {
                        g_map_units[s][i].flags &= ~0x1000;
                    }
                } else {
                    g_map_units[s][i].flags &= ~0x800;
                    g_map_units[s][i].flags &= ~0x1000;
                    fn_8002CBC8(&g_map_units[s][i].hilite, 0, out_step);
                }
                if (TestBit(g_map_units[s][i].flags, 11)) {
                    g->hover_side = s;
                    g->hover_unit = i;
                    g->hover_count++;
                }
            }
        }
    }
    if (g->prev_side != g->hover_side || g->prev_count != g->hover_count) {
        lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
    }
}

/* Draws the range circle of a base under the pointer: a ring of 32 points of radius 250 (500 with facility 5) around the base, pushed onto
 * the ground and clamped to the map, drawn in a random colour, then the unclamped points are restored. */
void fn_800170C0(void)
{
    MapScene* g = &g_map;
    Vec saved[32];
    Vec p;
    MapNode* n;
    int i;
    int ang;

    if (g->hover_count == 1 && g->hover_side == 2
        && ((n = (MapNode*) g_map_units[2][g->hover_unit].data, n->facility_a == 1) || n->facility_a == 2 || n->facility_b == 1
            || n->facility_b == 2)) {
        if (n->facility_a == 5 || n->facility_b == 5) {
            g->range_radius = 500.0f;
        } else {
            g->range_radius = 250.0f;
        }
        g->range_ring.color.r = HSD_Rand() % 128;
        g->range_ring.color.g = HSD_Rand() % 128;
        g->range_ring.color.b = HSD_Rand() % 128;
        g->range_center = *(Vec*) &g_map_units[2][g->hover_unit].x;
        g->range_center.y = 0.0f;
        for (i = 0; i < 0x20; i++) {
            saved[i] = g->range_ring.pt[i];
            ang = (int) (32768.0f * (0.2026834f * (f32) i) / 3.1415927f);
            g->range_ring.pt[i].x = g->range_radius * fn_800A99F4(ang);
            g->range_ring.pt[i].z = g->range_radius * fn_800A99F4(ang + 0x4000);
            g->range_ring.pt[i].y = 0.0f;
            p.z = g->range_ring.pt[i].z + g->range_center.z;
            p.x = g->range_ring.pt[i].x + g->range_center.x;
            if (p.z < -1440.0f) {
                p.z = -1440.0f;
            } else if (p.z > 1440.0f) {
                p.z = 1440.0f;
            }
            g->range_ring.pt[i].z = p.z - g->range_center.z;
            if (p.x < -1440.0f) {
                p.x = -1440.0f;
            } else if (p.x > 1440.0f) {
                p.x = 1440.0f;
            }
            g->range_ring.pt[i].x = p.x - g->range_center.x;
            if (fn_8001B768(&p) == 2 && p.y < 0.0f) {
                p.y = 0.0f;
            }
            g->range_ring.pt[i].y = p.y + g->range_height;
        }
        fn_8002B59C(&g->range_ring, g->range_view);
        for (i = 0; i < 0x20; i++) {
            g->range_ring.pt[i] = saved[i];
        }
    }
}

/* Per-frame check for battles: a facility of a base (an arrow tower or a ground trap) that has a hostile unit in range starts an engagement;
 * and the staged sequence once one has started (camera moves to the target, the damage tick, the camera moves back). */
void fn_80016B04(void)
{
    MapScene* g = &g_map;
    MapUnit* p;
    f32 range;
    int b;
    int k;
    int i;
    int owner;
    int other;
    MapNode* nn;
    int n;

    if (!TestBit(g->flags, 0)) {
        for (b = 0; b < g->node_count; b++) {
            for (k = 0; k < 2; k++) {
                if (node_of(&g_map_units[2][b])->facility[k] == 1 || node_of(&g_map_units[2][b])->facility[k] == 2) {
                    if (node_of(&g_map_units[2][b])->timer[k] != 0) {
                        node_of(&g_map_units[2][b])->timer[k]--;
                    } else {
                        owner = node_of(&g_map_units[2][b])->owner;
                        if (owner == 0) {
                            n = g->enemy_units;
                        } else if (owner == 1) {
                            n = g->player_units;
                        }
                        other = 1 - owner;
                        p = &g_map_units[other][0];
                        for (i = 0; i < n; p++, i++) {
                            if (((node_of(&g_map_units[2][b])->facility[k] == 1 && p->move_kind == 0)
                                 || (node_of(&g_map_units[2][b])->facility[k] == 2 && p->move_kind == 1))
                                && TestBit(p->flags, 0) && !TestBit(p->flags, 4)) {
                                if (node_of(&g_map_units[2][b])->facility[1 - k] == 5) {
                                    range = 500.0f;
                                } else {
                                    range = 250.0f;
                                }
                                if (fn_8002D0E4((Vec*) &g_map_units[2][b].x, (Vec*) &p->x) <= range + p->radius) {
                                    g_map_camera.timer = 0x14;
                                    *(Vec*) g->engage_pos = *(Vec*) g_map_camera.focus;
                                    g->engage_state = 0;
                                    g->engage_unit = b;
                                    g->engage_slot = k;
                                    nn = node_of(&g_map_units[2][b]);
                                    g->unkAA = nn->facility[k] - 1;
                                    g->engage_side = other;
                                    g->engage_target = i;
                                    g->flags |= 1;
                                    if (owner == 1) {
                                        g->unk90 |= 0x800;
                                    }
                                    goto done;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
done:
    if (!TestBit(g->popup[1].flags, 0) && TestBit(g->flags, 0)) {
        for (b = 0; b < 8; b++) {
            if (TestBit(g_map_units[2][b].flags, 0)) {
                if (fn_8002CD8C((Vec*) &g_map_units[2][b].x, g_map_units[2][b].radius) != 0) {
                    fn_80096FB8(b + 0x1E, 1);
                } else {
                    fn_80096FB8(b + 0x1E, 0);
                }
            }
        }
        switch (g->engage_state) {
        case 0:
            if (g_map_camera.timer != 0) {
                fn_8002CC8C((Vec*) g_map_camera.focus, (Vec*) &g_map_units[g->engage_side][g->engage_target].x, (s32*) &g_map_camera.timer);
                fn_8001C74C();
                return;
            }
            node_of(&g_map_units[2][g->engage_unit])->timer[g->engage_slot] = 0xE10;
            fn_800D34AC(g->unkAA);
            g->flags |= 0x2000;
            g->engage_state++;
            return;
        case 1: {
            Vec small = { 2.0f, 2.0f, 2.0f };
            Vec big = { 5.0f, 5.0f, 5.0f };
            if (fn_800D02FC() == 0) {
                fn_800D3480();
                g->flags |= 0x40000000;
                for (b = 0; b < 8; b++) {
                    if (TestBit(g_map_units[2][b].flags, 0)) {
                        model_set_pos(b + 0x1E, (Vec*) &g_map_units[2][b].x);
                        model_set_rot(b + 0x1E, (Vec*) &g_map_units[2][b].unk38);
                        model_set_scale(b + 0x1E, &small);
                    }
                }
                model_set_scale(0x27, &big);
                g->unk94 = 0x1E;
                g->engage_state++;
                return;
            }
            break;
        }
        case 2: {
            ArmySlot* a = fn_800A67E8(g->engage_side, g->engage_target);
            if (g->unk94 != 0) {
                g->unk94--;
                return;
            }
            if (a != NULL) {
                for (k = 0; k < 3; k++) {
                    if (a->monster[k].id != MONSTER_NONE) {
                        int dmg = (int) (0.7 * (f64) a->monster[k].stats.hp_max);
                        if (a->monster[k].stats.hp > (u16) dmg) {
                            a->monster[k].stats.hp = a->monster[k].stats.hp - dmg;
                        } else {
                            a->monster[k].stats.hp = 0;
                        }
                    }
                }
                if (a->monster[0].stats.hp == 0 && a->monster[1].stats.hp == 0 && a->monster[2].stats.hp == 0) {
                    g_map_units[g->engage_side][g->engage_target].flags &= ~1;
                    g_map_units[g->engage_side][g->engage_target].flags &= ~2;
                    g_map_units[g->engage_side][g->engage_target].flags |= 0x10;
                    g_map_units[g->engage_side][g->engage_target].unk8 = 0x2328;
                    fn_80096FB8(g->engage_target + g->engage_side * 8, 0);
                }
            }
            g_map_camera.timer = 0x14;
            g->engage_state++;
            return;
        }
        case 3:
            if (g_map_camera.timer != 0) {
                fn_8002CC8C((Vec*) g_map_camera.focus, (Vec*) g->engage_pos, (s32*) &g_map_camera.timer);
                fn_8001C74C();
                return;
            }
            g->engage_state++;
            g->flags &= ~0x2000;
            g->flags &= ~1;
            break;
        }
    }
}

/* Total rating of the player's living monsters on the map divided by ten (the rating shown for the army). */
u16 fn_80016A48(void)
{
    u32 total = 0;
    int i;
    int j;
    ArmySlot* a;

    for (i = 0; i < g_map.player_units; i++) {
        a = fn_800A67E8(0, i);
        if (a != NULL) {
            for (j = 0; j < 3; j++) {
                if (a->monster[j].id < MONSTER_NONE) {
                    total += a->monster[j].stats.rating;
                }
            }
        }
    }
    return total / 10;
}

/* Moves the three affinity values of the marshal of a unit and of each of its living monsters toward each other by amount. */
int fn_800168E0(int side, int unit, int amount)
{
    ArmySlot* s;
    int i;
    int k;
    int a;
    int b;

    if (side > 1) {
        return 0;
    }
    s = (ArmySlot*) g_map_units[side][unit].data;
    if (s != NULL) {
        for (i = 0; i < 3; i++) {
            if (s->monster[i].id < MONSTER_NONE && s->monster[i].stats.hp != 0) {
                for (k = 0; k < 3; k++) {
                    if (k == 0) {
                        a = s->marshal_rec->aff[0];
                        b = s->monster[i].roster->aff[0];
                    } else if (k == 1) {
                        a = s->marshal_rec->aff[1];
                        b = s->monster[i].roster->aff[1];
                    } else {
                        a = s->marshal_rec->aff[2];
                        b = s->monster[i].roster->aff[2];
                    }
                    if (a < b) {
                        a += amount;
                        b -= amount;
                    } else if (a > b) {
                        a -= amount;
                        b += amount;
                    }
                    if (a < 0) {
                        a = 0;
                    } else if (a > 0xFF) {
                        a = 0xFF;
                    }
                    if (b < 0) {
                        b = 0;
                    } else if (b > 0xFF) {
                        b = 0xFF;
                    }
                    if (k == 0) {
                        s->marshal_rec->aff[0] = a;
                        s->monster[i].roster->aff[0] = b;
                    } else if (k == 1) {
                        s->marshal_rec->aff[1] = a;
                        s->monster[i].roster->aff[1] = b;
                    } else {
                        s->marshal_rec->aff[2] = a;
                        s->monster[i].roster->aff[2] = b;
                    }
                }
            }
        }
    }
    return 1;
}

/* Initialises the map pointer: hides nothing else, scales the pointer model (slot 0x27), sets up its point light and the ring of 32 points around it. */
void fn_800166B8(void)
{
    MapScene* g = &g_map;
    Vec scale = { 5.0f, 5.0f, 5.0f };
    int i;
    int ang;

    fn_80096FB8(0x27, 1);
    model_set_scale(0x27, &scale);
    g_map.pointer.flags = 0;
    g_map.pointer.unk344.x = 0.0f;
    g_map.pointer.unk344.y = 0.0f;
    g_map.pointer.unk344.z = 0.0f;
    g_map.pointer.pos.x = 0.0f;
    g_map.pointer.pos.y = 0.0f;
    g_map.pointer.pos.z = 0.0f;
    g_map.pointer.screen_x = 0.0f;
    g_map.pointer.screen_y = 0.0f;
    g_map.pointer.unk37C = 0.0f;
    g_map.pointer.prev_x = 0.0f;
    g_map.pointer.prev_y = 0.0f;
    g_map.pointer.unk388 = 0.0f;
    g_map.pointer.margin = 4.0f;
    g_map.pointer.fx_flags = 4;
    g_map.pointer.fx_color.r = 0xFF;
    g_map.pointer.fx_color.g = 0xFF;
    g_map.pointer.fx_color.b = 0xFF;
    g_map.pointer.fx_pos.x = 0.0f;
    g_map.pointer.fx_pos.y = 0.0f;
    g_map.pointer.fx_pos.z = 0.0f;
    g_map.pointer.fx_attn[0] = 0.0f;
    g_map.pointer.fx_attn[1] = 0.0f;
    g_map.pointer.fx_attn[2] = 0.0f;
    g_map.pointer.fx_attn[3] = 0.0f;
    g_map.pointer.fx_attn[4] = 0.0f;
    g_map.pointer.fx_attn[5] = 0.0002f;
    fn_800A44F4(3, 4, &g_map.pointer.fx_color, (Vec3*) &g_map.pointer.fx_pos, (HSD_LightAttn*) g_map.pointer.fx_attn);
    g_map.pointer.unk418 = 0;
    g_map.pointer.unk41C = 0;
    g_map.pointer.unk421 = 0x18;
    g_map.pointer.unk420 = 1;
    g_map.pointer.ring_color.r = 0x80;
    g_map.pointer.ring_color.g = 0x80;
    g_map.pointer.ring_color.b = 0x80;
    g_map.pointer.ring_color.a = 0x20;
    g_map.pointer.ring_radius = 10.0f;
    for (i = 0; i < 0x20; i++) {
        ang = (int) (32768.0f * (0.2026834f * (f32) i) / 3.1415927f);
        g_map.pointer.ring[i].x = g->pointer.ring_radius * fn_800A99F4(ang);
        g_map.pointer.ring[i].z = g->pointer.ring_radius * fn_800A99F4(ang + 0x4000);
        g_map.pointer.ring[i].y = 0.0f;
    }
    g->pointer.unk5AC = 0.5f;
}

/* Initialises the ground ring of every unit and base on the map: the colour of its side and the 32 points around it. */
void fn_800164C0(void)
{
    MapScene* g = &g_map;
    u32 col[3] = { 0x10801020, 0x80101020, 0x80601020 };
    int s;
    int i;
    int k;
    int n;
    int ang;
    f32* rp;

    for (s = 0; s < 3; s++) {
        if (s == 0) {
            n = g->player_units;
        } else if (s == 1) {
            n = g->enemy_units;
        } else if (s == 2) {
            n = g->node_count;
        }
        for (i = 0; i < n; i++) {
            g_map_units[s][i].unkBC = 0;
            g_map_units[s][i].unkC0 = 0;
            g_map_units[s][i].unkC5 = 0x24;
            g_map_units[s][i].unkC4 = 0;
            if (s == 2) {
                g_map_units[s][i].ring_color = col[((MapNode*) g_map_units[s][i].data)->owner];
            } else {
                g_map_units[s][i].ring_color = col[s];
            }
            rp = &g_map_units[s][i].ring_radius;
            g_map_units[s][i].ring_radius = g_map_units[s][i].radius;
            for (k = 0; k < 0x20; k++) {
                ang = (int) (32768.0f * (0.2026834f * (f32) k) / 3.1415927f);
                g_map_units[s][i].ring[k].x = *rp * fn_800A99F4(ang);
                g_map_units[s][i].ring[k].z = *rp * fn_800A99F4(ang + 0x4000);
                g_map_units[s][i].ring[k].y = 0.0f;
            }
            g_map_units[s][i].ring_pulse = 0.5f;
        }
    }
}

#ifdef TARGET_PC
/* The pointer's box on screen: on PC it is a variable that the port sets before each call (port/src/port_mouse_game.c): wider on a
 * widescreen display, and the whole screen while the mouse moves the pointer (port/docs/mouse.md). */
extern f32 g_port_map_x_max, g_port_map_x_min, g_port_map_y_max, g_port_map_y_min;
void port_map_pointer_begin(void);
int port_map_mouse_pointer(f32* screen_x, f32* screen_y, f32* prev_x, f32* prev_y);
#define MAP_PTR_X_MAX g_port_map_x_max
#define MAP_PTR_X_MIN g_port_map_x_min
#define MAP_PTR_Y_MAX g_port_map_y_max
#define MAP_PTR_Y_MIN g_port_map_y_min
#else
#define MAP_PTR_X_MAX 230.0f
#define MAP_PTR_X_MIN -230.0f
#define MAP_PTR_Y_MAX 50.0f
#define MAP_PTR_Y_MIN -150.0f
#endif

/* Moves the map pointer: with the stick (or onto the highlighted unit), keeps it on the map, finds the ground point under it
 * and places its point light. */
void fn_80016058(void)
{
    MapScene* g = &g_map;
    GamePlane plane;
    Vec p;
    Vec a = { -1440.0f, 0.0f, -1440.0f };
    Vec b = { -1440.0f, 0.0f, 1440.0f };
    Vec c = { 1440.0f, 0.0f, 1440.0f };
    int moved = 0;
    f32 lim;
    f32 nlim;

#ifdef TARGET_PC
    port_map_pointer_begin();
#endif
    math_plane_from_points(&a, &b, &c, &plane);
    if (g_map_pad.stick_x != 0 || g_map_pad.stick_y != 0) {
        g->pointer.screen_x = 0.3f * (f32) g_map_pad.stick_x + g->pointer.screen_x;
        g->pointer.screen_y = 0.3f * (f32) g_map_pad.stick_y + g->pointer.screen_y;
        g->pointer.prev_x = g->pointer.screen_x;
        g->pointer.prev_y = g->pointer.screen_y;
        g->pointer.flags &= ~0x400;
        g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].flags &= ~0x400;
    } else {
        g->pointer.prev_x = g->pointer.screen_x;
        g->pointer.prev_y = g->pointer.screen_y;
    }
#ifdef TARGET_PC
    /* The mouse places the pointer (the stick's movement above is the same thing with a pad); it unlocks the pointer from a unit
       exactly as the stick does. */
    if (port_map_mouse_pointer(&g->pointer.screen_x, &g->pointer.screen_y, &g->pointer.prev_x, &g->pointer.prev_y)) {
        g->pointer.flags &= ~0x400;
        if (g_map_camera.cycle_index > 0) {
            g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].flags &= ~0x400;
        }
    }
#endif
    if (g->pointer.screen_x > MAP_PTR_X_MAX) {
        g->pointer.screen_x = MAP_PTR_X_MAX;
        g->pointer.flags |= 0x100000;
    }
    if (g->pointer.screen_x < MAP_PTR_X_MIN) {
        g->pointer.screen_x = MAP_PTR_X_MIN;
        g->pointer.flags |= 0x100000;
    }
    if (g->pointer.screen_y > MAP_PTR_Y_MAX) {
        g->pointer.screen_y = MAP_PTR_Y_MAX;
        g->pointer.flags |= 0x100000;
    }
    if (g->pointer.screen_y < MAP_PTR_Y_MIN) {
        g->pointer.screen_y = MAP_PTR_Y_MIN;
        g->pointer.flags |= 0x100000;
    }
    if (TestBit(g->pointer.flags, 10)) {
        g->pointer.pos.y = 0.0f;
        moved = 1;
        g->pointer.pos.x = g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].x;
        g->pointer.pos.z = g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].z;
    } else {
        math_image_plane_to_world(&g->pointer.ray, g->pointer.screen_x, g->pointer.screen_y);
        math_plane_intersect_line(&plane, &g->pointer.ray, (Vec*) g_map_camera.eye, &g->pointer.pos);
        math_image_plane_to_world(&g->pointer.ray, g->pointer.prev_x, g->pointer.prev_y);
        math_plane_intersect_line(&plane, &g->pointer.ray, (Vec*) g_map_camera.eye, &g->pointer.delta);
        lim = 1440.0f - (2.0f + g->pointer.margin);
        g->pointer.delta.y = 0.0f;
        g->pointer.delta.x = g->pointer.delta.x - g->pointer.pos.x;
        g->pointer.delta.z = g->pointer.delta.z - g->pointer.pos.z;
        if (g->pointer.pos.x > lim) {
            g->pointer.pos.x = lim;
            moved = 1;
        }
        nlim = -lim;
        if (g->pointer.pos.x < nlim) {
            g->pointer.pos.x = nlim;
            moved = 1;
        }
        if (g->pointer.pos.z > lim) {
            g->pointer.pos.z = lim;
            moved = 1;
        }
        if (g->pointer.pos.z < nlim) {
            g->pointer.pos.z = nlim;
            moved = 1;
        }
    }
    p.x = g->pointer.pos.x;
    p.z = g->pointer.pos.z;
    g->pointer.terrain = fn_8001B768(&p);
    g->pointer.height = p.y;
    if (moved != 0 || TestBit(g->flags, 0x18)) {
        fn_8002D188(&g->pointer.pos, (Vec*) &g->pointer.screen_x);
        if (g->pointer.screen_x > MAP_PTR_X_MAX) {
            g->pointer.screen_x = MAP_PTR_X_MAX;
            g->pointer.flags |= 0x100000;
        }
        if (g->pointer.screen_x < MAP_PTR_X_MIN) {
            g->pointer.screen_x = MAP_PTR_X_MIN;
            g->pointer.flags |= 0x100000;
        }
        if (g->pointer.screen_y > MAP_PTR_Y_MAX) {
            g->pointer.screen_y = MAP_PTR_Y_MAX;
            g->pointer.flags |= 0x100000;
        }
        if (g->pointer.screen_y < MAP_PTR_Y_MIN) {
            g->pointer.screen_y = MAP_PTR_Y_MIN;
            g->pointer.flags |= 0x100000;
        }
    }
    g->pointer.fx_pos.x = g->pointer.pos.x;
    g->pointer.fx_pos.z = g->pointer.pos.z;
    g->pointer.fx_pos.y = 40.0f + (g->pointer.pos.y + g->pointer.height);
    fn_800A44F4(3, g->pointer.fx_flags, &g->pointer.fx_color, (Vec3*) &g->pointer.fx_pos, (HSD_LightAttn*) g->pointer.fx_attn);
}

/* Draws the arrow marker of the pointer: two crossed triangles standing on the ground, turning around their axis (t is the view). */
void fn_80015E98(HudXform* t)
{
    fn_800A1998();
    {
        Vec pts[2][4] = {
            { { 0.0f, 0.0f, 0.0f }, { -10.0f, 30.0f, 0.0f }, { 10.0f, 30.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
            { { 0.0f, 0.0f, 0.0f }, { 0.0f, 30.0f, -10.0f }, { 0.0f, 30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
        };
        HudQuadC q;
        f32 depth[4];
        f32 h = g_map.pointer.height;

        pts[0][0].y += h;
        pts[0][1].y += h;
        pts[0][2].y += h;
        pts[0][3].y += h;
        pts[1][0].y += h;
        pts[1][1].y += h;
        pts[1][2].y += h;
        pts[1][3].y += h;
        t->rot.x = 0.0f;
        t->rot.z = 0.0f;
        t->rot.y += 0.2f;
        q.flags = 0x82;
        q.tag = 0x58;
        q.layers = 3;
        q.extra = 0;
        q.unkC = 0x9B9B9B9B;
        q.unk8 = 0;
        q.unk4 = 0;
        prim_set_blend_mode((GfxPrim*) &q, 1);
        prim_set_mtx((GfxPrim*) &q, 1);
        q.v[0].color.r = 0x80;
        q.v[0].color.g = 0x80;
        q.v[0].color.b = 0x80;
        q.v[0].color.a = 0x80;
        q.v[1].color.r = 0x20;
        q.v[1].color.g = 0x80;
        q.v[1].color.b = 0x10;
        q.v[1].color.a = 0x80;
        q.v[2].color.r = 0x20;
        q.v[2].color.g = 0x80;
        q.v[2].color.b = 0x10;
        q.v[2].color.a = 0x80;
        q.v[3].color.r = 0x80;
        q.v[3].color.g = 0x80;
        q.v[3].color.b = 0x80;
        q.v[3].color.a = 0x80;
        math_prim_to_view(pts[0], (MtxPtr) t, (GfxPrim*) &q, depth);
        math_prim_to_view(pts[1], (MtxPtr) t, (GfxPrim*) &q, depth);
    }
}

/* Initialises the map clock: the dial sprite, the hand sprites and the gauge bar below it. */
void fn_80015C20(void)
{
    g_map.clock[0].s.flags = 0x80000;
    g_map.clock[0].s.draw_count = 0;
    g_map.clock[0].s.blend = 0;
    g_map.clock[0].s.group = 0;
    g_map.clock[0].s.index = 0;
    g_map.clock[0].s.sub = 3;
    g_map.clock[0].s.image = asset_get_image(0, 0, 3);
    g_map.clock[0].s.u0 = 0.0f;
    g_map.clock[0].s.v0 = 0.0f;
    g_map.clock[0].s.u1 = 1.0f;
    g_map.clock[0].s.v1 = 1.0f;
    g_map.clock[0].s.color[0] = 0x80;
    g_map.clock[0].s.color[1] = 0x80;
    g_map.clock[0].s.color[2] = 0x80;
    g_map.clock[0].s.color[3] = 0;
    g_map.clock[0].s.x = 272.5f;
    g_map.clock[0].s.y = -190.0f;
    g_map.clock[0].s.w = 20.0f;
    g_map.clock[0].s.h = 64.0f;
    g_map.clock[0].angle = 0.0f;

    g_map.clock[1].s.flags = 0x80000;
    g_map.clock[1].s.draw_count = 0;
    g_map.clock[1].s.blend = 0;
    g_map.clock[1].s.group = 0;
    g_map.clock[1].s.index = 0;
    g_map.clock[1].s.sub = 4;
    g_map.clock[1].s.image = asset_get_image(0, 0, 4);
    g_map.clock[1].s.u0 = 0.0f;
    g_map.clock[1].s.v0 = 0.0f;
    g_map.clock[1].s.u1 = 1.0f;
    g_map.clock[1].s.v1 = 1.0f;
    g_map.clock[1].s.color[0] = 0x80;
    g_map.clock[1].s.color[1] = 0x80;
    g_map.clock[1].s.color[2] = 0x80;
    g_map.clock[1].s.color[3] = 0;
    g_map.clock[1].s.x = 272.5f;
    g_map.clock[1].s.y = -190.0f;
    g_map.clock[1].s.w = 20.0f;
    g_map.clock[1].s.h = 64.0f;
    g_map.clock[1].angle = 0.0f;

    g_map.clock[2].s.flags = 0x80000;
    g_map.clock[2].s.draw_count = 0;
    g_map.clock[2].s.blend = 0;
    g_map.clock[2].s.group = 0;
    g_map.clock[2].s.index = 0;
    g_map.clock[2].s.sub = 5;
    g_map.clock[2].s.image = asset_get_image(0, 0, 5);
    g_map.clock[2].s.u0 = 0.0f;
    g_map.clock[2].s.v0 = 0.0f;
    g_map.clock[2].s.u1 = 1.0f;
    g_map.clock[2].s.v1 = 1.0f;
    g_map.clock[2].s.color[0] = 0x80;
    g_map.clock[2].s.color[1] = 0x80;
    g_map.clock[2].s.color[2] = 0x80;
    g_map.clock[2].s.color[3] = 0;
    g_map.clock[2].s.x = 44.0f;
    g_map.clock[2].s.y = -224.0f;
    g_map.clock[2].s.w = 260.0f;
    g_map.clock[2].s.h = 64.0f;

    g_map.clock_bar.flags = 0x180000;
    g_map.clock_bar.draw_count = 0;
    g_map.clock_bar.blend = 0;
    g_map.clock_bar.c[0][0] = 0x80;
    g_map.clock_bar.c[0][1] = 0x20;
    g_map.clock_bar.c[0][2] = 0x20;
    g_map.clock_bar.c[0][3] = 0;
    g_map.clock_bar.c[1][0] = 0x20;
    g_map.clock_bar.c[1][1] = 0x80;
    g_map.clock_bar.c[1][2] = 0x20;
    g_map.clock_bar.c[1][3] = 0;
    g_map.clock_bar.c[2][0] = 0x20;
    g_map.clock_bar.c[2][1] = 0x80;
    g_map.clock_bar.c[2][2] = 0x20;
    g_map.clock_bar.c[2][3] = 0;
    g_map.clock_bar.c[3][0] = 0x80;
    g_map.clock_bar.c[3][1] = 0x20;
    g_map.clock_bar.c[3][2] = 0x20;
    g_map.clock_bar.c[3][3] = 0;
    g_map.clock_bar.v[0].x = 74.0f;
    g_map.clock_bar.v[0].y = -198.0f;
    g_map.clock_bar.v[0].z = 0.0f;
    g_map.clock_bar.v[1].x = 236.0f;
    g_map.clock_bar.v[1].y = -198.0f;
    g_map.clock_bar.v[1].z = 0.0f;
    g_map.clock_bar.v[2].x = 236.0f;
    g_map.clock_bar.v[2].y = -191.0f;
    g_map.clock_bar.v[2].z = 0.0f;
    g_map.clock_bar.v[3].x = 74.0f;
    g_map.clock_bar.v[3].y = -191.0f;
    g_map.clock_bar.v[3].z = 0.0f;
}

/* Draws the clock of the map screen: the dial, the hour and minute hands and the gauge of the time left (green to red). */
void fn_80015A24(void)
{
    MapScene* g = &g_map;
    f32 frac;
    f32 len;

    g->clock_bar.c[3][3] = g->clock_alpha;
    g->clock_bar.c[2][3] = g->clock_alpha;
    g->clock_bar.c[1][3] = g->clock_alpha;
    g->clock_bar.c[0][3] = g->clock_alpha;
    g->clock[0].s.color[3] = g->clock_alpha;
    g->clock[1].s.color[3] = g->clock_alpha;
    g->clock[2].s.color[3] = g->clock_alpha;
    fn_8002B1D4(&g->clock[2].s);
    g_map.clock[1].angle = 0.008726646f * (60.0f * (f32) g_map.hour + (f32) g_map.minute);
    fn_8002AE84(&g_map.clock[1]);
    g_map.clock[0].angle = 0.10471976f * (f32) g_map.minute;
    fn_8002AE84(&g_map.clock[0]);
    frac = (f32) g_map.time_left / (f32) g_map.time_total;
    len = 162.0f * frac;
    g_map.clock_bar.v[2].x = g_map.clock_bar.v[1].x = 74.0f + len;
    g_map.clock_bar.c[1][0] = g_map.clock_bar.c[2][0] = 0x80 - (int) (96.0f * frac);
    g_map.clock_bar.c[1][1] = g_map.clock_bar.c[2][1] = (int) (96.0f * ((f32) g_map.time_left / (f32) g_map.time_total)) + 0x20;
    fn_8002B388(&g_map.clock_bar, NULL);
    if (g_map.mode == 3 || g->mode == 9) {
        fn_8002CBC8(&g->clock_alpha, 0, 8);
    } else {
        fn_8002CC58(&g->clock_alpha, 0x80, 8);
    }
}

/* Draws the second message window (popup 1): the text of a unit or base event, or the gold and skill prize of a stage. */
void fn_80015464(void)
{
    MapScene* g = &g_map;
    GXColor c = { 0x80, 0x80, 0x80, 0 };

    if (TestBit(g->popup[1].flags, 14) && fn_8002CC58(&g->popup[1].alpha, 0x80, 0x10) == 0) {
        g->popup[1].flags &= ~0x4000;
    }
    if (TestBit(g->popup[1].flags, 15) && fn_8002CBC8(&g->popup[1].alpha, 0, 0x10) == 0) {
        g->popup[1].flags &= ~0x8000;
        g->popup[1].flags &= ~1;
        g->flags &= ~1;
        lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
    }
    if (g->popup[1].mode < 2) {
        fn_800ACB0C(1, (f32) g->popup[1].x, (f32) g->popup[1].y, (f32) g->popup[1].w, (f32) g->popup[1].h, g->popup[1].alpha);
        fn_800ACB0C(2, (f32) (g->popup[1].x + 6), (f32) (g->popup[1].y + 6), (f32) (g->popup[1].w - 0xC), (f32) (g->popup[1].h - 0xC),
                    g->popup[1].alpha);
    }
    c.a = g->popup[1].alpha;
    if (g->popup[1].mode == 0) {
        c.b = 0x10;
        fn_8002C8CC(g->popup[1].x + 0x10, g->popup[1].y + 0x19, 0xC, 0x18, &c, MON_MSG(g->popup[1].value, g->popup[1].value + 0xB7));
        c.b = 0x80;
        fn_8002C2B0(g->popup[1].x + 0x10, g->popup[1].y + 0x40, 1, 0xC, 0x18, &c, 0x5BB);
    } else if (g->popup[1].mode == 1) {
        fn_800ACB0C(1, (f32) g->popup[1].x, (f32) (g->popup[1].y - 0x42), (f32) g->popup[1].w, 66.0f, g->popup[1].alpha);
        fn_8002BE78(g->popup[1].x + 0x10, g->popup[1].y - 0x3A, 2, 0xC, 0x18, &c, g->stage * 8 + 0x856 + g->popup[1].id[2], 0x5C1);
        fn_800ABB84(0x49, (f32) (g->popup[1].x + 0x1C), (f32) (g->popup[1].y + 0x1C), 24.0f, 24.0f, g->popup[1].alpha);
        fn_800AC2F0(0, &c, "%dＧ", (f32) (g->popup[1].x + 0x2C), (f32) (g->popup[1].y + 0x10), 24.0f, 24.0f, 4.0f, g->popup[1].value);
        if (g->popup[1].id[0] != 0xFF) {
            fn_800ABB84(fn_8002B6D0(g->popup[1].id[0]), (f32) (g->popup[1].x + 0x1C), (f32) (g->popup[1].y + 0x3C), 24.0f, 24.0f,
                        g->popup[1].alpha);
            fn_8002C8CC(g->popup[1].x + 0x2C, g->popup[1].y + 0x30, 9, 0x18, &c, g->popup[1].id[0] + 0x552);
        }
        fn_8002C2B0(g->popup[1].x + 0x10, g->popup[1].y + 0x56, 1, 0xC, 0x18, &c, 0x5BA);
    } else if (g->popup[1].mode == 2) {
        fn_800ACB0C(1, (f32) g->popup[1].x, (f32) g->popup[1].y, (f32) g->popup[1].w, 66.0f, g->popup[1].alpha);
        fn_8002BE78(g->popup[1].x + 0x10, g->popup[1].y + 8, 2, 0xC, 0x18, &c, g->stage * 8 + 0x856 + g->popup[1].id[2], 0x5C1);
    } else if (g->popup[1].mode == 3) {
        fn_800ACB0C(1, (f32) g->popup[1].x, (f32) g->popup[1].y, (f32) g->popup[1].w, 66.0f, g->popup[1].alpha);
        fn_8002BE78(g->popup[1].x + 0x10, g->popup[1].y + 8, 2, 0xC, 0x18, &c, g->stage * 8 + 0x856 + g->popup[1].id[2], 0x5C2);
    }
}

/* The mission briefing window (popup 0): the victory and defeat conditions from the script, or the reward page
 * (gold coins and up to three skills) that follows it. */
void fn_80014D94(void)
{
    MapScene* g = &g_map;
    MissionScript* s = fn_8002B848();
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    int i;
    int n;

    if (TestBit(g_map.popup[0].flags, 14) && fn_8002CC58(&g->popup[0].alpha, 0x80, 0x10) == 0) {
        g->popup[0].timer = 0;
        g->popup[0].flags &= ~0x4000;
    }
    if (TestBit(g->popup[0].flags, 15) && fn_8002CBC8(&g->popup[0].alpha, 0, 0x10) == 0) {
        g->popup[0].flags &= ~0x8000;
        g->popup[0].flags &= ~1;
    }
    fn_800ACB0C(1, (f32) g->popup[0].x, (f32) g->popup[0].y, (f32) g->popup[0].w, (f32) g->popup[0].h, g->popup[0].alpha);
    c.a = g->popup[0].alpha;
    if (g->popup[0].mode == 0) {
        fn_800ACB0C(2, (f32) (g->popup[0].x + 0x14), (f32) (g->popup[0].y + 0x28), 380.0f, 91.0f, g->popup[0].alpha);
        for (i = 0; i < 2; i++) {
            fn_800ABB84(0x3B, (f32) (g->popup[0].x + 0x2C + i * 0x52), (f32) (g->popup[0].y + 0x1C), 24.0f, 24.0f, g->popup[0].alpha);
        }
        fn_8002C6C4(g->popup[0].x + 0x55, g->popup[0].y + 0x12, 0x16, 0x12, &c, 0x88);
        for (i = 0; i < 3; i++) {
            if (s->win_msg[i] != 0xFFFF) {
                fn_8002C8CC(g->popup[0].x + 0x1C, g->popup[0].y + 0x30 + i * 0x19, 0xF, 0x18, &c, s->win_msg[i]);
            }
        }
        fn_800ACB0C(2, (f32) (g->popup[0].x + 0x14), (f32) (g->popup[0].y + 0xA3), 380.0f, 91.0f, g->popup[0].alpha);
        for (i = 0; i < 2; i++) {
            fn_800ABB84(0x3C, (f32) (g->popup[0].x + 0x2C + i * 0x52), (f32) (g->popup[0].y + 0x97), 24.0f, 24.0f, g->popup[0].alpha);
        }
        fn_8002C6C4(g->popup[0].x + 0x55, g->popup[0].y + 0x8D, 0x16, 0x12, &c, 0x89);
        for (i = 0; i < 3; i++) {
            if (s->lose_msg[i] != 0xFFFF) {
                fn_8002C8CC(g->popup[0].x + 0x1C, g->popup[0].y + 0xAB + i * 0x19, 0xF, 0x18, &c, s->lose_msg[i]);
            }
        }
    } else {
        fn_8002C8CC(g->popup[0].x + 0x1C, g->popup[0].y + 0x12, 0xF, 0x16, &c, 0x8A);
        n = g->popup[0].value / 50;
        if (!TestBit(g->popup[0].flags, 14)) {
            for (i = 0; i < n; i++) {
                if (i * 2 < g->popup[0].timer) {
                    fn_800ABB5C(0x49, &c, (f32) (g->popup[0].x + 0x2C + (i % 10) * 32 + i / 10 * 16),
                                (f32) (g->popup[0].y + 0x38 + i / 10 * 16), 32.0f, 32.0f);
                }
            }
            c.b = 0x20;
            if (n * 2 < g->popup[0].timer) {
                fn_800AC2F0(0, &c, "%4dＧ", (f32) (g->popup[0].x + 0x11C), (f32) (g->popup[0].y + 0x70), 24.0f, 24.0f, 4.0f,
                            g->popup[0].value);
            }
        }
        fn_800ACB0C(2, (f32) (g->popup[0].x + 0x14), (f32) (g->popup[0].y + 0xA3), 380.0f, 91.0f, g->popup[0].alpha);
        c.b = 0x80;
        fn_8002C8CC(g->popup[0].x + 0x1C, g->popup[0].y + 0x8D, 0xF, 0x16, &c, 0x8B);
        if (!TestBit(g->popup[0].flags, 14)) {
            for (i = 0; i < 3; i++) {
                if (g->popup[0].id[i] != 0xFF && i * 10 < g->popup[0].timer) {
                    fn_800ABB84(fn_8002B6D0(g->popup[0].id[i]), (f32) (g->popup[0].x + 0x28), (f32) (g->popup[0].y + 0xB5 + i * 0x1A), 24.0f, 24.0f,
                                g->popup[0].alpha);
                    fn_8002C8CC(g->popup[0].x + 0x38, g->popup[0].y + 0xA9 + i * 0x1A, 9, 0x18, &c, g->popup[0].id[i] + 0x552);
                }
            }
        }
    }
    if (!TestBit(g->popup[0].flags, 14)) {
        g->popup[0].timer++;
    }
}

/* Initialises the radar (the minimap in the corner): its rectangle, the map sprite, the four dot sprites cut from one image, and the line
 * that joins a unit to its target. */
void fn_80014950(void)
{
    TplDescriptor* im;
    f32 fw;
    f32 fh;
    f32 ua;
    f32 va;
    f32 ub;
    f32 vb;
    f32 uc;

    g_map.unk5F0 = 0;
    g_map.radar_draw_count = 0;
    g_map.radar_alpha = 0x80;
    g_map.radar_x = 0x10;
    g_map.radar_y = 0x10;
    g_map.radar_w = 0x6A;
    g_map.radar_h = 0x6A;

    g_map.radar_sprite[0].s.flags = 0x80000;
    g_map.radar_sprite[0].s.draw_count = 0;
    g_map.radar_sprite[0].s.blend = 0;
    g_map.radar_sprite[0].s.group = 2;
    g_map.radar_sprite[0].s.index = 0;
    g_map.radar_sprite[0].s.sub = 0;
    g_map.radar_sprite[0].s.image = asset_get_image(2, 0, 0);
    g_map.radar_sprite[0].s.u0 = 0.0f;
    g_map.radar_sprite[0].s.v0 = 0.0f;
    g_map.radar_sprite[0].s.u1 = 1.0f;
    g_map.radar_sprite[0].s.v1 = 1.0f;
    g_map.radar_sprite[0].s.color[0] = 0x80;
    g_map.radar_sprite[0].s.color[1] = 0x80;
    g_map.radar_sprite[0].s.color[2] = 0x80;
    g_map.radar_sprite[0].s.color[3] = 0x60;
    g_map.radar_sprite[0].s.x = -299.0f;
    g_map.radar_sprite[0].s.y = -219.0f;
    g_map.radar_sprite[0].s.w = 90.0f;
    g_map.radar_sprite[0].s.h = 90.0f;

    g_map.radar_sprite[1].s.flags = 0x80000;
    g_map.radar_sprite[1].s.draw_count = 0;
    g_map.radar_sprite[1].s.blend = 0;
    g_map.radar_sprite[1].s.group = 0;
    g_map.radar_sprite[1].s.index = 0;
    g_map.radar_sprite[1].s.sub = 7;
    im = asset_get_image(0, 0, 7);
    g_map.radar_sprite[1].s.image = im;
    fw = (f32) im->image->width;
    fh = (f32) im->image->height;
    ua = 144.0f / fw;
    g_map.radar_sprite[1].s.color[0] = 0x10;
    g_map.radar_sprite[1].s.color[1] = 0x80;
    g_map.radar_sprite[1].s.color[2] = 0x10;
    va = 32.0f / fh;
    g_map.radar_sprite[1].s.u0 = ua;
    g_map.radar_sprite[1].s.color[3] = 0x60;
    g_map.radar_sprite[1].s.x = -296.0f;
    g_map.radar_sprite[1].s.y = -216.0f;
    g_map.radar_sprite[1].s.w = 8.0f;
    ub = 160.0f / fw;
    g_map.radar_sprite[1].s.v0 = va;
    g_map.radar_sprite[1].s.h = 8.0f;
    g_map.radar_sprite[2].s.flags = 0x80000;
    g_map.radar_sprite[2].s.draw_count = 0;
    g_map.radar_sprite[2].s.blend = 0;
    vb = 48.0f / fh;
    g_map.radar_sprite[1].s.u1 = ub;
    g_map.radar_sprite[2].s.group = 0;
    g_map.radar_sprite[2].s.index = 0;
    g_map.radar_sprite[2].s.sub = 7;
    g_map.radar_sprite[1].s.v1 = vb;

    g_map.radar_sprite[2].s.image = asset_get_image(0, 0, 7);
    g_map.radar_sprite[2].s.u0 = ua;
    g_map.radar_sprite[2].s.v0 = va;
    g_map.radar_sprite[2].s.u1 = ub;
    g_map.radar_sprite[2].s.v1 = vb;
    g_map.radar_sprite[2].s.color[0] = 0x80;
    g_map.radar_sprite[2].s.color[1] = 0x10;
    g_map.radar_sprite[2].s.color[2] = 0x10;
    g_map.radar_sprite[2].s.color[3] = 0x60;
    g_map.radar_sprite[2].s.x = -296.0f;
    g_map.radar_sprite[2].s.y = -216.0f;
    g_map.radar_sprite[2].s.w = 8.0f;
    g_map.radar_sprite[2].s.h = 8.0f;

    g_map.radar_sprite[3].s.flags = 0x80000;
    g_map.radar_sprite[3].s.draw_count = 0;
    g_map.radar_sprite[3].s.blend = 0;
    g_map.radar_sprite[3].s.group = 0;
    g_map.radar_sprite[3].s.index = 0;
    g_map.radar_sprite[3].s.sub = 7;
    g_map.radar_sprite[3].s.image = asset_get_image(0, 0, 7);
    uc = 176.0f / fw;
    g_map.radar_sprite[3].s.u0 = ub;
    g_map.radar_sprite[3].s.v0 = va;
    g_map.radar_sprite[3].s.u1 = uc;
    g_map.radar_sprite[3].s.v1 = vb;
    g_map.radar_sprite[3].s.color[0] = 0x80;
    g_map.radar_sprite[3].s.color[1] = 0x80;
    g_map.radar_sprite[3].s.color[2] = 0x80;
    g_map.radar_sprite[3].s.color[3] = 0x60;
    g_map.radar_sprite[3].s.x = -296.0f;
    g_map.radar_sprite[3].s.y = -216.0f;
    g_map.radar_sprite[3].s.w = 8.0f;
    g_map.radar_sprite[3].s.h = 8.0f;

    g_map.radar_sprite[4].s.flags = 0x80000;
    g_map.radar_sprite[4].s.draw_count = 0;
    g_map.radar_sprite[4].s.blend = 1;
    g_map.radar_sprite[4].s.group = 0;
    g_map.radar_sprite[4].s.index = 0;
    g_map.radar_sprite[4].s.sub = 7;
    g_map.radar_sprite[4].s.image = asset_get_image(0, 0, 7);
    g_map.radar_sprite[4].s.u0 = uc;
    g_map.radar_sprite[4].s.v0 = 224.0f / fh;
    g_map.radar_sprite[4].s.u1 = 208.0f / fw;
    g_map.radar_sprite[4].s.v1 = 256.0f / fh;
    g_map.radar_sprite[4].s.color[0] = 0x80;
    g_map.radar_sprite[4].s.color[1] = 0x80;
    g_map.radar_sprite[4].s.color[2] = 0x80;
    g_map.radar_sprite[4].s.color[3] = 0x80;
    g_map.radar_sprite[4].s.x = -296.0f;
    g_map.radar_sprite[4].s.y = -216.0f;
    g_map.radar_sprite[4].s.w = 16.0f;
    g_map.radar_sprite[4].s.h = 16.0f;

    g_map.radar_line.flags = 0;
    g_map.radar_line.draw_count = 0;
    g_map.radar_line.blend = 0;
    g_map.radar_line.width = 0x80;
    g_map.radar_line.count = 2;
    g_map.radar_line.c0.r = 0x10;
    g_map.radar_line.c0.g = 0x80;
    g_map.radar_line.c0.b = 0x10;
    g_map.radar_line.c0.a = 0x80;
    g_map.radar_line.c1.r = 0x80;
    g_map.radar_line.c1.g = 0x10;
    g_map.radar_line.c1.b = 0x10;
    g_map.radar_line.c1.a = 0x80;
    g_map.radar_line.pts = g_map.radar_line_pts;
    g_map.radar_line_pts[0].x = -294.0f;
    g_map.radar_line_pts[0].y = -180.0f;
    g_map.radar_line_pts[0].z = 0.0f;
    g_map.radar_line_pts[1].x = -34.0f;
    g_map.radar_line_pts[1].y = -180.0f;
    g_map.radar_line_pts[1].z = 0.0f;
}

/* Per-frame update and drawing of the radar: slides it in and out, grows and shrinks the dots, fades it, then draws the map picture, the
 * dots of the bases, the player units (blinking when marked, with a line to their target), the enemy units and the pointer. */
void fn_800140D0(void)
{
    MapScene* g = &g_map;
    f32 hw;
    f32 inv;
    f32 ox;
    f32 oy;
    f32 half;
    f32 bx;
    f32 by;
    f32 hp;
    int i;

    if (TestBit(g->unk5F0, 0xB)) {
        if (fn_8002CB6C(&g->radar_sprite[0].s.y, -520.0f, 30.1f) == 0) {
            g->unk5F0 &= ~0x800;
            g->unk8--;
            g->unk5F0 &= ~1;
        }
        g->radar_y = (int) (235.0f + g->radar_sprite[0].s.y);
    }
    if (TestBit(g->unk5F0, 0xA)) {
        if (fn_8002CBFC(&g->radar_sprite[0].s.y, -219.0f, 30.1f) == 0) {
            g->unk5F0 &= ~0x400;
            g->unk8--;
        }
        g->radar_y = (int) (235.0f + g->radar_sprite[0].s.y);
    }
    if (TestBit(g->unk5F0, 0xC)) {
        fn_8002CBFC(&g->radar_sprite[0].s.w, 270.0f, 18.0f);
        if (fn_8002CBFC(&g->radar_sprite[0].s.h, 270.0f, 18.0f) == 0) {
            g->radar_sprite[1].s.w = 16.0f;
            g->radar_sprite[1].s.h = 16.0f;
            g->radar_sprite[2].s.w = 16.0f;
            g->radar_sprite[2].s.h = 16.0f;
            g->radar_sprite[3].s.w = 16.0f;
            g->radar_sprite[3].s.h = 16.0f;
            g->radar_sprite[4].s.w = 32.0f;
            g->radar_sprite[4].s.h = 32.0f;
            g->unk5F0 &= ~0x1000;
            g->unk8--;
        }
    }
    if (TestBit(g->unk5F0, 0xD)) {
        g->radar_sprite[1].s.w = 8.0f;
        g->radar_sprite[1].s.h = 8.0f;
        g->radar_sprite[2].s.w = 8.0f;
        g->radar_sprite[2].s.h = 8.0f;
        g->radar_sprite[3].s.w = 8.0f;
        g->radar_sprite[3].s.h = 8.0f;
        g->radar_sprite[4].s.w = 16.0f;
        g->radar_sprite[4].s.h = 16.0f;
        fn_8002CB6C(&g->radar_sprite[0].s.w, 90.0f, 18.0f);
        if (fn_8002CB6C(&g->radar_sprite[0].s.h, 90.0f, 18.0f) == 0) {
            g->unk5F0 &= ~0x2000;
            g->unk8--;
        }
    }
    if (TestBit(g->unk5F0, 0xE)) {
        if (fn_8002CC58(&g->radar_alpha, 0x80, 0x20) == 0) {
            g->unk5F0 &= ~0x4000;
        }
        g->radar_sprite[4].s.color[3] = g->radar_sprite[3].s.color[3] = g->radar_sprite[2].s.color[3] = g->radar_sprite[1].s.color[3] =
            g->radar_sprite[0].s.color[3] = (g->radar_alpha >> 2) * 3;
    }
    if (TestBit(g->unk5F0, 0xF)) {
        if (fn_8002CBC8(&g->radar_alpha, 0, 0x20) == 0) {
            g->unk5F0 &= ~0x8000;
        }
        g->radar_sprite[4].s.color[3] = g->radar_sprite[3].s.color[3] = g->radar_sprite[2].s.color[3] = g->radar_sprite[1].s.color[3] =
            g->radar_sprite[0].s.color[3] = (g->radar_alpha >> 2) * 3;
    }
    hw = g->radar_sprite[0].s.w * 0.5f;
    inv = 1440.0f / hw;
    half = g->radar_sprite[1].s.w * 0.5f;
    ox = -320.0f + (f32) (g->radar_x + 5) + hw;
    oy = (g->radar_sprite[0].s.h * 0.5f) + (-240.0f + (f32) (g->radar_y + 5));
    fn_800ACB0C(1, (f32) g->radar_x, (f32) g->radar_y, (f32) ((int) g->radar_sprite[0].s.w + 0xA), (f32) ((int) g->radar_sprite[0].s.h + 0xA),
                g->radar_alpha);
    g->radar_sprite[0].s.image = asset_get_image(g->radar_sprite[0].s.group, g->radar_sprite[0].s.index, g->radar_sprite[0].s.sub);
    fn_8002B1D4(&g->radar_sprite[0].s);
    bx = ox - half;
    by = oy - half;
    for (i = 0; i < g->node_count; i++) {
        g->radar_sprite[3].s.x = (f32) (int) (bx + g_map_units[2][i].x / inv);
        g->radar_sprite[3].s.y = (f32) (int) (by + g_map_units[2][i].z / inv);
        fn_8002B1D4(&g->radar_sprite[3].s);
    }
    for (i = 0; i < g->player_units; i++) {
        g->radar_sprite[1].s.x = (f32) (int) (bx + g_map_units[0][i].x / inv);
        g->radar_sprite[1].s.y = (f32) (int) (by + g_map_units[0][i].z / inv);
        if (TestBit(g_map_units[0][i].flags, 9)) {
            if (g->unk4 % 30 < 15) {
                g->radar_sprite[1].s.blend = 1;
            } else {
                g->radar_sprite[1].s.blend = 0;
            }
        } else {
            g->radar_sprite[1].s.blend = 0;
        }
        if (!TestBit(g_map_units[0][i].flags, 4)) {
            if (TestBit(g_map_units[0][i].flags, 1)) {
                g->radar_line.c0.a = g->radar_line.c1.a = g->radar_alpha;
                hp = g->radar_sprite[2].s.w * 0.5f + (f32) (int) (bx + g_map_units[0][i].x / inv);
                g->radar_line_pts[0].x = hp;
                g->radar_line_pts[0].y = g->radar_sprite[2].s.h * 0.5f + (f32) (int) (by + g_map_units[0][i].z / inv);
                g->radar_line_pts[1].x = g->radar_sprite[2].s.w * 0.5f + (f32) (int) (bx + g_map_units[0][i].target_x / inv);
                g->radar_line_pts[1].y = g->radar_sprite[2].s.h * 0.5f + (f32) (int) (by + g_map_units[0][i].target_z / inv);
                fn_8002A63C(&g->radar_line);
            }
            fn_8002B1D4(&g->radar_sprite[1].s);
        }
    }
    for (i = 0; i < g->enemy_units; i++) {
        g->radar_sprite[2].s.x = (f32) (int) (bx + g_map_units[1][i].x / inv);
        g->radar_sprite[2].s.y = (f32) (int) (by + g_map_units[1][i].z / inv);
        if (!TestBit(g_map_units[1][i].flags, 4)) {
            fn_8002B1D4(&g->radar_sprite[2].s);
        }
    }
    hp = g->radar_sprite[4].s.w * 0.5f;
    g->radar_sprite[4].s.x = (f32) (int) ((ox - hp) + g->pointer.pos.x / inv);
    g->radar_sprite[4].s.y = (f32) (int) ((oy - hp) + g->pointer.pos.z / inv);
    g->radar_sprite[4].s.color[3] = (int) ((f32) lbl_801821C0 * ((f32) g->radar_alpha * 0.0078125f));
    fn_8002B1D4(&g->radar_sprite[4].s);
    if (g->unk4 % 15 < 8) {
        fn_8002CBC8(&lbl_801821C0, 0x20, 7);
    } else {
        fn_8002CC58(&lbl_801821C0, 0x80, 7);
    }
}

/* Initialises the status window: its rectangle and slide animation, the affinity icon, the monster sprite, the HP bar, the
 * marshal portrait and the two ribbons (ruled lines and the outline of the selected monster). */
void fn_80013C84(void)
{
    MapScene* g = &g_map;
    g->stat_flags = 0;
    g->unk780 = 0;
    g->stat_side = 0;
    g->stat_mon = 1;
    g->unk786 = 0;
    g->unk787 = 1;
    g->stat_x = 0x10;
    g->stat_y = 0x1E0;
    g->stat_w = 0x118;
    g->stat_prog = 0xA2;
    g->stat_anim[0] = 16.0f;
    g->stat_anim[1] = 480.0f;
    g->stat_anim[2] = 280.0f;
    g->stat_anim[3] = 162.0f;

    g->stat_icon.flags = 0x80000;
    g->stat_icon.draw_count = 0;
    g->stat_icon.blend = 0;
    g->stat_icon.group = 0;
    g->stat_icon.index = 0;
    g->stat_icon.sub = 9;
    g->stat_icon.image = asset_get_image(0, 0, 9);
    g->stat_icon.u0 = 0.0f;
    g->stat_icon.v0 = 0.0f;
    g->stat_icon.u1 = 1.0f;
    g->stat_icon.v1 = 1.0f;
    g->stat_icon.color[0] = 0x80;
    g->stat_icon.color[1] = 0x80;
    g->stat_icon.color[2] = 0x80;
    g->stat_icon.color[3] = 0x80;
    g->stat_icon.x = 0.0f;
    g->stat_icon.y = 0.0f;
    g->stat_icon.w = 48.0f;
    g->stat_icon.h = 48.0f;

    g->stat_sprite.flags = 0x80000;
    g->stat_sprite.draw_count = 0;
    g->stat_sprite.blend = 0;
    g->stat_sprite.group = 1;
    g->stat_sprite.index = 0;
    g->stat_sprite.sub = 0;
    g->stat_sprite.image = asset_get_image(1, 0, 0);
    g->stat_sprite.u0 = 0.0f;
    g->stat_sprite.v0 = 0.0f;
    g->stat_sprite.u1 = 1.0f;
    g->stat_sprite.v1 = 1.0f;
    g->stat_sprite.color[0] = 0x80;
    g->stat_sprite.color[1] = 0x80;
    g->stat_sprite.color[2] = 0x80;
    g->stat_sprite.color[3] = 0x80;
    g->stat_sprite.x = -283.0f;
    g->stat_sprite.y = 130.0f;
    g->stat_sprite.w = 72.0f;
    g->stat_sprite.h = 72.0f;

    g->stat_portrait.s.flags = 0x88000;
    g->stat_portrait.s.draw_count = 0;
    g->stat_portrait.s.blend = 0;
    g->stat_portrait.s.group = 1;
    g->stat_portrait.s.index = 0;
    g->stat_portrait.s.sub = 0;
    g->stat_portrait.s.image = asset_get_image(1, 0, 0);
    g->stat_portrait.s.u0 = 0.2688356f;
    g->stat_portrait.s.v0 = 0.0f;
    g->stat_portrait.s.u1 = 0.7311644f;
    g->stat_portrait.s.v1 = 1.0f;
    g->stat_portrait.s.color[0] = 0x80;
    g->stat_portrait.s.color[1] = 0x80;
    g->stat_portrait.s.color[2] = 0x80;
    g->stat_portrait.s.color[3] = 0;
    g->stat_portrait.s.x = -283.0f;
    g->stat_portrait.s.y = 130.0f;
    g->stat_portrait.s.w = 270.0f;
    g->stat_portrait.s.h = 438.0f;

    g->stat_bar.flags = 0x180000;
    g->stat_bar.draw_count = 0;
    g->stat_bar.blend = 0;
    g->stat_bar.c[0][0] = 0;
    g->stat_bar.c[0][1] = 0x20;
    g->stat_bar.c[0][2] = 0;
    g->stat_bar.c[0][3] = 0x80;
    g->stat_bar.c[1][0] = 0;
    g->stat_bar.c[1][1] = 0x20;
    g->stat_bar.c[1][2] = 0;
    g->stat_bar.c[1][3] = 0x80;
    g->stat_bar.c[2][0] = 0;
    g->stat_bar.c[2][1] = 0x80;
    g->stat_bar.c[2][2] = 0;
    g->stat_bar.c[2][3] = 0x80;
    g->stat_bar.c[3][0] = 0;
    g->stat_bar.c[3][1] = 0x80;
    g->stat_bar.c[3][2] = 0;
    g->stat_bar.c[3][3] = 0x80;
    g->stat_bar.v[0].x = 0.0f;
    g->stat_bar.v[0].y = 0.0f;
    g->stat_bar.v[1].x = 0.0f;
    g->stat_bar.v[1].y = 0.0f;
    g->stat_bar.v[2].x = 0.0f;
    g->stat_bar.v[2].y = 0.0f;
    g->stat_bar.v[3].x = 0.0f;
    g->stat_bar.v[3].y = 0.0f;

    g->stat_trail.flags = 0x30000000;
    g->stat_trail.draw_count = 0;
    g->stat_trail.blend = 1;
    g->stat_trail.width = 0xC;
    g->stat_trail.count = 2;
    g->stat_trail.group = 0;
    g->stat_trail.index = 1;
    g->stat_trail.sub = 5;
    g->stat_trail.tex = (GameTexBuf*) asset_get_image(0, 1, 5);
    g->stat_trail.length = 8.0f;
    g->stat_trail.phase = 0.0f;
    g->stat_trail.u0 = 0.0f;
    g->stat_trail.v0 = 0.0f;
    g->stat_trail.u1 = 0.0f;
    g->stat_trail.v1 = 1.0f;
    g->stat_trail.color.r = 0x80;
    g->stat_trail.color.g = 0x80;
    g->stat_trail.color.b = 0x80;
    g->stat_trail.color.a = 0x80;
    g->stat_trail.pts = g->stat_trail_pts;
    g->stat_trail_pts[0].x = -294.0f;
    g->stat_trail_pts[0].y = -180.0f;
    g->stat_trail_pts[0].z = 0.0f;
    g->stat_trail_pts[1].x = -34.0f;
    g->stat_trail_pts[1].y = -180.0f;
    g->stat_trail_pts[1].z = 0.0f;

    g->stat_trail2.flags = 0x10000000;
    g->stat_trail2.draw_count = 0;
    g->stat_trail2.blend = 1;
    g->stat_trail2.width = 0x30;
    g->stat_trail2.count = 5;
    g->stat_trail2.group = 0;
    g->stat_trail2.index = 1;
    g->stat_trail2.sub = 4;
    g->stat_trail2.tex = (GameTexBuf*) asset_get_image(0, 1, 4);
    g->stat_trail2.length = 8.0f;
    g->stat_trail2.phase = 0.1f;
    g->stat_trail2.u0 = 0.0f;
    g->stat_trail2.v0 = 0.0f;
    g->stat_trail2.u1 = 0.0f;
    g->stat_trail2.v1 = 1.0f;
    g->stat_trail2.color.r = 0x10;
    g->stat_trail2.color.g = 0x80;
    g->stat_trail2.color.b = 0x10;
    g->stat_trail2.color.a = 0x80;
    g->stat_trail2.pts = g->stat_trail2_pts;
    g->stat_trail2_pts[0].x = -16.0f;
    g->stat_trail2_pts[0].y = -158.0f;
    g->stat_trail2_pts[0].z = 0.0f;
    g->stat_trail2_pts[1].x = 44.0f;
    g->stat_trail2_pts[1].y = -158.0f;
    g->stat_trail2_pts[1].z = 0.0f;
    g->stat_trail2_pts[2].x = 44.0f;
    g->stat_trail2_pts[2].y = -114.0f;
    g->stat_trail2_pts[2].z = 0.0f;
    g->stat_trail2_pts[3].x = -16.0f;
    g->stat_trail2_pts[3].y = -114.0f;
    g->stat_trail2_pts[3].z = 0.0f;
    g->stat_trail2_pts[4].x = -16.0f;
    g->stat_trail2_pts[4].y = -158.0f;
    g->stat_trail2_pts[4].z = 0.0f;
}

/* Per-frame update of the status window (unit, base or marshal page): opens, slides and resizes it, then draws the portrait and the page. */
void fn_80013614(void)
{
    MapScene* g = &g_map;
    int fac = 0;

    if (g->sel_side != 2) {
        Formation* f = fn_800A6A88(((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->id >> 4,
                                   ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->id & 0xF);
        if (f != NULL) {
            g_map_units[g->sel_side][g->sel_unit].id = f->marshal;
        }
        fn_800A7124(g_map_units[g->sel_side][g->sel_unit].unk1A);
        if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, 4) && !TestBit(g_map_units[g->sel_side][g->sel_unit].flags, 0)) {
            MapNode* n = (MapNode*) g_map_units[2][g_map_units[g->sel_side][g->sel_unit].base].data;
            if (n->facility_a == 3 || n->facility_b == 3) {
                fac = 1;
            }
            fn_800A70B8(n->type | (((g->sel_side << 4) & 0xFF0) | (fac << 5)));
        }
        fn_800A69F4(g->sel_side, g->sel_unit, -1, 0);
    }
    if (TestBit(g->stat_flags, 9)) {
        if (fn_8002CB6C(&g->stat_anim[0], -280.0f, 29.6f) == 0) {
            g->stat_flags &= ~0x200;
            g->unk5F0 |= 1;
            g->unk8--;
            g->stat_flags &= ~1;
            lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
            g->stat_anim[0] = 16.0f;
            g->stat_anim[1] = 480.0f;
            g->stat_anim[2] = 280.0f;
            g->stat_anim[3] = 162.0f;
            g->stat_side = 0;
            g->stat_mon = 1;
            g->unk5F0 |= 0x4000;
            g->radar_x = 0x10;
            g->radar_y = 0x10;
            g->radar_w = 0x6A;
            g->radar_h = 0x6A;
            g->radar_alpha = 0;
            g->radar_sprite[0].s.color[3] = 0;
            g->radar_sprite[1].s.color[3] = 0;
            g->radar_sprite[2].s.color[3] = 0;
            g->radar_sprite[3].s.color[3] = 0;
            g->radar_sprite[4].s.color[3] = 0;
            g->radar_sprite[0].s.x = -299.0f;
            g->radar_sprite[0].s.y = -219.0f;
            g->radar_sprite[0].s.w = 90.0f;
            g->radar_sprite[0].s.h = 90.0f;
            g->radar_sprite[1].s.w = 8.0f;
            g->radar_sprite[1].s.h = 8.0f;
            g->radar_sprite[2].s.w = 8.0f;
            g->radar_sprite[2].s.h = 8.0f;
            g->radar_sprite[3].s.w = 8.0f;
            g->radar_sprite[3].s.h = 8.0f;
            g->radar_sprite[4].s.w = 16.0f;
            g->radar_sprite[4].s.h = 16.0f;
        }
        g->stat_x = (int) g->stat_anim[0];
        g->stat_y = (int) g->stat_anim[1];
        g->stat_w = (int) g->stat_anim[2];
        g->stat_prog = (int) g->stat_anim[3];
    }
    if (TestBit(g->stat_flags, 10)) {
        if (fn_8002CB6C(&g->stat_anim[1], 302.0f, 17.8f) == 0) {
            g->stat_flags &= ~0x400;
            g->unk8--;
        }
        g->stat_y = (int) g->stat_anim[1];
    }
    if (TestBit(g->stat_flags, 11)) {
        if (fn_8002CBFC(&g->stat_anim[1], 480.0f, 17.8f) == 0) {
            g->stat_flags &= ~0x800;
            g->unk8--;
            g->stat_flags &= ~1;
        }
        g->stat_y = (int) g->stat_anim[1];
    }
    if (TestBit(g->stat_flags, 12)) {
        if (fn_8002CB6C(&g->stat_anim[1], 16.0f, 28.6f) == 0) {
            g->stat_flags &= ~0x1000;
            g->unk8--;
        }
        g->stat_y = (int) g->stat_anim[1];
        g->stat_prog = 0x1D0 - g->stat_y;
    }
    if (TestBit(g->stat_flags, 13)) {
        if (fn_8002CBFC(&g->stat_anim[1], 302.0f, 28.6f) == 0) {
            g->stat_flags &= ~0x2000;
            g->unk8--;
        }
        g->stat_y = (int) g->stat_anim[1];
        g->stat_prog = 0x1D0 - g->stat_y;
    }
    fn_800ACB0C(1, (f32) g->stat_x, (f32) g->stat_y, (f32) g->stat_w, (f32) g->stat_prog, 0x80);
    if (g->stat_y == 0x10) {
        fn_8002CC58(&g->stat_portrait.s.color[3], 0x10, 4);
    } else {
        fn_8002CBC8(&g->stat_portrait.s.color[3], 0, 4);
    }
    if (g->sel_side == 2) {
        g->stat_portrait.s.image = asset_get_image(6, ((MapNode*) g_map_units[2][g->sel_unit].data)->type, 0);
    } else {
        g->stat_portrait.s.image = asset_get_image(5, g_map_units[g->sel_side][g->sel_unit].id, 0);
    }
    g->stat_portrait.s.x = -320.0f + (f32) (g->stat_x + 5);
    g->stat_portrait.s.y = -240.0f + (f32) (g->stat_y + 5);
    fn_8002B1D4(&g->stat_portrait.s);
    g->stat_trail_pts[0].x = -320.0f + (f32) (g->stat_x + 0xA);
    g->stat_trail_pts[1].x = 260.0f + g->stat_trail_pts[0].x;
    if (g->phase == 0xB) {
        fn_80010B28(0x80);
    } else if (g->sel_side == 2) {
        fn_8001236C(0x80);
    } else {
        fn_80011988(0x80);
    }
    fn_80012AF4(0x80);
}


/* The portraits of the status window: the three monsters of a unit (with HP gauges) or the facilities of a base
 * (with build timers), the frames around them, the outline of the selected monster, and the monsters' levels. */
void fn_80012AF4(u8 alpha)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };
    MapUnit* base;
    f32 f;
    int i;
    int j;
    int k;
    u8 v;

    base = &g_map_units[2][g->sel_unit];
    if (g->sel_side == 0 || g->sel_side == 1) {
    {
        f32 y0 = 4.0f + (-240.0f + (f32) (g->stat_y + (g->stat_prog - 0x1E)));
        f32 y1 = 4.0f + y0;
        v = 0;
        j = 0;
        g->stat_bar.v[1].y = g->stat_bar.v[0].y = y0;
        g->stat_bar.v[3].y = g->stat_bar.v[2].y = y1;
        do {
            if (ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, fn_8002CD64(v)).id != MONSTER_NONE) {
                f32 hpm;
                f32 bx;
                f32 len;
                g->stat_sprite.image = asset_get_image(1, ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, fn_8002CD64(v)).id, 0);
                g->stat_sprite.x = -320.0f + (f32) (g->stat_x + j + 0x11);
                g->stat_sprite.y = -240.0f + (f32) (g->stat_y + (g->stat_prog - 0x72));
                fn_8002B1D4(&g->stat_sprite);
                hpm = (f32) ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, fn_8002CD64(v)).stats.hp_max;
                bx = 4.0f + (-320.0f + (f32) (g->stat_x + j + 0xD));
                len = 72.0f * ((f32) ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->monster[fn_8002CD64(v)].stats.hp / hpm);
                g->stat_bar.v[3].x = bx;
                g->stat_bar.v[0].x = bx;
                g->stat_bar.v[2].x = bx + len;
                g->stat_bar.v[1].x = bx + len;
                if (len > 0.0f) {
                    fn_8002B388(&g->stat_bar, NULL);
                }
            }
            fn_800ACB0C(2, (f32) (g->stat_x + j + 0xD), (f32) (g->stat_y + (g->stat_prog - 0x76)), 80.0f, 80.0f, alpha);
            fn_800ACB0C(2, (f32) (g->stat_x + j + 0xD), (f32) (g->stat_y + (g->stat_prog - 0x1E)), 80.0f, 16.0f, alpha);
            v++;
            j += 0x57;
        } while (v < 3);
    }
    } else if (g->sel_side == 2) {
        i = 0;
        j = 0;
        k = 0;
        do {
            switch (MENU_NODE(base)->facility[i]) {
            case 0:
                break;
            case 1:
            case 2: {
                HubBar bar;
                f32 top;
                f32 bot;
                u16 t;
                int ty = g->stat_y;
                int tx = g->stat_x;
                top = 4.0f + (-240.0f + (f32) (ty + 0x1A2));
                bot = 4.0f + top;
                bar.flags = 0x180000;
                bar.draw_count = 0;
                bar.blend = 0;
                bar.c[0][0] = bar.c[1][0] = 0x20;
                bar.c[2][0] = bar.c[3][0] = 0x80;
                bar.c[0][1] = bar.c[0][2] = 0;
                bar.c[0][3] = alpha;
                bar.c[1][1] = bar.c[1][2] = 0;
                bar.c[1][3] = alpha;
                bar.c[2][1] = bar.c[2][2] = 0;
                bar.c[2][3] = alpha;
                bar.c[3][1] = bar.c[3][2] = 0;
                bar.c[3][3] = alpha;
                bar.v[0].x = bar.v[0].y = 0.0f;
                bar.v[1].x = bar.v[1].y = 0.0f;
                bar.v[2].x = bar.v[2].y = 0.0f;
                bar.v[3].x = bar.v[3].y = 0.0f;
                bar.v[1].y = bar.v[0].y = top;
                bar.v[3].y = bar.v[2].y = bot;
                t = MENU_NODE(base)->timer[i];
                if (t <= 0xE10) {
                    f32 len = 72.0f * ((f32) (0xE10 - t) / 3600.0f);
                    f32 bx = 4.0f + (-320.0f + (f32) (tx + j + 0xD));
                    bar.v[3].x = bar.v[0].x = bx;
                    bar.v[2].x = bar.v[1].x = bx + len;
                    if (len > 0.0f) {
                        fn_8002B388(&bar, NULL);
                    }
                }
                fn_800ACB0C(2, (f32) (tx + j + 0xD), (f32) (ty + 0x1A2), 80.0f, 16.0f, alpha);
            }
                /* fallthrough */
            default:
                if (MENU_NODE(base)->timer[i] == 0) {
                    g->stat_sprite.color[2] = g->stat_sprite.color[1] = g->stat_sprite.color[0] = 0x80;
                } else {
                    g->stat_sprite.color[2] = g->stat_sprite.color[1] = g->stat_sprite.color[0] = 0x40;
                }
                g->stat_sprite.image = asset_get_image(6, (u8) (MENU_NODE(base)->facility[i] + 0xA), 0);
                f = -240.0f + (f32) (g->stat_y + (g->stat_prog - 0x72));
                g->stat_sprite.x = -320.0f + (f32) (g->stat_x + j + 0x11);
                g->stat_sprite.y = f;
                fn_8002B1D4(&g->stat_sprite);
                break;
            }
            fn_800ACB0C(2, (f32) (g->stat_x + j + 0xD), (f32) (g->stat_y + (g->stat_prog - 0x76)), 80.0f, 80.0f, alpha);
            i++;
            j += 0x57;
            k += 2;
        } while (i < 2);
        c.b = c.g = c.r = 0x80;
        if ((MENU_NODE(base)->event == 0) && MENU_NODE(base)->facility_a != 6 && MENU_NODE(base)->facility_b != 6) {
            fn_800AC2F0(0, &c, "\x81\x40ＣＬＯＳＥＤ", (f32) (g->stat_x + 0xC3), (f32) (g->stat_y + (g->stat_prog - 0x36)), 12.0f, 12.0f, 4.0f);
            g->stat_sprite.color[2] = g->stat_sprite.color[1] = g->stat_sprite.color[0] = 0x40;
        } else {
            fn_800AC2F0(0, &c, "ＯＮ\x81\x40ＳＡＬＥ！", (f32) (g->stat_x + 0xC3), (f32) (g->stat_y + (g->stat_prog - 0x36)), 12.0f, 12.0f, 4.0f);
            g->stat_sprite.color[2] = g->stat_sprite.color[1] = g->stat_sprite.color[0] = 0x80;
        }
        g->stat_sprite.image = asset_get_image(6, 0xA, 0);
        f = -320.0f + (f32) (g->stat_x + 0xC7);
        g->stat_sprite.w = 56.0f;
        g->stat_sprite.x = f;
        g->stat_sprite.h = 56.0f;
        g->stat_sprite.y = -240.0f + (f32) (g->stat_y + (g->stat_prog - 0x72));
        fn_8002B1D4(&g->stat_sprite);
        fn_800ACB0C(2, (f32) (g->stat_x + 0xC3), (f32) (g->stat_y + (g->stat_prog - 0x76)), 64.0f, 64.0f, alpha);
        g->stat_sprite.color[2] = g->stat_sprite.color[1] = g->stat_sprite.color[0] = 0x80;
        g->stat_sprite.w = 72.0f;
        g->stat_sprite.h = 72.0f;
    }
    if (g->unk8 == 0 && (g->phase == 0xB || g->phase == 0xD)) {
        fn_80026D88(1, g->stat_x + 0xD, g->stat_y + (g->stat_prog - 0x76), 0xFE, 0x50, alpha);
    }
    if (g->unk8 == 0 && g->phase == 0xB) {
        f32 d;
        f32 x0;
        f32 x1;
        if (g->sel_side == 0) {
            g->stat_trail2.color.r = 0x10;
            g->stat_trail2.color.g = 0x80;
            g->stat_trail2.color.b = 0x10;
        } else if (g->sel_side == 1) {
            g->stat_trail2.color.r = 0x80;
            g->stat_trail2.color.g = 0x10;
            g->stat_trail2.color.b = 0x10;
        } else {
            g->stat_trail2.color.r = 0x80;
            g->stat_trail2.color.g = 0x60;
            g->stat_trail2.color.b = 0x10;
        }
        g->stat_trail2_pts[0].y = 108.0f;
        d = 87.0f * (f32) g->stat_mon;
        g->stat_trail2_pts[1].y = 108.0f;
        x0 = -289.0f + d;
        g->stat_trail2_pts[2].y = 184.0f;
        x1 = -213.0f + d;
        g->stat_trail2_pts[3].y = 184.0f;
        g->stat_trail2_pts[0].x = x0;
        g->stat_trail2_pts[1].x = x1;
        g->stat_trail2_pts[2].x = x1;
        g->stat_trail2_pts[3].x = x0;
        g->stat_trail2_pts[4].x = x0;
        g->stat_trail2_pts[4].y = 108.0f;
        fn_8002A048(&g->stat_trail2);
    }
    if (g->sel_side != 2) {
        v = 0;
        j = 0;
        do {
            if (ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, fn_8002CD64(v)).id != MONSTER_NONE) {
                fn_800AC410(0, 0x80, "%2d", (f32) (g->stat_x + j + 0x3F), (f32) (g->stat_y + (g->stat_prog - 0x3A)), 16.0f, 16.0f, 6.0f,
                            ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, fn_8002CD64(v)).stats.level);
            }
            v++;
            j += 0x57;
        } while (v < 3);
    }
}

/* The base status window (the base selected in the selection panel): its name, the empty garrison cells,
 * the garrisoned units, and the comment text, each part appearing as stat_prog grows. */
void fn_8001236C(u8 alpha)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };
    Sprite2D spr;
    f32 ys[7];
    MapUnit* base;
    int i;
    int j;
    int n;
    u8 v;

    i = 0;
    base = &g_map_units[2][g->sel_unit];
    spr.flags = 0x88000;
    spr.draw_count = 0;
    spr.blend = 0;
    spr.u0 = 0.0f;
    spr.v0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.color[0] = 0x80;
    spr.color[1] = 0x80;
    spr.color[2] = 0x80;
    spr.color[3] = alpha;
    spr.w = 56.0f;
    spr.h = 40.0f;
    c.a = d.a = alpha;
    ys[0] = -240.0f + (f32) (g->stat_y + 0x2C);
    ys[1] = -240.0f + (f32) (g->stat_y + 0x52);
    ys[2] = -240.0f + (f32) (g->stat_y + 0x55);
    ys[3] = -240.0f + (f32) (g->stat_y + 0x58);
    ys[4] = -240.0f + (f32) (g->stat_y + 0xC6);
    ys[5] = -240.0f + (f32) (g->stat_y + 0xC9);
    ys[6] = -240.0f + (f32) (g->stat_y + 0xCC);
    do {
        g->stat_trail_pts[0].y = g->stat_trail_pts[1].y = ys[i];
        if (ys[i] < 100.0f) {
            fn_8002A048(&g->stat_trail);
        }
        i++;
    } while (i < 7);
    if (MENU_NODE(base)->owner == 0) {
        d.r = 0x10;
        d.g = 0x80;
        d.b = 0x10;
    } else if (MENU_NODE(base)->owner == 1) {
        d.r = 0x80;
        d.g = 0x10;
        d.b = 0x10;
    } else {
        d.r = 0x80;
        d.g = 0x60;
        d.b = 0x10;
    }
    fn_800ABB5C(0x1E, &d, (f32) (g->stat_x + 0x18), (f32) (g->stat_y + 0x18), 32.0f, 32.0f);
    d.b = d.g = d.r = 0x80;
    fn_8002C8CC(g->stat_x + 0x30, g->stat_y + 0xC, 9, 0x18, &c, g->stage * 8 + g->sel_unit + 0x856);
    if (g->stat_prog >= 0xCE) {
        v = MENU_NODE(base)->type;
        n = 7 - v;
        if (v < 4) {
            n = 4 - v;
        }
        if (v < 7) {
            i = 0;
            j = 0;
            while (i < n) {
                fn_800ABB84(0x3B, (f32) (g->stat_x + j + 0x14), (f32) (g->stat_y + 0x40), 24.0f, 24.0f, alpha);
                j += 0x18;
                i++;
            }
        }
        v = MENU_NODE(base)->unk11;
        j = v * 0x10;
        c.r = j + 0x30;
        c.g = 0x80 - v * 0x18;
        c.b = 0x80 - j;
        fn_8002C8CC(g->stat_x + 0xC0, g->stat_y + 0x32, 3, 0x18, &c, MENU_NODE(base)->unk11 + 0x5B4);
        v = (u8) alpha >> 1;
        i = 0;
        do {
            u8 w;
            if (i < 5 - MENU_NODE(base)->unk11) {
                w = alpha;
                d.b = d.g = d.r = w;
            } else {
                w = v;
                d.b = d.g = d.r = w;
            }
            fn_800ABB5C(0x20, &d, (f32) (g->stat_x + (i % 3 + i / 3) * 0x10 + 0x94), (f32) (g->stat_y + i / 3 * 0x10 + 0x36), 16.0f, 16.0f);
            i++;
        } while (i < 5);
        d.a = alpha;
    }
    if (g->stat_prog >= 0xD2) {
        fn_800AC410(0, alpha, "ＴＥＡＭ", (f32) (g->stat_x + 0x6E), (f32) (g->stat_y + 0x4D), 18.0f, 18.0f, 4.0f);
    }
    if (g->stat_prog >= i / 4 * 0x30 + 0xFE) {
        j = 0;
        while (j < MENU_NODE(base)->garrison_count) {
            if (MENU_NODE(base)->garrison[j] != 0xFF) {
                spr.image = asset_get_image(5, g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[j]].id, 0);
                spr.color[3] = alpha;
                spr.x = -320.0f + (f32) (g->stat_x + j % 4 * 0x40 + 0x11);
                spr.y = -240.0f + (f32) (g->stat_y + j / 4 * 0x30 + 0x64);
                fn_8002B1D4(&spr);
            }
            j++;
        }
        i = 0;
        do {
            fn_800ACB0C(2, (f32) (g->stat_x + i % 4 * 0x40 + 0xD), (f32) (g->stat_y + i / 4 * 0x30 + 0x60), 64.0f, 48.0f, alpha);
            i++;
        } while (i < 8);
    }
    if (g->stat_prog >= 0x14D) {
        fn_800AC410(0, alpha, "ＣＯＭＭＥＮＴ", (f32) (g->stat_x + 0x59), (f32) (g->stat_y + 0xC1), 18.0f, 18.0f, 4.0f);
    }
    c.b = c.g = c.r = 0x60;
    if (g->stat_prog >= 0x1B8) {
        fn_8002C2B0(g->stat_x + 9, g->stat_y + 0xD8, 4, 0xB, 0x18, &c, g->stage * 8 + g->sel_unit + 0x90E);
    }
}

/* The marshal status window: name, move kind, level and experience, the three point bars (battle, life, action,
 * ten pips each) and the affinity icon and ability, each row appearing as stat_prog grows. */
void fn_80011988(u8 alpha)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0 };
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    GXColor shadow = { 0, 0, 0x30, 0 };
    f32 ys[5];
    ArmySlot* a;
    int i;

    c.a = d.a = alpha;
    ys[0] = -240.0f + (f32) (g_map.stat_y + 0x2C);
    ys[1] = -240.0f + (f32) (g_map.stat_y + 0x50);
    ys[2] = -240.0f + (f32) (g_map.stat_y + 0xE2);
    ys[3] = -240.0f + (f32) (g_map.stat_y + 0xE5);
    ys[4] = -240.0f + (f32) (g_map.stat_y + 0xE8);
    for (i = 0; i < 5; i++) {
        g->stat_trail_pts[0].y = g->stat_trail_pts[1].y = ys[i];
        if (ys[i] < 100.0f) {
            fn_8002A048(&g->stat_trail);
        }
    }
    fn_8002C8CC(g->stat_x + 0x30, g->stat_y + 0xC, 6, 0x18, &c, g_map_units[g->sel_side][g->sel_unit].id + 0x172);
    fn_800ABB84(g_map_units[g->sel_side][g->sel_unit].move_kind + 0x44, (f32) (g->stat_x + 0x18), (f32) (g->stat_y + 0x18), 32.0f, 32.0f,
                alpha);
    fn_800ABB84(0x3F, (f32) (g->stat_x + 0xDC), (f32) (g->stat_y + 0x18), 40.0f, 24.0f, alpha);
    fn_800AC410(0, alpha, "%d", (f32) (g->stat_x + 0xF0), (f32) (g->stat_y + 0x10), 20.0f, 20.0f, 6.0f,
                ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal.level);
    if (g->stat_prog >= 0xBA) {
        fn_800ABB84(0x40, (f32) (g->stat_x + 0x34), (f32) (g->stat_y + 0x3C), 48.0f, 24.0f, alpha);
        fn_800AC410(0, alpha, "%d", (f32) (g->stat_x + 0x50), (f32) (g->stat_y + 0x34), 20.0f, 20.0f, 6.0f,
                    ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal.exp);
    }
    if (g->stat_prog >= 0x108) {
        fn_800AC410(0, alpha, "ＢＡＴＴＬＥ\x81\x7CＰ", (f32) (g->stat_x + 0x14), (f32) (g->stat_y + 0x58), 18.0f, 18.0f, 4.0f);
        for (i = 0; i < 10; i++) {
            if (i < ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal_rec->stat_a) {
                d.r = d.g = d.b = 0x80;
            } else {
                d.r = d.g = d.b = 0x40;
            }
            fn_800ABB5C(0x39, &d, (f32) (i % 5 * 0x14 + i / 5 * 0xA + g->stat_x + 0x20), (f32) (g->stat_y + i / 5 * 0x14 + 0x74), 20.0f,
                        20.0f);
        }
    }
    if (g->stat_prog >= 0x108) {
        fn_800AC410(0, alpha, "ＬＩＦＥ\x81\x7CＰ", (f32) (g->stat_x + 0x96), (f32) (g->stat_y + 0x58), 18.0f, 18.0f, 4.0f);
        for (i = 0; i < 10; i++) {
            if (i < ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal_rec->stat_b) {
                d.r = d.g = d.b = 0x80;
            } else {
                d.r = d.g = d.b = 0x40;
            }
            fn_800ABB5C(0x34, &d, (f32) (i % 5 * 0x14 + i / 5 * 0xA + g->stat_x + 0xA2), (f32) (g->stat_y + i / 5 * 0x14 + 0x74), 20.0f,
                        20.0f);
        }
    }
    if (g->stat_prog >= 0x14C) {
        fn_800AC410(0, alpha, "ＡＣＴＩＯＮ\x81\x7CＰ", (f32) (g->stat_x + 0x3C), (f32) (g->stat_y + 0x9C), 18.0f, 18.0f, 4.0f);
        for (i = 0; i < 10; i++) {
            if (i < ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal_rec->stat_c) {
                d.r = d.g = d.b = 0x80;
            } else {
                d.r = d.g = d.b = 0x40;
            }
            fn_800ABB5C(0x38, &d, (f32) (i % 5 * 0x14 + i / 5 * 0xA + g->stat_x + 0x48), (f32) (g->stat_y + i / 5 * 0x14 + 0xB8), 20.0f,
                        20.0f);
        }
    }
    if (g->stat_prog >= 0x166) {
        a = (ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data;
        g->stat_icon.color[0] = a->marshal.aff[0];
        g->stat_icon.color[1] = a->marshal.aff[1];
        g->stat_icon.color[2] = a->marshal.aff[2];
        g->stat_icon.x = -320.0f + (f32) (g->stat_x + 0xCC);
        g->stat_icon.y = -240.0f + (f32) (g->stat_y + 0xA8);
        fn_8002B1D4(&g->stat_icon);
    }
    if (g->unk4 % 30 < 0xF) {
        fn_8002CBC8(&g->stat_icon.color[3], 0x60, 2);
    } else {
        fn_8002CC58(&g->stat_icon.color[3], 0x80, 2);
    }
    if (g->stat_prog >= 0x165) {
        fn_800AC410(0, alpha, "ＡＢＩＬＩＴＹ", (f32) (g->stat_x + 0x59), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f);
    }
    if (g->stat_prog >= 0x182) {
        a = (ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data;
        if (a->marshal_def->ability_level != 0 && a->marshal.level >= a->marshal_def->ability_level) {
            fn_8002C8CC(g->stat_x + 8, g->stat_y + 0xF2, 0xB, 0x18, &c, a->marshal_def->ability + 0x29);
        }
    }
}

/* The monster status window: the move kind, name, the ability / battle arts / item page selected by stat_side,
 * and the numbers (level, experience, HP, attack, defence, energy, rating) with the affinity icon. */
void fn_80010B28(u8 alpha)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0 };
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    GXColor shadow = { 0, 0, 0x30, 0 };
    f32 ys[5];
    ArmySlotMonster* m;
    int i;
    int j;
    int k;
    u32 req;

    m = &((ArmySlot*) g_map_units[g_map.sel_side][g_map.sel_unit].data)->monster[fn_8002CD64(g_map.stat_mon)];
    c.a = d.a = alpha;
    ys[0] = -240.0f + (f32) (g_map.stat_y + 0x2C);
    ys[1] = -240.0f + (f32) (g_map.stat_y + 0x50);
    ys[2] = -240.0f + (f32) (g_map.stat_y + 0xE2);
    ys[3] = -240.0f + (f32) (g_map.stat_y + 0xE5);
    ys[4] = -240.0f + (f32) (g_map.stat_y + 0xE8);
    for (i = 0; i < 5; i++) {
        g->stat_trail_pts[0].y = g->stat_trail_pts[1].y = ys[i];
        if (i > 1) {
            if (g->stat_side == 0) {
                g->stat_trail.color.r = 0x10;
                g->stat_trail.color.g = 0x80;
                g->stat_trail.color.b = 0x10;
            } else if (g->stat_side == 1) {
                g->stat_trail.color.r = 0x80;
                g->stat_trail.color.g = 0x10;
                g->stat_trail.color.b = 0x10;
            } else {
                g->stat_trail.color.r = 0x80;
                g->stat_trail.color.g = 0x60;
                g->stat_trail.color.b = 0x10;
            }
        } else {
            g->stat_trail.color.r = 0x80;
            g->stat_trail.color.g = 0x80;
            g->stat_trail.color.b = 0x80;
        }
        if (g->stat_trail_pts[0].y < 100.0f) {
            fn_8002A048(&g->stat_trail);
        }
        g->stat_trail.color.r = 0x80;
        g->stat_trail.blend = 1;
        g->stat_trail.color.g = 0x80;
        g->stat_trail.color.b = 0x80;
    }
    if (m->id != MONSTER_NONE) {
        fn_800ABB84(m->stats.move_kind + 0x44, (f32) (g->stat_x + 0x18), (f32) (g->stat_y + 0x18), 32.0f, 32.0f, alpha);
        fn_8002C8CC(g->stat_x + 0x30, g->stat_y + 0xC, 9, 0x18, &c, MON_MSG(m->id, m->id + 0xB7));
    }
    if (g->stat_side == 0) {
        fn_800AC410(0, alpha, "ＡＢＩＬＩＴＹ", (f32) (g->stat_x + 0x59), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f);
        if (m->id != MONSTER_NONE) {
            i = 0;
            j = 0;
            k = 0;
            do {
                req = m->def->trait[i].req_level;
                if (req != 0 && m->stats.level >= req) {
                    fn_8002C8CC(g->stat_x + 8, g->stat_y + j + 0xF2, 0xB, 0x18, &c, MON_MSG(m->id, m->id * 3 + i + 0x321));
                }
                i++;
                j += 0x1C;
                k += 4;
            } while (i < 3);
        }
    } else if (g->stat_side == 1) {
        fn_800AC410(0, alpha, "ＢＡＴＴＬＥＡＲＴＳ", (f32) (g->stat_x + 0x3E), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f);
        fn_800ABB84(0x36, (f32) (g->stat_x + 0x14), (f32) (g->stat_y + 0xFE), 24.0f, 24.0f, alpha);
        if (m->id != MONSTER_NONE) {
            req = ((u8*) m->def)[0x26];  /* x64-safe: pointer-free */
            if (req != 0 && m->stats.level >= req) {
                fn_800ABB84(0x35, (f32) (g->stat_x + 0x14), (f32) (g->stat_y + 0x11A), 24.0f, 24.0f, alpha);
            }
            i = 0;
            j = 0;
            do {
                if (i == 0) {
                    req = ((u8*) m->def)[0x22];  /* x64-safe: pointer-free */
                    if (req != 0 && m->stats.level >= req) {
                        d.r = 0x80;
                        d.g = 0x80;
                        d.b = 0x10;
                    } else {
                        d.r = 0x80;
                        d.g = 0x80;
                        d.b = 0x80;
                    }
                    fn_8002C8CC(g->stat_x + 0x20, g->stat_y + j + 0xF2, 0xA, 0x18, &c, MON_MSG(m->id, m->id + 0x1AB));
                } else {
                    d.r = 0x80;
                    d.g = 0x80;
                    d.b = 0x80;
                    req = ((u8*) m->def)[0x26];  /* x64-safe: pointer-free */
                    if (req != 0 && m->stats.level >= req) {
                        fn_8002C8CC(g->stat_x + 0x20, g->stat_y + j + 0xF2, 0xA, 0x18, &c, MON_MSG(m->id, m->id + 0x266));
                    }
                }
                i++;
                j += 0x1C;
            } while (i < 2);
        }
    } else {
        fn_800AC410(0, alpha, "ＩＴＥＭ", (f32) (g->stat_x + 0x74), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f);
        if (m->id != MONSTER_NONE) {
            i = 0;
            j = 0;
            do {
                if (m->stats.skill[i].id != 0xFF) {
                    fn_800ABB84(fn_8002B6D0(m->stats.skill[i].id), (f32) (g->stat_x + 0x14), (f32) (g->stat_y + j + 0xFE), 24.0f, 24.0f, alpha);
                    if (fn_8002B6D0(m->stats.skill[i].id) == 0x41 || fn_8002B6D0(m->stats.skill[i].id) == 0x43) {
                        fn_800AC410(0, alpha, "%d", (f32) (g->stat_x + 0x20), (f32) (g->stat_y + j + 0xF8), 18.0f, 18.0f, 4.0f,
                                    m->stats.skill[i].uses);
                    } else {
                        fn_800AC410(0, alpha, "\x81\x7C", (f32) (g->stat_x + 0x20), (f32) (g->stat_y + j + 0xF8), 18.0f, 18.0f, 4.0f);
                    }
                    fn_8002C8CC(g->stat_x + 0x38, g->stat_y + j + 0xF2, 9, 0x18, &d, m->stats.skill[i].id + 0x552);
                }
                i++;
                j += 0x1C;
            } while (i < 3);
        }
    }
    fn_800ABB84(0x40, (f32) (g->stat_x + 0x34), (f32) (g->stat_y + 0x3C), 48.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        fn_800AC410(0, alpha, "%d", (f32) (g->stat_x + 0x50), (f32) (g->stat_y + 0x34), 20.0f, 20.0f, 6.0f, m->stats.exp);
    }
    fn_800ABB84(0x3F, (f32) (g->stat_x + 0xC8), (f32) (g->stat_y + 0x3C), 40.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        fn_800AC410(0, alpha, "%d", (f32) (g->stat_x + 0xDC), (f32) (g->stat_y + 0x34), 20.0f, 20.0f, 6.0f, m->stats.level);
    }
    fn_800ABB84(0x34, (f32) (g->stat_x + 0x34), (f32) (g->stat_y + 0x64), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        fn_800AC410(0, alpha, "%4d／%4d", (f32) (g->stat_x + 0x44), (f32) (g->stat_y + 0x58), 24.0f, 24.0f, 6.0f, m->stats.hp, m->stats.hp_max);
    }
    fn_800ABB84(0x36, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0x88), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        fn_800AC410(0, alpha, "%4d", (f32) (g->stat_x + 0x30), (f32) (g->stat_y + 0x7C), 24.0f, 24.0f, 6.0f, m->stats.atk);
    }
    fn_800ABB84(0x37, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0xA8), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        fn_800AC410(0, alpha, "%4d", (f32) (g->stat_x + 0x30), (f32) (g->stat_y + 0x9C), 24.0f, 24.0f, 6.0f, m->stats.def);
    }
    fn_800ABB84(0x38, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0xC8), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        fn_800AC410(0, alpha, "%2d", (f32) (g->stat_x + 0x30), (f32) (g->stat_y + 0xBC), 24.0f, 24.0f, 6.0f, m->stats.energy_max);
    }
    fn_800ABB84(0x49, (f32) (g->stat_x + 0xA4), (f32) (g->stat_y + 0x90), 32.0f, 32.0f, alpha);
    if (m->id != MONSTER_NONE) {
        fn_800AC410(0, alpha, "%4d", (f32) (g->stat_x + 0xB8), (f32) (g->stat_y + 0x84), 24.0f, 24.0f, 6.0f, m->stats.rating);
    }
    if (m->id != MONSTER_NONE) {
        fn_800ABB84(m->def->unk0_hi + 0xB, (f32) (g->stat_x + 0xAC), (f32) (g->stat_y + 0xC0), 32.0f, 32.0f, alpha);
        g->stat_icon.color[0] = m->stats.aff[0];
        g->stat_icon.color[1] = m->stats.aff[1];
        g->stat_icon.color[2] = m->stats.aff[2];
        g->stat_icon.x = -320.0f + (f32) (g->stat_x + 0xCC);
        g->stat_icon.y = -240.0f + (f32) (g->stat_y + 0xA8);
        fn_8002B1D4(&g->stat_icon);
        if (g->unk4 % 30 < 0xF) {
            fn_8002CBC8(&g->stat_icon.color[3], 0x60, 2);
            return;
        }
        fn_8002CC58(&g->stat_icon.color[3], 0x80, 2);
    }
}

/* Initialises the unit selection panel: the queue, the panel position and its icons, tag and outline. */
void fn_8001068C(void)
{
    g_map.sel_state = 0;
    g_map.unkA5C = 0;
    g_map.sel_side = 0;
    g_map.sel_unit = 0;
    g_map.sel_alpha = 0;
    g_map.sel_queue[0] = 0;
    g_map.sel_queue[1] = 0;
    g_map.sel_queue[2] = 0;
    g_map.sel_queue[3] = 0;
    g_map.sel_queue[4] = 0;
    g_map.sel_queue[5] = 0;
    g_map.sel_queue[6] = 0;
    g_map.sel_queue[7] = 0;
    g_map.sel_alpha_b = 0x80;
    g_map.sel_count = 0;
    g_map.sel_x = 0x12E;
    g_map.sel_y = 0x48;
    g_map.unkA78 = 0;
    g_map.sel_step = 0;

    g_map.sel_side_icon.flags = 0x80000;
    g_map.sel_side_icon.draw_count = 0;
    g_map.sel_side_icon.blend = 0;
    g_map.sel_side_icon.group = 5;
    g_map.sel_side_icon.index = 0;
    g_map.sel_side_icon.sub = 0;
    g_map.sel_side_icon.image = asset_get_image(5, 0, 0);
    g_map.sel_side_icon.u0 = 0.0f;
    g_map.sel_side_icon.v0 = 0.0f;
    g_map.sel_side_icon.u1 = 1.0f;
    g_map.sel_side_icon.v1 = 1.0f;
    g_map.sel_side_icon.color[0] = 0x80;
    g_map.sel_side_icon.color[1] = 0x80;
    g_map.sel_side_icon.color[2] = 0x80;
    g_map.sel_side_icon.color[3] = 0;
    g_map.sel_side_icon.x = -320.0f + (f32) (g_map.sel_x + 0x50);
    g_map.sel_side_icon.y = -240.0f + (f32) (g_map.sel_y + 0x40);
    g_map.sel_side_icon.w = 128.0f;
    g_map.sel_side_icon.h = 96.0f;

    g_map.sel_unit_icon.flags = 0x80000;
    g_map.sel_unit_icon.draw_count = 0;
    g_map.sel_unit_icon.blend = 0;
    g_map.sel_unit_icon.group = 5;
    g_map.sel_unit_icon.index = 0;
    g_map.sel_unit_icon.sub = 0;
    g_map.sel_unit_icon.image = asset_get_image(5, 0, 0);
    g_map.sel_unit_icon.u0 = 0.0f;
    g_map.sel_unit_icon.v0 = 0.0f;
    g_map.sel_unit_icon.u1 = 1.0f;
    g_map.sel_unit_icon.v1 = 1.0f;
    g_map.sel_unit_icon.color[0] = 0x80;
    g_map.sel_unit_icon.color[1] = 0x80;
    g_map.sel_unit_icon.color[2] = 0x80;
    g_map.sel_unit_icon.color[3] = 0;
    g_map.sel_unit_icon.x = 207.0f;
    g_map.sel_unit_icon.y = -104.0f;
    g_map.sel_unit_icon.w = 80.0f;
    g_map.sel_unit_icon.h = 60.0f;

    g_map.sel_drag.flags = 0x80000;
    g_map.sel_drag.draw_count = 0;
    g_map.sel_drag.blend = 0;
    g_map.sel_drag.group = 5;
    g_map.sel_drag.index = 0;
    g_map.sel_drag.sub = 0;
    g_map.sel_drag.image = asset_get_image(5, 0, 0);
    g_map.sel_drag.u0 = 0.0f;
    g_map.sel_drag.v0 = 0.0f;
    g_map.sel_drag.u1 = 1.0f;
    g_map.sel_drag.v1 = 1.0f;
    g_map.sel_drag.color[0] = 0x80;
    g_map.sel_drag.color[1] = 0x80;
    g_map.sel_drag.color[2] = 0x80;
    g_map.sel_drag.color[3] = 0;
    g_map.sel_drag.x = -320.0f + (f32) (g_map.sel_x + 0x50);
    g_map.sel_drag.y = -240.0f + (f32) (g_map.sel_y + 0x40);
    g_map.sel_drag.w = 128.0f;
    g_map.sel_drag.h = 96.0f;

    g_map.sel_row.flags = 0x80000;
    g_map.sel_row.draw_count = 0;
    g_map.sel_row.blend = 0;
    g_map.sel_row.group = 5;
    g_map.sel_row.index = 0;
    g_map.sel_row.sub = 0;
    g_map.sel_row.image = asset_get_image(5, 0, 0);
    g_map.sel_row.u0 = 0.0f;
    g_map.sel_row.v0 = 0.0f;
    g_map.sel_row.u1 = 1.0f;
    g_map.sel_row.v1 = 1.0f;
    g_map.sel_row.color[0] = 0x80;
    g_map.sel_row.color[1] = 0x80;
    g_map.sel_row.color[2] = 0x80;
    g_map.sel_row.color[3] = 0;
    g_map.sel_row.x = -14.0f;
    g_map.sel_row.y = -156.0f;
    g_map.sel_row.w = 56.0f;
    g_map.sel_row.h = 40.0f;

    g_map.sel_tag.flags = 0x80000;
    g_map.sel_tag.draw_count = 0;
    g_map.sel_tag.blend = 0;
    g_map.sel_tag.group = 0;
    g_map.sel_tag.index = 1;
    g_map.sel_tag.sub = 6;
    g_map.sel_tag.image = asset_get_image(0, 1, 6);
    g_map.sel_tag.u0 = 0.0f;
    g_map.sel_tag.v0 = 0.0f;
    g_map.sel_tag.u1 = 1.0f;
    g_map.sel_tag.v1 = 1.0f;
    g_map.sel_tag.color[0] = 0x80;
    g_map.sel_tag.color[1] = 0x80;
    g_map.sel_tag.color[2] = 0x80;
    g_map.sel_tag.color[3] = 0;
    g_map.sel_tag.x = 208.0f;
    g_map.sel_tag.y = -34.0f;
    g_map.sel_tag.w = 64.0f;
    g_map.sel_tag.h = 24.0f;

    g_map.sel_trail.flags = 0x10000000;
    g_map.sel_trail.draw_count = 0;
    g_map.sel_trail.blend = 1;
    g_map.sel_trail.width = 0x30;
    g_map.sel_trail.count = 5;
    g_map.sel_trail.group = 0;
    g_map.sel_trail.index = 1;
    g_map.sel_trail.sub = 4;
    g_map.sel_trail.tex = (GameTexBuf*) asset_get_image(0, 1, 4);
    g_map.sel_trail.length = 8.0f;
    g_map.sel_trail.phase = 0.1f;
    g_map.sel_trail.u0 = 0.0f;
    g_map.sel_trail.v0 = 0.0f;
    g_map.sel_trail.u1 = 0.0f;
    g_map.sel_trail.v1 = 1.0f;
    g_map.sel_trail.color.r = 0x10;
    g_map.sel_trail.color.g = 0x80;
    g_map.sel_trail.color.b = 0x10;
    g_map.sel_trail.color.a = 0x80;
    g_map.sel_trail.pts = g_map.sel_trail_pts;
    g_map.sel_trail_pts[0].x = -16.0f;
    g_map.sel_trail_pts[0].y = -158.0f;
    g_map.sel_trail_pts[0].z = 0.0f;
    g_map.sel_trail_pts[1].x = 44.0f;
    g_map.sel_trail_pts[1].y = -158.0f;
    g_map.sel_trail_pts[1].z = 0.0f;
    g_map.sel_trail_pts[2].x = 44.0f;
    g_map.sel_trail_pts[2].y = -114.0f;
    g_map.sel_trail_pts[2].z = 0.0f;
    g_map.sel_trail_pts[3].x = -16.0f;
    g_map.sel_trail_pts[3].y = -114.0f;
    g_map.sel_trail_pts[3].z = 0.0f;
    g_map.sel_trail_pts[4].x = -16.0f;
    g_map.sel_trail_pts[4].y = -158.0f;
    g_map.sel_trail_pts[4].z = 0.0f;
}

/* The unit selection panel on the right of the map: the side icon, the rows of the units of one group (with the
 * defeated / selected / headquarters marks), the queue of dragged units, and the two rectangles that mark the
 * selected group and unit. */
void fn_8000F808(void)
{
    MapScene* g = &g_map;
    GXColor col;
    u32 frame;
    f32 d;
    f32 d2;
    int i;
    int j;

    frame = sys_frame_count_get();
    if (TestBit(g->sel_state, 12) && fn_8002CC2C(&g->sel_step, 0x30, 5) == 0) {
        g->sel_state &= ~0x1000;
        g->unk8--;
    }
    if (TestBit(g->sel_state, 13) && fn_8002CB9C(&g->sel_step, 0, 5) == 0) {
        g->sel_state &= ~0x2000;
        g->unk8--;
    }
    if (TestBit(g->sel_state, 14) && fn_8002CC58(&g->sel_alpha, 0x80, 0xD) == 0) {
        g->sel_state &= ~0x4000;
        g->unk8--;
    }
    if (TestBit(g->sel_state, 15) && fn_8002CBC8(&g->sel_alpha, 0, 0xD) == 0) {
        g->sel_state &= ~0x8000;
        g->unk8--;
        g->sel_state &= ~1;
        g->phase = 0;
        g->sel_side = 0;
        g->sel_unit = 0;
        for (i = 0; i < 8; i++) {
            g->sel_queue[i] = 0;
            g_map_units[0][i].flags &= ~0x200;
        }
        g->sel_count = 0;
    }
    if (TestBit(g->sel_state, 20)) {
        fn_8002CB6C(&g->sel_drag.w, 80.0f, 9.6f);
        fn_8002CB6C(&g->sel_drag.h, 60.0f, 7.2f);
        if (fn_8002CBFC(&g->sel_drag.x, 205.0f, 28.6f) == 0) {
            g->sel_state &= ~0x100000;
            g->unk8--;
            g->sel_count++;
        }
    }
    if (frame % 30 > 0xF) {
        fn_8002CBC8(&g->sel_alpha_b, 0x40, 5);
    } else {
        fn_8002CC58(&g->sel_alpha_b, 0x80, 5);
    }
    if (g->sel_side == 0) {
        g->sel_last = g->player_units - 1;
    } else if (g->sel_side == 1) {
        g->sel_last = g->enemy_units - 1;
    } else {
        g->sel_last = g->node_count - 1;
    }
    if (TestBit(g->sel_state, 21)) {
        fn_8002CBFC(&g->sel_drag.w, 128.0f, 9.6f);
        fn_8002CBFC(&g->sel_drag.h, 96.0f, 7.2f);
        if (fn_8002CB6C(&g->sel_drag.x, 62.0f, 28.6f) == 0) {
            g_map_units[0][g->sel_queue[0]].flags &= ~0x200;
            for (i = 0; i < 7; i++) {
                g->sel_queue[i] = g->sel_queue[i + 1];
            }
            g->sel_count--;
            g->sel_state &= ~0x200000;
            g->unk8--;
        }
    }
    if (g->sel_count != 0 && (g->sel_count != 1 || TestBit(g->sel_state, 21) == 0)) {
        for (j = g->sel_count - 1; j > -1; j--) {
            fn_800ACB0C(1, (f32) (j * 2 + 0x208), (f32) (0x83 - j * 3), 90.0f, 70.0f, g->sel_alpha);
        }
        if (TestBit(g->sel_state, 20) || TestBit(g->sel_state, 21)) {
            g->sel_unit_icon.image = asset_get_image(5, g_map_units[0][g->sel_queue[1]].id, 0);
        } else {
            g->sel_unit_icon.image = asset_get_image(5, g_map_units[0][g->sel_queue[0]].id, 0);
        }
        g->sel_unit_icon.color[3] = g->sel_alpha;
        fn_8002B1D4(&g->sel_unit_icon);
    }
    if (g->phase == 2) {
        fn_800ABB84(0x1F, 560.0f, 218.0f, 48.0f, 32.0f, g->sel_alpha);
    }
    if (TestBit(g->sel_state, 20) || TestBit(g->sel_state, 21)) {
        fn_800ACB0C(1, (f32) (s32) (315.0f + g->sel_drag.x), (f32) (s32) (235.0f + g->sel_drag.y), (f32) (s32) (10.0f + g->sel_drag.w),
                    (f32) (s32) (10.0f + g->sel_drag.h), g->sel_alpha);
        g->sel_drag.color[3] = g->sel_alpha;
        g->sel_drag.image = asset_get_image(5, g_map_units[0][g->sel_queue[0]].id, 0);
        fn_8002B1D4(&g->sel_drag);
    }
    fn_800ACB0C(1, (f32) (g->sel_x + 0x4B), (f32) (g->sel_y + 0x3B), 138.0f, 106.0f, g->sel_alpha);
    g->sel_side_icon.color[0] = g->sel_side_icon.color[1] = g->sel_side_icon.color[2] = 0x80;
    g->sel_side_icon.color[3] = g->sel_alpha;
    if (g->sel_side == 2) {
        g->sel_side_icon.image = asset_get_image(6, ((MapNode*) g_map_units[2][g->sel_unit].data)->type, 0);
    } else {
        g->sel_side_icon.image = asset_get_image(5, g_map_units[g->sel_side][g->sel_unit].id, 0);
    }
    fn_8002B1D4(&g->sel_side_icon);
    if (TestBit(g->unk5F0, 0)) {
        g->outline.color.a = g->sel_alpha;
        if (g->phase != 0xA) {
            if (TestBit(g_map_units[g_map.sel_side][g_map.sel_unit].flags, 4) == 0) {
                MapUnit* u = &g_map_units[g->sel_side][g->sel_unit];
                f32 py = -84.0f + u->z / 10.7f;
                f32 px;
                g->outline_pts[6].y = py;
                g->outline_pts[0].y = py;
                px = -164.0f + u->x / 10.7f;
                g->outline_pts[6].x = px;
                g->outline_pts[0].x = px;
            } else {
                g->outline_pts[6].x = 54.0f;
                g->outline_pts[0].x = 54.0f;
                g->outline_pts[6].y = -106.0f;
                g->outline_pts[0].y = -106.0f;
            }
            fn_8002A048(&g->outline);
        }
    }
    for (i = 0; i < 3; i++) {
        fn_800ACB0C(1, (f32) (i * g->sel_step + 0x17A), 72.0f, 48.0f, 48.0f, g->sel_alpha);
        if (i == 0) {
            col.r = 0x10;
            col.g = 0x80;
        } else if (i == 1) {
            col.r = 0x80;
            col.g = 0x10;
        } else {
            col.r = 0x80;
            col.g = 0x60;
        }
        col.b = 0x10;
        col.a = g->sel_alpha;
        fn_800ABB5C(i + 0x1C, &col, (f32) (i * g->sel_step + 0x192), 96.0f, 32.0f, 32.0f);
    }
    g->sel_row.color[3] = g->sel_alpha;
    for (i = 0; i < g->sel_last + 1; i++) {
        fn_800ACB0C(1, 302.0f, (f32) (i * g->sel_step + 0x50), 64.0f, 48.0f, g->sel_alpha);
        g->sel_row.y = -156.0f + (f32) (i * g->sel_step);
        if (g->sel_side == 2) {
            g->sel_row.image = asset_get_image(6, ((MapNode*) g_map_units[2][i].data)->type, 0);
        } else {
            g->sel_row.image = asset_get_image(5, g_map_units[g->sel_side][i].id, 0);
        }
        if (TestBit(g_map_units[g->sel_side][i].flags, 9)) {
            g->sel_row.color[1] = 0x80;
            g->sel_row.color[0] = g->sel_alpha_b;
            g->sel_row.color[2] = g->sel_alpha_b;
            fn_8002B1D4(&g->sel_row);
            col.r = 0x10;
            col.g = 0x80;
            col.b = 0x10;
            col.a = g->sel_alpha;
            fn_800AC2F0(0, &col, "\x82r", 306.0f, (f32) (i * g->sel_step + 0x54), 18.0f, 18.0f, 4.0f);
        } else if (TestBit(g_map_units[g->sel_side][i].flags, 4)) {
            g->sel_row.color[0] = 0x80;
            g->sel_row.color[1] = g->sel_alpha_b;
            g->sel_row.color[2] = g->sel_alpha_b;
            fn_8002B1D4(&g->sel_row);
            col.r = 0x80;
            col.g = 0x10;
            col.b = 0x10;
            col.a = g->sel_alpha;
            fn_800AC2F0(0, &col, "\x82w", 306.0f, (f32) (i * g->sel_step + 0x54), 56.0f, 40.0f, 4.0f);
        } else if (TestBit(g_map_units[g->sel_side][i].flags, 0) == 0) {
            g->sel_row.color[0] = 0x40;
            g->sel_row.color[1] = 0x40;
            g->sel_row.color[2] = 0x40;
            fn_8002B1D4(&g->sel_row);
        } else {
            g->sel_row.color[0] = g->sel_row.color[1] = g->sel_row.color[2] = 0x80;
            fn_8002B1D4(&g->sel_row);
        }
        if (g->sel_side == 2) {
            if (i == g->hq_player) {
                col.r = 0x10;
                col.g = 0x80;
                col.b = 0x10;
                col.a = g->sel_alpha;
                fn_800AC2F0(0, &col, "\x82q", 306.0f, (f32) (i * g->sel_step + 0x54), 18.0f, 18.0f, 4.0f);
            } else if (i == g->hq_enemy) {
                col.r = 0x80;
                col.g = 0x10;
                col.b = 0x10;
                col.a = g->sel_alpha;
                fn_800AC2F0(0, &col, "\x82q", 306.0f, (f32) (i * g->sel_step + 0x54), 18.0f, 18.0f, 4.0f);
            }
        }
    }
    if (g->unk8 == 0 && (g->phase == 0 || (u32) (g->phase - 1) <= 1U || g->phase == 0xA)) {
        fn_80026D88(1, 0x17A, 0x48, 0x90, 0x30, g->sel_alpha);
        fn_80026D88(0, 0x12E, 0x50, 0x40, (g->sel_last + 1) * 0x30, g->sel_alpha);
    }
    if (g->unk8 == 0 && g->phase != 0xB) {
        g->sel_trail.color.a = g->sel_alpha;
        if (g->sel_side == 0) {
            g->sel_trail.color.r = 0x10;
            g->sel_trail.color.g = 0x80;
            g->sel_trail.color.b = 0x10;
        } else if (g->sel_side == 1) {
            g->sel_trail.color.r = 0x80;
            g->sel_trail.color.g = 0x10;
            g->sel_trail.color.b = 0x10;
        } else {
            g->sel_trail.color.r = 0x80;
            g->sel_trail.color.g = 0x60;
            g->sel_trail.color.b = 0x10;
        }
        g->sel_trail_pts[0].y = -166.0f;
        d = 48.0f * (f32) g->sel_side;
        g->sel_trail_pts[1].y = -166.0f;
        g->sel_trail_pts[2].y = -122.0f;
        g->sel_trail_pts[3].y = -122.0f;
        g->sel_trail_pts[0].x = 60.0f + d;
        g->sel_trail_pts[1].x = 104.0f + d;
        g->sel_trail_pts[2].x = 104.0f + d;
        g->sel_trail_pts[3].x = 60.0f + d;
        g->sel_trail_pts[4].x = 60.0f + d;
        g->sel_trail_pts[4].y = -166.0f;
        fn_8002A048(&g->sel_trail);
        g->sel_trail_pts[0].x = -16.0f;
        d2 = 48.0f * (f32) g->sel_unit;
        g->sel_trail_pts[1].x = 44.0f;
        g->sel_trail_pts[2].x = 44.0f;
        g->sel_trail_pts[3].x = -16.0f;
        g->sel_trail_pts[4].x = -16.0f;
        g->sel_trail_pts[0].y = -158.0f + d2;
        g->sel_trail_pts[1].y = -158.0f + d2;
        g->sel_trail_pts[2].y = -114.0f + d2;
        g->sel_trail_pts[3].y = -114.0f + d2;
        g->sel_trail_pts[4].y = -158.0f + d2;
        fn_8002A048(&g->sel_trail);
    }
    for (i = 0; i < g->sel_count; i++) {
    }
}

/* Initialises the unit info window and its info box rectangle. */
void fn_8000F748(void)
{
    g_map.info_state = 0;
    g_map.info_timer = 0;
    g_map.info_flags = 0;
    g_map.info_kind = 2;
    g_map.tip_mon = 1;
    g_map.tip_skill = 0;
    g_map.info_mon = 1;
    g_map.info_alpha = 0;
    g_map.info_x = 0x10;
    g_map.info_y = 0x10;
    g_map.info_w = 0x118;
    g_map.info_h = 0x1C0;
    g_map.tip_x = 0x130;
    g_map.tip_y = 0x58;
    g_map.tip_w = 0x140;
    g_map.tip_h = 0x9C;
    g_map.tip_alpha = 0;
    fn_80029CB4(&g_map.info_cursor, 0x76, 0x15E, 0x4C, 0x4C);
    g_map.info_cursor.trail.blend = 1;
}

/* The unit info window of the map (opened on a unit): the unit page with its monsters, the skill rows
 * with their uses, the frame and the info box (fn_8000E704). Phases 0xB..0x16 select what is shown. */
void fn_8000EEA4(void)
{
    MapScene* g = &g_map;
    GXColor col = { 0x80, 0x80, 0x80, 0 };
    GXColor icon_col = { 0x80, 0x80, 0x80, 0 };
    u32 frame;
    ArmySlot* a;
    HudMonView* mv;
    int mon;
    int page;
    u8 i;
    int y;
    int x;

    frame = sys_frame_count_get();
    if (TestBit(g->info_state, 14) && fn_8002CC58(&g->info_alpha, 0x80, 0x20) == 0) {
        g->info_state &= ~0x4000;
        g->unk8--;
        g->info_state |= 0x80000;
    }
    if (TestBit(g->info_state, 15) && fn_8002CBC8(&g->info_alpha, 0, 0x20) == 0) {
        g->info_state &= ~0x8000;
        g->info_state &= ~1;
        g->unk8--;
    }
    if (TestBit(g->info_state, 19)) {
        fn_80029CB4(&g->info_cursor, g->info_x + 0x66, g->info_y + 0x14E, 0x4C, 0x4C);
        g->info_cursor.trail.blend = 1;
        g->info_cursor.trail.color.a = 0;
        g->info_state &= ~0x80000;
    }
    fn_800A7124(g_map_units[g->unk30][g->unk31].unk1A);
    a = fn_800A69F4(g->unk30, g->unk31, -1, 0);
    if (g->phase == 0xE) {
        if (g->info_timer != 0) {
            g->info_timer--;
        }
        if (g->info_timer == 0) {
            snd_play(0x9001);
            g->info_cursor.flags |= 2;
            g->info_cursor.ix = g->info_cursor.jx;
            g->info_cursor.iy = g->info_cursor.jy;
            g->info_cursor.iw = g->info_cursor.jw;
            g->info_cursor.ih = g->info_cursor.jh;
            g->unk8++;
            g->info_flags = 0;
            lbl_80190CF4[1 - lbl_80190DA4].flags |= 0x80000000;
            g->phase = 0xC;
        }
    }
    if (g->phase >= 0xB) {
        if (g->tip_mon == 0) {
            mon = 1;
        } else if (g->tip_mon == 1) {
            mon = 0;
        } else {
            mon = g->tip_mon;
        }
    } else {
        mon = 3;
    }
    if ((u32) (g->phase - 0xC) <= 1U || g->phase == 0xE) {
        if (g->info_kind == 2) {
            page = 3;
        }
    } else {
        page = g->info_kind;
    }
    if (g->phase == 0xD || g->phase == 0xE) {
        fn_800293D0(a, g->info_x, g->info_y, fn_8002CD64(g->info_mon), page, g->info_alpha);
    } else {
        fn_800293D0(a, g->info_x, g->info_y, mon, page, g->info_alpha);
    }
    if (page == 3) {
        col.a = g->info_alpha;
        icon_col.a = g->info_alpha;
        i = 0;
        y = 0;
        mv = (HudMonView*) ((u8*) a + mon * sizeof(ArmySlotMonster));
        do {
            if (mv->m.stats.skill[i].id != 0xFF) {
                if (TestBit(g->info_flags, i)) {
                    col.r = 0x40;
                    col.g = 0x80;
                    col.b = 0x40;
                } else {
                    int ok = fn_80009274(g->unk31, g->tip_mon, i);
                    if (ok == 0) {
                        col.b = col.g = col.r = 0x40;
                    } else {
                        col.b = col.g = col.r = 0x80;
                    }
                }
                fn_800ABB5C(fn_8002B6D0(mv->m.stats.skill[i].id), &col, (f32) (g->info_x + 0x14), (f32) (g->info_y + y + 0xFE), 24.0f, 24.0f);
                if (fn_8002B6D0(mv->m.stats.skill[i].id) == 0x41 || fn_8002B6D0(mv->m.stats.skill[i].id) == 0x43) {
                    fn_800AC2F0(0, &col, "%d", (f32) (g->info_x + 0x20), (f32) (g->info_y + y + 0xF8), 18.0f, 18.0f, 4.0f,
                                mv->m.stats.skill[i].uses);
                } else {
                    fn_800AC2F0(0, &col, "\x81\x7C", (f32) (g->info_x + 0x20), (f32) (g->info_y + y + 0xF8), 18.0f, 18.0f, 4.0f);
                }
                fn_8002C8CC(g->info_x + 0x38, g->info_y + y + 0xF2, 9, 0x18, &col, mv->m.stats.skill[i].id + 0x552);
            }
            i++;
            y += 0x1C;
        } while (i < 3);
        if (frame % 30 > 0xF) {
            fn_8002CBC8(&g->info_alpha_b, 0x40, 5);
        } else {
            fn_8002CC58(&g->info_alpha_b, 0x80, 5);
        }
        i = 0;
        x = 0;
        do {
            fn_80026BBC(2, 1, ARMY_MON(a, fn_8002CD64(i)).id, g->info_x + x + 0xD, g->info_y + (g->info_h - 0x76), 0x50, 0x50,
                        &icon_col);
            i++;
            x += 0x57;
        } while (i < 3);
    }
    fn_8000E704();
    if (g->phase == 0xB || g->phase == 0xD) {
        fn_80026D88(1, g->info_x + 0xD, g->info_y + (g->info_h - 0x76), 0xFE, 0x50, g->info_alpha);
    }
    if (g->phase == 0xC || g->phase == 0x15 || g->phase == 0x16) {
        fn_80026D88(0, g->info_x + 8, g->info_y + 0xF2, 0x18, 0x50, g->info_alpha);
    }
    if (TestBit(g->info_cursor.flags, 1)) {
        if (g->phase == 0xB) {
            g->info_cursor.jw = 0x4C;
            g->info_cursor.jy = g->info_y + 0x14E;
            g->info_cursor.jx = g->info_x + g->tip_mon * 0x57 + 0xF;
            g->info_cursor.jh = 0x4C;
        }
        if (g->phase == 0xC) {
            g->info_cursor.jw = 0x108;
            g->info_cursor.jx = g->info_x + 8;
            g->info_cursor.jy = g->info_y + g->tip_skill * 0x1C + 0xF2;
            g->info_cursor.jh = 0x18;
        }
        if (g->phase == 0xD) {
            g->info_cursor.jw = 0x4C;
            g->info_cursor.jy = g->info_y + 0x14E;
            g->info_cursor.jx = g->info_x + g->info_mon * 0x57 + 0xF;
            g->info_cursor.jh = 0x4C;
        }
        if (g->phase == 0x15) {
            g->info_cursor.jw = 0x108;
            g->info_cursor.jx = g->info_x + 8;
            g->info_cursor.jy = g->info_y + g->tip_skill * 0x1C + 0xF2;
            g->info_cursor.jh = 0x18;
        }
        if (g->phase == 0x16) {
            g->info_cursor.jw = 0x108;
            g->info_cursor.jx = g->info_x + 8;
            g->info_cursor.jy = g->info_y + g->tip_skill * 0x1C + 0xF2;
            g->info_cursor.jh = 0x18;
        }
        if (fn_800088DC(&g->info_cursor) == 0) {
            g->info_cursor.flags &= ~2;
            g->unk8--;
        }
    } else if (g->phase == 0xB || (u32) (g->phase - 0xC) <= 1U || (u32) (g->phase - 0x14) <= 1U || g->phase == 0x16) {
        fn_8002CC58(&g->info_cursor.trail.color.a, 0x80, 0x10);
    } else {
        fn_8002CBC8(&g->info_cursor.trail.color.a, 0, 0x10);
    }
    if (g->unk30 == 0) {
        g->info_cursor.trail.color.r = 0x10;
        g->info_cursor.trail.color.g = 0x80;
        g->info_cursor.trail.color.b = 0x10;
    } else if (g->unk30 == 1) {
        g->info_cursor.trail.color.r = 0x80;
        g->info_cursor.trail.color.g = 0x10;
        g->info_cursor.trail.color.b = 0x10;
    }
    if (g->info_cursor.trail.color.a > g->info_alpha) {
        g->info_cursor.trail.color.a = g->info_alpha;
    }
    fn_80029C1C(&g->info_cursor);
}

/* The info box of the hovered unit: the marshal ability (phase 0xA), a monster skill (0xC), a monster trait
 * (0x15) and the two attribute lines of a monster (0x16). The box fades out when the row has nothing to show. */
void fn_8000E704(void)
{
    MapScene* g = &g_map;
    GXColor name_col = { 0x80, 0x80, 0x80, 0 };
    GXColor desc_col = { 0x60, 0x60, 0x60, 0 };
    ArmySlot* a;
    u32 req;

    fn_800ACB0C(1, 304.0f, 88.0f, 320.0f, 156.0f, g_map.tip_alpha);
    if (g->phase == 0xA) {
        a = (ArmySlot*) g_map_units[g->unk30][g->unk31].data;
        if (a->marshal_def->ability_level != 0 && a->marshal.level >= a->marshal_def->ability_level) {
            fn_8002CC58(&g->tip_alpha, 0x80, 0x10);
            name_col.a = desc_col.a = g->tip_alpha;
            fn_8002C8CC(g->tip_x + 0x18, g->tip_y + 0xC, 0xB, 0x18, &name_col, a->marshal_def->ability + 0x29);
            fn_8002C2B0(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col, a->marshal_def->ability + 0x814);
            return;
        }
        fn_8002CBC8(&g->tip_alpha, 0, 0x10);
        return;
    }
    if (g->phase == 0xC) {
        a = (ArmySlot*) g_map_units[g->unk30][g->unk31].data;
        if (a->monster[fn_8002CD64(g->tip_mon)].stats.skill[g->tip_skill].id < 0x3D) {
            fn_8002CC58(&g->tip_alpha, 0x80, 0x10);
            name_col.a = desc_col.a = g->tip_alpha;
            fn_800ABB5C(fn_8002B6D0(a->monster[fn_8002CD64(g->tip_mon)].stats.skill[g->tip_skill].id), &name_col,
                        (f32) (g->tip_x + 0x19), (f32) (g->tip_y + 0x19), 26.0f, 26.0f);
            fn_8002C8CC(g->tip_x + 0x26, g->tip_y + 0xC, 9, 0x1A, &name_col,
                        a->monster[fn_8002CD64(g->tip_mon)].stats.skill[g->tip_skill].id + 0x552);
            fn_8002C2B0(g->tip_x + 0xC, g->tip_y + 0x2C, 5, 0xF, 0x14, &desc_col,
                        a->monster[fn_8002CD64(g->tip_mon)].stats.skill[g->tip_skill].id + 0x819);
            return;
        }
        fn_8002CBC8(&g->tip_alpha, 0, 0x10);
        return;
    }
    if (g->phase == 0x15) {
        a = (ArmySlot*) g_map_units[g->unk30][g->unk31].data;
        if (a->monster[fn_8002CD64(g->tip_mon)].id < MONSTER_NONE) {
            if (a->monster[fn_8002CD64(g->tip_mon)].def->trait[g->tip_skill].req_level != 0) {
                req = a->monster[fn_8002CD64(g->tip_mon)].def->trait[g->tip_skill].req_level;
                if (a->monster[fn_8002CD64(g->tip_mon)].stats.level >= req) {
                    fn_8002CC58(&g->tip_alpha, 0x80, 0x10);
                    name_col.a = desc_col.a = g->tip_alpha;
                    fn_8002C8CC(g->tip_x + 0x18, g->tip_y + 0xC, 0xB, 0x18, &name_col,
                                MON_MSG(a->monster[fn_8002CD64(g->tip_mon)].id, a->monster[fn_8002CD64(g->tip_mon)].id * 3 + (g->tip_skill + 0x321)));
                    fn_8002C2B0(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col,
                                a->monster[fn_8002CD64(g->tip_mon)].def->trait[g->tip_skill].kind + 0x7FE);
                    return;
                }
            }
            fn_8002CBC8(&g->tip_alpha, 0, 0x10);
            return;
        }
        fn_8002CBC8(&g->tip_alpha, 0, 0x10);
        return;
    }
    if (g->phase == 0x16) {
        a = (ArmySlot*) g_map_units[g->unk30][g->unk31].data;
        if (a->monster[fn_8002CD64(g->tip_mon)].id < MONSTER_NONE) {
            if (g->tip_skill == 0) {
                if (((u8*) a->monster[fn_8002CD64(g->tip_mon)].def)[0x22] != 0) {  /* x64-safe: pointer-free */
                    req = ((u8*) a->monster[fn_8002CD64(g->tip_mon)].def)[0x22];  /* x64-safe: pointer-free */
                    if (a->monster[fn_8002CD64(g->tip_mon)].stats.level >= req) {
                        fn_8002CC58(&g->tip_alpha, 0x80, 0x10);
                        name_col.a = desc_col.a = g->tip_alpha;
                        fn_800ABB84(0x36, (f32) (g->tip_x + 0x18), (f32) (g->tip_y + 0x18), 24.0f, 24.0f, g->tip_alpha);
                        fn_8002C8CC(g->tip_x + 0x24, g->tip_y + 0xC, 0xA, 0x18, &name_col,
                                    MON_MSG(a->monster[fn_8002CD64(g->tip_mon)].id, a->monster[fn_8002CD64(g->tip_mon)].id + 0x1AB));
                        fn_8002C2B0(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col,
                                    MON_MSG(a->monster[fn_8002CD64(g->tip_mon)].id, a->monster[fn_8002CD64(g->tip_mon)].id + 0x690));
                        return;
                    }
                }
                fn_8002CBC8(&g->tip_alpha, 0, 0x10);
                return;
            }
            if (g->tip_skill == 1) {
                if (((u8*) a->monster[fn_8002CD64(g->tip_mon)].def)[0x26] != 0) {  /* x64-safe: pointer-free */
                    req = ((u8*) a->monster[fn_8002CD64(g->tip_mon)].def)[0x26];  /* x64-safe: pointer-free */
                    if (a->monster[fn_8002CD64(g->tip_mon)].stats.level >= req) {
                        fn_8002CC58(&g->tip_alpha, 0x80, 0x10);
                        name_col.a = desc_col.a = g->tip_alpha;
                        fn_800ABB84(0x35, (f32) (g->tip_x + 0x18), (f32) (g->tip_y + 0x18), 24.0f, 24.0f, g->tip_alpha);
                        fn_8002C8CC(g->tip_x + 0x20, g->tip_y + 0xC, 0xA, 0x18, &name_col,
                                    MON_MSG(a->monster[fn_8002CD64(g->tip_mon)].id, a->monster[fn_8002CD64(g->tip_mon)].id + 0x266));
                        fn_8002C2B0(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col,
                                    MON_MSG(a->monster[fn_8002CD64(g->tip_mon)].id, a->monster[fn_8002CD64(g->tip_mon)].id + 0x747));
                        return;
                    }
                }
                fn_8002CBC8(&g->tip_alpha, 0, 0x10);
                return;
            }
            fn_8002CBC8(&g->tip_alpha, 0, 0x10);
            return;
        }
        fn_8002CBC8(&g->tip_alpha, 0, 0x10);
        return;
    }
    fn_8002CBC8(&g->tip_alpha, 0, 0x10);
}

/* Builds the outline ribbon of the menu: a trail through seven points around a rectangle. */
void fn_8000E5C8(void)
{
    g_map.outline.flags = 0x10000000;
    g_map.outline.draw_count = 0;
    g_map.outline.blend = 0;
    g_map.outline.width = 0x30;
    g_map.outline.count = 7;
    g_map.outline.group = 0;
    g_map.outline.index = 1;
    g_map.outline.sub = 4;
    g_map.outline.tex = (GameTexBuf*) asset_get_image(0, 1, 4);
    g_map.outline.length = 8.0f;
    g_map.outline.phase = 0.1f;
    g_map.outline.u0 = 0.0f;
    g_map.outline.v0 = 0.0f;
    g_map.outline.u1 = 0.0f;
    g_map.outline.v1 = 10.0f;
    g_map.outline.color.r = 0x80;
    g_map.outline.color.g = 0x60;
    g_map.outline.color.b = 0x10;
    g_map.outline.color.a = 0x80;
    g_map.outline.pts = g_map.outline_pts;
    g_map.outline_pts[0].x = 54.0f;
    g_map.outline_pts[0].y = -100.0f;
    g_map.outline_pts[0].z = 0.0f;
    g_map.outline_pts[1].x = 54.0f;
    g_map.outline_pts[1].y = -112.0f;
    g_map.outline_pts[1].z = 0.0f;
    g_map.outline_pts[2].x = 198.0f;
    g_map.outline_pts[2].y = -112.0f;
    g_map.outline_pts[2].z = 0.0f;
    g_map.outline_pts[3].x = 198.0f;
    g_map.outline_pts[3].y = 0.0f;
    g_map.outline_pts[3].z = 0.0f;
    g_map.outline_pts[4].x = 54.0f;
    g_map.outline_pts[4].y = 0.0f;
    g_map.outline_pts[4].z = 0.0f;
    g_map.outline_pts[5].x = 54.0f;
    g_map.outline_pts[5].y = -102.0f;
    g_map.outline_pts[5].z = 0.0f;
    g_map.outline_pts[6].x = 54.0f;
    g_map.outline_pts[6].y = -100.0f;
    g_map.outline_pts[6].z = 0.0f;
}

/* Initialises the menu state, the list and window rectangles and the HUD widgets of the base menu
 * (the ribbon under the list header, the unit icon, the portrait, the menu sprite and the gauge bar). */
void fn_8000E210(void)
{
    MapScene* g = &g_map;

    g_map.menu_state = 0;
    g_map.unkC38 = 0;
    g_map.menu_flags = 0;
    g_map.menu_kind = 0;
    g_map.menu_slot = 0;
    g_map.unkC47 = 0;
    g_map.menu_mon = 1;
    g_map.list_alpha = 0;
    g_map.menu_alpha_a = 0;
    g_map.menu_alpha_b = 0;
    g_map.menu_alpha_c = 0;
    g_map.menu_alpha_d = 0;
    g_map.list_alpha_b = 0x80;
    g_map.list_x = -0x118;
    g_map.list_y = 0x10;
    g_map.list_w = 0x118;
    g_map.list_h = 0x1C0;
    g_map.list_anim = -280.0f;
    g_map.unkC64[0] = 16.0f;
    g_map.unkC64[1] = 280.0f;
    g_map.unkC64[2] = 448.0f;
    g_map.win_x = -0x118;
    g_map.win_y = 0x58;
    g_map.win_w = 0x88;
    g_map.win_h = 0x9C;
    g_map.unkC80 = -280.0f;
    g_map.unkC84 = 88.0f;
    g_map.win_anim_x = 136.0f;
    g_map.win_anim_y = 156.0f;

    g_map.trail.flags = 0x30000000;
    g_map.trail.draw_count = 0;
    g_map.trail.blend = 1;
    g_map.trail.width = 0xC;
    g_map.trail.count = 2;
    g_map.trail.group = 0;
    g_map.trail.index = 1;
    g_map.trail.sub = 5;
    g_map.trail.tex = (GameTexBuf*) asset_get_image(0, 1, 5);
    g_map.trail.length = 8.0f;
    g_map.trail.phase = 0.0f;
    g_map.trail.u0 = 0.0f;
    g_map.trail.v0 = 0.0f;
    g_map.trail.u1 = 0.0f;
    g_map.trail.v1 = 1.0f;
    g_map.trail.color.r = 0x80;
    g_map.trail.color.g = 0x80;
    g_map.trail.color.b = 0x80;
    g_map.trail.color.a = 0x80;
    g_map.trail.pts = g_map.trail_pts;
    g_map.trail_pts[0].x = -294.0f;
    g_map.trail_pts[0].y = -180.0f;
    g_map.trail_pts[0].z = 0.0f;
    g_map.trail_pts[1].x = -34.0f;
    g_map.trail_pts[1].y = -180.0f;
    g_map.trail_pts[1].z = 0.0f;
    fn_80029CB4(&g_map.cursor, g_map.win_x + 8, g_map.win_y + 8, 0x78, 0x18);

    g_map.unit_icon.flags = 0x80000;
    g_map.unit_icon.draw_count = 0;
    g_map.unit_icon.blend = 0;
    g_map.unit_icon.group = 5;
    g_map.unit_icon.index = 0;
    g_map.unit_icon.sub = 0;
    g_map.unit_icon.image = asset_get_image(5, 0, 0);
    g_map.unit_icon.u0 = 0.0f;
    g_map.unit_icon.v0 = 0.0f;
    g_map.unit_icon.u1 = 1.0f;
    g_map.unit_icon.v1 = 1.0f;
    g_map.unit_icon.color[0] = 0x80;
    g_map.unit_icon.color[1] = 0x80;
    g_map.unit_icon.color[2] = 0x80;
    g_map.unit_icon.color[3] = 0x80;
    g_map.unit_icon.w = 56.0f;
    g_map.unit_icon.h = 40.0f;

    g_map.portrait.flags = 0x80000;
    g_map.portrait.draw_count = 0;
    g_map.portrait.blend = 0;
    g_map.portrait.group = 1;
    g_map.portrait.index = 0;
    g_map.portrait.sub = 0;
    g_map.portrait.image = asset_get_image(1, 0, 0);
    g_map.portrait.u0 = 0.0f;
    g_map.portrait.v0 = 0.0f;
    g_map.portrait.u1 = 1.0f;
    g_map.portrait.v1 = 1.0f;
    g_map.portrait.color[0] = 0x80;
    g_map.portrait.color[1] = 0x80;
    g_map.portrait.color[2] = 0x80;
    g_map.portrait.color[3] = 0x80;
    g_map.portrait.x = -283.0f;
    g_map.portrait.y = 130.0f;
    g_map.portrait.w = 76.0f;
    g_map.portrait.h = 76.0f;

    g_map.menu_sprite.flags = 0x80000;
    g_map.menu_sprite.draw_count = 0;
    g_map.menu_sprite.blend = 0;
    g_map.menu_sprite.group = 1;
    g_map.menu_sprite.index = 0;
    g_map.menu_sprite.sub = 0;
    g_map.menu_sprite.image = asset_get_image(1, 0, 0);
    g_map.menu_sprite.u0 = 0.0f;
    g_map.menu_sprite.v0 = 0.0f;
    g_map.menu_sprite.u1 = 1.0f;
    g_map.menu_sprite.v1 = 1.0f;
    g_map.menu_sprite.color[0] = 0x80;
    g_map.menu_sprite.color[1] = 0x80;
    g_map.menu_sprite.color[2] = 0x80;
    g_map.menu_sprite.color[3] = 0x80;
    g_map.menu_sprite.w = 56.0f;
    g_map.menu_sprite.h = 56.0f;

    g_map.hp_bar.flags = 0x180000;
    g_map.hp_bar.draw_count = 0;
    g_map.hp_bar.blend = 0;
    g_map.hp_bar.c[0][1] = g_map.hp_bar.c[1][1] = 0x20;
    g_map.hp_bar.c[2][1] = g_map.hp_bar.c[3][1] = 0x80;
    g_map.hp_bar.c[0][0] = 0;
    g_map.hp_bar.c[0][2] = 0;
    g_map.hp_bar.c[0][3] = 0x80;
    g_map.hp_bar.v[0].x = 0.0f;
    g_map.hp_bar.v[0].y = 0.0f;
    g_map.hp_bar.c[1][0] = 0;
    g_map.hp_bar.c[1][2] = 0;
    g_map.hp_bar.c[1][3] = 0x80;
    g_map.hp_bar.v[1].x = 0.0f;
    g_map.hp_bar.v[1].y = 0.0f;
    g_map.hp_bar.c[2][0] = 0;
    g_map.hp_bar.c[2][2] = 0;
    g_map.hp_bar.c[2][3] = 0x80;
    g_map.hp_bar.v[2].x = 0.0f;
    g_map.hp_bar.v[2].y = 0.0f;
    g_map.hp_bar.c[3][0] = 0;
    g_map.hp_bar.c[3][2] = 0;
    g_map.hp_bar.c[3][3] = 0x80;
    g_map.hp_bar.v[3].x = 0.0f;
    g_map.hp_bar.v[3].y = 0.0f;
}

/* The garrison list screen of a base: unit icons, monster portraits and HP bars, the facility icons, the item and
 * comment pages, and the selection frame (cursor) that follows the current row. */
void fn_8000BBA8(void)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };
    u32 frame;
    MapUnit* base;
    MapUnit* unit;
    ArmySlotMonster* mon;
    ArmySlotMonster* sm;
    f32 ys[7];
    f32 f;
    int i;
    int j;
    int found;
    MapNode* node0;
    u8 slot;
    u8 v;

    frame = sys_frame_count_get();
    base = &g_map_units[2][g_map.menu_base];
    node0 = MENU_NODE(base);
    unit = &g_map_units[node0->owner][node0->garrison[g_map.menu_slot]];
    mon = &((ArmySlot*) unit->data)->monster[fn_8002CD64(g_map.menu_mon)];

    if (TestBit(g->menu_state, 10)) {
        if (fn_8002CBFC(&g->list_anim, 16.0f, 26.4f) == 0) {
            g->menu_state &= ~0x400;
            g->unk8--;
            g->menu_state |= 0x80000;
        }
        f = g->win_anim_x * 0.5f + (-1.0f * g->list_anim + 640.0f - 280.0f);
        g->list_x = (s32) g->list_anim;
        g->unkC80 = f;
        g->win_x = (s32) f;
        g->cursor.jx = g->win_x;
        g->cursor.jy = g->win_y;
        g->cursor.jw = g->win_w;
        g->cursor.jh = g->win_h;
        g->cursor.ix = g->win_x;
        g->cursor.iy = g->win_y;
        g->cursor.iw = g->win_w;
        g->cursor.ih = g->win_h;
        g->cursor.x = 8.0f + (-320.0f + f);
    }
    if (TestBit(g->menu_state, 11)) {
        if (fn_8002CB6C(&g->list_anim, -280.0f, 26.4f) == 0) {
            g->menu_state &= ~0x800;
            g->unk5F0 |= 1;
            g->unk8--;
            g->menu_state &= ~1;
            g->phase = 0;
            g->menu_slot = 0;
            g->unkC47 = 0;
            g->menu_mon = 1;
            g->unk5F0 |= 0x4000;
        }
        f = g->win_anim_x * 0.5f + (-1.0f * g->list_anim + 640.0f - 280.0f);
        g->list_x = (s32) g->list_anim;
        g->unkC80 = f;
        g->win_x = (s32) f;
        g->cursor.x = 8.0f + (-320.0f + f);
    }
    if (TestBit(g->menu_state, 19)) {
        fn_80029CB4(&g->cursor, g->win_x + 8, g->win_y + g->menu_kind * 0x1C + 8, 0x78, 0x18);
        g->menu_state &= ~0x80000;
    }
    if (TestBit(g->menu_state, 26)) {
        if (g->phase == 0x1D) {
            g->gold -= facility_price(g, ((MapNode*) g_map_units[2][g->menu_base].data));
            node_of(base)->facility[g->unkC47] = g->menu_slot + 1;
            if (node_of(base)->facility[g->unkC47] == 1 || node_of(base)->facility[g->unkC47] == 2) {
                node_of(base)->timer[g->unkC47] = 0x708;
            }
        }
        if (g->phase == 0x27) {
            i = 0;
            do {
                if (TestBit(g->menu_flags, i)) {
                    sm = sel_monster(g, &g_map_units[2][g->menu_base]);
                    if (sm != NULL) {
                        const SkillDef* sk = fn_800A5660(sm->stats.skill[i].id);
                        if (sk != NULL) {
                            sm->stats.skill[i].uses = sk->max_uses;
                        }
                    }
                }
                i++;
            } while (i < 3);
            g->gold = g->menu_amount;
        }
        if (g->phase == 0x31) {
            g->gold = g->menu_amount;
        }
        if (g->phase == 0x3B) {
            i = 0;
            unit = &g_map_units[0][((MapNode*) g_map_units[2][g->menu_base].data)->garrison[g->menu_slot]];
            do {
                if (TestBit(g->menu_flags, i)) {
                    ((ArmySlot*) unit->data)->monster[fn_8002CD64(i)].stats.hp = ((ArmySlot*) unit->data)->monster[fn_8002CD64(i)].stats.hp_max;
                }
                i++;
            } while (i < 3);
            g->gold = g->menu_amount;
        }
        g->menu_state &= ~0x4000000;
    }
    if (TestBit(g->menu_state, 27)) {
        v = 0;
        j = 0;
        do {
            if (TestBit(g->menu_flags, v)) {
                fn_800A6EBC(MENU_NODE(base)->shop[v].skill);
            }
            v++;
            j += 4;
        } while (v < 3);
        g->menu_flags = 0;
        g->menu_state &= ~0x8000000;
    }
    if (g->phase == 0xA || g->phase == 0xB) {
        i = 0;
        while (i < MENU_NODE(base)->garrison_count) {
            if (TestBit(g_map_units[0][MENU_NODE(base)->garrison[i]].flags, 5)) {
                g->menu_state |= 0x2000000;
            }
            i++;
        }
        if (TestBit(g->menu_state, 25)) {
            found = 0;
            if (MENU_NODE(base)->garrison_count != 0) {
                while (MENU_NODE(base)->garrison[g->menu_slot] == 0xFF) {
                    found++;
                    g->menu_slot--;
                }
                if (found != 0) {
                    g->cursor.flags |= 2;
                    g->cursor.ix = g->cursor.jx;
                    g->cursor.iy = g->cursor.jy;
                    g->cursor.iw = g->cursor.jw;
                    g->cursor.ih = g->cursor.jh;
                    g->unk8++;
                }
            } else {
                g->phase = 0;
                g->menu_state |= 0x100000;
            }
            g->menu_state &= ~0x2000000;
        }
    }
    if (g->phase == 0xB) {
        fn_8002CBC8(&g->list_alpha, 0, 0x10);
    } else {
        fn_8002CC58(&g->list_alpha, 0x80, 0x10);
    }
    c.a = d.a = g->list_alpha;
    fn_800ACB0C(1, (f32) g->list_x, (f32) g->list_y, (f32) g->list_w, (f32) g->list_h, g->list_alpha);

    /* the ruled lines under the header */
    ys[0] = -240.0f + (f32) (g->list_y + 0x2C);
    ys[1] = -240.0f + (f32) (g->list_y + 0x52);
    ys[2] = -240.0f + (f32) (g->list_y + 0x55);
    ys[3] = -240.0f + (f32) (g->list_y + 0x58);
    ys[4] = -240.0f + (f32) (g->list_y + 0xC6);
    ys[5] = -240.0f + (f32) (g->list_y + 0xC9);
    ys[6] = -240.0f + (f32) (g->list_y + 0xCC);
    f = -320.0f + (f32) (g->list_x + 0xA);
    g->trail.color.a = g->list_alpha;
    g->trail_pts[0].x = f;
    g->trail_pts[1].x = 260.0f + f;
    for (i = 0; i < 7; i++) {
        g->trail_pts[0].y = g->trail_pts[1].y = ys[i];
        if (ys[i] < 100.0f) {
            fn_8002A048(&g->trail);
        }
    }

    /* owner colour of the header icon */
    if (MENU_NODE(base)->owner == 0) {
        d.r = 0x10;
        d.g = 0x80;
        d.b = 0x10;
    } else if (MENU_NODE(base)->owner == 1) {
        d.r = 0x80;
        d.g = 0x10;
        d.b = 0x10;
    } else {
        d.r = 0x80;
        d.g = 0x60;
        d.b = 0x10;
    }
    fn_800ABB5C(0x1E, &d, (f32) (g->list_x + 0x18), (f32) (g->list_y + 0x18), 32.0f, 32.0f);
    d.b = d.g = d.r = 0x80;
    fn_8002C8CC(g->list_x + 0x30, g->list_y + 0xC, 9, 0x18, &c, g->stage * 8 + g_map.menu_base + 0x856);

    /* the empty garrison cells */
    if (MENU_NODE(base)->type <= 6) {
        if (MENU_NODE(base)->type < 4) {
            for (i = 0; i < 4 - MENU_NODE(base)->type; i++) {
                fn_800ABB84(0x3B, (f32) (g->list_x + i * 0x18 + 0x14), (f32) (g->list_y + 0x40), 24.0f, 24.0f, g->list_alpha);
            }
        } else {
            for (i = 0; i < 7 - MENU_NODE(base)->type; i++) {
                fn_800ABB84(0x3B, (f32) (g->list_x + i * 0x18 + 0x14), (f32) (g->list_y + 0x40), 24.0f, 24.0f, g->list_alpha);
            }
        }
    }
    v = MENU_NODE(base)->unk11;
    j = v * 0x10;
    c.r = j + 0x30;
    c.g = 0x80 - v * 0x18;
    c.b = 0x80 - j;
    fn_8002C8CC(g->list_x + 0xC0, g->list_y + 0x32, 3, 0x18, &c, MENU_NODE(base)->unk11 + 0x5B4);
    c.b = c.g = c.r = 0x80;
    for (i = 0; i < 5; i++) {
        u16 off;
        if (i < 5 - MENU_NODE(base)->unk11) {
            v = g->list_alpha;
            d.b = d.g = d.r = v;
        } else {
            v = (u8) g->list_alpha >> 1;
            d.b = d.g = d.r = v;
        }
        off = (i % 3 + i / 3) * 0x10;
        fn_800ABB5C(0x20, &d, (f32) (g->list_x + off + 0x94), (f32) (g->list_y + i / 3 * 0x10 + 0x36), 16.0f, 16.0f);
    }
    d.a = g->list_alpha;
    fn_800AC410(0, g->list_alpha, "ＴＥＡＭ", (f32) (g->list_x + 0x6E), (f32) (g->list_y + 0x4D), 18.0f, 18.0f, 4.0f);

    /* the garrisoned units */
    for (i = 0; i < MENU_NODE(base)->garrison_count; i++) {
        if (MENU_NODE(base)->garrison[i] != 0xFF) {
            g->unit_icon.image = asset_get_image(5, g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[i]].id, 0);
            g->unit_icon.color[3] = g->list_alpha;
            f = -320.0f + (f32) (g->list_x + i % 4 * 0x40 + 0x11);
            g->unit_icon.x = f;
            g->unit_icon.y = -240.0f + (f32) (g->list_y + i / 4 * 0x30 + 0x64);
            if (TestBit(g_map_units[0][MENU_NODE(base)->garrison[i]].flags, 5)) {
                g->unit_icon.color[2] = g->unit_icon.color[1] = g->unit_icon.color[0] = 0x40;
            } else {
                g->unit_icon.color[2] = g->unit_icon.color[1] = g->unit_icon.color[0] = 0x80;
            }
            fn_8002B1D4(&g->unit_icon);
        }
    }
    for (i = 0; i < 8; i++) {
        fn_800ACB0C(2, (f32) (g->list_x + i % 4 * 0x40 + 0xD), (f32) (g->list_y + i / 4 * 0x30 + 0x60), 64.0f, 48.0f, g->list_alpha);
    }
    g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x80;
    g->portrait.color[3] = g->list_alpha;
    g->portrait.w = 72.0f;
    g->portrait.h = 72.0f;
    if (g->phase == 0xA || (u32) (g->phase - 0x1E) <= 3U || g->phase == 0x27 || (u32) (g->phase - 0x32) <= 2U || g->phase == 0x3B) {
        /* the three monsters of the selected unit */
        f32 y0 = 4.0f + (-240.0f + (f32) (g->list_y + (g->list_h - 0x1E)));
        f32 y1 = 4.0f + y0;
        g->hp_bar.v[1].y = g->hp_bar.v[0].y = y0;
        g->hp_bar.v[3].y = y1;
        g->hp_bar.v[2].y = y1;
        if (frame % 30 > 0xF) {
            fn_8002CBC8(&g->list_alpha_b, 0x40, 5);
        } else {
            fn_8002CC58(&g->list_alpha_b, 0x80, 5);
        }
        v = 0;
        j = 0;
        do {
            ArmySlot* a = (ArmySlot*) g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[g->menu_slot]].data;
            if (a != NULL) {
                int x = g->list_x + j + 0x11;
                g->portrait.image = asset_get_image(1, ARMY_MON(a, fn_8002CD64(v)).id, 0);
                g->portrait.x = -320.0f + (f32) x;
                g->portrait.y = -240.0f + (f32) (g->list_y + (g->list_h - 0x72));
                if (g->phase == 0x33 || g->phase == 0x34) {
                    if (TestBit(g->menu_flags, v)) {
                        g->portrait.color[1] = 0x80;
                        g->portrait.color[0] = g->list_alpha_b;
                        g->portrait.color[2] = g->list_alpha_b;
                    } else {
                        if (fn_80008C50(v) == 0) {
                            g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x40;
                            c.r = 0x80;
                            c.g = 0x10;
                            c.b = 0x10;
                        } else {
                            g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x80;
                        }
                    }
                }
                if (ARMY_MON(g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[g->menu_slot]].data, fn_8002CD64(v)).id < MONSTER_NONE) {
                    fn_8002B1D4(&g->portrait);
                }
            }
            if (g->phase == 0x33 || g->phase == 0x34) {
                ArmySlotMonster* m1 = &((ArmySlot*) g_map_units[0][((MapNode*) g_map_units[2][g->menu_base].data)->garrison[g->menu_slot]].data)->monster[fn_8002CD64(v)];
                u16 hp_max = m1->stats.hp_max;
                u16 hp;
                int missing;
                m1 = &((ArmySlot*) g_map_units[0][((MapNode*) g_map_units[2][g->menu_base].data)->garrison[g->menu_slot]].data)->monster[fn_8002CD64(v)];
                hp = m1->stats.hp;
                c.a = g->list_alpha;
                missing = hp_max - hp;
                if (fn_80008C50(v) == 0) {
                    c.r = 0x80;
                    c.g = 0x10;
                    c.b = 0x10;
                } else {
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x10;
                }
                if (missing != 0) {
                    fn_800AC2F0(0, &c, "%4d\x82\x66", (f32) (g->list_x + j + 0x19), (f32) (g->list_y + (g->list_h - 0x3A)), 16.0f, 16.0f, 4.0f, missing);
                }
                c.b = c.g = c.r = 0x80;
            }
            fn_800ACAE4(2, (GXColor*) g->portrait.color, (f32) (g->list_x + j + 0xD), (f32) (g->list_y + (g->list_h - 0x76)), 80.0f, 80.0f);
            g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x80;
            {
                ArmySlot* a2 = (ArmySlot*) g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[g->menu_slot]].data;
                f32 hpm = (f32) ARMY_MON(a2, fn_8002CD64(v)).stats.hp_max;
                f32 bx = 4.0f + (-320.0f + (f32) (g->list_x + j + 0xD));
                f32 len = 72.0f * ((f32) ((ArmySlot*) g_map_units[0][((MapNode*) g_map_units[2][g->menu_base].data)->garrison[g->menu_slot]].data)->monster[fn_8002CD64(v)].stats.hp / hpm);
                g->hp_bar.v[3].x = bx;
                g->hp_bar.v[0].x = bx;
                g->hp_bar.v[2].x = bx + len;
                g->hp_bar.v[1].x = bx + len;
                if (len > 0.0f) {
                    fn_8002B388(&g->hp_bar, NULL);
                }
            }
            fn_800ACB0C(2, (f32) (g->list_x + j + 0xD), (f32) (g->list_y + (g->list_h - 0x1E)), 80.0f, 16.0f, 0x80);
            v++;
            j += 0x57;
        } while (v < 3);
    } else {
        int off = 0;
        int off2 = 0;
        i = 0;
        do {
            switch (MENU_NODE(base)->facility[i]) {
            case 0:
                break;
            case 1:
            case 2: {
                HubBar bar;
                f32 top;
                f32 bot;
                u16 t;
                v = g->list_alpha;
                top = 4.0f + (-240.0f + (f32) (g->list_y + 0x1A2));
                bot = 4.0f + top;
                bar.flags = 0x180000;
                bar.draw_count = 0;
                bar.blend = 0;
                bar.c[0][0] = bar.c[1][0] = 0x20;
                bar.c[2][0] = bar.c[3][0] = 0x80;
                bar.c[0][1] = bar.c[0][2] = 0;
                bar.c[0][3] = v;
                bar.c[1][1] = bar.c[1][2] = 0;
                bar.c[1][3] = v;
                bar.c[2][1] = bar.c[2][2] = 0;
                bar.c[2][3] = v;
                bar.c[3][1] = bar.c[3][2] = 0;
                bar.c[3][3] = v;
                bar.v[0].x = bar.v[0].y = 0.0f;
                bar.v[1].x = bar.v[1].y = 0.0f;
                bar.v[2].x = bar.v[2].y = 0.0f;
                bar.v[3].x = bar.v[3].y = 0.0f;
                bar.v[1].y = bar.v[0].y = top;
                bar.v[3].y = bar.v[2].y = bot;
                t = MENU_NODE(base)->timer[i];
                if (t <= 0xE10) {
                    f32 len = 72.0f * ((f32) (0xE10 - t) / 3600.0f);
                    f32 bx = 4.0f + (-320.0f + (f32) (g->list_x + off + 0xD));
                    bar.v[3].x = bar.v[0].x = bx;
                    bar.v[2].x = bar.v[1].x = bx + len;
                    if (len > 0.0f) {
                        fn_8002B388(&bar, NULL);
                    }
                }
                fn_800ACB0C(2, (f32) (g->list_x + off + 0xD), (f32) (g->list_y + 0x1A2), 80.0f, 16.0f, v);
            }
                /* fallthrough */
            default:
                if (MENU_NODE(base)->timer[i] == 0) {
                    g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x80;
                } else {
                    g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x40;
                }
                g->portrait.image = asset_get_image(6, (u8) (MENU_NODE(base)->facility[i] + 0xA), 0);
                f = -240.0f + (f32) (g->list_y + (g->list_h - 0x72));
                g->portrait.x = -320.0f + (f32) (g->list_x + off + 0x11);
                g->portrait.y = f;
                fn_8002B1D4(&g->portrait);
                break;
            }
            fn_800ACB0C(2, (f32) (g->list_x + off + 0xD), (f32) (g->list_y + (g->list_h - 0x76)), 80.0f, 80.0f, g->list_alpha);
            i++;
            off += 0x57;
            off2 += 2;
        } while (i < 2);
        c.b = c.g = c.r = 0x80;
        if ((MENU_NODE(base)->event == 0) && MENU_NODE(base)->facility_a != 6 && MENU_NODE(base)->facility_b != 6) {
            fn_800AC2F0(0, &c, "\x81\x40ＣＬＯＳＥＤ", (f32) (g->list_x + 0xC3), (f32) (g->list_y + (g->list_h - 0x36)), 12.0f, 12.0f, 4.0f);
            g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x40;
        } else {
            fn_800AC2F0(0, &c, "ＯＮ\x81\x40ＳＡＬＥ！", (f32) (g->list_x + 0xC3), (f32) (g->list_y + (g->list_h - 0x36)), 12.0f, 12.0f, 4.0f);
            g->portrait.color[2] = g->portrait.color[1] = g->portrait.color[0] = 0x80;
        }
        g->portrait.image = asset_get_image(6, 0xA, 0);
        f = -320.0f + (f32) (g->list_x + 0xC7);
        g->portrait.w = 56.0f;
        g->portrait.x = f;
        g->portrait.h = 56.0f;
        g->portrait.y = -240.0f + (f32) (g->list_y + (g->list_h - 0x72));
        fn_8002B1D4(&g->portrait);
        fn_800ACB0C(2, (f32) (g->list_x + 0xC3), (f32) (g->list_y + (g->list_h - 0x76)), 64.0f, 64.0f, g->list_alpha);
    }
    c.b = c.g = c.r = 0x60;
    switch (g->phase) {
    case 0x1F:
    case 0x20:
    case 0x21:
        fn_800AC410(0, g->list_alpha, "ＩＴＥＭ", (f32) (g->list_x + 0x74), (f32) (g->list_y + 0xC1), 18.0f, 18.0f, 4.0f);
        v = 0;
        j = 0;
        do {
            if (mon->stats.skill[v].id != 0xFF) {
                if (TestBit(g->menu_flags, v)) {
                    c.r = 0x40;
                    c.g = 0x80;
                    c.b = 0x40;
                } else {
                    u16 cost = refill_cost(g, &g_map_units[2][g->menu_base], v);
                    if (cost != 0 && cost <= g->menu_amount) {
                        c.b = c.g = c.r = 0x60;
                    } else {
                        c.b = c.g = c.r = 0x30;
                    }
                }
                fn_800ABB5C(fn_8002B6D0(mon->stats.skill[v].id), &c, (f32) (g->list_x + 0x14), (f32) (g->list_y + j + 0xE2), 24.0f, 24.0f);
                if (fn_8002B6D0(mon->stats.skill[v].id) == 0x41 || fn_8002B6D0(mon->stats.skill[v].id) == 0x43) {
                    fn_800AC2F0(0, &c, "%d", (f32) (g->list_x + 0x20), (f32) (g->list_y + j + 0xDC), 18.0f, 18.0f, 4.0f,
                                mon->stats.skill[v].uses);
                } else {
                    fn_800AC2F0(0, &c, "\x81\x7C", (f32) (g->list_x + 0x20), (f32) (g->list_y + j + 0xDC), 18.0f, 18.0f, 4.0f);
                }
                fn_8002C8CC(g->list_x + 0x34, g->list_y + j + 0xD6, 9, 0x18, &c, mon->stats.skill[v].id + 0x552);
            }
            v++;
            j += 0x1C;
        } while (v < 3);
        c.r = 0x80;
        c.g = 0x80;
        c.b = 0x10;
        if (g->phase == 0x20) {
            if (fn_80008E58(g->unkC47) != 0) {
                fn_800AC2F0(0, &c, "%4d\x82\x66", (f32) (g->list_x + 0xBC), (f32) (g->list_y + 0x12A), 20.0f, 20.0f, 4.0f,
                            refill_cost(g, &g_map_units[2][g_map.menu_base], g->unkC47));
            }
        }
        break;
    case 0x28:
        fn_800AC410(0, g->list_alpha, "ＰＲＯＰＥＲＴＹ", (f32) (g->list_x + 0x52), (f32) (g->list_y + 0xC1), 18.0f, 18.0f, 4.0f);
        if (MENU_NODE(base)->shop[g->unkC47].skill != 0xFF) {
            fn_800ABB5C(fn_8002B6D0(MENU_NODE(base)->shop[g->unkC47].skill), &c, (f32) (g->list_x + 0x14), (f32) (g->list_y + 0xE0), 24.0f, 24.0f);
            fn_8002C8CC(g->list_x + 0x24, g->list_y + 0xD4, 9, 0x18, &c, MENU_NODE(base)->shop[g->unkC47].skill + 0x552);
            fn_8002C2B0(g->list_x + 8, g->list_y + 0xEC, 4, 0xC, 0x16, &c, MENU_NODE(base)->shop[g->unkC47].skill + 0x819);
        }
        break;
    default:
        fn_800AC410(0, g->list_alpha, "ＣＯＭＭＥＮＴ", (f32) (g->list_x + 0x59), (f32) (g->list_y + 0xC1), 18.0f, 18.0f, 4.0f);
        fn_8002C2B0(g->list_x + 9, g->list_y + 0xD4, 4, 0xB, 0x18, &c, g->stage * 8 + g_map.menu_base + 0x90E);
        break;
    }
    if (MENU_NODE(base)->owner == 0) {
        fn_80009414();
        if (g->phase == 0xA || g->phase == 0x1E || g->phase == 0x32) {
            fn_80026D88(1, g->list_x + 0xD, g->list_y + 0x60, 0x100, 0x60, g->list_alpha);
        }
        if (g->phase == 0x1F || g->phase == 0x33) {
            fn_80026D88(1, g->list_x + 0xD, g->list_y + (g->list_h - 0x76), 0xFE, 0x50, g->list_alpha);
        }
        if (g->phase == 0x14) {
            fn_80026D88(1, g->list_x + 0xD, g->list_y + (g->list_h - 0x76), 0xA7, 0x50, g->list_alpha);
        }
        if (g->phase == 0x20) {
            fn_80026D88(0, g->list_x + 8, g->list_y + 0xD6, 0x18, 0x50, g->list_alpha);
        }
        if (TestBit(g->cursor.flags, 1)) {
            switch (g->phase) {
            case 0:
                g->cursor.jw = 0x78;
                g->cursor.jx = g->win_x + 8;
                g->cursor.jy = g->win_y + g->menu_kind * 0x1C + 8;
                g->cursor.jh = 0x18;
                break;
            case 0xA:
                g->cursor.jw = 0x3C;
                g->cursor.jh = 0x2C;
                g->cursor.jx = g->list_x + g->menu_slot % 4 * 0x40 + 0xF;
                g->cursor.jy = g->list_y + g->menu_slot / 4 * 0x30 + 0x62;
                break;
            case 0x14:
                g->cursor.jw = 0x4C;
                g->cursor.jx = g->list_x + g->unkC47 * 0x57 + 0xF;
                g->cursor.jy = g->list_y + (g->list_h - 0x74);
                g->cursor.jh = 0x4C;
                break;
            case 0x1E:
                g->cursor.jw = 0x3C;
                g->cursor.jh = 0x2C;
                g->cursor.jx = g->list_x + g->menu_slot % 4 * 0x40 + 0xF;
                g->cursor.jy = g->list_y + g->menu_slot / 4 * 0x30 + 0x62;
                break;
            case 0x1F:
                g->cursor.jw = 0x4C;
                g->cursor.jx = g->list_x + g->menu_mon * 0x57 + 0xF;
                g->cursor.jy = g->list_y + (g->list_h - 0x74);
                g->cursor.jh = 0x4C;
                break;
            case 0x20:
                g->cursor.jw = 0x108;
                g->cursor.jx = g->list_x + 8;
                g->cursor.jy = g->list_y + g->unkC47 * 0x1C + 0xD6;
                g->cursor.jh = 0x18;
                break;
            case 0x28:
                g->cursor.jw = 0x130;
                g->cursor.jx = g->win_x + 8;
                g->cursor.jy = g->win_y + g->unkC47 * 0x1C + 0x45;
                g->cursor.jh = 0x18;
                break;
            case 0x32:
                g->cursor.jw = 0x3C;
                g->cursor.jh = 0x2C;
                g->cursor.jx = g->list_x + g->menu_slot % 4 * 0x40 + 0xF;
                g->cursor.jy = g->list_y + g->menu_slot / 4 * 0x30 + 0x62;
                break;
            case 0x33:
                g->cursor.jw = 0x4C;
                g->cursor.jx = g->list_x + g->menu_mon * 0x57 + 0xF;
                g->cursor.jy = g->list_y + (g->list_h - 0x74);
                g->cursor.jh = 0x4C;
                break;
            }
            if (fn_800088DC(&g->cursor) == 0) {
                g->cursor.flags &= ~2;
                g->unk8--;
            }
        } else if (g->phase == 0x29 || g->phase == 0x1D || g->phase == 0x21 || g->phase == 0x27 || g->phase == 0x31 || g->phase == 0x34
                   || g->phase == 0x3B) {
            fn_8002CBC8(&g->cursor.trail.color.a, 0, 0x10);
        } else {
            fn_8002CC58(&g->cursor.trail.color.a, 0x80, 0x10);
        }
        if (g->cursor.trail.color.a > g->list_alpha) {
            g->cursor.trail.color.a = g->list_alpha;
        }
        fn_80029C1C(&g->cursor);
    }
}


/* Recomputes the rectangle of the menu window from its animation phase. */
#define WIN_FOLLOW_ANIM(g)                                         \
    do {                                                           \
        (g)->unkC80 = (320.0f - (g)->win_anim_x) * 0.5f + 304.0f; \
        (g)->win_w = (s32) (g)->win_anim_x;                       \
        (g)->win_x = (s32) (g)->unkC80;                           \
    } while (0)

#define MENU_NODE(base) ((MapNode*) (base)->data)

void fn_80009414(void)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0 };
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    GXColor shadow = { 0, 0, 0x30, 0 };
    MapUnit* base;
    MapUnit* u;
    MapNode* node;
    ArmySlotMonster* m;
    int k;
    int shown;
    int total;
    int missing;
    int v;
    u8 id;

    base = &g_map_units[2][g->menu_base];
    c.a = d.a = g->menu_alpha_a;
    if (TestBit(g->menu_state, 20)) {
        g->cursor.flags |= 2;
        g->cursor.ix = g->cursor.jx;
        g->cursor.iy = g->cursor.jy;
        g->cursor.iw = g->cursor.jw;
        g->cursor.ih = g->cursor.jh;
        g->unk8++;
        g->menu_slot = 0;
        g->unkC47 = 0;
        g->menu_mon = 1;
        switch (g->menu_kind) {
        case 0:
            g->menu_state |= 0x200000;
            g->menu_state |= 0x400000;
            break;
        case 1:
            g->menu_state |= 0x200000;
            break;
        case 2:
            g->menu_state |= 0x200000;
            break;
        case 3:
            g->cursor.trail.color.a = 0;
            g->menu_state |= 0x200000;
            break;
        case 4:
            g->menu_state |= 0x200000;
            break;
        }
        g->menu_state &= ~0x100000;
    }
    fn_800ACB0C(1, (f32) g->win_x, (f32) g->win_y, (f32) g->win_w, (f32) g->win_h, 0x80);
    if (g->phase == 0) {
        if (TestBit(g->menu_state, 21)) {
            if (fn_8002CB6C(&g->win_anim_x, 136.0f, 36.8f) == 0) {
                g->menu_state &= ~0x200000;
            }
            WIN_FOLLOW_ANIM(g);
        }
        if (TestBit(g->menu_state, 22)) {
            if (fn_8002CBFC(&g->win_anim_y, 156.0f, 23.2f) == 0) {
                g->menu_state &= ~0x400000;
            }
            g->win_h = (s32) g->win_anim_y;
        }
        for (k = 0; k < 5; k++) {
            if (k == 0 && MENU_NODE(base)->garrison_count == 0) {
                c.r = c.g = c.b = 0x40;
            } else if (k == 1 && (g->mission == 0 || MENU_NODE(base)->garrison_count == 0)) {
                c.r = c.g = c.b = 0x40;
            } else if (k == 2 && (MENU_NODE(base)->garrison_count == 0 || (MENU_NODE(base)->facility_a != 7 && MENU_NODE(base)->facility_b != 7))) {
                c.r = c.g = c.b = 0x40;
            } else if (k == 3
                       && (MENU_NODE(base)->garrison_count == 0
                           || (MENU_NODE(base)->facility_a != 6 && MENU_NODE(base)->facility_b != 6 && MENU_NODE(base)->event == 0))) {
                c.r = c.g = c.b = 0x40;
            } else if (k == 4 && (MENU_NODE(base)->garrison_count == 0 || (MENU_NODE(base)->facility_a != 4 && MENU_NODE(base)->facility_b != 4))) {
                c.r = c.g = c.b = 0x40;
            } else {
                c.r = c.g = c.b = 0x80;
            }
            fn_8002C8CC(g->win_x + 8, g->win_y + k * 0x1C + 8, 5, 0x18, &c, k + 0x58F);
        }
    } else if (g->phase == 10 || g->phase == 11) {
        if (TestBit(g->menu_state, 21)) {
            if (fn_8002CBFC(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                g->menu_state &= ~0x200000;
            }
            WIN_FOLLOW_ANIM(g);
        }
        if (TestBit(g->menu_state, 22)) {
            if (fn_8002CB6C(&g->win_anim_y, 40.0f, 23.2f) == 0) {
                g->menu_state &= ~0x400000;
            }
            g->win_h = (s32) g->win_anim_y;
        }
        if (TestBit(g->menu_state, 21) == 0 && TestBit(g->menu_state, 22) == 0) {
            if (g->phase == 10) {
                fn_8002C6C4(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x5A4);
            } else if (g->phase == 11) {
                fn_8002C6C4(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x5A7);
            }
        }
    } else if (g->phase == 20 || g->phase == 22) {
        if (TestBit(g->menu_state, 21)) {
            if (fn_8002CBFC(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                g->menu_state &= ~0x200000;
            }
            WIN_FOLLOW_ANIM(g);
        } else {
            if (g->phase == 20) {
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                fn_8002C6C4(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x8C);
                g->menu_sprite.image = asset_get_image(6, g->menu_slot + 0xB, 0);
                g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0xC);
                g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0x34);
                g->menu_sprite.w = 88.0f;
                g->menu_sprite.h = 88.0f;
                g->menu_sprite.color[3] = g->menu_alpha_a;
                if (fn_8000932C()) {
                    g->menu_sprite.color[0] = 0x80;
                    g->menu_sprite.color[1] = 0x80;
                    g->menu_sprite.color[2] = 0x80;
                } else {
                    g->menu_sprite.color[0] = 0x40;
                    g->menu_sprite.color[1] = 0x40;
                    g->menu_sprite.color[2] = 0x40;
                }
                fn_8002B1D4(&g->menu_sprite);
                g->menu_sprite.color[0] = 0x80;
                g->menu_sprite.color[1] = 0x80;
                g->menu_sprite.color[2] = 0x80;
                fn_800ACB0C(2, (f32) (g->win_x + 8), (f32) (g->win_y + 0x30), 96.0f, 96.0f, g->menu_alpha_a);
                fn_80026D88(0, g->win_x + 8, g->win_y + 0x30, 0x60, 0x60, g->menu_alpha_a);
                if (fn_8000932C()) {
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x10;
                } else {
                    c.r = 0x80;
                    c.g = 0x10;
                    c.b = 0x10;
                }
                c.a = g->menu_alpha_a;
                fn_800AC2F0(0, &c, "%4d\x82\x66", (f32) (g->win_x + 0xE), (f32) (g->win_y + 0x78), 20.0f, 20.0f, 4.0f,
                            facility_price(g, MENU_NODE(base)));
                if (fn_8000932C()) {
                    c.r = 0x10;
                    c.g = 0x80;
                    c.b = 0x40;
                } else {
                    c.r = 8;
                    c.g = 0x40;
                    c.b = 0x20;
                }
                fn_8002C8CC(g->win_x + 0x80, g->win_y + 0x28, 5, 0x18, &c, g->menu_slot + 0x594);
                fn_8002C2B0(g->win_x + 0x6C, g->win_y + 0x4C, 3, 0xA, 0x14, &c, g->menu_slot + 0x9C6);
            }
            if (g->phase == 22) {
                if (((u8*) MENU_NODE(base))[g->unkC47 + 0x1C] != 0) {  /* x64-safe: pointer-free */
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    fn_8002C6C4(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x8D);
                } else {
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    fn_8002C6C4(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x8E);
                }
                id = ((u8*) MENU_NODE(base))[g->unkC47 + 0x1C];  /* x64-safe: pointer-free */
                if (id != 0) {
                    g->menu_sprite.image = asset_get_image(6, id + 0xA, 0);
                    g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0x14);
                    g->menu_sprite.w = 56.0f;
                    g->menu_sprite.h = 56.0f;
                    g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0x34);
                    g->menu_sprite.color[3] = g->menu_alpha_a;
                    fn_8002B1D4(&g->menu_sprite);
                }
                fn_800ACB0C(2, (f32) (g->win_x + 0x10), (f32) (g->win_y + 0x30), 64.0f, 64.0f, g->menu_alpha_a);
                g->menu_sprite.image = asset_get_image(6, g->menu_slot + 0xB, 0);
                g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0x5C);
                g->menu_sprite.w = 88.0f;
                g->menu_sprite.h = 88.0f;
                g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0x34);
                g->menu_sprite.color[3] = g->menu_alpha_a;
                fn_8002B1D4(&g->menu_sprite);
                fn_800ACB0C(2, (f32) (g->win_x + 0x58), (f32) (g->win_y + 0x30), 96.0f, 96.0f, g->menu_alpha_a);
                fn_80026A70(g->win_x + 0x28, g->win_y + 0x70, g->menu_alpha_a);
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                fn_8002C8CC(g->win_x + 0xC0, g->win_y + 0x40, 4, 0x18, &c, g->menu_slot + 0x594);
                c.r = 0x80;
                c.g = 0x60;
                c.b = 0x10;
                fn_800AC2F0(0, &c, "%4d\x82\x66", (f32) (g->win_x + 0xD0), (f32) (g->win_y + 0x68), 24.0f, 24.0f, 4.0f,
                            facility_price(g, MENU_NODE(base)));
            }
        }
    } else if (g->phase == 29) {
        d.r = d.g = d.b = 0x80;
        g->menu_sprite.image = asset_get_image(6, g->menu_slot + 0xB, 0);
        g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0xC);
        g->menu_sprite.w = 132.0f;
        g->menu_sprite.h = 132.0f;
        g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0xC);
        g->menu_sprite.color[0] = 0x80;
        g->menu_sprite.color[1] = 0x80;
        g->menu_sprite.color[2] = 0x80;
        g->menu_sprite.color[3] = g->menu_alpha_a;
        fn_8002B1D4(&g->menu_sprite);
        fn_800ACB0C(2, (f32) (g->win_x + 8), (f32) (g->win_y + 8), 140.0f, 140.0f, g->menu_alpha_a);
        c.r = 0x10;
        c.g = 0x80;
        c.b = 0x40;
        fn_8002C8CC(g->win_x + 0xB0, g->win_y + 0x28, 3, 0x20, &c, g->menu_slot + 0x594);
        c.r = 0x80;
        c.g = 0x80;
        c.b = 0x80;
        fn_8002C2B0(g->win_x + 0x9D, g->win_y + 0x75, 1, 8, 0x16, &c, 0x5BA);
    } else {
        if ((u32) (g->phase - 0x1E) <= 2U || g->phase == 0x21) {
            shown = 0;
            if (TestBit(g->menu_state, 21)) {
                if (fn_8002CBFC(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                    g->menu_state &= ~0x200000;
                }
                g->menu_alpha_b = 0;
                WIN_FOLLOW_ANIM(g);
            } else {
                g->menu_amount = g->gold;
                for (k = 0; k < 3; k++) {
                    if (TestBit(g->menu_flags, k)) {
                        shown++;
                        g->menu_amount = g->menu_amount - refill_cost(g, base, k);
                    }
                }
                g->menu_sprite.image = asset_get_image(6, 0x11, 0);
                g->menu_sprite.x = -320.0f + (f32) (g->win_x + 9);
                g->menu_sprite.w = 56.0f;
                g->menu_sprite.h = 56.0f;
                g->menu_sprite.y = -240.0f + (f32) (g->win_y + 9);
                g->menu_sprite.color[3] = g->menu_alpha_b;
                fn_8002B1D4(&g->menu_sprite);
                fn_800ACB0C(2, (f32) (g->win_x + 5), (f32) (g->win_y + 5), 64.0f, 64.0f, g->menu_alpha_b);
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                c.a = d.a = g->menu_alpha_b;
                fn_8002C2B0(g->win_x + 0x47, g->win_y + 5, 1, 0xC, 0x14, &c, 0x59A);
                c.r = 0x10;
                c.g = 0x80;
                c.b = 0x40;
                c.a = d.a = g->menu_alpha_a;
                if (g->phase == 30) {
                    fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A4);
                } else if (g->phase == 31) {
                    fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A5);
                } else if (g->phase == 32) {
                    fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A6);
                } else if (g->phase == 33) {
                    fn_8002BCCC(g->win_x + 0x47, g->win_y + 0x1A, 0x14, &c, 0x59F, g->gold - g->menu_amount, 0x5A0);
                    fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x2F, 2, 0xC, 0x14, &c, 0x5A1);
                }
            }
            c.r = 0x80;
            c.g = 0x80;
            c.b = 0x80;
            c.a = d.a = g->menu_alpha_a;
            fn_8002BCCC(g->win_x + 0x20, g->win_y + 0x49, 0x16, &c, 0x8F, shown, 0x90);
            fn_8002BCCC(g->win_x + 0x20, g->win_y + 0x7D, 0x16, &c, 0x91, g->gold - g->menu_amount, 0x92);
        } else {
            if (g->phase == 39) {
                d.b = d.g = d.r = 0x80;
                for (k = 0; k < 3; k++) {
                    id = ARMY_MON(g_map_units[0][MENU_NODE(base)->garrison[g->menu_slot]].data, fn_8002CD64(g->menu_mon)).stats.skill[k].id;
                    if (id != 0xFF) {
                        if (TestBit(g->menu_flags, k)) {
                            d.a = g->menu_alpha_a;
                        } else {
                            d.a = 0;
                        }
                        fn_800ABB5C(fn_8002B6D0(id), &d, (f32) (g->win_x + 0x18), (f32) (g->win_y + k * 0x1C + 0x18), 24.0f, 24.0f);
                        fn_8002C8CC(g->win_x + 0x28, g->win_y + k * 0x1C + 0xC, 0xB, 0x18, &d, id + 0x552);
                    }
                    d.a = g->menu_alpha_a;
                }
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                fn_8002C2B0(g->win_x + 0x20, g->win_y + 0x7D, 1, 8, 0x16, &c, 0x93);
            } else if (g->phase == 40 || g->phase == 41) {
                if (TestBit(g->menu_state, 21)) {
                    if (fn_8002CBFC(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                        g->menu_state &= ~0x200000;
                    }
                    g->menu_alpha_b = 0;
                    WIN_FOLLOW_ANIM(g);
                } else {
                    g->menu_amount = g->gold;
                    for (k = 0; k < 3; k++) {
                        if (TestBit(g->menu_flags, k)) {
                            g->menu_amount = g->menu_amount - shop_price(MENU_NODE(base), k);
                        }
                    }
                    g->menu_sprite.image = asset_get_image(6, 0xA, 0);
                    g->menu_sprite.x = -320.0f + (f32) (g->win_x + 9);
                    g->menu_sprite.w = 56.0f;
                    g->menu_sprite.h = 56.0f;
                    g->menu_sprite.y = -240.0f + (f32) (g->win_y + 9);
                    g->menu_sprite.color[3] = g->menu_alpha_b;
                    fn_8002B1D4(&g->menu_sprite);
                    fn_800ACB0C(2, (f32) (g->win_x + 5), (f32) (g->win_y + 5), 64.0f, 64.0f, g->menu_alpha_b);
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    c.a = g->menu_alpha_b;
                    fn_8002C2B0(g->win_x + 0x47, g->win_y + 5, 1, 0xC, 0x14, &c, 0x592);
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x10;
                    c.a = g->menu_alpha_a;
                    if (g->phase == 0x28) {
                        fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x59D);
                    } else if (g->phase == 0x29) {
                        fn_8002BCCC(g->win_x + 0x47, g->win_y + 0x1A, 0x14, &c, 0x59F, g->gold - g->menu_amount, 0x5A0);
                        fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x2F, 2, 0xC, 0x14, &c, 0x5A1);
                    }
                    for (k = 0; k < 3; k++) {
                        if (MENU_NODE(base)->shop[k].skill != 0xFF) {
                            if (TestBit(g->menu_flags, k)) {
                                d.r = 0x40;
                                d.g = 0x80;
                                d.b = 0x40;
                            } else if (fn_80008D10(k) == 0) {
                                d.b = d.g = d.r = 0x40;
                            } else {
                                d.b = d.g = d.r = 0x80;
                            }
                            fn_800ABB5C(fn_8002B6D0(MENU_NODE(base)->shop[k].skill), &d, (f32) (g->win_x + 0x14),
                                        (f32) (g->win_y + k * 0x1C + 0x51), 24.0f, 24.0f);
                            fn_8002C8CC(g->win_x + 0x24, g->win_y + k * 0x1C + 0x45, 9, 0x18, &d,
                                        MENU_NODE(base)->shop[k].skill + 0x552);
                            fn_800AC2F0(0, &d, "%4d", (f32) (g->win_x + 0xFC), (f32) (g->win_y + k * 0x1C + 0x4B), 18.0f, 18.0f, 4.0f,
                                        shop_price(MENU_NODE(base), k));
                            d.b = d.g = d.r = 0x80;
                        }
                    }
                }
            } else if (g->phase == 49) {
                d.b = d.g = d.r = 0x80;
                for (k = 0; k < 3; k++) {
                    if (MENU_NODE(base)->shop[k].skill != 0xFF) {
                        if (TestBit(g->menu_flags, k)) {
                            d.a = g->menu_alpha_a;
                        } else {
                            d.a = 0;
                        }
                        fn_800ABB5C(fn_8002B6D0(MENU_NODE(base)->shop[k].skill), &d, (f32) (g->win_x + 0x18),
                                    (f32) (g->win_y + k * 0x1C + 0x18), 24.0f, 24.0f);
                        fn_8002C8CC(g->win_x + 0x28, g->win_y + k * 0x1C + 0xC, 9, 0x18, &d, MENU_NODE(base)->shop[k].skill + 0x552);
                    }
                    d.a = g->menu_alpha_a;
                }
                fn_8002C2B0(g->win_x + 0x85, g->win_y + 0x75, 1, 8, 0x16, &c, 0x5BA);
            } else {
                if ((u32) (g->phase - 0x32) <= 1U || g->phase == 0x34) {
                    shown = 0;
                    total = 0;
                    if (TestBit(g->menu_state, 21)) {
                        if (fn_8002CBFC(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                            g->menu_state &= ~0x200000;
                        }
                        g->menu_alpha_b = 0;
                        WIN_FOLLOW_ANIM(g);
                    } else {
                        g->menu_amount = g->gold;
                        for (k = 0; k < 3; k++) {
                            if (TestBit(g->menu_flags, k)) {
                                u = &g_map_units[0][MENU_NODE(base)->garrison[g->menu_slot]];
                                m = &((ArmySlot*) u->data)->monster[fn_8002CD64(k)];
                                shown++;
                                missing = m->stats.hp_max - ((ArmySlot*) u->data)->monster[fn_8002CD64(k)].stats.hp;
                                g->menu_amount = g->menu_amount - missing;
                                total += missing;
                            }
                        }
                        g->menu_sprite.image = asset_get_image(6, 0xE, 0);
                        g->menu_sprite.x = -320.0f + (f32) (g->win_x + 9);
                        g->menu_sprite.w = 56.0f;
                        g->menu_sprite.h = 56.0f;
                        g->menu_sprite.y = -240.0f + (f32) (g->win_y + 9);
                        g->menu_sprite.color[3] = g->menu_alpha_b;
                        fn_8002B1D4(&g->menu_sprite);
                        fn_800ACB0C(2, (f32) (g->win_x + 5), (f32) (g->win_y + 5), 64.0f, 64.0f, g->menu_alpha_b);
                        c.r = 0x80;
                        c.g = 0x80;
                        c.b = 0x80;
                        c.a = g->menu_alpha_b;
                        fn_8002C2B0(g->win_x + 0x47, g->win_y + 5, 1, 0xC, 0x14, &c, 0x597);
                        c.r = 0x10;
                        c.g = 0x80;
                        c.b = 0x80;
                        c.a = g->menu_alpha_a;
                        if (g->phase == 0x32) {
                            fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A4);
                        } else if (g->phase == 0x33) {
                            fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A5);
                        } else if (g->phase == 0x34) {
                            fn_8002BCCC(g->win_x + 0x47, g->win_y + 0x1A, 0x14, &c, 0x59F, g->gold - g->menu_amount, 0x5A0);
                            fn_8002C2B0(g->win_x + 0x47, g->win_y + 0x2F, 2, 0xC, 0x14, &c, 0x5A1);
                        }
                    }
                    d.b = d.g = d.r = 0x80;
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    c.a = d.a = g->menu_alpha_a;
                    fn_8002BCCC(g->win_x + 0x20, g->win_y + 0x49, 0x16, &c, 0x94, shown, 0x95);
                    fn_8002BCCC(g->win_x + 0x20, g->win_y + 0x63, 0x16, &c, 0x96, total, 0x97);
                    fn_8002BCCC(g->win_x + 0x20, g->win_y + 0x7D, 0x16, &c, 0x98, g->gold - g->menu_amount, 0x99);
                } else if (g->phase == 0x3B) {
                    d.b = d.g = d.r = 0x80;
                    for (k = 0; k < 3; k++) {
                        if (TestBit(g->menu_flags, k)) {
                            id = ARMY_MON(g_map_units[0][MENU_NODE(base)->garrison[g->menu_slot]].data, fn_8002CD64(k)).id;
                            d.a = g->menu_alpha_a;
                        } else {
                            id = 0;
                            d.a = 0;
                        }
                        fn_8002C8CC(g->win_x + 0xC, g->win_y + k * 0x1C + 0xC, 0xC, 0x18, &d, MON_MSG(id, id + 0xB7));
                        d.a = g->menu_alpha_a;
                    }
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    fn_8002C2B0(g->win_x + 0x20, g->win_y + 0x7D, 1, 8, 0x16, &c, 0x9A);
                }
            }
        }
    }
    if (g->menu_kind == 3) {
        fn_800ACB0C(1, 304.0f, (f32) (g->win_y + 0xA4), 160.0f, 48.0f, g->menu_alpha_d);
        fn_800ABB84(0x41, 328.0f, (f32) (g->win_y + 0xBC), 32.0f, 32.0f, g->menu_alpha_d);
        c.r = 0x80;
        c.g = 0x80;
        c.b = 0x10;
        c.a = g->menu_alpha_d;
        fn_800AC2F0(0, &c, "%3d", 348.0f, (f32) (g->win_y + 0xB0), 24.0f, 24.0f, 6.0f, fn_800A6F54());
        fn_800AC410(0, g->menu_alpha_d, "/512", 402.0f, (f32) (g->win_y + 0xB4), 18.0f, 18.0f, 6.0f);
    }
    if (g->phase == 0) {
        fn_8002CBC8(&g->menu_alpha_d, 0, 0x10);
    } else {
        fn_8002CC58(&g->menu_alpha_d, 0x80, 0x10);
    }
    if (g->menu_kind == 1 || (u8) (g->menu_kind - 2) <= 1 || g->menu_kind == 4) {
        fn_800ACB0C(1, 464.0f, (f32) (g->win_y + 0xA4), 160.0f, 48.0f, g->menu_alpha_c);
        fn_800ABB84(0x49, 488.0f, (f32) (g->win_y + 0xBC), 32.0f, 32.0f, g->menu_alpha_c);
        if (g->gold < 100000) {
            fn_800AC410(0, g->menu_alpha_c, "%5d", 512.0f, (f32) (g->win_y + 0xB0), 24.0f, 24.0f, 6.0f, g->gold);
        } else {
            v = g->gold;
            k = 0;
            while (v > 9) {
                k++;
                v = v / 10;
            }
            fn_800AC410(0, g->menu_alpha_c, "%d", 512.0f, (f32) (g->win_y + 0xB0), (f32) ((k * 6 + 0x60) / (k + 1)), 24.0f, 6.0f, g->gold);
        }
    }
    if (g->phase == 0) {
        fn_8002CBC8(&g->menu_alpha_c, 0, 0x10);
    } else {
        fn_8002CC58(&g->menu_alpha_c, 0x80, 0x10);
    }
    if (TestBit(g->menu_state, 21) == 0) {
        fn_8002CC58(&g->menu_alpha_a, 0x80, 0x10);
        fn_8002CC58(&g->menu_alpha_b, 0x80, 0x10);
    }
}

int fn_8000932C(void)
{
    MapScene* g = &g_map;
    int i;
    int marshal_seller;
    MapNode* node;
    int fac;
    u16 price;

    node = (MapNode*) g_map_units[2][g->menu_base].data;
    fac = g->menu_slot + 1;
    if (node->facility_a != fac && node->facility_b != fac) {
        i = marshal_seller = 0;
        for (i = 0; i < node->garrison_count; i++) {
            if (((ArmySlot*) g_map_units[0][node->garrison[i]].data)->marshal_def->ability == 1) {
                marshal_seller = 1;
                break;
            }
        }
        if (marshal_seller) {
            price = g->unk36[g->menu_slot] * 3 / 4;
        } else {
            price = g->unk36[g->menu_slot];
        }
        if (price <= g->gold) {
            return 1;
        }
    }
    return 0;
}

int fn_80009274(u8 unit, u8 mon, u8 slot)
{
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;

    u = &g_map_units[0][unit];
    if (u != NULL) {
        m = &((ArmySlot*) u->data)->monster[fn_8002CD64(mon)];
        if (m != NULL) {
            sk = fn_800A5660(m->stats.skill[slot].id);
            if (sk != NULL && (sk->category == 1 || sk->category == 3) && m->stats.skill[slot].uses != 0) {
                return 1;
            }
        }
    }
    return 0;
}

int fn_800091B0(u8 unit, u8 mon, u8 slot)
{
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;

    u = &g_map_units[0][unit];
    if (u != NULL && (m = &((ArmySlot*) u->data)->monster[fn_8002CD64(mon)]) != NULL
        && (sk = fn_800A5660(m->stats.skill[slot].id)) != NULL) {
        switch (sk->target_mode) {
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 3;
        }
    }
    return 0;
}

int fn_80008F64(u8 unit, u8 mon, u8 slot, u8 target)
{
    MapUnit* u;
    ArmySlotMonster* m;
    ArmySlotMonster* t;
    const SkillDef* sk;
    int i;

    u = &g_map_units[0][unit];
    if (u != NULL && (m = &((ArmySlot*) u->data)->monster[fn_8002CD64(mon)]) != NULL
        && (sk = fn_800A5660(m->stats.skill[slot].id)) != NULL) {
        switch (sk->effect) {
        case 0:
            if (sk->target_mode == 0) {
                t = &((ArmySlot*) u->data)->monster[fn_8002CD64(target)];
                if (t != NULL) {
                    if (t->stats.hp != 0) {
                        t->stats.hp = t->stats.hp + (t->stats.hp_max * sk->value) / 100;
                        if (t->stats.hp > t->stats.hp_max) {
                            t->stats.hp = t->stats.hp_max;
                        }
                        m->stats.skill[slot].uses--;
                        return 1;
                    }
                    return 0;
                }
            } else if (sk->target_mode == 1) {
                for (i = 0; i < 3; i++) {
                    t = &((ArmySlot*) u->data)->monster[fn_8002CD64(i)];
                    if (t != NULL && t->stats.hp != 0) {
                        t->stats.hp = t->stats.hp + (t->stats.hp_max * sk->value) / 100;
                        if (t->stats.hp > t->stats.hp_max) {
                            t->stats.hp = t->stats.hp_max;
                        }
                    }
                }
                m->stats.skill[slot].uses--;
                return 2;
            }
        case 1:
            t = &((ArmySlot*) u->data)->monster[fn_8002CD64(target)];
            if (t != NULL) {
                if (t->stats.hp == 0) {
                    t->stats.hp = (u32) t->stats.hp_max >> 1;
                    m->stats.skill[slot].uses--;
                    return 1;
                }
                return 0;
            }
        case 8:
            return 0;
        case 9:
            return 0;
        case 10:
            return 0;
        }
    }
    return 0;
}

int fn_80008E58(u8 slot)
{
    MapScene* g = &g_map;
    MapUnit* base;
    MapNode* node;
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;
    u8 missing;
    u16 cost;

    base = &g_map_units[2][g->menu_base];
    if (base != NULL && (node = base->data, u = &g_map_units[node->owner][node->garrison[g->menu_slot]], u != NULL)
        && (m = &((ArmySlot*) u->data)->monster[fn_8002CD64(g->menu_mon)], m != NULL)
        && (sk = fn_800A5660(m->stats.skill[slot].id), sk != NULL)
        && (missing = sk->max_uses - m->stats.skill[slot].uses, missing != 0)) {
        cost = sk->refill_price * missing;
    } else {
        cost = 0;
    }
    if (cost != 0 && cost <= g->menu_amount) {
        return 1;
    }
    return 0;
}

int fn_80008D10(u8 slot)
{
    MapScene* g = &g_map;
    int i;
    int cheap;
    MapNode* node;
    int free_slots;
    int a;
    int b;
    int c;
    u16 price;

    a = TestBit(g->menu_flags, 1);
    b = TestBit(g->menu_flags, 0);
    c = TestBit(g->menu_flags, 2);
    cheap = 0;
    free_slots = 0x200 - (b + a + c);
    node = (MapNode*) g_map_units[2][g->menu_base].data;
    for (i = 0; i < node->garrison_count; i++) {
        if (((ArmySlot*) g_map_units[0][node->garrison[i]].data)->marshal_def->ability == 2) {
            cheap = 1;
            break;
        }
    }
    if (cheap) {
        price = node->shop[slot].price * 3 / 4;
    } else {
        price = node->shop[slot].price;
    }
    if (price <= g->menu_amount && fn_800A6F54() < free_slots) {
        return 1;
    }
    return 0;
}

int fn_80008C50(u8 mon)
{
    MapScene* g = &g_map;
    MapNode* node;
    void** pdata;
    HudMonView* m;
    int hp_max;
    int missing;

    node = (MapNode*) g_map_units[2][g->menu_base].data;
    pdata = &g_map_units[0][node->garrison[g->menu_slot]].data;
    m = (HudMonView*) ((u8*) *pdata + fn_8002CD64(mon) * sizeof(ArmySlotMonster));
    hp_max = m->m.stats.hp_max;
    m = (HudMonView*) ((u8*) *pdata + fn_8002CD64(mon) * sizeof(ArmySlotMonster));
    missing = hp_max - m->m.stats.hp;
    if (missing != 0 && missing <= g->menu_amount) {
        return 1;
    }
    return 0;
}

int fn_800088DC(HudFrame* f)
{
    int n;
    f32 dx;
    f32 dy;
    f32 dw;
    f32 dh;

    n = 0;
    dx = (f32) (f->jx - f->ix);
    dy = (f32) (f->jy - f->iy);
    dw = (f32) (f->jw - f->iw);
    dh = (f32) (f->jh - f->ih);
    if (dx > 0.0f) {
        if (fn_8002CBFC(&f->x, -320.0f + (f32) f->jx, dx / 5.0f) == 0) {
            n = 1;
        }
    } else if (dx < 0.0f) {
        if (fn_8002CB6C(&f->x, -320.0f + (f32) f->jx, -dx / 5.0f) == 0) {
            n = 1;
        }
    } else {
        n = 1;
    }
    if (dy > 0.0f) {
        if (fn_8002CBFC(&f->y, -240.0f + (f32) f->jy, dy / 5.0f) == 0) {
            n += 1;
        }
    } else if (dy < 0.0f) {
        if (fn_8002CB6C(&f->y, -240.0f + (f32) f->jy, -dy / 5.0f) == 0) {
            n += 1;
        }
    } else {
        n += 1;
    }
    if (dw > 0.0f) {
        if (fn_8002CBFC(&f->w, (f32) f->jw, dw / 5.0f) == 0) {
            n += 1;
        }
    } else if (dw < 0.0f) {
        if (fn_8002CB6C(&f->w, (f32) f->jw, -dw / 5.0f) == 0) {
            n += 1;
        }
    } else {
        n += 1;
    }
    if (dh > 0.0f) {
        if (fn_8002CBFC(&f->h, (f32) f->jh, dh / 5.0f) == 0) {
            n += 1;
        }
    } else if (dh < 0.0f) {
        if (fn_8002CB6C(&f->h, (f32) f->jh, -dh / 5.0f) == 0) {
            n += 1;
        }
    } else {
        n += 1;
    }
    return n != 4;
}

void fn_80008668(void)
{
    MapScene* g = &g_map;
    GameTexImage** img;
    GameTexImage* im;
    f32 fw;
    f32 fh;

    g->unk10E8 = 0;
    g->engage_frame = 0;
    g->sprite[4].s.flags = 0x88000;
    g->sprite[4].s.draw_count = 0;
    g->sprite[4].s.blend = 1;
    g->sprite[4].s.group = 0;
    g->sprite[4].s.index = 0;
    g->sprite[4].s.sub = 7;
    img = (GameTexImage**) asset_get_image(0, 0, 7);
    g_map.sprite[4].s.image = img;
    im = *img;
    fw = im->width;
    fh = im->height;
    g_map.sprite[4].s.u0 = 0.0f;
    g_map.sprite[4].s.u1 = 47.0f / fw;
    g_map.sprite[4].s.color[0] = 0x80;
    g_map.sprite[4].s.color[1] = 0x80;
    g_map.sprite[4].s.v0 = 176.0f / fh;
    g_map.sprite[4].s.color[2] = 0x80;
    g_map.sprite[4].s.color[3] = 0;
    g_map.sprite[4].s.x = 0.0f;
    g_map.sprite[4].s.y = 0.0f;
    g_map.sprite[4].s.v1 = 214.0f / fh;
    g_map.sprite[4].s.w = 1410.0f;
    g_map.sprite[4].s.h = 1140.0f;
    g_map.sprite[4].angle = -15.0f;
    g_map.sprite[0].s.flags = 0x88000;
    g_map.sprite[0].s.draw_count = 0;
    g_map.sprite[0].s.blend = 0;
    g_map.sprite[0].s.group = 0;
    g_map.sprite[0].s.index = 0;
    g_map.sprite[0].s.sub = 0;
    g_map.sprite[0].s.u0 = 0.0f;
    g_map.sprite[0].s.v0 = 0.0f;
    g_map.sprite[0].s.u1 = 1.0f;
    g_map.sprite[0].s.v1 = 1.0f;
    g_map.sprite[0].s.color[0] = 0x10;
    g_map.sprite[0].s.color[1] = 0x80;
    g_map.sprite[0].s.color[2] = 0x10;
    g_map.sprite[0].s.color[3] = 0x40;
    g_map.sprite[0].s.x = -304.0f;
    g_map.sprite[0].s.y = -190.0f;
    g_map.sprite[0].s.w = 256.0f;
    g_map.sprite[0].s.h = 192.0f;
    g_map.sprite[2].s.flags = 0x88000;
    g_map.sprite[2].s.draw_count = 0;
    g_map.sprite[2].s.blend = 0;
    g_map.sprite[2].s.group = 0;
    g_map.sprite[2].s.index = 0;
    g_map.sprite[2].s.sub = 0;
    g_map.sprite[2].s.u0 = 0.0f;
    g_map.sprite[2].s.v0 = 0.0f;
    g_map.sprite[2].s.u1 = 1.0f;
    g_map.sprite[2].s.v1 = 1.0f;
    g_map.sprite[2].s.color[0] = 0x10;
    g_map.sprite[2].s.color[1] = 0x80;
    g_map.sprite[2].s.color[2] = 0x10;
    g_map.sprite[2].s.color[3] = 0x40;
    g_map.sprite[2].s.x = -320.0f;
    g_map.sprite[2].s.y = -90.0f;
    g_map.sprite[2].s.w = 96.0f;
    g_map.sprite[2].s.h = 96.0f;
    g_map.sprite[1].s.flags = 0x88000;
    g_map.sprite[1].s.draw_count = 0;
    g_map.sprite[1].s.blend = 0;
    g_map.sprite[1].s.group = 4;
    g_map.sprite[1].s.index = 0;
    g_map.sprite[1].s.sub = 0;
    g_map.sprite[1].s.u0 = 0.0f;
    g_map.sprite[1].s.v0 = 0.0f;
    g_map.sprite[1].s.u1 = 1.0f;
    g_map.sprite[1].s.v1 = 1.0f;
    g_map.sprite[1].s.color[0] = 0x80;
    g_map.sprite[1].s.color[1] = 0x10;
    g_map.sprite[1].s.color[2] = 0x10;
    g_map.sprite[1].s.color[3] = 0x40;
    g_map.sprite[1].s.x = 16.0f;
    g_map.sprite[1].s.y = -90.0f;
    g_map.sprite[1].s.w = 256.0f;
    g_map.sprite[1].s.h = 192.0f;
    g_map.sprite[3].s.flags = 0x88000;
    g_map.sprite[3].s.draw_count = 0;
    g_map.sprite[3].s.blend = 0;
    g_map.sprite[3].s.group = 4;
    g_map.sprite[3].s.index = 0;
    g_map.sprite[3].s.sub = 0;
    g_map.sprite[3].s.u0 = 0.0f;
    g_map.sprite[3].s.v0 = 0.0f;
    g_map.sprite[3].s.u1 = 1.0f;
    g_map.sprite[3].s.v1 = 1.0f;
    g_map.sprite[3].s.color[0] = 0x80;
    g_map.sprite[3].s.color[1] = 0x10;
    g_map.sprite[3].s.color[2] = 0x10;
    g_map.sprite[3].s.color[3] = 0x40;
    g_map.sprite[3].s.x = 0.0f;
    g_map.sprite[3].s.y = -90.0f;
    g_map.sprite[3].s.w = 96.0f;
    g_map.sprite[3].s.h = 96.0f;
}

/* A unit step is blocked when the ground there is off the map (terrain 0x63), when it would leave the map (the unit is then reset), or
 * when it would overlap another live unit of the same group. */
static int move_blocked(MapUnit* p, int slot, int side, int self)
{
    int n;
    int j;

    if (side == 0) {
        n = g_map.player_units;
    } else if (side == 1) {
        n = g_map.enemy_units;
    }
    if (fn_8001B768((Vec*) &p->x) == 0x63) {
        return 1;
    }
    if (bounds_fail(p, slot)) {
        return 1;
    }
    for (j = 0; j < n; j++) {
        if (!TestBit(g_map_units[side][j].flags, 4) && TestBit(g_map_units[side][j].flags, 0) && j != self
            && fn_8002CFE0((Vec*) &p->x, (Vec*) &g_map_units[side][j].x, 1.2f * p->radius, 1.2f * g_map_units[side][j].radius) != 0) {
            return 1;
        }
    }
    return 0;
}

int fn_800079D4(void)
{
    MapScene* g = &g_map;
    u32 colors[3] = { 0x10801020, 0x80101020, 0x80601020 };
    Vec tmp;
    Vec save;
    MapUnit* a;
    MapUnit* b;
    MapNode* node;
    MapUnit* e;
    MapUnit* p;
    u8 mode_type;
    u8 t;
    int grp;
    int i;
    int slot;
    int count;
    int hit;

    mode_type = fn_800A6D40();
    if (g->mode != 9) {
        return 0;
    }
    if (g->engage_frame == 5) {
        fn_800AE710(0, g->sel_player);
        fn_800AE710(1, g->sel_enemy);
        fn_800AEE20(0);
        snd_play(0x9009);
    }
    if (g->engage_frame >= 5) {
        fn_800AEDA0();
    }
    if (g->sel_player != 0xFF) {
        a = &g_map_units[0][g->sel_player];
    }
    if (g->sel_enemy != 0xFF) {
        b = &g_map_units[1][g->sel_enemy];
    }
    fn_8002CC8C((Vec*) &g_map_camera.focus[0], (Vec*) &g->unk48[0], (s32*) &g_map_camera.timer);
    if (g->engage_frame == 0x5A) {
        g->flags |= 0x400;
    }
    if (g->engage_frame == 0x6E && a->data != NULL && b->data != NULL) {
        if (g->sel_player < g->player_units && SLOT_DEAD((ArmySlot*) a->data)) {
            if (TestBit(a->flags, 0) == 0) {
                BASE_NODE(a)->garrison[BASE_NODE(a)->garrison_count - 1] = 0xFF;
                BASE_NODE(a)->garrison_count--;
                node = BASE_NODE(a);
                if (node->garrison_count == 0) {
                    node->owner = 1;
                    g_map_units[2][a->base].ring_color = colors[1];
                    e = &g_map_units[1][g->sel_enemy];
                    BASE_NODE(e)->garrison[BASE_NODE(e)->garrison_count] = g->sel_enemy;
                    BASE_NODE(e)->garrison_count++;
                    e->z = g_map_units[2][e->base].z;
                    e->x = g_map_units[2][e->base].x;
                    e->y = g_map_units[2][e->base].y;
                    e->target_z = g_map_units[2][e->base].z;
                    e->target_x = g_map_units[2][e->base].x;
                    e->target_y = g_map_units[2][e->base].y;
                    model_set_default_set(g->sel_enemy + 8, 4);
                    g_map_units[1][g->sel_enemy].flags &= ~1;
                    fn_80096FB8(g->sel_enemy + 8, 0);
                    fn_800178B8(1, a->base);
                }
                a->base = 0xFF;
            }
            a->flags &= ~1;
            a->flags &= ~2;
            a->flags |= 0x10;
            a->unk8 = 0x2328;
            fn_80096FB8(g->sel_player, 0);
            g->retreat_a_timer = 0;
        }
        if (g->sel_enemy < g->enemy_units) {
            if (SLOT_DEAD((ArmySlot*) b->data)) {
                if (TestBit(b->flags, 0) == 0) {
                    BASE_NODE(b)->garrison[BASE_NODE(b)->garrison_count - 1] = 0xFF;
                    BASE_NODE(b)->garrison_count--;
                    node = BASE_NODE(b);
                    if (node->garrison_count == 0) {
                        node->owner = 0;
                        g_map_units[2][b->base].ring_color = colors[0];
                        e = &g_map_units[0][g->sel_player];
                        BASE_NODE(e)->garrison[BASE_NODE(e)->garrison_count] = g->sel_player;
                        BASE_NODE(e)->garrison_count++;
                        e->z = g_map_units[2][e->base].z;
                        e->x = g_map_units[2][e->base].x;
                        e->y = g_map_units[2][e->base].y;
                        e->target_z = g_map_units[2][e->base].z;
                        e->target_x = g_map_units[2][e->base].x;
                        e->target_y = g_map_units[2][e->base].y;
                        model_set_default_set(g->sel_player, 4);
                        g_map_units[0][g->sel_player].flags &= ~1;
                        fn_80096FB8(g->sel_player, 0);
                        fn_800178B8(0, b->base);
                    }
                    b->base = 0xFF;
                }
                b->flags &= ~1;
                b->flags &= ~2;
                b->flags |= 0x10;
                b->unk8 = 0x2328;
                fn_80096FB8(g->sel_enemy + 8, 0);
                g->retreat_b_timer = 0;
            }
        } else if (g->sel_enemy >= g->enemy_units) {
            if (SLOT_DEAD((ArmySlot*) b->data)) {
                g->retreat_b_timer = 0;
                b->flags |= 0x10;
            }
        }
        if (mode_type == 0) {
            fn_800060C8();
        } else {
            if (TestBit(a->flags, 0) != 0) {
                if (fn_800AE69C() != 0 || g->sel_node != 0xFF) {
                    g->retreat_a.x = a->x + (a->x - b->x);
                    g->retreat_a.z = a->z + (a->z - b->z);
                    fn_8001B768(&g->retreat_a);
                    a->timer = 0x96;
                    g->retreat_a_timer = 10;
                    a->flags &= ~8;
                    a->base = 0xFF;
                } else {
                    g->retreat_a_timer = 0;
                    a->timer = 0;
                }
            }
            if (TestBit(b->flags, 0) != 0) {
                if (fn_800AE69C() != 1 || g->sel_node != 0xFF) {
                    g->retreat_b.x = b->x + (b->x - a->x);
                    g->retreat_b.z = b->z + (b->z - a->z);
                    fn_8001B768(&g->retreat_b);
                    b->timer = 0x96;
                    g->retreat_b_timer = 10;
                    b->flags &= ~8;
                    b->base = 0xFF;
                } else {
                    g->retreat_b_timer = 0;
                    b->timer = 0;
                }
            }
        }
    }
    if (g->engage_frame >= 0x6E) {
        if (mode_type == 0) {
            for (grp = 0, slot = 0; grp < 2; grp++, slot += 8) {
                if (grp == 0) {
                    count = g->player_units;
                } else if (grp == 1) {
                    count = g->enemy_units;
                }
                for (i = 0; i < count; i++) {
                    p = &g_map_units[grp][i];
                    if (p->push_timer != 0) {
                        save = *(Vec*) &p->x;
                        fn_8002CC8C((Vec*) &p->x, (Vec*) &p->push_x, (s32*) &p->push_timer);
                        t = fn_8001B768((Vec*) &p->x);
                        if (t != 0x63) {
                            p->unk1A = t;
                            p->y = p->y + p->unk20;
                            model_set_pos(slot + i, (Vec*) &p->x);
                            p->flags |= 4;
                        } else {
                            *(Vec*) &p->x = save;
                            p->push_timer = 0;
                        }
                    }
                }
            }
        } else {
            if (g->retreat_a_timer != 0) {
                tmp = *(Vec*) &a->x;
                fn_8002CC8C(&tmp, &g->retreat_a, &g->retreat_a_timer);
                hit = 0;
                for (grp = 0; grp < 3; grp++) {
                    if (grp == 0) {
                        count = g->player_units;
                    } else if (grp == 1) {
                        count = g->enemy_units;
                    } else {
                        count = g->node_count;
                    }
                    for (i = 0; i < count; i++) {
                        if (TestBit(g_map_units[grp][i].flags, 0) && (grp != 0 || i != g->sel_player)
                            && (g->sel_node != 0xFF || grp != 1 || i != g->sel_enemy) && (grp != 2 || i != g->sel_node)
                            && fn_8002CFE0(&tmp, (Vec*) &g_map_units[grp][i].x, a->radius, 1.2f * g_map_units[grp][i].radius)) {
                            g->retreat_a_timer = 0;
                            hit = 1;
                            break;
                        }
                    }
                    if (hit) {
                        break;
                    }
                }
                if (!hit) {
                    if (fn_8001B768(&tmp) != 0x63 && bounds_fail(&g_map_units[0][g->sel_player], g->sel_player) == 0) {
                        a->x = tmp.x;
                        a->y = tmp.y;
                        a->z = tmp.z;
                        a->unk1A = fn_8001B768((Vec*) &a->x);
                        a->y = a->y + a->unk20;
                        model_set_pos(g->sel_player, (Vec*) &a->x);
                        a->flags |= 4;
                    } else {
                        g->retreat_a_timer = 0;
                    }
                }
            }
            if (g->retreat_b_timer != 0) {
                tmp = *(Vec*) &b->x;
                fn_8002CC8C(&tmp, &g->retreat_b, &g->retreat_b_timer);
                hit = 0;
                for (grp = 0; grp < 3; grp++) {
                    if (grp == 0) {
                        count = g->player_units;
                    } else if (grp == 1) {
                        count = g->enemy_units;
                    } else {
                        count = g->node_count;
                    }
                    for (i = 0; i < count; i++) {
                        if (TestBit(g_map_units[grp][i].flags, 0) && (g->sel_node != 0xFF || grp != 0 || i != g->sel_player)
                            && (grp != 1 || i != g->sel_enemy) && (grp != 2 || i != g->sel_node)
                            && fn_8002CFE0(&tmp, (Vec*) &g_map_units[grp][i].x, b->radius, 1.2f * g_map_units[grp][i].radius)) {
                            g->retreat_b_timer = 0;
                            hit = 1;
                            break;
                        }
                    }
                    if (hit) {
                        break;
                    }
                }
                if (!hit) {
                    if (fn_8001B768(&tmp) != 0x63 && bounds_fail(&g_map_units[1][g->sel_enemy], g->sel_enemy + 8) == 0) {
                        b->x = tmp.x;
                        b->y = tmp.y;
                        b->z = tmp.z;
                        b->unk1A = fn_8001B768((Vec*) &b->x);
                        b->y = b->y + b->unk20;
                        model_set_pos(g->sel_enemy + 8, (Vec*) &b->x);
                        b->flags |= 4;
                    } else {
                        g->retreat_b_timer = 0;
                    }
                }
            }
        }
    }
    if ((mode_type == 0 && g->engage_frame == 0x78)
        || (mode_type == 1
            && (g->engage_frame == 0x78 || (g->engage_frame >= 0x6E && g->retreat_a_timer == 0 && g->retreat_b_timer == 0)))) {
        if (g->sel_player < g->player_units) {
            a->flags |= 2;
            fn_80096B14(g->sel_player, 4);
            model_set_default_set(g->sel_player, 4);
        }
        if (g->sel_enemy < g->enemy_units) {
            b->flags |= 2;
            fn_80096B14(g->sel_enemy + 8, 4);
            model_set_default_set(g->sel_enemy + 8, 4);
        }
        g->sel_player = 0xFF;
        g->sel_enemy = 0xFF;
        g->sel_node = 0xFF;
        g->mode = 0;
        g->engage_frame = 0;
        return 1;
    }
    if (TestBit(g->flags, 11) == 0) {
        g->engage_frame++;
    }
    return 0;
}

/* The engagement overlay (map mode 9): the screen frame and, during the approach, the battle start flash. */
static void engage_overlay(void)
{
    MapScene* g = &g_map;
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c2 = { 0x10, 0x80, 0x10, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };

    if (g->mode == 9) {
        fn_8002AB14(&c);
        if (g->engage_frame >= 6 && g->engage_frame < 0x5C) {
            fn_800AED60();
        }
    }
}

void fn_80007618(void)
{
    MapScene* g = &g_map;
    GXColor c = { 0x80, 0x80, 0x80, 0 };

    c.a = g->gauge[0];
    fn_800ACB0C(1, 86.0f, 416.0f, 144.0f, 48.0f, g->gauge[0]);
    fn_8002C6C4(0xAE, 0x1A8, 3, 0x1E, &c, 0xA6);
    fn_800ABB84(7, 110.0f, 440.0f, 32.0f, 32.0f, g->gauge[0]);
    c.a = g_map.gauge[1];
    fn_800ACB0C(1, 246.0f, 416.0f, 144.0f, 48.0f, g_map.gauge[1]);
    fn_8002C6C4(0x14E, 0x1A8, 3, 0x1E, &c, 0xA7);
    fn_800ABB84(9, 270.0f, 440.0f, 32.0f, 32.0f, g_map.gauge[1]);
    c.a = g_map.gauge[2];
    fn_800ACB0C(1, 406.0f, 416.0f, 144.0f, 48.0f, g_map.gauge[2]);
    fn_8002C6C4(0x1EE, 0x1A8, 3, 0x1E, &c, 0xA8);
    fn_800ABB84(8, 430.0f, 440.0f, 32.0f, 32.0f, g_map.gauge[2]);
    if (TestBit(g_map.flags, 0)) {
        fn_8002CBC8(&g->gauge[0], 0, 0x10);
        fn_8002CBC8(&g->gauge[1], 0, 0x10);
        fn_8002CBC8(&g->gauge[2], 0, 0x10);
        return;
    }
    switch (g->mode) {
    case 0:
        if (g->phase == 10) {
            fn_8002CBC8(&g->gauge[0], 0, 0x10);
            fn_8002CBC8(&g->gauge[1], 0, 0x10);
            fn_8002CBC8(&g->gauge[2], 0, 0x10);
        } else if (g->phase < 10) {
            fn_8002CC58(&g->gauge[0], 0x80, 0x10);
            fn_8002CC58(&g->gauge[1], 0x80, 0x10);
            fn_8002CBC8(&g->gauge[2], 0, 0x10);
        } else if (g->phase > 10) {
            fn_8002CBC8(&g->gauge[0], 0, 0x10);
            fn_8002CBC8(&g->gauge[1], 0, 0x10);
            fn_8002CC58(&g->gauge[2], 0x80, 0x10);
        }
        break;
    case 1:
        fn_8002CBC8(&g->gauge[0], 0, 0x10);
        fn_8002CBC8(&g->gauge[1], 0, 0x10);
        fn_8002CC58(&g->gauge[2], 0x80, 0x10);
        break;
    case 2:
        if (g->phase == 11) {
            fn_8002CC58(&g->gauge[0], 0x80, 0x10);
            fn_8002CC58(&g->gauge[1], 0x80, 0x10);
            fn_8002CBC8(&g->gauge[2], 0, 0x10);
        } else {
            fn_8002CBC8(&g->gauge[0], 0, 0x10);
            fn_8002CBC8(&g->gauge[1], 0, 0x10);
            if (((MapNode*) g_map_units[2][g->unk31].data)->owner != 0) {
                fn_8002CBC8(&g->gauge[2], 0, 0x10);
            } else {
                fn_8002CC58(&g->gauge[2], 0x80, 0x10);
            }
        }
        break;
    case 3:
    case 4:
    case 9:
    case 0x3E7:
        fn_8002CBC8(&g->gauge[0], 0, 0x10);
        fn_8002CBC8(&g->gauge[1], 0, 0x10);
        fn_8002CBC8(&g->gauge[2], 0, 0x10);
        break;
    }
}

void fn_80007480(void)
{
    MapScene* g = &g_map;
    int i;
    int ang;
    f32 radius;
    f32 zero;

    g->fx.spark_a.parts = g->fx.spark_a_parts;
    g->fx.spark_a.flags = 0x38000000;
    g->fx.spark_a.draw_count = 0;
    g->fx.spark_a.count = 0x40;
    g->fx.spark_a.blend = 0;
    g->fx.spark_a.group = 0;
    g->fx.spark_a.index = 1;
    g->fx.spark_a.sub = 0;
    zero = 0.0f;
    radius = 10.0f;
    g_map.fx.spark_a.tex = (GameTexBuf*) asset_get_image(0, 1, 0);
    g_map.fx.spark_a.sx = 32.0f;
    g_map.fx.spark_a.sy = 32.0f;
    g_map.fx.spark_a.grow = 1.0f;
    g_map.fx.spark_a.uv0.u = zero;
    g_map.fx.spark_a.uv0.v = zero;
    g_map.fx.spark_a.uv1.u = 1.0f;
    g_map.fx.spark_a.uv1.v = 1.0f;
    g_map.fx.spark_a.color.r = 0x50;
    g_map.fx.spark_a.color.g = 0x50;
    g_map.fx.spark_a.color.b = 0x40;
    g_map.fx.spark_a.color.a = 0x20;
    g_map.fx.spark_a.rot.x = zero;
    g_map.fx.spark_a.rot.y = zero;
    g_map.fx.spark_a.rot.z = zero;
    for (i = 0; i < g->fx.spark_a.count; i++) {
        ang = (rand() % 0x10000) * 2;
        g_map.fx.spark_a_parts[i].pos.z = radius * fn_800A99F4(ang + GAME_ANGLE_HALF_PI);
        g_map.fx.spark_a_parts[i].pos.x = radius * fn_800A99F4(ang);
        g->fx.spark_a.color.a = 0;
        g_map.fx.spark_a_parts[i].alpha = 0;
        g_map.fx.spark_a_parts[i].pos.y = zero;
        g_map.fx.spark_a_parts[i].age = -(rand() % 8);
    }
}

void fn_800072EC(void)
{
    MapScene* g = &g_map;
    int i;
    int ang;
    f32 radius;
    f32 zero;

    g->fx.spark_b.parts = g->fx.spark_b_parts;
    g->fx.spark_b.flags = 0x38000000;
    g->fx.spark_b.draw_count = 0;
    g->fx.spark_b.count = 0x80;
    g->fx.spark_b.blend = 1;
    g->fx.spark_b.group = 0;
    g->fx.spark_b.index = 1;
    g->fx.spark_b.sub = 1;
    zero = 0.0f;
    radius = 10.0f;
    g_map.fx.spark_b.tex = (GameTexBuf*) asset_get_image(0, 1, 1);
    g_map.fx.spark_b.sx = 32.0f;
    g_map.fx.spark_b.sy = 32.0f;
    g_map.fx.spark_b.grow = 1.0f;
    g_map.fx.spark_b.uv0.u = zero;
    g_map.fx.spark_b.uv0.v = zero;
    g_map.fx.spark_b.uv1.u = 1.0f;
    g_map.fx.spark_b.uv1.v = 1.0f;
    g_map.fx.spark_b.color.r = 0x80;
    g_map.fx.spark_b.color.g = 0x80;
    g_map.fx.spark_b.color.b = 0x80;
    g_map.fx.spark_b.color.a = 0x20;
    g_map.fx.spark_b.rot.x = zero;
    g_map.fx.spark_b.rot.y = zero;
    g_map.fx.spark_b.rot.z = zero;
    for (i = 0; i < g->fx.spark_b.count; i++) {
        ang = (rand() % 0x10000) * 2;
        g_map.fx.spark_b_parts[i].pos.z = radius * fn_800A99F4(ang + GAME_ANGLE_HALF_PI);
        g_map.fx.spark_b_parts[i].pos.x = radius * fn_800A99F4(ang);
        g->fx.spark_b.color.a = 0;
        g_map.fx.spark_b_parts[i].alpha = 0;
        g_map.fx.spark_b_parts[i].pos.y = zero;
        g_map.fx.spark_b_parts[i].age = -(rand() % 8);
    }
}

void fn_80007108(void)
{
    MapScene* g = &g_map;
    int i;
    int ang;
    f32 r;
    f32 base_r;
    f32 height;

    g->fx.spark_c.parts = g->fx.spark_c_parts;
    g->fx.spark_c.flags = 0x30000000;
    g->fx.spark_c.draw_count = 0;
    g->fx.spark_c.count = 0x80;
    g->fx.spark_c.blend = 0;
    g->fx.spark_c.group = 0;
    g->fx.spark_c.index = 1;
    g->fx.spark_c.sub = 2;
    g_map.fx.spark_c.tex = (GameTexBuf*) asset_get_image(0, 1, 2);
    base_r = 5.0f;
    height = 20.0f;
    g_map.fx.spark_c.sx = 4.0f;
    g_map.fx.spark_c.sy = 8.0f;
    g_map.fx.spark_c.grow = 1.0f;
    g_map.fx.spark_c.uv0.u = 0.0f;
    g_map.fx.spark_c.uv0.v = 0.0f;
    g_map.fx.spark_c.uv1.u = 1.0f;
    g_map.fx.spark_c.uv1.v = 1.0f;
    g_map.fx.spark_c.color.r = 0x80;
    g_map.fx.spark_c.color.g = 0x80;
    g_map.fx.spark_c.color.b = 0x80;
    g_map.fx.spark_c.color.a = 0x80;
    g_map.fx.spark_c.rot.x = 0.0f;
    g_map.fx.spark_c.rot.y = 1.0f;
    g_map.fx.spark_c.rot.z = 0.0f;
    for (i = 0; i < g->fx.spark_c.count; i++) {
        ang = (rand() % 0x10000) * 2;
        g_map.fx.spark_c_parts[i].pos.z = (base_r + (f32) (i % 5)) * fn_800A99F4(ang + GAME_ANGLE_HALF_PI);
        g_map.fx.spark_c_parts[i].pos.x = (base_r + (f32) (i % 5)) * fn_800A99F4(ang);
        g->fx.spark_c.color.a = 0;
        g_map.fx.spark_c_parts[i].alpha = 0;
        g_map.fx.spark_c_parts[i].pos.y = height;
        g_map.fx.spark_c_parts[i].age = -(rand() % 8);
    }
}

void fn_80006F20(void)
{
    MapScene* g = &g_map;
    int i;
    f32 scale;

    g->fx.dust.flags = 0;
    g->fx.dust.draw_count = 0;
    g_map.fx.dust.tex = (GameTexBuf*) asset_get_image(0, 1, 7);
    scale = 0.0001f;
    g_map.fx.dust.count = 0x40;
    g_map.fx.dust.unk10 = 3.0f;
    g_map.fx.dust.unk14 = 20.0f;
    g_map.fx.dust.rgba.r = 0x80;
    g_map.fx.dust.rgba.g = 0x80;
    g_map.fx.dust.rgba.b = 0x80;
    g_map.fx.dust.rgba.a = 0x20;
    g_map.fx.dust.u0 = 0.0f;
    g_map.fx.dust.v0 = 0.0f;
    g_map.fx.dust.u1 = 1.0f;
    g_map.fx.dust.v1 = 1.0f;
    g_map.fx.dust.corners[0].x = -1.0f;
    g_map.fx.dust.corners[0].y = 20.0f;
    g_map.fx.dust.corners[0].z = 0.0f;
    g_map.fx.dust.corners[1].x = 1.0f;
    g_map.fx.dust.corners[1].y = 20.0f;
    g_map.fx.dust.corners[1].z = 0.0f;
    g_map.fx.dust.corners[2].x = 0.5f;
    g_map.fx.dust.corners[2].y = 0.0f;
    g_map.fx.dust.corners[2].z = 0.0f;
    g_map.fx.dust.corners[3].x = -0.5f;
    g_map.fx.dust.corners[3].y = 0.0f;
    g_map.fx.dust.corners[3].z = 0.0f;
    g_map.fx.dust.rots = g_map.fx.dust_rots;
    for (i = 0; i < g->fx.dust.count; i++) {
        g_map.fx.dust_rots[i].x = scale * (f32) (HSD_Rand() % 62832);
        g_map.fx.dust_rots[i].y = scale * (f32) (HSD_Rand() % 62832);
        g_map.fx.dust_rots[i].z = scale * (f32) (HSD_Rand() % 62832);
    }
}

/* Per-frame update of the four particle groups (fn_800240F4): rising sparks fade and respawn at the base, the ring sparks drift
 * outward and respawn on a circle, the dust motes turn. */
static void spark_a_update(void)
{
    MapScene* g = &g_map;
    int i;

    for (i = 0; i < g->fx.spark_a.count; i++) {
        if (g->fx.spark_a_parts[i].age > 0) {
            g->fx.spark_a_parts[i].pos.y += 0.4f;
            if (fn_8002CBC8(&g->fx.spark_a_parts[i].alpha, 0, 1) == 0) {
                g->fx.spark_a_parts[i].pos.y = 0.0f;
                g->fx.spark_a_parts[i].age = -(rand() % 8);
                g->fx.spark_a_parts[i].alpha = g->fx.spark_a.color.a;
            }
        }
    }
}

static void spark_b_update(void)
{
    MapScene* g = &g_map;
    int i;

    for (i = 0; i < g->fx.spark_b.count; i++) {
        if (g->fx.spark_b_parts[i].age > 0) {
            g->fx.spark_b_parts[i].pos.y += 0.4f;
            if (fn_8002CBC8(&g->fx.spark_b_parts[i].alpha, 0, 4) == 0) {
                g->fx.spark_b_parts[i].pos.y = 0.0f;
                g->fx.spark_b_parts[i].age = -(rand() % 8);
                g->fx.spark_b_parts[i].alpha = g->fx.spark_b.color.a;
            }
        }
    }
}

static void spark_c_update(void)
{
    MapScene* g = &g_map;
    int k;
    f32 rad;
    f32 cz;
    s32 ang;

    for (k = 0; k < g->fx.spark_c.count; k++) {
        if (g->fx.spark_c_parts[k].age > 0) {
            g->fx.spark_c_parts[k].pos.y *= 1.05f;
            g->fx.spark_c_parts[k].pos.x *= 1.1f;
            g->fx.spark_c_parts[k].pos.z *= 1.1f;
            if (fn_8002CBC8(&g->fx.spark_c_parts[k].alpha, 0, 8) == 0) {
                ang = rand() % 0x10000;
                ang *= 2;
                cz = fn_800A99F4(ang + 0x4000);
                rad = 5.0f + (f32) (k % 5);
                g->fx.spark_c_parts[k].pos.z = rad * cz;
                g->fx.spark_c_parts[k].pos.x = rad * fn_800A99F4(ang);
                g->fx.spark_c_parts[k].pos.y = 20.0f;
                g->fx.spark_c_parts[k].age = -(rand() % 8);
                g->fx.spark_c_parts[k].alpha = g->fx.spark_c.color.a;
            }
        }
    }
}

static void dust_update(void)
{
    MapScene* g = &g_map;
    int m;

    for (m = 0; m < g->fx.dust.count; m++) {
        g->fx.dust_rots[m].x += 0.02f;
        g->fx.dust_rots[m].y += 0.02f;
        g->fx.dust_rots[m].z += 0.02f;
    }
}

void fn_80006C80(void)
{
    MapScene* g = &g_map;
    MapUnit* u;
    int side;
    int slot;
    int i;

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 8; i++) {
            u = &g_map_units[side][i];
            slot = side * 8 + i;
            if (TestBit(u->flags, MAPUNIT_ENEMY) == 0) {
                g->fx.dust.rgba.a = u->dust_alpha;
                if (model_is_in_view(slot, NULL, NULL, 1.0f) != 0) {
                    fn_80029EA4(&g->fx.dust, u->dust_view);
                }
                fn_8002CBFC(&u->dust_scale[0], 3.0f, 0.2f);
                fn_8002CBFC(&u->dust_scale[1], 3.0f, 0.2f);
                fn_8002CBFC(&u->dust_scale[2], 3.0f, 0.2f);
                fn_8002CBC8(&u->dust_alpha, 0, 2);
            } else {
                u->dust_scale[0] = 0.2f;
                u->dust_scale[1] = 0.2f;
                u->dust_scale[2] = 0.2f;
                u->dust_alpha = 0x30;
            }
            if (model_is_in_view(slot, NULL, NULL, 1.0f) != 0) {
                if (u->unk1A == 5) {
                    fn_8002CC58(&u->spark_alpha, 0x20, 2);
                    g->fx.spark_a.color.a = u->spark_alpha;
                    fn_8002A7B0(&g->fx.spark_a, u->spark_view);
                } else if (u->unk1A == 2 || u->unk1A == 3) {
                    fn_8002CC58(&u->spark_alpha, 0x80, 8);
                    g->fx.spark_b.color.a = u->spark_alpha;
                    fn_8002A7B0(&g->fx.spark_b, u->spark_view);
                } else if (u->unk1A == 1) {
                    fn_8002CC58(&u->spark_alpha, 0x80, 8);
                    g->fx.spark_c.color.a = u->spark_alpha;
                    fn_8002A7B0(&g->fx.spark_c, u->spark_view);
                } else {
                    fn_8002CBC8(&u->spark_alpha, 0, 8);
                }
            }
        }
    }
    for (i = 0; i < g->fx.spark_a.count; i++) {
        g->fx.spark_a.parts[i].age++;
    }
    g->fx.spark_a.draw_count++;
    for (i = 0; i < g->fx.spark_b.count; i++) {
        g->fx.spark_b.parts[i].age++;
    }
    g->fx.spark_b.draw_count++;
    for (i = 0; i < g->fx.spark_c.count; i++) {
        g->fx.spark_c.parts[i].age++;
    }
    g->fx.spark_c.draw_count++;
}

/* Stand-in (unlinked, see docs/hard-functions.md): the original had a stripped function here whose literals -1440.0, 32.0 and the
 * signed int-to-float constant sit between fn_800060C8's and fn_80006C80's in .rodata. The map grid is 90 cells of 32 units from
 * -1440 (fn_8001B768 is the inverse). Nothing calls it; the linker drops it. */
void map_dead_cell_pos(Vec* out, int gx, int gz)
{
    out->x = -1440.0f + 32.0f * (f32) gx;
    out->z = -1440.0f + 32.0f * (f32) gz;
}

int fn_800060C8(void)
{
    /*D1*/
    PushEntry* top;
    int s3;
    MapUnit* b;
    PushEntry* sp;
    int s4;
    f32 lim;
    PushEntry stack[16];
    f32 dz;
    Vec sum = { 0.0f, 0.0f, 0.0f };
    Vec d = { 0.0f, 0.0f, 0.0f };
    f32* opx;
    int i0;
    int s1;
    f32* opz;
    MapUnit* a;
    f32 dx;
    MapUnit* cur;
    MapScene* g = &g_map;
    int i3;
    int i1;
    int n;
    MapUnit* o;
    f32* orad;
    int i4;
    int s2;
    int owner;
    int i2;
    int j;
    f32 len;
    int count;

    sp = stack;
    for (i0 = 0; i0 < 16; i0++, sp++) {
        sp->side = 0xFF;
        sp->idx = 0xFF;
    }
    if (g->sel_player != 0xFF) {
        a = &g_map_units[0][g->sel_player];
    }
    if (g->sel_enemy != 0xFF) {
        b = &g_map_units[1][g->sel_enemy];
    }
    if (g->sel_node != 0xFF) {
        owner = ((MapNode*) g_map_units[2][g->sel_node].data)->owner;
        switch (owner) {
        case 0:
            a = &g_map_units[2][g->sel_node];
            dz = b->z - a->z;
            dx = b->x - a->x;
            len = sqrtf(dx * dx + dz * dz);
            b->push_z = (dz / len) * (2.0f * a->radius + b->radius) + a->z;
            b->push_x = (dx / len) * (2.0f * a->radius + b->radius) + a->x;
            clamp_push(b);
            fn_8001B768((Vec*) &b->push_x);
            b->flags |= 0x40000;
            b->push_timer = 10;
            if (fn_800AE69C() == 1) {
                b->timer = 0;
            } else {
                b->timer = 0x96;
            }
            stack[0].side = 1;
            stack[0].idx = g->sel_enemy;
            break;
        case 1:
            b = &g_map_units[2][g->sel_node];
            dz = a->z - b->z;
            dx = a->x - b->x;
            len = sqrtf(dx * dx + dz * dz);
            a->push_z = (dz / len) * (2.0f * b->radius + a->radius) + b->z;
            a->push_x = (dx / len) * (2.0f * b->radius + a->radius) + b->x;
            clamp_push(a);
            fn_8001B768((Vec*) &a->push_x);
            a->flags |= 0x40000;
            a->push_timer = 10;
            if (fn_800AE69C() == 0) {
                a->timer = 0;
            } else {
                a->timer = 0x96;
            }
            stack[0].side = 0;
            stack[0].idx = g->sel_player;
            break;
        default:
            return 0;
        }
        printf("type %d\nb %x\np %f\ne %f\n", owner, g->sel_node, a->radius, b->radius);
    }
    if (g->sel_node == 0xFF) {
        dz = b->z - a->z;
        dx = b->x - a->x;
        len = sqrtf(dx * dx + dz * dz);
        a->push_z = 2.0f * (b->radius * (dz / len)) + a->z;
        a->push_x = 2.0f * (b->radius * (dx / len)) + a->x;
        fn_8001B768((Vec*) &a->push_x);
        a->flags |= 0x40000;
        a->push_timer = 10;
        if (fn_800AE69C() == 0) {
            a->timer = 0;
        } else {
            a->timer = 0x96;
        }
        dz = a->z - b->z;
        dx = a->x - b->x;
        len = sqrtf(dx * dx + dz * dz);
        b->push_z = 2.0f * (a->radius * (dz / len)) + b->z;
        b->push_x = 2.0f * (a->radius * (dx / len)) + b->x;
        fn_8001B768((Vec*) &b->push_x);
        b->flags |= 0x40000;
        b->push_timer = 10;
        if (fn_800AE69C() == 1) {
            b->timer = 0;
        } else {
            b->timer = 0x96;
        }
        if (a->radius != b->radius) {
            if (a->radius > b->radius) {
                stack[0].side = 0;
                stack[0].idx = g->sel_player;
            } else if (b->radius > a->radius) {
                stack[0].side = 1;
                stack[0].idx = g->sel_enemy;
            }
        } else {
            stack[0].idx = 0xFF;
            stack[0].side = 0xFF;
        }
    }
    if ((g->sel_node == 0xFF && a->radius != b->radius) || g->sel_node != 0xFF) {
        n = 0;
        while (stack[0].side != 0xFF && stack[0].idx != 0xFF) {
            top = &stack[n];
        again:
            cur = &g_map_units[top->side][top->idx];
            for (s1 = 0; s1 < 2; s1++) {
                if (s1 == 0) {
                    count = g->player_units;
                } else if (s1 == 1) {
                    count = g->enemy_units;
                }
                for (i1 = 0; i1 < count; i1++) {
                    if (TestBit(g_map_units[s1][i1].flags, MAPUNIT_ACTIVE) && !TestBit(g_map_units[s1][i1].flags, MAPUNIT_PUSHED)
                        && fn_8002CFE0((Vec*) &cur->push_x, (Vec*) &g_map_units[s1][i1].x, cur->radius, g_map_units[s1][i1].radius)) {
                        dz = g_map_units[s1][i1].z - cur->push_z;
                        dx = g_map_units[s1][i1].x - cur->push_x;
                        len = sqrtf(dx * dx + dz * dz);
                        top[1].side = s1;
                        n++;
                        top[1].idx = i1;
                        top++;
                        g_map_units[s1][i1].push_z = (dz / len) * (cur->radius + g_map_units[s1][i1].radius) + cur->push_z;
                        g_map_units[s1][i1].push_x = (dx / len) * (cur->radius + g_map_units[s1][i1].radius) + cur->push_x;
                        g_map_units[s1][i1].flags |= 0x40000;
                        g_map_units[s1][i1].push_timer = 10;
                        goto again;
                    }
                }
            }
            if (n == 0) {
                stack[0].side = 0xFF;
                stack[0].idx = 0xFF;
            } else {
                stack[n].side = 0xFF;
                stack[n].idx = 0xFF;
                n--;
            }
        }
        {
            for (s2 = 0; s2 < 2; s2++) {
                if (s2 == 0) {
                    count = g->player_units;
                } else if (s2 == 1) {
                    count = g->enemy_units;
                }
                for (i2 = 0; i2 < count; i2++) {
                    o = &g_map_units[s2][i2];
                    if (TestBit(o->flags, MAPUNIT_ACTIVE) && TestBit(o->flags, MAPUNIT_PUSHED)) {
                        orad = &o->radius;
                        opx = &o->push_x;
                        opz = &o->push_z;
                        for (j = 0; j < g->node_count; j++) {
                            if (fn_8002CFE0((Vec*) opx, (Vec*) &g_map_units[2][j].x, *orad, g_map_units[2][j].radius)) {
                                dz = *opz - g_map_units[2][j].z;
                                dx = *opx - g_map_units[2][j].x;
                                len = sqrtf(dx * dx + dz * dz);
                                d.z = (dz / len) * (g_map_units[2][j].radius + *orad);
                                d.x = (dx / len) * (g_map_units[2][j].radius + *orad);
                                sum.z = sum.z + (d.z - dz);
                                sum.x = sum.x + (d.x - dx);
                                printf("[%d][%d]-%d\n", s2, i2, j);
                                printf("(%f,%f)\n\n", sum.z, sum.x);
                            }
                        }
                    }
                }
            }
        }
        {
            for (s3 = 0; s3 < 2; s3++) {
                if (s3 == 0) {
                    count = g->player_units;
                } else if (s3 == 1) {
                    count = g->enemy_units;
                }
                for (i3 = 0; i3 < count; i3++) {
                    o = &g_map_units[s3][i3];
                    if (TestBit(o->flags, MAPUNIT_PUSHED)) {
                        o->push_z += sum.z;
                        o->push_x += sum.x;
                        fn_8001B768((Vec*) &o->push_x);
                    }
                }
            }
        }
    }
    {
        for (s4 = 0; s4 < 2; s4++) {
            if (s4 == 0) {
                count = g->player_units;
            } else if (s4 == 1) {
                count = g->enemy_units;
            }
            for (i4 = 0; i4 < count; i4++) {
                g_map_units[s4][i4].flags &= ~0x40000;
            }
        }
    }
    return 0;
}

/* Sends unit u to t (a base for kind 2, a unit for kind 0): the target position, and for a base its radius. */
static void set_target(MapUnit* u, MapUnit* t, int kind, int idx)
{
    u->flags |= 4;
    u->target_x = t->x;
    u->target_z = t->z;
    u->unk11 = kind;
    u->unk12 = idx;
    if (u->unk11 == 2) {
        u->unk28 = t->radius;
    } else {
        u->unk28 = 0.0f;
    }
}

/* Keeps the push-out target of a unit inside the map (half size 1408) minus its radius. */
static void clamp_push(MapUnit* u)
{
    f32 lim = 1408.0f - u->radius;
    if (u->push_x > lim) {
        u->push_x = lim;
    }
    if (u->push_x < -lim) {
        u->push_x = -lim;
    }
    if (u->push_z > lim) {
        u->push_z = lim;
    }
    if (u->push_z < -lim) {
        u->push_z = -lim;
    }
}

/* After an engagement retreat: true when the unit would end up outside the map; it is then put back to its idle animation. */
static int bounds_fail(MapUnit* p, int slot)
{
    f32 lim = 1408.0f - p->radius;
    if (p->x > lim || p->x < -lim || p->z > lim || p->z < -lim) {
        p->flags &= ~2;
        fn_80096B14(slot, 0);
        model_set_default_set(slot, 0);
        return 1;
    }
    return 0;
}

static u16 facility_price(MapScene* g, MapNode* node)
{
    int i;
    int cheap = 0;
    for (i = 0; i < node->garrison_count; i++) {
        if (((ArmySlot*) g_map_units[0][node->garrison[i]].data)->marshal_def->ability == 1) {
            cheap = 1;
            break;
        }
    }
    if (cheap) {
        return g->unk36[g->menu_slot] * 3 / 4;
    }
    return g->unk36[g->menu_slot];
}

static u16 shop_price(MapNode* node, u8 slot)
{
    int i;
    int cheap = 0;
    for (i = 0; i < node->garrison_count; i++) {
        if (((ArmySlot*) g_map_units[0][node->garrison[i]].data)->marshal_def->ability == 2) {
            cheap = 1;
            break;
        }
    }
    if (cheap) {
        return node->shop[slot].price * 3 / 4;
    }
    return node->shop[slot].price;
}

static u16 refill_cost(MapScene* g, MapUnit* base, u8 slot)
{
    MapNode* node;
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;
    u8 missing;
    u16 cost;

    if (base != NULL && (node = base->data, u = &g_map_units[node->owner][node->garrison[g->menu_slot]], u != NULL)
        && (m = &((ArmySlot*) u->data)->monster[fn_8002CD64(g->menu_mon)], m != NULL)
        && (sk = fn_800A5660(m->stats.skill[slot].id), sk != NULL)
        && (missing = sk->max_uses - m->stats.skill[slot].uses, missing != 0)) {
        cost = sk->refill_price * missing;
    } else {
        cost = 0;
    }
    return cost;
}

/* The monster the base menu has selected (the garrisoned unit menu_slot, monster menu_mon), NULL when there is none. */
static ArmySlotMonster* sel_monster(MapScene* g, MapUnit* base)
{
    MapNode* node;
    MapUnit* u;
    ArmySlotMonster* m;

    if (base != NULL && (node = base->data, u = &g_map_units[node->owner][node->garrison[g->menu_slot]], u != NULL)
        && (m = &((ArmySlot*) u->data)->monster[fn_8002CD64(g->menu_mon)], m != NULL)) {
        return m;
    }
    return NULL;
}

/* The base node of a base object. */
static MapNode* node_of(MapUnit* base)
{
    return (MapNode*) base->data;
}


