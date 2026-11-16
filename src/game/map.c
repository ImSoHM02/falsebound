/*
 * Map scene (SCENE_MAP = 6): the real-time map layer. See
 * include/game/map.h, include/game/map_types.h and docs/game-structs.md.
 *
 * Build notes (docs/matching-notes.md, "game/map.c"):
 *  - Region A is built with `-inline deferred,auto`, which emits the functions
 *    and the data in reverse source order. The functions are therefore written
 *    in reverse address order: the highest address first, the lowest (the
 *    first function of the unit) last, and the .bss objects in reverse order of
 *    their addresses.
 *  - The unit is matched in batches by address order. A new batch adds its
 *    functions ABOVE the ones that are already here.
 */
#ifndef TARGET_PC
#define UI_TEXT_FLOAT_FIRST
#endif
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <game/gdiv.h>
#include <sysdolphin/baselib/random.h>
#include <game/card_data.h>
#include <game/battle.h>
#include <game/light.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/sound_if.h>
#include <game/sin.h>
#include <game/map.h>
#include <game/event.h>

/* The number/text helpers ui_num_printf (colour) and ui_num_printf_alpha (alpha) take the colour or alpha and the format before the floats in
 * their definitions (ui.h), but this unit's calls evaluate the float arguments first: their literals enter the .rodata pool
 * before the format strings (306.0 before "\x82r", 18.0 before "%4d"). The console build declares them with the floats first (same
 * registers) and the calls are written MAP_NUM_C/_A(flags, x, y, w, h, spacing, colour, fmt, ...), like HUD_TEXT in hud.c and
 * BATTLE_NUM_C/_A in battle.c. On PC the real prototypes are used and the macros put the arguments back in the definition's order. */
#ifdef TARGET_PC
#define MAP_NUM_C(flags, x, y, w, h, sp, color, fmt, ...) ui_num_printf(flags, color, fmt, x, y, w, h, sp, ##__VA_ARGS__)
#define MAP_NUM_A(flags, x, y, w, h, sp, alpha, fmt, ...) ui_num_printf_alpha(flags, alpha, fmt, x, y, w, h, sp, ##__VA_ARGS__)
#else
int ui_num_printf(int flags, f32 x, f32 y, f32 w, f32 h, f32 spacing, GXColor* color, const char* fmt, ...);
int ui_num_printf_alpha(int flags, f32 x, f32 y, f32 w, f32 h, f32 spacing, u8 alpha, const char* fmt, ...);
#define MAP_NUM_C ui_num_printf
#define MAP_NUM_A ui_num_printf_alpha
#endif

/*
 * .data (in definition order): the stage geometry table (MapStageNode, 25 stages x 8 bases; a base with type 0xFF is an unused slot) and the blink alpha of the
 * radar pointer. The rest of the unit's .data (0x801821C4-0x80182328) is the compiler's jump tables.
 */
MapStageNode map_stage_nodes[MAP_STAGE_NODE_ROWS][8] = {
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
u8 map_radar_blink = 0x80;

/*
 * .bss: -inline deferred lays the objects out in reverse order of definition, so they are defined
 * from the highest address down. The unit's .bss is 0x8018E280-0x80195DC0 (0x7B40 bytes); the
 * objects with unknown contents are plain arrays for now.
 */
MapPadSnap g_map_pad;
MapCamera g_map_camera;
MapLightKey g_map_light_keys[3][3];                   /* [story][light]: keys of the ambient, directional and point light (0x120 bytes) */
MapLightDesc g_map_light_descs[3];                     /* point light parameters per key */
MapLightState g_map_lights[3];                    /* ambient, directional and point light being blended */
MapFogKey g_map_fog_keys[3];                        /* the three fog keys */
MapFogState g_map_fog;                         /* the fog being blended */
MapNodes g_map_nodes;
MapUnit g_map_units[3][MAP_UNITS_PER_SIDE];
u32 map_menu_panel_cur;
HudPanel map_menu_panels[2];                         /* the two menu panels the unit info window flips between (HudPanel, 0x58 bytes each) */
MapScene g_map;

static void clamp_push(MapUnit* u);
static u16 facility_price(void);
static u16 shop_price(MapNode* node, u8 slot);
static u16 refill_cost(u8 slot);
static void refill_uses(u8 slot);
static int missing_hp(u8 mon);
static int bounds_fail(int side, s32 unit);

/* The base node a unit is in or heads to; all three monsters of an army slot are dead. */
static MapNode* base_node(MapUnit* u)
{
    return (MapNode*) g_map_units[MAP_SIDE_BASES][u->base].data;
}
#define BASE_NODE(u) base_node(u)
#define SLOT_DEAD(s) ((s)->monster[0].stats.hp == 0 && (s)->monster[1].stats.hp == 0 && (s)->monster[2].stats.hp == 0)

static MapNode* node_of(MapUnit* base);

#define MENU_NODE(base) ((MapNode*) (base)->data)

/* Monster i of an ArmySlot (MapUnit.data), reached the way the original does: the ArmySlot seen from the start of monster i.
 * ArmySlot and ArmySlotMonster hold pointers (def, roster, marshal_def, marshal_rec), so the stride is sizeof(ArmySlotMonster)
 * (0x24 on the GameCube, 0x2C on x64), never a literal 0x24. */
#define ARMY_MON(data, i) (((HudMonView*) ((u8*) (data) + (i) * sizeof(ArmySlotMonster)))->m)

/* A node seen from `off` bytes into it (the original indexes the facility bytes and timers by adding to the pointer).
 * x64-safe: pointer-free (MapNode has no pointer field). */
#define NODE_AT(n, off) ((MapNode*) ((u8*) (n) + (off)))

/* Layout of the unit info window and its tip box, in screen pixels. */
#define INFO_X 16
#define INFO_Y 16
#define INFO_W 280
#define INFO_H 448
#define TIP_X 304
#define TIP_Y 88
#define TIP_W 320
#define TIP_H 156
/* The three monster tiles of the status windows are MON_TILE_STEP apart; the info cursor over tile i is at
 * (info_x + INFO_TILE_X + i * MON_TILE_STEP, info_y + INFO_TILE_Y), INFO_TILE_SIZE square. */
#define MON_TILE_STEP 87
#define INFO_TILE_X 15
#define INFO_TILE_Y 334
#define INFO_TILE_SIZE 76

static int move_blocked(MapUnit* unit, int slot, int side, s32 self);

double atan2(double y, double x);
static void set_target(MapUnit* u, MapUnit* side, int kind, u8 idx);
static void engage_overlay(void);
static void set_box(Vec* pts, f32 x0, f32 x1, f32 y0, f32 y1);
static void sel_outline_update(void);
static void timer_bar(int x, int off, int y, u16 timer, u8 alpha);
static void spark_a_update(void);
static void spark_b_update(void);
static void spark_c_update(void);
static void dust_update(void);
void map_dead_cell_pos(Vec* out, int gx, int gz);
/* @@NEXT_BATCH_ABOVE@@ */

/* @@BLOCK_80024008@@ map_clock_tick..map_enter and their file-scope helpers go below this line, highest address first. */

#include <game/scene.h>
#include <game/fog.h>
void map_input(void);
void map_script_step(void);
void map_cam_cycle(void);
void map_lights_update(void);
void map_fog_update(void);
void map_draw_menu_panels(void);
void map_menu_panel_set_row(int row, int icon, u16 msg);
void map_menu_panel_clear(void);
void map_clock_tick(void);
void map_exit(void);
void map_update(void);
void map_draw_hud(void);
void map_draw_3d(void);
void map_enter(int resume);
void map_lights_init(void);
void map_env_unpack(void);


/* A transform record of the map scene seen at a byte offset. x64-safe: pointer-free; every use is below
 * MapScene offset 0x620 (0xB0, 0x2AC, 0x308, 0x3C4), before the first pointer field (radar_line.pts). The fields
 * further in (the pointer mark and link at 0x1048 / 0x1098, the info cursor trail) are named members now. */
#define XFORM_4008(p, off) ((HudXform*) ((u8*) (p) + (off)))

/* Shows the models of the units on the map and of the bases at their positions (the same loop runs on a fresh entry and on every
 * resume). Units not on the map are hidden. */
static void place_models(void)
{
    s32 side;
    s32 i;

    for (side = 0; side < 3; side++) {
        for (i = 0; i < 8; i++) {
            if (side == MAP_SIDE_BASES) {
                model_set_visible(i + 0x1E, 1);
                model_set_pos(i + 0x1E, &g_map_units[MAP_SIDE_BASES][i].pos);
                model_set_rot(i + 0x1E, (Vec*) &g_map_units[MAP_SIDE_BASES][i].rot_x);
            } else if (TestBit(g_map_units[side][i].flags, MAPUNIT_ACTIVE)) {
                model_set_visible(side * 8 + i, 1);
                model_set_pos(side * 8 + i, &g_map_units[side][i].pos);
                g_map_units[side][i].heading = atan2(g_map_units[side][i].vel_x, g_map_units[side][i].vel_z);
                model_set_rot(side * 8 + i, (Vec*) &g_map_units[side][i].rot_x);
            } else {
                model_set_visible(side * 8 + i, 0);
            }
        }
    }
}

/* Picks the fog key (day, evening, night) whose time span holds the current hour, key 2 when none does, and sets the fog from it at
 * once with no blend in progress. */
static void fog_init_from_clock(void)
{
    MapScene* g = &g_map;
    int k;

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
    fog_set_simple(g_map_fog.type, (GXColor*) g_map_fog.rgb, g_map_fog.start, g_map_fog.end);
}

/* Sets up the pop-up message windows 0 and 1 (closed, at their default rectangles). Inlined into map_enter: the original's own
 * helper (a fresh &g_map in the caller marks where it starts). */
static void popup_reset(void)
{
    MapScene* g = &g_map;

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
}

/* Resets the engagement counters and builds the range ring (32 points on a circle of radius 250). Inlined into map_enter, like
 * popup_reset. */
static void range_ring_init(void)
{
    MapScene* g = &g_map;
    int k;

    g->cannon_flags = 0;
    g->engage_wait = 0;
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
        g->range_ring.pt[k].x = g->range_radius * math_sin((s32) (32768.0f * (0.20268340408802032f * (f32) k) / 3.1415927f));
        g->range_ring.pt[k].z = g->range_radius * math_sin((s32) (32768.0f * (0.20268340408802032f * (f32) k) / 3.1415927f) + 0x4000);
        g->range_ring.pt[k].y = 0.0f;
    }
    g->pointer.ring_pulse = 1.0f;
}

/* Scene enter hook of the map scene: resume is 0 on a fresh entry (sets up the whole scene) and nonzero when the scene is entered again from
 * a pushed scene (battle, menu); in both cases the models and the lighting are placed again. */
void map_enter(int resume)
{
    char buf[24];
    MapScene* g = &g_map;
    HubScript* ctx;
    MissionScript* script;
    int k;
    int idx;
    int t;
    int start_total;
    int end_total;
    MapUnit* row;

    ctx = hub_get_script();
    script = map_get_script();
    {
    Vec scale_a = { 2.0f, 2.0f, 2.0f };
    Vec scale_b = { 2.0f, 3.0f, 2.0f };
    g->story = game_get_story();
    g->mission = game_get_mission();
    g->stage_id = mission_get_stage();
    g->stage = dbg_var_get(6);
    asset_release(2, 0);
    asset_load(2, 0, g->stage);
    /* A map started without the hub (GameData.flags bit 1 clear, the debug menu): load the stage files and dbg.lsc. */
    if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE) && g->mode != MAPMODE_ENGAGE) {
        g->mode = MAPMODE_INTRO;
        sprintf(buf, "map%003d_map_%003d.dat", g->stage, g->stage);
        dvd_request_queue_simple(0x40000000, buf, map_get_terrain_file(), -1, NULL, 0);
        sprintf(buf, "map%003dW.dat", g->stage);
        dvd_request_queue_simple(0x40000000, buf, map_get_world_file(), -1, NULL, 0);
        dvd_request_queue_simple(0x40000000, "dbg.lsc", map_get_script(), -1, (DvdRequestCallback) map_on_script_loaded, 0);
    }
    /* Back from a battle (mode 9): load the stage files and the script again. */
    if (g->mode == MAPMODE_ENGAGE) {
        sprintf(buf, "map%003d_map_%003d.dat", g->stage, g->stage);
        dvd_request_queue_simple(0x40000000, buf, map_get_terrain_file(), -1, NULL, 0);
        sprintf(buf, "map%003dW.dat", g->stage);
        dvd_request_queue_simple(0x40000000, buf, map_get_world_file(), -1, NULL, 0);
        if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE)) {
            dvd_request_queue_simple(0x40000000, "dbg.lsc", map_get_script(), -1, NULL, 0);
        } else {
            if (g->story == 0) {
                sprintf(buf, "y%02d.lsc", g->mission + 1);
            } else if (g->story == 1) {
                sprintf(buf, "s%02d.lsc", g->mission + 1);
            } else if (g->story == 2) {
                sprintf(buf, "j%02d.lsc", g->mission + 1);
            }
            dvd_request_queue_simple(0x40000000, buf, map_get_script(), -1, NULL, 0);
        }
    }
    /* Fresh entry: the clock, gold and prices (fixed values without the hub, else from the script header), the bases and units,
     * the fade, the camera and every HUD widget. */
    if (resume == 0) {
        g->flags = 0;
        g->konami_state = 0;
        g->input_guard = 0;
        g->draw_count = 0;
        g->phase = MAP_PHASE_TOP;
        g->hover_count = 0;
        g->hover_unit = 0;
        g->hover_side = MAP_SIDE_PLAYER;
        g->prev_count = 0;
        g->prev_unit = 0;
        g->prev_side = MAP_SIDE_PLAYER;
        if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE)) {
            t = dbg_var_get(7);
            if (t == 3) {
                g->flags2 |= 1;
                g->mode = MAPMODE_DEBUG;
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
            end_total = g->end_day * 0xA8C0 + g->end_hour * 0x708 + g->end_minute * 0x1E;
            g->time_left = end_total;
            start_total = g->day * 0xA8C0 + g->hour * 0x708 + g->minute * 0x1E;
            g->time_total = g->time_left = end_total - start_total;
            if ((g->hour == 0x12 && g->minute >= 0x2D) || g->hour > 0x12 || (g->hour == 6 && g->minute <= 0xF) || g->hour < 6) {
                g->flags |= MAPFLAG_NIGHT;
            }
            g->gold = game_get_gold();
            g->facility_price[0] = script->header.value10[0] * 10;
            g->facility_price[1] = script->header.value10[1] * 10;
            g->facility_price[2] = script->header.value10[2] * 10;
            g->facility_price[3] = script->header.value10[3] * 10;
            g->facility_price[4] = script->header.value10[4] * 10;
            g->facility_price[5] = script->header.value10[5] * 10;
            g->facility_price[6] = script->header.value10[6] * 10;
            map_build_bases();
            map_spawn_units();
            place_models();
        }
        map_env_unpack();
        g->fade_flags = FADE_ACTIVE;
        *(u32*) g->unk2A0 = 0;
        g->fade_b = 0;
        g->fade_g = 0;
        g->fade_r = 0;
        g->fade_a = 0x80;
        g->fade_step = 0x10;
        if (!(game_get_flags() & GAME_FLAG_SCRIPT_STARTED)) {
            g->fade_a = 0;
        }
        /* Debug mode: only player unit 0 stays, every other model is hidden. */
        if (TestBit(g->flags2, 0)) {
            for (k = 0, row = g_map_units[MAP_SIDE_PLAYER]; k < 3; k++, row += 8) {
                row[0].flags &= ~1;
                row[1].flags &= ~1;
                row[2].flags &= ~1;
                row[3].flags &= ~1;
                row[4].flags &= ~1;
                row[5].flags &= ~1;
                row[6].flags &= ~1;
                row[7].flags &= ~1;
            }
            g_map_units[MAP_SIDE_PLAYER][0].flags |= 1 << MAPUNIT_ACTIVE;
            for (k = 1; k < 0x28; k++) {
                model_set_visible(k, 0);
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
        hud_xform_reset((HudXform*) g_map_camera.xform);
        g_map_camera.focus[0] = g_map_camera.offset[0];
        g_map_camera.focus[2] = g_map_camera.offset[2];
        map_cam_update();
        map_clock_init();
        map_menu_panel_cur = 0;
        hud_panel_init(&map_menu_panels[0], 0x1AA, 0xF4, 0x80);
        hud_panel_init(&map_menu_panels[1], 0x1AA, 0xF4, 0);
        map_menu_panels[0].flags |= 1;
        popup_reset();
        map_radar_init();
        g->radar_flags |= 1;
        map_status_init();
        map_unit_info_init();
        map_sel_panel_init();
        map_base_menu_init();
        map_engage_init();
        range_ring_init();
        map_spark_a_init();
        map_spark_b_init();
        map_spark_c_init();
        map_dust_init();
    }
    /* Resume after a battle: the loser's unit (both after a draw) loses its target. */
    if (resume != 0) {
        g->flags &= ~MAPFLAG_BATTLE_NEXT;
        g->radar_flags |= 1;
        g->battle_winner = battle_get_winner();
        if (g->battle_winner == 0) {
            g_map_units[MAP_SIDE_ENEMY][g->sel_enemy].flags &= ~(1 << MAPUNIT_TARGET);
        } else if (g->battle_winner == 1) {
            g_map_units[MAP_SIDE_PLAYER][g->sel_player].flags &= ~(1 << MAPUNIT_TARGET);
        } else {
            g_map_units[MAP_SIDE_PLAYER][g->sel_player].flags &= ~(1 << MAPUNIT_TARGET);
            g_map_units[MAP_SIDE_ENEMY][g->sel_enemy].flags &= ~(1 << MAPUNIT_TARGET);
        }
    }
    /* Both: resync the sky and the animation sets, place the models, the lights and fog (set from the clock unless back from a
     * battle), the camera, the pointer and the remaining HUD sprites. */
    g->flags |= MAPFLAG_CLOCK_RESYNC;
    g->flags |= MAPFLAG_UNIT_ANIMS;
    place_models();
    for (idx = 0x14; idx < 0x27; idx++) {
        model_set_scale(idx, &scale_a);
    }
    model_set_scale(0x1D, &scale_b);
    if (g->mode != MAPMODE_ENGAGE) {
        map_lights_init();
        light_set_shadow_cull_dist(100.0f);
        map_lights_update();
        fog_init_from_clock();
        map_fog_update();
    } else {
        map_lights_update();
        map_fog_update();
        /* The original indexes the unit group with the stale counter of the scale loop above (it ends at 39; the
         * indexing is at 0x8002641C), not a side 0-2. On the console the two stores below land at
         * 0x801CDCA8 + 0x1B/0x1C + k * 0x320, inside snd_if's cue table (snd_if 0x801C1060, SndIfState.cues): k = 0-4 and 6-7 hit
         * unused cues, k = 5 (the sixth player unit) overwrites the low byte of skill card 33's (Dian Keto) cue 0 sound 0x903F with
         * move_kind (0x9000 + move_kind) and the first byte of its cue 1 with the speed class, until the next reset (the cue table is
         * loaded once at boot). On PC the same index points into unrelated memory: the stores are skipped there. */
#ifndef TARGET_PC
        row = g_map_units[idx];
#endif
        for (k = 0; k < g->player_units; k++) {
            ArmySlot* s = army_slot_refresh(0, k, -1, 0);
            int m;
            m = 0;
            if (MON_IS_ROSTER(s->monster[0].id)) {
                m = 0;
            } else if (MON_IS_ROSTER(s->monster[1].id)) {
                m = 1;
            } else if (MON_IS_ROSTER(s->monster[2].id)) {
                m = 2;
            }
#ifndef TARGET_PC
            row[k].move_kind = s->monster[m].stats.move_kind;
            row[k].speed_class = s->monster[m].stats.speed;
#endif
        }
    }
    cam_set_eye(0, (Vec*) g_map_camera.eye);
    cam_set_interest(0, (Vec*) g_map_camera.offset);
    map_pointer_init();
    ui_frame_set_palette(0, 0, 0x386C, 0xDAFA, 0xFFFF);
    ui_frame_set_palette(1, 0, 0x386C, 0xDAFA, 0xFFFF);
    ui_frame_set_palette(2, 0, 0x386C, 0xDAFA, 0xFFFF);
    ui_font_set_palette(0, 0, 0x800C, 0xFFFF);
    map_rings_init();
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
    map_menu_outline_init();
    map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
    g->pointer_link.flags = 0x10000000;
    g->pointer_link.draw_count = 0;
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

/* Drops each visible unit's range ring onto the terrain and draws it (inlined into map_draw_3d).
 * Written this way to match the original build; see docs/hard-functions.md, unit_rings_draw. */
static void unit_rings_draw(void)
{
    int side;
    int i;
    int k;
    Vec p;

    for (side = 0; side < 3; side++) {
        for (i = 0; i < 8; i++) {
            if (TestBit(g_map_units[side][i].flags, MAPUNIT_ACTIVE)
                && ((side < 2 && model_is_in_view(side * 8 + i, NULL, NULL, 1.0f) != 0) || (side == MAP_SIDE_BASES && model_get_visible_flag(i + 0x1E) != 0))) {
                for (k = 0; k < 32; k++) {
                    p.x = g_map_units[side][i].ring[k].x + g_map_units[side][i].ring_xf.pos.x;
                    p.z = g_map_units[side][i].ring[k].z + g_map_units[side][i].ring_xf.pos.z;
                    if (map_terrain_at(&p) == 2 && p.y < 0.0f) {
                        p.y = 0.0f;
                    }
                    g_map_units[side][i].ring[k].y = p.y + g_map_units[side][i].ring_pulse;
                }
                hud_draw_line_strip((HudLineStrip*) &g_map_units[side][i].ring_flags, g_map_units[side][i].ring_xf.m);
            }
        }
    }
}

/* Builds the pointer's ground ring (32 points on the terrain) and draws it with the pointer arrow; inlined into
 * map_draw_3d with its own scene pointer.
 * Written this way to match the original build; see docs/hard-functions.md, pointer_ring_draw. */
static void pointer_ring_draw(void)
{
    MapScene* q;
    int k;
    Vec v;

    q = &g_map;
    q->pointer.ring_radius = q->pointer.margin;
    for (k = 0; k < 32; k++) {
        q->pointer.ring[k].x = q->pointer.ring_radius * math_sin((s32) (32768.0f * (0.20268340408802032f * (f32) k) / 3.1415927f));
        q->pointer.ring[k].z = q->pointer.ring_radius * math_sin((s32) (32768.0f * (0.20268340408802032f * (f32) k) / 3.1415927f) + 0x4000);
        v.x = q->pointer.ring[k].x + q->pointer.dest.x;
        v.z = q->pointer.ring[k].z + q->pointer.dest.z;
        if (map_terrain_at(&v) == 2 && v.y < 0.0f) {
            v.y = 0.0f;
        }
        q->pointer.ring[k].y = v.y + q->pointer.ring_pulse;
    }
    hud_draw_line_strip((HudLineStrip*) ((u8*) q + 0x418), (MtxPtr) ((u8*) q + 0x3C4)); /* x64-safe: pointer-free prefix */
    map_draw_pointer_arrow(XFORM_4008(q, 0x308));
}

/* The map's 3D pass, every draw: rebuilds the transforms of the camera, the pointer and every unit and base ring, sets the sky model's
 * frame from the clock when flags bit 30 asks for it, and draws the rings, the sparks and the pointer's link line. */
void map_draw_3d(void)
{
    MapScene* g = &g_map;
    int side;
    int i;
    int count;

    if (g->draw_count == 0) {
        hud_xform_reset(XFORM_4008(g, 0x2AC));
        hud_xform_reset(XFORM_4008(g, 0x308));
        hud_xform_reset(XFORM_4008(g, 0x3C4));
        hud_xform_reset(XFORM_4008(g, 0xB0));
        for (side = 0; side < 3; side++) {
            for (i = 0; i < 8; i++) {
                hud_xform_reset(&g_map_units[side][i].ring_xf);
                hud_xform_reset(&g_map_units[side][i].spark_xf);
                hud_xform_reset(&g_map_units[side][i].dust_xf);
            }
        }
    }
    hud_xform_build(XFORM_4008(g, 0x2AC));
    hud_xform_build((HudXform*) g_map_camera.xform);
    hud_xform_build((HudXform*) &g->pointer.unk304[4]);
    g->pointer.dest = g->pointer.pos;
    hud_xform_build((HudXform*) &g->pointer.unk3C1[3]);
    hud_xform_build(XFORM_4008(g, 0xB0));
    for (side = 0; side < 2; side++) {
        if (side == MAP_SIDE_PLAYER) {
            count = g->player_units;
        } else if (side == MAP_SIDE_ENEMY) {
            count = g->enemy_units;
        }
        for (i = 0; i < count; i++) {
            g_map_units[side][i].ring_xf.pos = g_map_units[side][i].spark_xf.pos = g_map_units[side][i].pos;
            g_map_units[side][i].ring_xf.pos.y = 0.0f;
            hud_xform_build(&g_map_units[side][i].ring_xf);
            hud_xform_build(&g_map_units[side][i].spark_xf);
            model_get_center(side * 8 + i, &g_map_units[side][i].dust_xf.pos);
            hud_xform_build(&g_map_units[side][i].dust_xf);
            map_world_to_screen(&g_map_units[side][i].dust_xf.pos, &g_map_units[side][i].screen);
        }
    }
    for (i = 0; i < g->node_count; i++) {
        g_map_units[MAP_SIDE_BASES][i].ring_xf.pos = g_map_units[MAP_SIDE_BASES][i].pos;
        g_map_units[MAP_SIDE_BASES][i].ring_xf.pos.y = 0.0f;
        hud_xform_build(&g_map_units[MAP_SIDE_BASES][i].ring_xf);
    }
    if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && g->mode != MAPMODE_DEBUG) {
        model_set_dir(0x1D, 1);
    } else {
        model_set_dir(0x1D, 0);
    }
    if (TestBit(g->flags, MAPBIT_CLOCK_RESYNC)) {
        model_set_frame0(0x1D, (f32) (int) ((u32) g->second >> 1) + (f32) ((g->hour - 5) * 0x708 + g->minute * 0x1E));
        g->flags &= ~MAPFLAG_CLOCK_RESYNC;
    }
    unit_rings_draw();

    map_draw_range_ring();
    pointer_ring_draw();

    map_fx_update();
    if ((g->mode == MAPMODE_PLAY && g->phase == MAP_PHASE_MOVE) || (g->mode == MAPMODE_BASE_MENU && g->phase == MAP_PHASE_BASE_TEAM_DEST)) {
        g->link_from = g->pointer.dest;
        map_terrain_at(&g->link_from);
        hud_draw_trail_3d(&g->pointer_link, NULL);
    }
    if (g->draw_count % 20 < 10) {
        g->pointer_mark.x = -((g->pointer_mark.w / 2.0f) - g->pointer.screen_x);
        g->pointer_mark.y = -g->pointer.screen_y;
    }
}

/* Draws the map HUD every draw, in order: unit markers, the open windows, the button plates (rebuilt for the current mode, phase
 * and hovered thing when flagged), the bottom plates, the clock (which also ticks here), popups, the fade and the briefing. */
void map_draw_hud(void)
{
    char buf[8];
    GXColor col;
    MapScene* g = &g_map;
    int side;
    int i;
    int count;
    int n;

    /* Markers: the cannon's target label, then the seconds left over each pushed-back unit. */
    if (TestBit(g->flags, MAPBIT_CANNON_LABEL)) {
        switch (g->engage_state) {
        case 0:
            map_draw_marker(0, g->engage_side, g->engage_target, "\x83\x8d\x83\x62\x83\x4e\x83\x49\x83\x93\x81\x49");
            break;
        case 2:
            map_draw_marker(0, g->engage_side, g->engage_target, "\x83\x5f\x83\x81\x81\x5b\x83\x57\x81\x49");
            break;
        case 3:
            break;
        }
    }
    for (side = 0; side < 2; side++) {
        if (side == MAP_SIDE_PLAYER) {
            count = g->player_units;
        } else if (side == MAP_SIDE_ENEMY) {
            count = g->enemy_units;
        }
        for (i = 0; i < count; i++) {
            if (g_map_units[side][i].timer != 0) {
                sprintf(buf, "%d", g_map_units[side][i].timer / 30);
                map_draw_marker(1, side, i, buf);
            }
        }
    }
    /* The radar slides out in the info pages, the base menu and the non-interactive modes, and in otherwise. */
    if (TestBit(g->radar_flags, 0)) {
        if ((g->mode == MAPMODE_PLAY && g->phase >= MAP_PHASE_INFO) || (g->mode == MAPMODE_BASE_MENU && g->phase != MAP_PHASE_BASE_TEAM_DEST) || g->mode == MAPMODE_ENGAGE || g->mode == MAPMODE_INTRO || g->mode == MAPMODE_END) {
            g->radar_flags |= 0x8000;
            g->radar_flags &= ~0x4000;
        } else {
            g->radar_flags |= 0x4000;
            g->radar_flags &= ~0x8000;
        }
        map_radar_update();
    }
    if (TestBit(g->sel_state, 0)) {
        map_draw_sel_panel();
    }
    if (TestBit(g->stat_flags, 0)) {
        map_status_update();
    }
    if (TestBit(g->info_state, 0)) {
        map_draw_unit_info();
    }
    if (TestBit(g->menu_state, 0)) {
        map_draw_base_list();
    }
    if (TestBit(g->msg_window_flags, 0)) { /* never true: no code sets bit 0 (map_script_step clears it) */
        hud_draw_msg_window((HudMsgRef*) &g->msg_window_flags);
    }
    /* The button plates: refill the hidden panel for the mode, phase and hovered thing, then swap the two. */
    if (TestBit(map_menu_panels[1 - map_menu_panel_cur].flags, 0x1F)) {
        map_menu_panel_clear();
        if (!TestBit(g->flags, MAPBIT_ACTIVE)) {
            if (g->mode == MAPMODE_PLAY) {
                if (g->phase == MAP_PHASE_TOP) {
                    if (g->hover_count == 1) {
                        if (g->hover_side == MAP_SIDE_PLAYER) {
                            map_menu_panel_set_row(1, 0, 0x70);
                            map_menu_panel_set_row(2, 3, 0x7C);
                        } else if (g->hover_side == MAP_SIDE_ENEMY) {
                            map_menu_panel_set_row(2, 3, 0x7C);
                        } else if (g->hover_side == MAP_SIDE_BASES) {
                            if (((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->owner == MAP_OWNER_PLAYER) {
                                map_menu_panel_set_row(2, 0, 0x77);
                            } else if (((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->type < 4) {
                                map_menu_panel_set_row(2, 3, 0x73);
                            } else {
                                map_menu_panel_set_row(2, 3, 0x78);
                            }
                        }
                    }
                    map_menu_panel_set_row(4, 4, 0x6C);
                } else if (g->phase == MAP_PHASE_MOVE) {
                    map_menu_panel_set_row(1, 0, 0x76);
                    map_menu_panel_set_row(3, 1, 0x74);
                } else if (g->phase == MAP_PHASE_INFO) {
                    map_menu_panel_set_row(2, 3, 0x83);
                    map_menu_panel_set_row(3, 1, 0x74);
                } else if (g->phase == MAP_PHASE_INFO_MONSTERS) {
                    if (g->info_kind == 0) {
                        if (g->hover_side == MAP_SIDE_PLAYER) {
                            map_menu_panel_set_row(1, 0, 0x81);
                        }
                        map_menu_panel_set_row(2, 6, 0x7E);
                    } else if (g->info_kind == 1) {
                        if (g->hover_side == MAP_SIDE_PLAYER) {
                            map_menu_panel_set_row(1, 0, 0x81);
                        }
                        map_menu_panel_set_row(2, 6, 0x6D);
                    } else {
                        if (g->hover_side == MAP_SIDE_PLAYER) {
                            map_menu_panel_set_row(1, 0, 0x6D);
                        }
                        map_menu_panel_set_row(2, 6, 0x6F);
                    }
                    map_menu_panel_set_row(3, 1, 0x74);
                } else if (g->phase == MAP_PHASE_CARD_ROWS) {
                    map_menu_panel_set_row(1, 0, 0x7D);
                    map_menu_panel_set_row(3, 1, 0x74);
                } else if (g->phase == MAP_PHASE_CARD_TARGET) {
                    map_menu_panel_set_row(1, 0, 0x7B);
                    map_menu_panel_set_row(3, 1, 0x74);
                } else if (g->phase == MAP_PHASE_CARD_USED) {
                } else if (g->phase == MAP_PHASE_TRAIT_ROWS) {
                    map_menu_panel_set_row(3, 1, 0x82);
                } else if (g->phase == MAP_PHASE_SPECIAL_ROWS) {
                    map_menu_panel_set_row(3, 1, 0x82);
                }
            } else if (g->mode == MAPMODE_UNIT_LIST) {
                switch (g->phase) {
                case MAP_PHASE_TOP:
                    if (g->sel_side == MAP_SIDE_PLAYER && !TestBit(g_map_units[MAP_SIDE_PLAYER][g->sel_unit].flags, MAPUNIT_DEFEATED)) {
                        map_menu_panel_set_row(1, 0, 0x70);
                    }
                    if (g->sel_side == MAP_SIDE_BASES) {
                        if (((MapNode*) g_map_units[MAP_SIDE_BASES][g->sel_unit].data)->type < 4) {
                            map_menu_panel_set_row(2, 3, 0x73);
                        } else {
                            map_menu_panel_set_row(2, 3, 0x78);
                        }
                    } else {
                        map_menu_panel_set_row(2, 3, 0x80);
                    }
                    if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, MAPUNIT_DEFEATED)) {
                        map_menu_panel_set_row(3, 6, 0x84);
                    }
                    break;
                case MAP_PHASE_LIST_QUEUE:
                    if (g->sel_side == MAP_SIDE_PLAYER) {
                        map_menu_panel_set_row(1, 0, 0x70);
                    }
                    map_menu_panel_set_row(2, 3, 0x80);
                    break;
                case MAP_PHASE_LIST_SEND:
                    map_menu_panel_set_row(1, 0, 0x76);
                    map_menu_panel_set_row(2, 3, 0x80);
                    map_menu_panel_set_row(3, 1, 0x74);
                    break;
                case MAP_PHASE_LIST_STATUS:
                    if (g->sel_side != MAP_SIDE_BASES) {
                        map_menu_panel_set_row(2, 3, 0x83);
                    }
                    map_menu_panel_set_row(3, 1, 0x74);
                    break;
                case MAP_PHASE_LIST_STATUS_MONSTERS:
                    if (g->stat_side == 0) {
                        map_menu_panel_set_row(2, 6, 0x7E);
                    } else if (g->stat_side == 1) {
                        map_menu_panel_set_row(2, 6, 0x6D);
                    } else {
                        map_menu_panel_set_row(2, 6, 0x6F);
                    }
                    map_menu_panel_set_row(3, 1, 0x74);
                    break;
                }
                map_menu_panel_set_row(4, 4, 0x6B);
            } else if (g->mode == MAPMODE_BASE_MENU) {
                switch (g->phase) {
                case MAP_PHASE_TOP:
                    if (((MapNode*) g_map_units[MAP_SIDE_BASES][g->menu_base].data)->owner == MAP_OWNER_PLAYER) {
                        map_menu_panel_set_row(2, 0, 0x75);
                    }
                    map_menu_panel_set_row(4, 1, 0x82);
                    break;
                case MAP_PHASE_BASE_TEAM:
                    map_menu_panel_set_row(2, 0, 0x79);
                    map_menu_panel_set_row(4, 1, 0x82);
                    break;
                case MAP_PHASE_BASE_TEAM_DEST:
                    map_menu_panel_set_row(2, 0, 0x76);
                    map_menu_panel_set_row(4, 1, 0x82);
                    break;
                case MAP_PHASE_BASE_BUILD:
                    map_menu_panel_set_row(2, 0, 0x75);
                    map_menu_panel_set_row(4, 1, 0x74);
                    break;
                case MAP_PHASE_BASE_BUILD_ASK:
                    map_menu_panel_set_row(2, 0, 0x7A);
                    map_menu_panel_set_row(4, 1, 0x74);
                    break;
                case MAP_PHASE_BASE_REFILL_UNIT:
                case MAP_PHASE_BASE_REFILL_MONSTER:
                case MAP_PHASE_BASE_REFILL_CARDS:
                    map_menu_panel_set_row(2, 0, 0x75);
                    map_menu_panel_set_row(4, 1, 0x82);
                    break;
                case MAP_PHASE_BASE_REFILL_ASK:
                    map_menu_panel_set_row(2, 0, 0x7F);
                    map_menu_panel_set_row(4, 1, 0x74);
                    break;
                case MAP_PHASE_BASE_SHOP:
                    map_menu_panel_set_row(2, 0, 0x75);
                    map_menu_panel_set_row(4, 1, 0x82);
                    break;
                case MAP_PHASE_BASE_SHOP_ASK:
                    map_menu_panel_set_row(2, 0, 0x72);
                    map_menu_panel_set_row(4, 1, 0x74);
                    break;
                case MAP_PHASE_BASE_HEAL_UNIT:
                case MAP_PHASE_BASE_HEAL_MONSTER:
                case MAP_PHASE_BASE_HEAL_ASK:
                    map_menu_panel_set_row(2, 0, 0x75);
                    map_menu_panel_set_row(4, 1, 0x82);
                    break;
                case MAP_PHASE_BASE_BUILD_DONE:
                case MAP_PHASE_BASE_REFILL_DONE:
                case MAP_PHASE_BASE_SHOP_DONE:
                case MAP_PHASE_BASE_HEAL_DONE:
                    map_menu_panel_set_row(2, 0, 0x71);
                    break;
                }
            }
        }
        map_menu_panels[map_menu_panel_cur = 1 - map_menu_panel_cur].flags &= 0x7FFFFFFF;
        map_menu_panels[map_menu_panel_cur].flags |= 1;
    }
    /* The rest, bottom to top: plates, the engagement overlay, gauges, the clock, popups, the fade and the briefing. */
    map_draw_menu_panels();
    engage_overlay();
    map_draw_gauges();
    map_draw_clock();
    if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && g->mode != MAPMODE_DEBUG) {
        map_clock_tick();
    }
    if (TestBit(g->popup[1].flags, 0)) {
        map_draw_event_popup();
    }
    if (TestBit(g->fade_flags, 0)) {
        hud_draw_fade((HubFade*) &g->fade_flags);
    }
    if (TestBit(g->popup[0].flags, 0)) {
        map_draw_briefing();
    }
    g->draw_count++;
}

/* Sends out every garrisoned unit whose flag 5 is set, toward the target it was given (queued_group, queued_index).
 * Inlined into map_update. */
static void garrison_send_marked(void)
{
    MapScene* g = &g_map;
    MapUnit* b;
    MapUnit* u;
    s32 n;
    int j;

    for (n = 0; n < g->node_count; n++) {
        b = &g_map_units[MAP_SIDE_BASES][n];
        if (node_of(b)->garrison_count != 0) {
            for (j = 0; j < node_of(b)->garrison_count; j++) {
                u = &g_map_units[node_of(b)->owner][node_of(b)->garrison[j]];
                if (TestBit(u->flags, MAPUNIT_PARKED)) {
                    map_unit_leave_base(node_of(b)->owner, node_of(b)->garrison[j], u->queued_group, u->queued_index);
                }
            }
        }
    }
}

/* The map scene's update, every frame. Plays the dawn and dusk cues, runs the engagement step and pushes the battle when it asks,
 * leaves for the hub when the mission ended (bit 12), and otherwise runs the script until a command yields, then input, enemy AI,
 * movement, lights, camera, pointer and garrison upkeep, the cannons and the ground effects. While flags bit 0 holds the map, only
 * A on the event popup is read. */
void map_update(void)
{
    HubScript* ctx;
    MapScene* g = &g_map;
    int i;

    ctx = hub_get_script();
    if (map_get_script()->header.day_cues != 0) {
        if (g->hour == 6 && g->minute == 0xF && TestBit(g->flags, MAPBIT_NIGHT)) {
            snd_play(0x100C);
            g->flags &= ~MAPFLAG_NIGHT;
        }
        if (g->hour == 0x12 && g->minute == 0x2D && !TestBit(g->flags, MAPBIT_NIGHT)) {
            snd_play(0x100D);
            g->flags |= MAPFLAG_NIGHT;
        }
    }
    if (TestBit(g->flags2, 0) == 0) {
        map_engage_step();
        if (TestBit(g->flags, MAPBIT_BATTLE_NEXT)) {
            dbg_var_set(3, g->battle_arena);
            dbg_var_set(7, g_map_lights[0].key);
            scene_request_push(3, 0);
            return;
        }
    }
    if (TestBit(g->flags, MAPBIT_END_MISSION)) {
        if (TestBit(g->flags, MAPBIT_CLEARED)) {
            for (i = 0; i < g->player_units; i++) {
                map_affinity_drift(0, i, 2);
            }
            game_set_flags(0);
            ctx->pc = 0;
            game_set_mission(game_get_mission() + 1);
            g->flags &= ~MAPFLAG_CLEARED;
        }
        game_set_gold(g->gold);
        for (i = 0; i < 16; i++) {
            ctx->flag[i] = 0;
        }
        g->flags &= ~MAPFLAG_END_MISSION;
        snd_play(0x1037);
        scene_request_pop();
        return;
    }
    if (TestBit(g->flags, MAPBIT_ACTIVE)) {
        if (game_pad_query(0, 1, PAD_BUTTON_A) != 0 && TestBit(g->popup[1].flags, 0) && !TestBit(g->popup[1].flags, 0xE)) {
            g->popup[1].flags |= 0x8000;
        }
    } else {
        game_set_flags(game_get_flags() & ~GAME_FLAG_YIELD);
        while (!(game_get_flags() & GAME_FLAG_YIELD)) {
            map_script_step();
        }
        map_input();
        if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && g->mode != MAPMODE_DEBUG) {
            map_enemy_ai();
        }
        map_units_move();
        if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && g->mode != MAPMODE_DEBUG) {
            map_lights_update();
            map_fog_update();
        }
        map_cam_cycle();
        map_cam_update();
        map_pointer_update();
        model_set_pos(0x27, &g->pointer.fx_pos);
        map_hover_update(0x80, 0x20, 8, 6);
        if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && g->mode != MAPMODE_DEBUG) {
            garrison_send_marked();
            map_units_upkeep();
        }
    }
    if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && g->mode != MAPMODE_DEBUG) {
        map_cannon_update();
    }
    spark_a_update();
    spark_b_update();
    spark_c_update();
    dust_update();
}

/* Leaving the map scene needs no clean-up. */
void map_exit(void)
{
}

/* Advances the map clock by 2 game seconds unless flags bit 0 holds the map, and counts down the time limit. Each new day drifts the
 * affinities of the player's units. */
void map_clock_tick(void)
{
    MapScene* g = &g_map;
    int i;

    if (TestBit(g->flags, MAPBIT_ACTIVE) == 0) {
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
                        map_affinity_drift(0, i, 1);
                    }
                }
            }
        }
        if (g->time_left != 0) {
            g->time_left -= 1;
        }
    }
}

/* @@BLOCK_8002066C@@ map_script_step and its file-scope helpers go below this line. */

void map_script_call(u16 target);
int map_base_arena(u8 type);

/* The mission script interpreter: arguments of the current command (HubCmd.arg) as a byte or a halfword at the command offset o. */
#define CB_066c(o) (cmd->arg.b[(o) - 2])
#define CW_066c(o) (cmd->arg.w[((o) - 2) / 2])
#define CS_066c(o) (((s16*) cmd->arg.w)[((o) - 2) / 2])
#define CU_066c (g_map_units[CB_066c(2)][CB_066c(3)])
#define CSLOT_066c ((ArmySlot*) CU_066c.data)
#define NODE_066c(i) ((MapNode*) g_map_units[MAP_SIDE_BASES][(i)].data)

/* The scene state of the battle trigger: the player unit P and the enemy unit E start an engagement at base N (0xFF = in the field). */
#define ENGAGE_066c(P, E, N)                                  \
    g->sel_player = (P);                                      \
    g->sel_enemy = (E);                                       \
    g->sel_node = (N);                                        \
    map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;       \
    g->pointer.flags &= ~0x400;                               \
    g_map_camera.cycle_index = 0;                             \
    g_map_camera.timer = 0xF;                                 \
    map_radar_init();                                            \
    map_sel_panel_init();                                            \
    g->sel_state &= ~1;                                       \
    map_status_init();                                            \
    g->stat_flags &= ~1;                                      \
    map_unit_info_init();                                            \
    g->info_state &= ~1;                                      \
    map_base_menu_init();                                            \
    g->menu_state &= ~1;

/* Executes the command the script context points at, one step per frame (the jump targets are script offsets; map_script_call takes one,
 * 0xFFFF = return). The opcode is map_script_fetch's: the opcode byte, 0x4C6B for a block marker (kind 0x4C), -1 for the skip record
 * that ends a section (kind 0xFF), 0 for any other kind. Unhandled opcodes yield without stepping on. Reference: game-engine.md 3.3. */
void map_script_step(void)
{
    MapScene* g = &g_map;
    MissionScript* script;
    HubScript* ctx;
    HubCmd* cmd;
    int op; /* the opcode, then the counter of the loops in cases 29, 32, 33, 36, 45 and 61 */
    int i;

    script = map_get_script();
    ctx = hub_get_script();
    op = map_script_fetch((MapScriptCtx*) ctx);
    dbg_format_flags(0x19, 0xC, game_get_flags());
    g->msg_window_flags &= ~1;
    switch (op) {
    /* Block marker: takes its script mode (until the main loop's mode is reached) and steps on in the same frame. */
    case SCRIPT_FETCH_MARKER:
        cmd = ctx->cmd;
        if (ctx->mode < SCRIPT_MODE_LOOP) {
            ctx->mode = cmd->arg.w[0];
        }
        ctx->pc++;
        return;
    case SCRIPT_OP_CUTSCENE:
        /* Cut-scene: event script id w2 * 10000 + w4 (category, number; evt_start_id), waits until it ends, then puts the base
         * models (slots 0x1E..0x25) and the pointer model (0x27) back. Bytes 6-15 are not read. */
        /* cmd is read before the scale templates are copied: the block's initialisers come after it. */
        cmd = ctx->cmd;
        {
            Vec scale_a = { 2.0f, 2.0f, 2.0f };
            Vec scale_b = { 5.0f, 5.0f, 5.0f };
            s32 i;

            if (!(game_get_flags() & GAME_FLAG_WAITING)) {
                evt_start_id(CW_066c(4) + CW_066c(2) * 10000);
                game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
            }
            if (evt_is_running() == 0) {
                g->flags |= MAPFLAG_CLOCK_RESYNC;
                for (i = 0; i < 8; i++) {
                    if (TestBit(g_map_units[MAP_SIDE_BASES][i].flags, MAPUNIT_ACTIVE)) {
                        model_set_pos(i + 0x1E, (Vec*) &g_map_units[MAP_SIDE_BASES][i].x);
                        model_set_rot(i + 0x1E, (Vec*) &g_map_units[MAP_SIDE_BASES][i].rot_x);
                        model_set_scale(i + 0x1E, &scale_a);
                    }
                }
                model_set_scale(0x27, &scale_b);
                ctx->pc++;
                game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
                return;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
            return;
        }
    case SCRIPT_OP_FADE_BLACK:
        cmd = ctx->cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            g->fade_r = g->fade_g = g->fade_b = 0;
            g->fade_step = GAME_DIV(0x80, (int) CB_066c(3));
            if (CB_066c(2) == 0) {
                g->fade_flags |= FADE_ACTIVE;
                g->fade_flags |= FADE_OUT;
            } else {
                g->fade_flags |= FADE_IN;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        } else {
            u8 t = CB_066c(2);
            if ((t == 0 && g->fade_a == 0x80) || (t == 1 && g->fade_a == 0)) {
                game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
                ctx->pc++;
            }
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    case SCRIPT_OP_FADE_WHITE:
        cmd = ctx->cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            g->fade_r = g->fade_g = g->fade_b = 0x80;
            g->fade_step = GAME_DIV(0x80, (int) CB_066c(3));
            if (CB_066c(2) == 0) {
                g->fade_flags |= FADE_ACTIVE;
                g->fade_flags |= FADE_OUT;
            } else {
                g->fade_flags |= FADE_IN;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        } else {
            u8 t = CB_066c(2);
            if ((t == 0 && g->fade_a == 0x80) || (t == 1 && g->fade_a == 0)) {
                game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
                ctx->pc++;
            }
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    /* Opcodes 15-17 do nothing. */
    case SCRIPT_OP_NOP_15:
        ctx->pc++;
        return;
    case SCRIPT_OP_NOP_16:
        ctx->pc++;
        return;
    case SCRIPT_OP_NOP_17:
        ctx->pc++;
        return;
    case SCRIPT_OP_FLAG_RANDOM:
        cmd = ctx->cmd;
        ctx->flag[CB_066c(2)] = HSD_Rand() % (CB_066c(3) + 1);
        ctx->pc++;
        return;
    case SCRIPT_OP_CLOCK_BACK: {
        int now;
        int sub;
        int left;

        cmd = ctx->cmd;
        now = g->day * 0xA8C0 + g->hour * 0x708 + g->minute * 0x1E;
        sub = CB_066c(2) * 0xA8C0 + CB_066c(3) * 0x708 + CB_066c(4) * 0x1E;
        now -= sub;
        g->day = now / 43200;
        g->second = 0;
        g->hour = (now % 43200) / 1800;
        g->minute = (now % 1800) / 30;
        g->time_left = g->end_day * 0xA8C0 + g->end_hour * 0x708 + g->end_minute * 0x1E;
        left = g->time_left - (g->day * 0xA8C0 + g->hour * 0x708 + g->minute * 0x1E);
        g->time_left = left;
        g->time_total = left;
        ctx->pc++;
        return;
    }
    case SCRIPT_OP_DAMAGE_SLOT: {
        ArmySlot* slot;
        f32 frac;

        cmd = ctx->cmd;
        slot = army_slot_get(CB_066c(2), CB_066c(3));
        frac = (f32) CB_066c(4) / 100.0f;
        if (slot != NULL) {
            for (i = 0; i < 3; i++) {
                if (slot->monster[i].id != MONSTER_NONE) {
                    u16 hp = slot->monster[i].stats.hp;
                    u16 dmg = (f32) slot->monster[i].stats.hp_max * frac;
                    if (hp > dmg) {
                        slot->monster[i].stats.hp -= dmg;
                    } else {
                        slot->monster[i].stats.hp = 1;
                    }
                }
            }
        }
        ctx->pc++;
        return;
    }
    case SCRIPT_OP_DAMAGE_BASE: {
        MapNode* node;
        ArmySlot* slot;
        f32 frac;
        int k;

        cmd = ctx->cmd;
        i = 0;
        node = (MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data;
        frac = (f32) CB_066c(3) / 100.0f;
        while (i < node->garrison_count) {
            slot = army_slot_get(node->owner, node->garrison[i]);
            if (slot != NULL) {
                for (k = 0; k < 3; k++) {
                    if (slot->monster[k].id != MONSTER_NONE) {
                        u16 hp = slot->monster[k].stats.hp;
                        u16 dmg = (f32) slot->monster[k].stats.hp_max * frac;
                        if (hp > dmg) {
                            slot->monster[k].stats.hp -= dmg;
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
    case SCRIPT_OP_DIALOGUE: {
        int kind;

        /* Dialogue: window b4 (0-2, else all windows are emptied), message w2 (0xFFFF none), portrait group b5 (0 -> image group 5,
         * marshals; 1 -> group 1, monsters; any other value leaves kind uninitialised, no script has one), portrait w6 (0xFF none).
         * Bytes 8-15 are not read. */
        cmd = ctx->cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            if (CB_066c(5) == 0) {
                kind = 5;
            } else if (CB_066c(5) == 1) {
                kind = 1;
            }
            evt_talk(CB_066c(4), CW_066c(2), kind, CW_066c(6), 1);
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        }
        if ((CW_066c(2) == 0xFFFF && evt_window_busy(-1) == 0) || (CW_066c(2) != 0xFFFF && evt_portrait_selected() == 0)) {
            ctx->pc++;
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            return;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    }
    case SCRIPT_OP_CAMERA_BASE:
        cmd = ctx->cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
            g_map_camera.timer = CB_066c(9);
            g->flags |= MAPFLAG_CAMERA_MOVE;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
        } else {
            vec_step_toward((Vec*) g_map_camera.focus, (Vec*) &g_map_units[MAP_SIDE_BASES][CB_066c(8)].x, (s32*) &g_map_camera.timer);
        }
        if (g_map_camera.timer == 0) {
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            g->flags &= ~MAPFLAG_CAMERA_MOVE;
            ctx->pc++;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    case SCRIPT_OP_CAMERA_POINT: {
        Vec target;

        /* Camera focus to the point (s16 w2, w4, w6) in b14 frames. Bytes 8-13 and 15 are not read (case 23: bytes 2-7 and 10-15). */
        cmd = ctx->cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
            g_map_camera.timer = CB_066c(0xE);
            g->flags |= MAPFLAG_CAMERA_MOVE;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
        } else {
            target.x = (f32) CS_066c(2);
            target.y = (f32) CS_066c(4);
            target.z = (f32) CS_066c(6);
            vec_step_toward((Vec*) g_map_camera.focus, &target, (s32*) &g_map_camera.timer);
        }
        if (g_map_camera.timer == 0) {
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            g->flags &= ~MAPFLAG_CAMERA_MOVE;
            ctx->pc++;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    }
    case SCRIPT_OP_WAIT:
        cmd = ctx->cmd;
        if (CW_066c(2) == 0) {
            if (dvd_request_find(3, 1) == 0) {
                ctx->pc++;
            }
        } else {
            if (!(game_get_flags() & GAME_FLAG_WAITING)) {
                game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
                ctx->wait = CW_066c(2);
            }
            if (ctx->wait != 0) {
                ctx->wait--;
            } else {
                game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
                ctx->pc++;
            }
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    case SCRIPT_OP_BRIEFING:
        cmd = ctx->cmd;
        if (TestBit(g->popup[0].flags, 0) == 0) {
            g->popup[0].flags |= 1;
            g->popup[0].flags |= 0x4000;
            g->popup[0].mode = CW_066c(2);
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
            ctx->wait = 10;
        }
        if (ctx->wait != 0) {
            ctx->wait--;
        } else {
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            game_set_flags(game_get_flags() | GAME_FLAG_CAN_CLOSE);
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    case SCRIPT_OP_GOTO:
        cmd = ctx->cmd;
        if (ctx->mode == SCRIPT_MODE_SETUP) {
            game_set_flags(game_get_flags() | GAME_FLAG_SETUP_GOTO);
            map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
        }
        ctx->pc = map_script_offset_to_index(CW_066c(2));
        return;
    case SCRIPT_OP_SET_FLAG:
        cmd = ctx->cmd;
        ctx->flag[CB_066c(2)] = CB_066c(3);
        ctx->pc++;
        return;
    case SCRIPT_OP_SET_FACILITIES: {

        cmd = ctx->cmd;
        if (CB_066c(3) > 6) {
            ((MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data)->facility[0] = 0;
        } else {
            ((MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data)->facility[0] = CB_066c(3) + 1;
        }
        if (CB_066c(4) > 6) {
            ((MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data)->facility[1] = 0;
        } else {
            ((MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data)->facility[1] = CB_066c(4) + 1;
        }
        for (op = 0; op < 2; op++) {
            MapNode* n = NODE_066c(CB_066c(2));
            u8 k = n->facility[op];
            if (k == 1 || k == 2) {
                ((MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data)->timer[op] = HSD_Rand() % 3600;
            }
        }
        ctx->pc++;
        return;
    }
    case SCRIPT_OP_RETURN:
        g->flags &= ~MAPFLAG_ENGAGE_BLOCK;
        if (g->mode == MAPMODE_ENGAGE) {
            if (g->engage_frame < 0x5A) {
                if (ctx->sp != 0) {
                    ctx->sp--;
                }
                ctx->pc = map_script_offset_to_index(ctx->stack[ctx->sp]);
                return;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
            return;
        }
        if (ctx->sp != 0) {
            ctx->sp--;
        }
        ctx->pc = map_script_offset_to_index(ctx->stack[ctx->sp]);
        return;
    case SCRIPT_OP_RETURN_ALL:
        g->flags &= ~MAPFLAG_ENGAGE_BLOCK;
        if (g->mode == MAPMODE_ENGAGE) {
            if (g->engage_frame < 0x5A) {
                ctx->sp = 0;
                ctx->pc = map_script_offset_to_index(ctx->stack[ctx->sp]);
                return;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
            return;
        }
        ctx->sp = 0;
        ctx->pc = map_script_offset_to_index(ctx->stack[ctx->sp]);
        return;
    /* Scripted engagements: each stages a battle and calls a block on its result. */
    case SCRIPT_OP_ENGAGE_MARSHAL: {
        /* Engagement as soon as the player unit of marshal id b3 is out on the map (no distance test): enemy unit b5 is moved to its
         * header placement. In any engagement it waits for frame 100, then calls w6 (won) or w8 (lost). */
        cmd = ctx->cmd;
        if (g->mode != MAPMODE_ENGAGE) {
            for (op = 0; op < g->player_units; op++) {
                Formation* f;
                u8 id;

                id = ((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][op].data)->id;
                f = formation_get(id >> 4, id & 0xF);
                if (f != NULL && TestBit(g_map_units[MAP_SIDE_PLAYER][op].flags, MAPUNIT_ACTIVE) && f->marshal == CB_066c(3)) {
                    g->mode = MAPMODE_ENGAGE;
                    g->input_guard = 0;
                    g->phase = MAP_PHASE_TOP;
                    ENGAGE_066c(op, CB_066c(5), 0xFF)
                    g_map_units[MAP_SIDE_ENEMY][CB_066c(5)].x = script->placement[8 + CB_066c(5)].x;
                    g_map_units[MAP_SIDE_ENEMY][CB_066c(5)].z = script->placement[8 + CB_066c(5)].z;
                    map_terrain_at((Vec*) &g_map_units[MAP_SIDE_ENEMY][CB_066c(5)].x);
                    g->battle_pos[0] = g_map_units[MAP_SIDE_PLAYER][op].x;
                    g->battle_pos[2] = g_map_units[MAP_SIDE_PLAYER][op].z;
                    g->battle_arena = map_terrain_at((Vec*) g->battle_pos);
                    game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
                    return;
                }
            }
            ctx->pc++;
            return;
        }
        if (g->engage_frame == 0x64) {
            if (battle_get_winner() == 0) {
                if (CW_066c(6) != 0) {
                    g->flags |= MAPFLAG_ENGAGE_BLOCK;
                    map_script_call(CW_066c(6));
                    return;
                }
                ctx->pc++;
                return;
            }
            if (CW_066c(8) != 0) {
                map_script_call(CW_066c(8));
                return;
            }
            ctx->pc++;
            return;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    }
    case SCRIPT_OP_ENGAGE_POINT: {
        Vec p;

        cmd = ctx->cmd;
        p.x = (f32) CS_066c(2);
        p.z = (f32) CS_066c(4);
        map_terrain_at(&p);
        if (g->mode != MAPMODE_ENGAGE) {
            for (op = 0; op < g->player_units; op++) {
                f32 reach;

                if (TestBit(g_map_units[MAP_SIDE_PLAYER][op].flags, MAPUNIT_ACTIVE)) {
                    reach = (f32) CW_066c(6) + g_map_units[MAP_SIDE_PLAYER][op].radius;
                    if (vec_distance((Vec*) &g_map_units[MAP_SIDE_PLAYER][op].x, &p) <= reach) {
                        g->mode = MAPMODE_ENGAGE;
                        g->input_guard = 0;
                        g->phase = MAP_PHASE_TOP;
                        ENGAGE_066c(op, CB_066c(0xA), 0xFF)
                        g_map_units[MAP_SIDE_ENEMY][CB_066c(0xA)].pos = p;
                        g->battle_pos[0] = g_map_units[MAP_SIDE_PLAYER][op].x;
                        g->battle_pos[2] = g_map_units[MAP_SIDE_PLAYER][op].z;
                        g->battle_arena = map_terrain_at((Vec*) g->battle_pos);
                        if (CB_066c(0xB) != 0xFF) {
                            g->battle_arena = CB_066c(0xB);
                        }
                        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
                        return;
                    }
                }
            }
            ctx->pc++;
            return;
        }
        if (g->engage_frame == 0x64) {
            if (battle_get_winner() == 0) {
                if (CW_066c(0xC) != 0) {
                    g->flags |= MAPFLAG_ENGAGE_BLOCK;
                    map_script_call(CW_066c(0xC));
                    return;
                }
                ctx->pc++;
                return;
            }
            if (CW_066c(0xE) != 0) {
                map_script_call(CW_066c(0xE));
                return;
            }
            ctx->pc++;
            return;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    }
    case SCRIPT_OP_ENGAGE_BASE:
        cmd = ctx->cmd;
        if (g->mode != MAPMODE_ENGAGE) {
            u8 first = ((MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data)->garrison[0];

            if (first != 0xFF) {
                g->input_guard = 0;
                g->mode = MAPMODE_ENGAGE;
                g->phase = MAP_PHASE_TOP;
                ENGAGE_066c(first, CB_066c(4), CB_066c(2))
                g->battle_pos[0] = g_map_units[MAP_SIDE_BASES][CB_066c(2)].x;
                g->battle_pos[2] = g_map_units[MAP_SIDE_BASES][CB_066c(2)].z;
                map_terrain_at((Vec*) g->battle_pos);
                g->battle_arena = map_base_arena(((MapNode*) g_map_units[MAP_SIDE_BASES][CB_066c(2)].data)->type);
                game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
                return;
            }
            ctx->pc++;
            return;
        }
        if (g->engage_frame == 0x64) {
            if (battle_get_winner() == 0) {
                if (CW_066c(6) != 0) {
                    g->flags |= MAPFLAG_ENGAGE_BLOCK;
                    map_script_call(CW_066c(6));
                    return;
                }
                ctx->pc++;
                return;
            }
            if (CW_066c(8) != 0) {
                map_script_call(CW_066c(8));
                return;
            }
            ctx->pc++;
            return;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    /* Army changes (give, remove), the end of the mission and the switch of the map mode (opcode 40). */
    case SCRIPT_OP_GIVE:
        cmd = ctx->cmd;
        if (CB_066c(4) == 0) {
            roster_init_from_def(CB_066c(5), monster_def_get(CW_066c(2)), roster_get(0, CW_066c(2)));
            monster_set_owned(0, CW_066c(2), 1);
            if (CB_066c(6) != 0) {
                g->flags |= MAPFLAG_ACTIVE;
                map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
                g->popup[1].flags |= 1;
                g->popup[1].flags |= 0x4000;
                g->popup[1].mode = 0;
                g->popup[1].value = CW_066c(2);
                game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
            }
        } else if (CB_066c(4) == 1) {
            skill_card_add(CW_066c(2));
        } else {
            start_unit_give(CW_066c(2));
        }
        ctx->pc++;
        return;
    case SCRIPT_OP_REMOVE:
        cmd = ctx->cmd;
        if (CB_066c(2) == 0) {
            marshal_set_army_slot(0, CB_066c(3), 8);
            marshal_set_unlocked(0, CB_066c(3), 0);
        } else {
            op = 0;
            do {
                Formation* f = formation_get(0, op);
                if (f->monster[0] == MON_SCRIPT_ID(cmd, 3, CB_066c(3))) {
                    f->monster[0] = MONSTER_NONE;
                }
                if (f->monster[1] == MON_SCRIPT_ID(cmd, 3, CB_066c(3))) {
                    f->monster[1] = MONSTER_NONE;
                }
                if (f->monster[2] == MON_SCRIPT_ID(cmd, 3, CB_066c(3))) {
                    f->monster[2] = MONSTER_NONE;
                }
                op++;
            } while (op < 0xA);
            roster_set_formation(0, MON_SCRIPT_ID(cmd, 3, CB_066c(3)), 0xA);
            monster_set_owned(0, MON_SCRIPT_ID(cmd, 3, CB_066c(3)), 0);
        }
        ctx->pc++;
        return;
    case SCRIPT_OP_END_MISSION:
        cmd = ctx->cmd;
        g->mode = MAPMODE_END;
        if (CB_066c(2) == 0) {
            g->flags |= MAPFLAG_END_MISSION;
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
                g->flags |= MAPFLAG_CLEARED;
                g->popup[0].flags |= 1;
                g->popup[0].mode = 1;
                g->popup[0].flags |= 0x4000;
                g->popup[0].value = script->node[7].unkB[5] * 10;
                spent = map_army_rating();
                if (g->popup[0].value > spent) {
                    g->popup[0].value = g->popup[0].value - spent;
                } else {
                    g->popup[0].value = 0;
                }
                g->gold = g->gold + g->popup[0].value;
                for (i = 0; i < 3; i++) {
                    g->popup[0].id[i] = script->reward_cards[i];
                    if (g->popup[0].id[i] != 0xFF) {
                        skill_card_add(g->popup[0].id[i]);
                    }
                }
                game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
                ctx->wait = 10;
            }
            if (ctx->wait != 0) {
                ctx->wait--;
            } else {
                game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
                game_set_flags(game_get_flags() | GAME_FLAG_CAN_CLOSE);
            }
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    case SCRIPT_OP_SCENE:
        cmd = ctx->cmd;
        if (CB_066c(2) != 0) {
            g->input_guard = 0;
            g->phase = MAP_PHASE_TOP;
            map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
            g_map_camera.timer = 0xF;
            map_radar_init();
            map_sel_panel_init();
            g->sel_state &= ~1;
            map_status_init();
            g->stat_flags &= ~1;
            map_unit_info_init();
            g->info_state &= ~1;
            map_base_menu_init();
            g->menu_state &= ~1;
            if (TestBit(g->flags, MAPBIT_ENGAGE_BLOCK) == 0) {
                g->mode = MAPMODE_INTRO;
            }
            evt_start(-1);
        } else {
            map_radar_init();
            g->radar_alpha = 0;
            g->radar_flags |= 1;
            if (TestBit(g->flags, MAPBIT_ENGAGE_BLOCK) == 0) {
                g->mode = MAPMODE_PLAY;
                map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
            }
            evt_stop();
        }
        ctx->pc++;
        return;
    /* Setting up units: enemy squads, player units, pictures, placement on the map, removal and enemy AI. */
    case SCRIPT_OP_ENEMY_SQUAD: {

        cmd = ctx->cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            Formation* f;
            ArmySlot* slot;

            f = formation_set(1, CB_066c(3), CB_066c(5), MON_SCRIPT_ID(cmd, 7, CB_066c(7)), MON_SCRIPT_ID(cmd, 0xC, CB_066c(0xC)), MON_SCRIPT_ID(cmd, 0x11, CB_066c(0x11)));
            slot = army_slot_refresh(1, CB_066c(3), CB_066c(3), 1);
            if (f != NULL && slot != NULL) {
                g_map_units[MAP_SIDE_ENEMY][CB_066c(3)].flags = 0;
                g_map_units[MAP_SIDE_ENEMY][CB_066c(3)].data = slot;
                g_map_units[MAP_SIDE_ENEMY][CB_066c(3)].id = f->marshal;
                asset_load(5, f->marshal, f->marshal);
                for (i = 0; i < 3; i++) {
                    asset_load(1, slot->monster[i].id, monster_card_number(slot->monster[i].id));
                }
                model_load(CB_066c(3) + 8, monster_card_number(slot->monster[0].id));
                marshal_init_level(CB_066c(4), slot->marshal_def, slot->marshal_rec);
                if (CB_066c(7) == 0xFF) {
                    CB_066c(7) = MON_SCRIPT_NONE;
                } else {
                    const SkillDef* sk;

                    roster_init_from_def(CB_066c(6), slot->monster[0].def, slot->monster[0].roster);
                    slot->monster[0].roster->skill[0].id = CB_066c(8);
                    sk = skill_def_get(CB_066c(8));
                    slot->monster[0].roster->skill[0].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[0].roster->skill[1].id = CB_066c(9);
                    sk = skill_def_get(CB_066c(9));
                    slot->monster[0].roster->skill[1].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[0].roster->skill[2].id = CB_066c(0xA);
                    sk = skill_def_get(CB_066c(0xA));
                    slot->monster[0].roster->skill[2].uses = sk != NULL ? sk->max_uses : 0;
                }
                if (CB_066c(0xC) == 0xFF) {
                    CB_066c(0xC) = MON_SCRIPT_NONE;
                } else {
                    const SkillDef* sk;

                    roster_init_from_def(CB_066c(0xB), slot->monster[1].def, slot->monster[1].roster);
                    slot->monster[1].roster->skill[0].id = CB_066c(0xD);
                    sk = skill_def_get(CB_066c(0xD));
                    slot->monster[1].roster->skill[0].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[1].roster->skill[1].id = CB_066c(0xE);
                    sk = skill_def_get(CB_066c(0xE));
                    slot->monster[1].roster->skill[1].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[1].roster->skill[2].id = CB_066c(0xF);
                    sk = skill_def_get(CB_066c(0xF));
                    slot->monster[1].roster->skill[2].uses = sk != NULL ? sk->max_uses : 0;
                }
                if (CB_066c(0x11) == 0xFF) {
                    CB_066c(0x11) = MON_SCRIPT_NONE;
                } else {
                    const SkillDef* sk;

                    roster_init_from_def(CB_066c(0x10), slot->monster[2].def, slot->monster[2].roster);
                    slot->monster[2].stats.level = CB_066c(0x10);
                    slot->monster[2].roster->skill[0].id = CB_066c(0x12);
                    sk = skill_def_get(CB_066c(0x12));
                    slot->monster[2].roster->skill[0].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[2].roster->skill[1].id = CB_066c(0x13);
                    sk = skill_def_get(CB_066c(0x13));
                    slot->monster[2].roster->skill[1].uses = sk != NULL ? sk->max_uses : 0;
                    slot->monster[2].roster->skill[2].id = CB_066c(0x14);
                    sk = skill_def_get(CB_066c(0x14));
                    slot->monster[2].roster->skill[2].uses = sk != NULL ? sk->max_uses : 0;
                }
            }
            army_slot_refresh(1, CB_066c(3), CB_066c(3), 1);
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
            return;
        }
        if (dvd_request_find(3, 1) == 0) {
            ctx->pc++;
            ctx->pc++;
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            return;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    }
    case SCRIPT_OP_PLAYER_UNIT: {
        Formation* f;
        ArmySlot* slot;

        cmd = ctx->cmd;
        f = formation_get(CB_066c(2), CB_066c(4));
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            start_unit_give(CB_066c(4));
            slot = army_slot_refresh(CB_066c(2), CB_066c(3), CB_066c(4), 1);
            if (f != NULL && slot != NULL) {
                g_map_units[MAP_SIDE_PLAYER][CB_066c(3)].data = slot;
                asset_load(5, f->marshal, f->marshal);
                for (i = 0; i < 3; i++) {
                    asset_load(1, slot->monster[i].id, monster_card_number(slot->monster[i].id));
                }
                for (i = 0; i < 3; i++) {
                    if (slot->monster[i].id != MONSTER_NONE) {
                        model_load(CB_066c(3), monster_card_number(slot->monster[i].id));
                        break;
                    }
                }
            }
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
            return;
        }
        if (dvd_request_find(3, 1) == 0 && dvd_request_find(0, 1) == 0) {
            ctx->pc++;
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            return;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    }
    case SCRIPT_OP_LOAD_PICTURE:
        cmd = ctx->cmd;
        if (CB_066c(4) == 0) {
            u16 id = CW_066c(2);
            asset_load(5, id, id);
        } else {
            asset_load(1, CW_066c(2), monster_card_number(CW_066c(2)));
        }
        ctx->pc++;
        return;
    case SCRIPT_OP_UNIT_ON:
        cmd = ctx->cmd;
        g_map_units[CB_066c(2)][CB_066c(3)].flags |= 1 << MAPUNIT_ACTIVE;
        if (CB_066c(2) == 0) {
            g->player_units++;
        } else {
            g->enemy_units++;
        }
        ctx->pc++;
        return;
    case SCRIPT_OP_UNIT_PLACE: {
        GXColor col[3] = { { 0x10, 0x80, 0x10, 0x20 }, { 0x80, 0x10, 0x10, 0x20 }, { 0x80, 0x60, 0x10, 0x20 } };
        int found_idx;
        int found;
        Formation* f;
        int id;
        MapNode* n;

        cmd = ctx->cmd;
        found_idx = 0;
        found = 0;
        id = CSLOT_066c->id;
        f = formation_get(id >> 4, id & 0xF);
        if (f != NULL) {
            CU_066c.id = f->marshal;
        }
        if (CB_066c(4) == 0) {
            if (TestBit(CU_066c.flags, 0)) {
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.base = CB_066c(5);
                map_unit_enter_base(CB_066c(2), CB_066c(3));
                CU_066c.flags &= ~2;
            } else {
                CU_066c.flags &= ~1;
                CU_066c.flags &= ~2;
                model_set_visible(CB_066c(3) + CB_066c(2) * 8, 0);
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.x = g_map_units[MAP_SIDE_BASES][CB_066c(5)].x;
                CU_066c.y = g_map_units[MAP_SIDE_BASES][CB_066c(5)].y;
                CU_066c.z = g_map_units[MAP_SIDE_BASES][CB_066c(5)].z;
                if (CU_066c.base != 0xFF) {
                    for (i = 0; i < NODE_066c(CU_066c.base)->garrison_count; i++) {
                        MapNode* q = NODE_066c(CU_066c.base);

                        if (q->garrison[i] == CB_066c(3)) {
                            found_idx = i;
                            found = 1;
                        }
                        if (found == 1 && i >= found_idx && i < 7) {
                            q->garrison[i] = q->garrison[i + 1];
                        }
                        if (i == 7) {
                            MapNode* m = NODE_066c(CU_066c.base);
                            m->garrison[i] = 0xFF;
                        }
                    }
                    NODE_066c(CU_066c.base)->garrison_count--;
                }
                CU_066c.base = CB_066c(5);
                n = NODE_066c(CU_066c.base);
                n->garrison[NODE_066c(CU_066c.base)->garrison_count] = CB_066c(3);
                NODE_066c(CU_066c.base)->garrison_count++;
            }
        } else {
            if (TestBit(CU_066c.flags, 0) == 0) {
                CU_066c.flags |= 1;
                CU_066c.flags &= ~2;
                model_play_set(CB_066c(3) + CB_066c(2) * 8, 0);
                model_set_default_set(CB_066c(3) + CB_066c(2) * 8, 0);
                CU_066c.x = (f32) CS_066c(6);
                CU_066c.z = (f32) CS_066c(8);
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.target_x = g_map_units[CB_066c(0xA)][CB_066c(0xB)].x;
                CU_066c.target_y = g_map_units[CB_066c(0xA)][CB_066c(0xB)].y;
                CU_066c.target_z = g_map_units[CB_066c(0xA)][CB_066c(0xB)].z;
                CU_066c.flags |= 1 << MAPUNIT_REAIM;
                CU_066c.terrain = map_terrain_at((Vec*) &CU_066c.x);
                CU_066c.y = CU_066c.y + CU_066c.y_offset;
                model_set_pos(CB_066c(3) + CB_066c(2) * 8, (Vec*) &CU_066c.x);
                model_set_visible(CB_066c(3) + CB_066c(2) * 8, 1);
                if (CU_066c.base != 0xFF) {
                    for (i = 0; i < NODE_066c(CU_066c.base)->garrison_count; i++) {
                        MapNode* q = NODE_066c(CU_066c.base);

                        if (q->garrison[i] == CB_066c(3)) {
                            found_idx = i;
                            found = 1;
                        }
                        if (found == 1 && i >= found_idx && i < 7) {
                            q->garrison[i] = q->garrison[i + 1];
                        }
                        if (i == 7) {
                            MapNode* m = NODE_066c(CU_066c.base);
                            m->garrison[i] = 0xFF;
                        }
                    }
                    NODE_066c(CU_066c.base)->garrison_count--;
                }
                CU_066c.base = 0xFF;
            } else {
                CU_066c.flags = CU_066c.flags | 1;
                CU_066c.x = (f32) CS_066c(6);
                CU_066c.z = (f32) CS_066c(8);
                CU_066c.move_kind = CSLOT_066c->monster[0].stats.move_kind;
                CU_066c.speed_class = CSLOT_066c->monster[0].stats.speed;
                CU_066c.radius = 10.0f * (f32) (u32) ((CSLOT_066c->monster[0].def->size_class >> 4) & 0xF);
                CU_066c.target_x = g_map_units[CB_066c(0xA)][CB_066c(0xB)].x;
                CU_066c.target_y = g_map_units[CB_066c(0xA)][CB_066c(0xB)].y;
                CU_066c.target_z = g_map_units[CB_066c(0xA)][CB_066c(0xB)].z;
                CU_066c.flags |= 1 << MAPUNIT_REAIM;
                CU_066c.terrain = map_terrain_at((Vec*) &CU_066c.x);
                CU_066c.y = CU_066c.y + CU_066c.y_offset;
                model_set_pos(CB_066c(3) + CB_066c(2) * 8, (Vec*) &CU_066c.x);
                model_set_visible(CB_066c(3) + CB_066c(2) * 8, 1);
            }
        }
        CU_066c.ring_flags = 0;
        CU_066c.ring_draw_count = 0;
        CU_066c.ring_width = 0x24;
        CU_066c.ring_blend = 0;
        CU_066c.ring_color = col[CB_066c(2)];
        CU_066c.ring_radius = CU_066c.radius;
        /* The ring loop counts with op (dead after the dispatch), and the angle is written at both uses as in range_ring_init. */
        for (op = 0; op < 0x20; op++) {
            CU_066c.ring[op].x = CU_066c.ring_radius * math_sin((s32) (32768.0f * (0.2026834f * (f32) op) / 3.1415927f));
            CU_066c.ring[op].z = CU_066c.ring_radius * math_sin((s32) (32768.0f * (0.2026834f * (f32) op) / 3.1415927f) + 0x4000);
            CU_066c.ring[op].y = 0.0f;
        }
        CU_066c.ring_pulse = 0.5f;
        ctx->pc++;
        return;
    }
    case SCRIPT_OP_UNIT_REMOVE:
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
        model_set_visible(CB_066c(3) + CB_066c(2) * 8, 0);
        if (CB_066c(2) == 0) {
            g->player_units--;
        } else {
            g->enemy_units--;
        }
        ctx->pc++;
        return;
    case SCRIPT_OP_ENEMY_AI:
        cmd = ctx->cmd;
        g_map_units[MAP_SIDE_ENEMY][CB_066c(2)].ai_kind = CB_066c(3);
        g_map_units[MAP_SIDE_ENEMY][CB_066c(2)].ai_state = CB_066c(4);
        g_map_units[MAP_SIDE_ENEMY][CB_066c(2)].ai_target = CB_066c(5);
        ctx->pc++;
        return;
    /* Conditions: most call target w2 when true and w4 when false; 0 steps on, 0xFFFF returns. */
    case SCRIPT_COND_MIDNIGHT:
        cmd = ctx->cmd;
        if (g->hour == 0 && g->minute == 0 && g->second == 0) {
            if (CW_066c(2) != 0) {
                map_script_call(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            map_script_call(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_TIME_UP:
        cmd = ctx->cmd;
        if (g->day == g->end_day && g->hour == g->end_hour && g->minute == g->end_minute) {
            if (CW_066c(2) != 0) {
                map_script_call(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            map_script_call(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_BASE_OWNER:
        cmd = ctx->cmd;
        if (NODE_066c(CB_066c(2))->owner == CB_066c(3)) {
            if (CW_066c(4) != 0) {
                map_script_call(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            map_script_call(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_ENGAGE_AT_BASE:
        cmd = ctx->cmd;
        if (g->mode == MAPMODE_ENGAGE && g->sel_node == CB_066c(6)) {
            if (CW_066c(2) != 0) {
                g->flags |= MAPFLAG_ENGAGE_BLOCK;
                map_script_call(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            map_script_call(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_FLAG_EQ:
        cmd = ctx->cmd;
        if (ctx->flag[CB_066c(2)] == CB_066c(3)) {
            if (CW_066c(4) != 0) {
                map_script_call(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            map_script_call(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_ENGAGE_UNITS:
        cmd = ctx->cmd;
        if (g->mode == MAPMODE_ENGAGE) {
            Formation* f;
            u8 id;

            id = ((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][g->sel_player].data)->id;
            f = formation_get(id >> 4, id & 0xF);
            if (f != NULL && (f->marshal == CB_066c(3) || CB_066c(3) == 0xFF) && (g->sel_enemy == CB_066c(5) || CB_066c(5) == 0xFF)) {
                if (CW_066c(6) != 0) {
                    g->flags |= MAPFLAG_ENGAGE_BLOCK;
                    map_script_call(CW_066c(6));
                    return;
                }
                ctx->pc++;
                return;
            }
        }
        if (CW_066c(8) != 0) {
            map_script_call(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_UNIT_NEAR: {
        Vec p;
        int s;
        int j;

        cmd = ctx->cmd;
        p.x = (f32) CS_066c(2);
        p.z = (f32) CS_066c(4);
        map_terrain_at(&p);
        for (s = 0; s < 2; s++) {
            for (j = 0; j < 8; j++) {
                if (TestBit(g_map_units[s][j].flags, MAPUNIT_ACTIVE)) {
                    Formation* f;
                    u8 id;

                    id = ((ArmySlot*) g_map_units[s][j].data)->id;
                    f = formation_get(id >> 4, id & 0xF);
                    if (f != NULL && s == CB_066c(8) && (CB_066c(9) == 0xFF || CB_066c(9) == f->marshal)) {
                        f32 reach = (f32) CW_066c(6) + g_map_units[s][j].radius;
                        if (vec_distance((Vec*) &g_map_units[s][j].x, &p) <= reach) {
                            if (CW_066c(0xA) != 0) {
                                map_script_call(CW_066c(0xA));
                                return;
                            }
                            ctx->pc++;
                        }
                    }
                }
            }
        }
        if (CW_066c(0xC) != 0) {
            map_script_call(CW_066c(0xC));
            return;
        }
        ctx->pc++;
        return;
    }
    case SCRIPT_COND_UNIT_IN_BASE: {
        MapNode* n;

        cmd = ctx->cmd;
        n = NODE_066c(CB_066c(4));
        if (n->owner == CB_066c(2)
            && (n->garrison[0] == CB_066c(3) || n->garrison[1] == CB_066c(3) || n->garrison[2] == CB_066c(3) || n->garrison[3] == CB_066c(3)
                || n->garrison[4] == CB_066c(3) || n->garrison[5] == CB_066c(3) || n->garrison[6] == CB_066c(3) || n->garrison[7] == CB_066c(3))) {
            if (CW_066c(6) != 0) {
                map_script_call(CW_066c(6));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(8) != 0) {
            map_script_call(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    }
    case SCRIPT_COND_BASE_COUNT: {
        s32 counts[3] = { 0, 0, 0 };

        cmd = ctx->cmd;
        for (i = 0; i < g->node_count; i++) {
            if (NODE_066c(i)->owner == MAP_OWNER_PLAYER) {
                counts[0]++;
            } else if (NODE_066c(i)->owner == MAP_OWNER_ENEMY) {
                counts[1]++;
            } else if (NODE_066c(i)->owner == MAP_OWNER_NEUTRAL) {
                counts[2]++;
            }
        }
        if (CB_066c(3) == counts[CB_066c(2)]) {
            if (CW_066c(4) != 0) {
                map_script_call(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            map_script_call(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    }
    case SCRIPT_COND_CLOCK:
        cmd = ctx->cmd;
        if ((CB_066c(2) == 0xF || CB_066c(2) == g->day) && CB_066c(3) == g->hour && CB_066c(4) == g->minute) {
            if (CW_066c(6) != 0) {
                map_script_call(CW_066c(6));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(8) != 0) {
            map_script_call(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_MARSHAL_UNLOCKED:
        cmd = ctx->cmd;
        if (marshal_is_unlocked(0, CB_066c(2)) != 0) {
            if (CW_066c(4) != 0) {
                map_script_call(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            map_script_call(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_MONSTER_OWNED:
        cmd = ctx->cmd;
        if (monster_is_owned(0, CW_066c(2)) != 0) {
            if (CW_066c(4) != 0) {
                map_script_call(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            map_script_call(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_UNIT_DEFEATED: {

        cmd = ctx->cmd;
        if (CB_066c(2) == 0) {
            for (i = 0; i < g->player_units; i++) {
                Formation* f;
                u8 id;

                id = ((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][i].data)->id;
                f = formation_get(id >> 4, id & 0xF);
                if (f != NULL && CB_066c(3) == f->marshal && TestBit(g_map_units[CB_066c(2)][i].flags, MAPUNIT_DEFEATED) != 0) {
                    if (CW_066c(4) != 0) {
                        map_script_call(CW_066c(4));
                        return;
                    }
                    ctx->pc++;
                    return;
                }
            }
            if (CW_066c(6) != 0) {
                map_script_call(CW_066c(6));
                return;
            }
            ctx->pc++;
            return;
        }
        if (TestBit(g_map_units[CB_066c(2)][CB_066c(3)].flags, MAPUNIT_DEFEATED) != 0) {
            if (CW_066c(4) != 0) {
                map_script_call(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(6) != 0) {
            map_script_call(CW_066c(6));
            return;
        }
        ctx->pc++;
        return;
    }
    case SCRIPT_COND_UNIT_HAS_MONSTER: {

        cmd = ctx->cmd;
        for (op = 0; op < g->player_units; op++) {
            Formation* f;
            u8 id;

            id = ((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][op].data)->id;
            f = formation_get(id >> 4, id & 0xF);
            if (f != NULL && CW_066c(2) == f->marshal
                && (CW_066c(4) == ((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][op].data)->monster[0].id || CW_066c(4) == ((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][op].data)->monster[1].id
                    || CW_066c(4) == ((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][op].data)->monster[2].id)
                && CW_066c(6) != 0) {
                map_script_call(CW_066c(6));
                break;
            }
        }
        if (CW_066c(8) != 0) {
            map_script_call(CW_066c(8));
            return;
        }
        ctx->pc++;
        return;
    }
    case SCRIPT_COND_CANNON_FIRED:
        /* An enemy base's cannon fired at a player unit since the last test (cannon_flags bit 11, set by map_cannon_update): w2 yes, w4 no. */
        cmd = ctx->cmd;
        if (TestBit(g->cannon_flags, 0xB) != 0) {
            g->cannon_flags &= ~0x800;
            if (CW_066c(2) != 0) {
                map_script_call(CW_066c(2));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(4) != 0) {
            map_script_call(CW_066c(4));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_COND_STORY_CLEARED:
        cmd = ctx->cmd;
        if ((u8) game_get_story_clear() != 0) {
            if (CW_066c(4) != 0) {
                map_script_call(CW_066c(4));
                return;
            }
            ctx->pc++;
            return;
        }
        if (CW_066c(2) != 0) {
            map_script_call(CW_066c(2));
            return;
        }
        ctx->pc++;
        return;
    case SCRIPT_OP_SOUND:
        snd_play(ctx->cmd->arg.w[0]);
        ctx->pc++;
        return;
    case SCRIPT_OP_COPY_HP: {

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
    /* End-of-section skip: in the main loop it jumps back to the loop entry, else it steps on; either way the frame ends. */
    case SCRIPT_FETCH_SKIP:
        if (ctx->mode == SCRIPT_MODE_LOOP) {
            ctx->pc = ctx->entry_b;
        } else {
            ctx->pc++;
        }
        g->flags &= ~MAPFLAG_ENGAGE_BLOCK;
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    /* Unhandled opcodes yield without stepping on. */
    default:
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        return;
    }
}

/* @@BLOCK_8001CFEC@@ map_script_call and map_input (and their file-scope helpers) go below this line, highest address first. */

/* Script call/return of the map scene's command interpreter (map_script_step): 0xFFFF pops the return stack and resumes there, any other
 * offset pushes the command after the current one and jumps to `target`. */
void map_script_call(u16 target)
{
    HubScript* ctx = hub_get_script();

    if (target == 0xFFFF) {
        if (ctx->sp != 0) {
            ctx->sp--;
        }
        ctx->pc = map_script_offset_to_index(ctx->stack[ctx->sp]);
        return;
    }
    ctx->stack[ctx->sp] = map_script_index_to_offset(ctx->pc + 1);
    ctx->sp++;
    ctx->pc = map_script_offset_to_index(target);
}

/* ---- map_input (map scene input handler): macros and helpers used only by this block ---- */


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
#define MON_ID_cfec() (mon = (HudMonView*) ((u8*) g_map_units[MAP_SIDE_PLAYER][g->pick_unit].data + hud_mon_order(g->tip_mon) * sizeof(ArmySlotMonster)), mon->m.id)

/* The base the menu is opened at, as the node record. */
#define MENU_NODE_cfec() ((MapNode*) g_map_units[MAP_SIDE_BASES][g->menu_base].data)

/* The map's input handler, called from map_update every frame the map is not held. It reads controller 1 by map mode and phase
 * (the free pointer, the unit list, the base menu, the intro and results windows), does nothing while a HUD animation runs
 * (input_guard), and copies the sticks and triggers for the pointer and camera when they may move. */
void map_input(void)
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

    /* Debug start (flags2 bit 0): the stick's vertical axis steps unk1244[3] up or down, held between 0 and 255. */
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
    /* Debug mode: A toggles a hovered player unit between standing and walking to a random point. */
    slot = army_slot_get(0, g->hover_unit);
    if (g->mode == MAPMODE_DEBUG && PAD_cfec(1, PAD_BUTTON_A) != 0 && g->hover_count == 1 && g->hover_side == MAP_SIDE_PLAYER) {
        if (TestBit(g_map_units[MAP_SIDE_PLAYER][g->hover_unit].flags, MAPUNIT_TARGET)) {
            g_map_units[MAP_SIDE_PLAYER][g->hover_unit].flags &= ~(1 << MAPUNIT_TARGET);
            model_play_set(g->hover_unit, 0);
            model_set_default_set(g->hover_unit, 0);
        } else {
            g_map_units[MAP_SIDE_PLAYER][g->hover_unit].flags |= 1 << MAPUNIT_TARGET;
            model_play_set(g->hover_unit, 4);
            model_set_default_set(g->hover_unit, 4);
            g_map_units[MAP_SIDE_PLAYER][g->hover_unit].target_z = 0.1f * (f32) ((HSD_Rand() * 2) % 25600 - 0x3200);
            g_map_units[MAP_SIDE_PLAYER][g->hover_unit].target_x = 0.1f * (f32) ((HSD_Rand() * 2) % 25600 - 0x3200);
            g_map_units[MAP_SIDE_PLAYER][g->hover_unit].flags |= 1 << MAPUNIT_REAIM;
            g_map_units[MAP_SIDE_PLAYER][g->hover_unit].speed_class = slot->monster[0].stats.speed;
        }
    }
    /* Any new press asks for the button plates to be rebuilt. */
    if (g->input_guard == 0) {
        if (PAD_cfec(1, PAD_BUTTON_UP) != 0 || PAD_cfec(1, PAD_BUTTON_DOWN) != 0 || PAD_cfec(1, PAD_BUTTON_LEFT) != 0 || PAD_cfec(1, PAD_BUTTON_RIGHT) != 0 || PAD_cfec(1, PAD_STICK_UP) != 0
            || PAD_cfec(1, PAD_STICK_DOWN) != 0 || PAD_cfec(1, PAD_STICK_LEFT) != 0 || PAD_cfec(1, PAD_STICK_RIGHT) != 0 || PAD_cfec(1, PAD_BUTTON_A) != 0
            || PAD_cfec(1, PAD_BUTTON_B) != 0 || PAD_cfec(1, PAD_BUTTON_X) != 0 || PAD_cfec(1, PAD_BUTTON_Y) != 0 || PAD_cfec(1, PAD_TRIGGER_Z) != 0
            || PAD_cfec(1, PAD_TRIGGER_L) != 0 || PAD_cfec(1, PAD_TRIGGER_R) != 0 || PAD_cfec(1, PAD_BUTTON_START) != 0 || PAD_cfec(2, PAD_BUTTON_UP) != 0
            || PAD_cfec(2, PAD_BUTTON_DOWN) != 0 || PAD_cfec(2, PAD_BUTTON_LEFT) != 0 || PAD_cfec(2, PAD_BUTTON_RIGHT) != 0 || PAD_cfec(2, PAD_STICK_UP) != 0
            || PAD_cfec(2, PAD_STICK_DOWN) != 0 || PAD_cfec(2, PAD_STICK_LEFT) != 0 || PAD_cfec(2, PAD_STICK_RIGHT) != 0) {
            map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
        }
        switch (g->mode) {
        /* Mode 0: the free pointer, the unit info window and its skill rows. Phase 0 also feeds the button code. */
        case MAPMODE_PLAY:
            if (g->phase == MAP_PHASE_TOP && hud_konami_step(&g->konami_state) != 0) {
                if (g->story == 0) {
                    snd_play(0x9021);
                } else if (g->story == 1) {
                    snd_play(0x902B);
                } else if (g->story == 2) {
                    snd_play(0x903A);
                }
                g->konami_state = 0;
                g->gold += 0x23D;
            }
            /* tip window of a marshal's skill rows: up and down */
            if ((PAD_cfec(2, PAD_BUTTON_UP) != 0 || PAD_cfec(2, PAD_STICK_UP) != 0) && (g->phase == MAP_PHASE_CARD_ROWS || g->phase == MAP_PHASE_TRAIT_ROWS || g->phase == MAP_PHASE_SPECIAL_ROWS)) {
                snd_play(SE_CURSOR);
                FRAME_SNAP_cfec(g->info_cursor);
                g->input_guard++;
                g->tip_skill--;
                if (g->tip_skill == 0xFF) {
                    g->tip_skill = 2;
                }
                goto done_cfec;
            }
            if ((PAD_cfec(2, PAD_BUTTON_DOWN) != 0 || PAD_cfec(2, PAD_STICK_DOWN) != 0) && (g->phase == MAP_PHASE_CARD_ROWS || g->phase == MAP_PHASE_TRAIT_ROWS || g->phase == MAP_PHASE_SPECIAL_ROWS)) {
                snd_play(SE_CURSOR);
                FRAME_SNAP_cfec(g->info_cursor);
                g->input_guard++;
                g->tip_skill++;
                if (g->tip_skill == 3) {
                    g->tip_skill = 0;
                }
                goto done_cfec;
            }
            /* left and right: the monster of the tip window or of the skill page */
            if (PAD_cfec(2, PAD_BUTTON_LEFT) != 0 || PAD_cfec(2, PAD_STICK_LEFT) != 0) {
                if (g->phase == MAP_PHASE_INFO_MONSTERS) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->tip_mon--;
                    if (g->tip_mon == 0xFF) {
                        g->tip_mon = 2;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_CARD_TARGET) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->info_mon--;
                    if (g->info_mon == 0xFF) {
                        g->info_mon = 2;
                    }
                    goto done_cfec;
                }
            }
            if (PAD_cfec(2, PAD_BUTTON_RIGHT) != 0 || PAD_cfec(2, PAD_STICK_RIGHT) != 0) {
                if (g->phase == MAP_PHASE_INFO_MONSTERS) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->tip_mon++;
                    if (g->tip_mon == 3) {
                        g->tip_mon = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_CARD_TARGET) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->info_mon++;
                    if (g->info_mon == 3) {
                        g->info_mon = 0;
                    }
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, PAD_TRIGGER_L) != 0 && g->phase == MAP_PHASE_INFO_MONSTERS) {
                snd_play(SE_SCROLL);
                g->info_kind--;
                if (g->info_kind == 0xFF) {
                    g->info_kind = 2;
                }
                goto done_cfec;
            }
            if (PAD_cfec(1, PAD_TRIGGER_R) != 0 && g->phase == MAP_PHASE_INFO_MONSTERS) {
                snd_play(SE_SCROLL);
                g->info_kind++;
                if (g->info_kind == 3) {
                    g->info_kind = 0;
                }
                goto done_cfec;
            }
            if (PAD_cfec(0, PAD_BUTTON_X) != 0 && g->phase == MAP_PHASE_TOP) {
                if (TestBit(g->pointer.flags, 8)) {
                    g->pointer.margin -= 4.0f;
                    if (g->pointer.margin < 4.0f) {
                        g->pointer.margin = 4.0f;
                        g->pointer.flags &= ~0x100;
                        goto done_cfec;
                    }
                } else {
                    g->pointer.margin += 4.0f;
                    if (g->pointer.margin > 60.0f) {
                        g->pointer.margin = 60.0f;
                        g->pointer.flags |= 0x100;
                        goto done_cfec;
                    }
                }
            }
            /* B button */
            if (PAD_cfec(1, PAD_BUTTON_B) != 0) {
                if (g->phase == MAP_PHASE_MOVE) {
                    snd_play(SE_CANCEL);
                    g->phase = MAP_PHASE_TOP;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_INFO) {
                    snd_play(SE_CANCEL);
                    g->phase = MAP_PHASE_TOP;
                    g->info_state |= 0x8000;
                    g->input_guard++;
                    g->pointer.flags &= ~0x400;
                    g_map_camera.timer = 0;
                    g_map_camera.cycle_index = 0;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_INFO_MONSTERS) {
                    snd_play(SE_CANCEL);
                    g->phase = MAP_PHASE_INFO;
                    g->tip_mon = 1;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_CARD_ROWS) {
                    snd_play(SE_CANCEL);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_INFO_MONSTERS;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_CARD_TARGET) {
                    snd_play(SE_CANCEL);
                    g->info_flags = 0;
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_CARD_ROWS;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_TRAIT_ROWS) {
                    snd_play(SE_CANCEL);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_INFO_MONSTERS;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_SPECIAL_ROWS) {
                    snd_play(SE_CANCEL);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_INFO_MONSTERS;
                    goto done_cfec;
                }
            }
            /* Y button */
            if (PAD_cfec(1, PAD_BUTTON_Y) != 0) {
                if (g->phase == MAP_PHASE_TOP) {
                    PAD_CLEAR_cfec();
                    if (g->hover_count == 1 && g->hover_side == MAP_SIDE_BASES) {
                        snd_play(SE_DECIDE);
                        g->menu_state |= 1;
                        g->menu_state |= 0x400;
                        g->input_guard++;
                        if (TestBit(g->radar_flags, 0)) {
                            g->radar_flags |= 0x8000;
                        }
                        g->menu_base = g->hover_unit;
                        g->pick_side = g->hover_side;
                        g->pick_unit = g->hover_unit;
                        g->mode = MAPMODE_BASE_MENU;
                        goto done_cfec;
                    }
                    if (g->hover_count == 1 && (g->hover_side == MAP_SIDE_PLAYER || g->hover_side == MAP_SIDE_ENEMY)) {
                        if (!TestBit(g_map_units[g->hover_side][g->hover_unit].flags, MAPUNIT_AT_BASE)) {
                            snd_play(SE_DECIDE);
                            g->pick_side = g->hover_side;
                            g->pick_unit = g->hover_unit;
                            g->pointer.flags |= 0x400;
                            g_map_camera.timer = 5;
                            g_map_camera.cycle_index = g->hover_unit + g->hover_side * 8 + 1;
                            g->info_state |= 1;
                            g->info_state |= 0x4000;
                            g->input_guard++;
                            g->phase = MAP_PHASE_INFO;
                        } else {
                            snd_play(SE_ERROR);
                        }
                        goto done_cfec;
                    }
                } else if (g->phase == MAP_PHASE_INFO) {
                    snd_play(SE_DECIDE);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_INFO_MONSTERS;
                    goto done_cfec;
                }
            }
            /* A button */
            if (PAD_cfec(1, PAD_BUTTON_A) == 0) {
                goto done_cfec;
            }
            if (g->phase == MAP_PHASE_TOP) {
                PAD_CLEAR_cfec();
                if (g->hover_count == 1 && g->hover_side == MAP_SIDE_PLAYER) {
                    if (!TestBit(g_map_units[g->hover_side][g->hover_unit].flags, MAPUNIT_AT_BASE)) {
                        snd_play(SE_DECIDE);
                        g->phase = MAP_PHASE_MOVE;
                        g->pick_side = g->hover_side;
                        g->pick_unit = g->hover_unit;
                        g->focus_pos = g_map_units[MAP_SIDE_PLAYER][g->hover_unit].pos;
                        if (TestBit(g_map_units[MAP_SIDE_PLAYER][g->hover_unit].flags, MAPUNIT_TARGET)) {
                            g_map_units[MAP_SIDE_PLAYER][g->pick_unit].flags &= ~(1 << MAPUNIT_TARGET);
                            model_play_set(g->pick_unit, 0);
                            model_set_default_set(g->pick_unit, 0);
                        }
                    } else {
                        snd_play(SE_ERROR);
                    }
                    goto done_cfec;
                }
                if (g->hover_count == 1 && g->hover_side == MAP_SIDE_ENEMY) {
                    if (!TestBit(g_map_units[g->hover_side][g->hover_unit].flags, MAPUNIT_AT_BASE)) {
                        snd_play(SE_DECIDE);
                        g->pick_side = g->hover_side;
                        g->pick_unit = g->hover_unit;
                        g->pointer.flags |= 0x400;
                        g_map_camera.timer = 5;
                        g_map_camera.cycle_index = g->hover_unit + g->hover_side * 8 + 1;
                        g->info_state |= 1;
                        g->info_state |= 0x4000;
                        g->input_guard++;
                        g->phase = MAP_PHASE_INFO;
                    } else {
                        snd_play(SE_ERROR);
                    }
                    goto done_cfec;
                }
                if (g->hover_count == 1 && g->hover_side == MAP_SIDE_BASES) {
                    snd_play(SE_DECIDE);
                    g->menu_state |= 1;
                    g->menu_state |= 0x400;
                    g->input_guard++;
                    if (TestBit(g->radar_flags, 0)) {
                        g->radar_flags |= 0x8000;
                    }
                    g->menu_base = g->hover_unit;
                    g->pick_side = g->hover_side;
                    g->pick_unit = g->hover_unit;
                    g->mode = MAPMODE_BASE_MENU;
                    goto done_cfec;
                }
            } else if (g->phase == MAP_PHASE_MOVE) {
                snd_play(SE_DECIDE);
                g_map_units[MAP_SIDE_PLAYER][g->pick_unit].flags |= 1 << MAPUNIT_TARGET;
                model_play_set(g->pick_unit, 4);
                model_set_default_set(g->pick_unit, 4);
                g_map_units[MAP_SIDE_PLAYER][g->pick_unit].target_group = 0xFF;
                g->phase = MAP_PHASE_TOP;
                g_map_units[MAP_SIDE_PLAYER][g->pick_unit].target_z = g->pointer.dest.z;
                g_map_units[MAP_SIDE_PLAYER][g->pick_unit].target_x = g->pointer.dest.x;
                g_map_units[MAP_SIDE_PLAYER][g->pick_unit].target_radius = 1.0f;
                g_map_units[MAP_SIDE_PLAYER][g->pick_unit].flags |= 1 << MAPUNIT_REAIM;
                goto done_cfec;
            } else if (g->phase == MAP_PHASE_INFO_MONSTERS) {
                if (g->info_kind == 2 && g->pick_side == MAP_SIDE_PLAYER) {
                    if (MON_ID_cfec() != MONSTER_NONE) {
                        snd_play(SE_DECIDE);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->input_guard++;
                        g->phase = MAP_PHASE_CARD_ROWS;
                    } else {
                        snd_play(SE_ERROR);
                    }
                } else if (g->info_kind == 0 && g->pick_side == MAP_SIDE_PLAYER) {
                    if (MON_ID_cfec() != MONSTER_NONE) {
                        snd_play(SE_DECIDE);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->input_guard++;
                        g->phase = MAP_PHASE_TRAIT_ROWS;
                    } else {
                        snd_play(SE_ERROR);
                    }
                } else if (g->info_kind == 1 && g->pick_side == MAP_SIDE_PLAYER) {
                    if (MON_ID_cfec() != MONSTER_NONE) {
                        snd_play(SE_DECIDE);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->input_guard++;
                        g->phase = MAP_PHASE_SPECIAL_ROWS;
                    } else {
                        snd_play(SE_ERROR);
                    }
                }
            } else if (g->phase == MAP_PHASE_CARD_ROWS) {
                if (map_item_usable(g->pick_unit, g->tip_mon, g->tip_skill) != 0) {
                    if (map_item_use(g->pick_unit, g->tip_mon, g->tip_skill) == 1) {
                        snd_play(SE_DECIDE);
                        FRAME_SNAP_cfec(g->info_cursor);
                        g->input_guard++;
                        g->info_flags |= 1 << g->tip_skill;
                        g->phase = MAP_PHASE_CARD_TARGET;
                    } else if (map_item_use(g->pick_unit, g->tip_mon, g->tip_skill) == 2) {
                        snd_play(SE_UI_0B);
                        g->info_flags |= 1 << g->tip_skill;
                        map_item_apply(g->pick_unit, g->tip_mon, g->tip_skill, g->info_mon);
                        g->phase = MAP_PHASE_CARD_USED;
                        g->info_timer = 0x1E;
                    }
                } else {
                    snd_play(SE_ERROR);
                }
            } else if (g->phase == MAP_PHASE_CARD_TARGET) {
                if (map_item_apply(g->pick_unit, g->tip_mon, g->tip_skill, g->info_mon) == 1) {
                    snd_play(SE_UI_0B);
                    FRAME_SNAP_cfec(g->info_cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_CARD_USED;
                    g->info_timer = 0x1E;
                } else {
                    snd_play(SE_ERROR);
                }
            }
            goto done_cfec;
        /* Mode 1: the unit list (tabs, units, the send queue and the status window). */
        case MAPMODE_UNIT_LIST:
            if ((PAD_cfec(2, PAD_BUTTON_UP) != 0 || PAD_cfec(2, PAD_STICK_UP) != 0) && g->phase != MAP_PHASE_LIST_STATUS_MONSTERS) {
                snd_play(SE_CURSOR);
                g->sel_unit--;
                if (g->sel_unit == 0xFF) {
                    g->sel_unit = g->sel_last;
                }
                goto done_cfec;
            }
            if ((PAD_cfec(2, PAD_BUTTON_DOWN) != 0 || PAD_cfec(2, PAD_STICK_DOWN) != 0) && g->phase != MAP_PHASE_LIST_STATUS_MONSTERS) {
                snd_play(SE_CURSOR);
                g->sel_unit++;
                if (g->sel_unit == g->sel_last + 1) {
                    g->sel_unit = 0;
                }
                goto done_cfec;
            }
            if (PAD_cfec(2, PAD_BUTTON_LEFT) != 0 || PAD_cfec(2, PAD_STICK_LEFT) != 0) {
                if (g->phase == MAP_PHASE_LIST_STATUS_MONSTERS) {
                    snd_play(SE_CURSOR);
                    g->stat_mon--;
                    if (g->stat_mon == 0xFF) {
                        g->stat_mon = 2;
                    }
                } else {
                    snd_play(SE_CURSOR);
                    g->sel_unit = 0;
                    g->sel_side--;
                    if (g->sel_side == 0xFF) {
                        g->sel_side = MAP_SIDE_BASES;
                    }
                }
                goto done_cfec;
            }
            if (PAD_cfec(2, PAD_BUTTON_RIGHT) != 0 || PAD_cfec(2, PAD_STICK_RIGHT) != 0) {
                if (g->phase == MAP_PHASE_LIST_STATUS_MONSTERS) {
                    snd_play(SE_CURSOR);
                    g->stat_mon++;
                    if (g->stat_mon == 3) {
                        g->stat_mon = 0;
                    }
                } else {
                    snd_play(SE_CURSOR);
                    g->sel_unit = 0;
                    g->sel_side++;
                    if (g->sel_side == 3) {
                        g->sel_side = MAP_SIDE_PLAYER;
                    }
                }
                goto done_cfec;
            }
            if (PAD_cfec(1, PAD_BUTTON_A) != 0) {
                if (g->phase == MAP_PHASE_TOP || g->phase == MAP_PHASE_LIST_QUEUE) {
                    if (g->sel_side == MAP_SIDE_PLAYER && !TestBit(g_map_units[g->sel_side][g->sel_unit].flags, MAPUNIT_DEFEATED)) {
                        snd_play(SE_DECIDE);
                        g->phase = MAP_PHASE_LIST_SEND;
                        if (g->sel_count == 0) {
                            g->sel_state |= 0x100000;
                            g->sel_drag.x = 62.0f;
                            g->sel_drag.w = 128.0f;
                            g->sel_drag.h = 96.0f;
                            g->sel_queue[0] = g->sel_unit;
                            g_map_units[MAP_SIDE_PLAYER][g->sel_unit].flags |= 1 << MAPUNIT_IN_QUEUE;
                            g->input_guard++;
                        }
                        g->sel_side = MAP_SIDE_BASES;
                        g->sel_unit = 0;
                    } else {
                        snd_play(SE_ERROR);
                    }
                } else if (g->phase == MAP_PHASE_LIST_SEND) {
                    snd_play(SE_DECIDE);
                    g->phase = MAP_PHASE_TOP;
                    map_send_queue();
                }
                goto done_cfec;
            }
            if (g->sel_side == MAP_SIDE_PLAYER && PAD_cfec(1, PAD_BUTTON_X) != 0 && (g->phase == MAP_PHASE_TOP || g->phase == MAP_PHASE_LIST_QUEUE)) {
                if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, MAPUNIT_DEFEATED)) {
                    if (!TestBit(g_map_units[MAP_SIDE_PLAYER][g->sel_unit].flags, MAPUNIT_IN_QUEUE)) {
                        if (g->sel_count < 8) {
                            snd_play(SE_PAGE);
                            g->phase = MAP_PHASE_LIST_QUEUE;
                            g->sel_state |= 0x100000;
                            g->sel_drag.x = 62.0f;
                            g->sel_drag.w = 128.0f;
                            g->sel_drag.h = 96.0f;
                            for (i = 7; i > 0; i--) {
                                g->sel_queue[i] = g->sel_queue[i - 1];
                            }
                            g->sel_queue[0] = g->sel_unit;
                            g_map_units[MAP_SIDE_PLAYER][g->sel_unit].flags |= 1 << MAPUNIT_IN_QUEUE;
                            g->input_guard++;
                            goto done_cfec;
                        }
                    } else {
                        if (g->sel_count == 1) {
                            snd_play(SE_PAGE);
                            g->phase = MAP_PHASE_TOP;
                        }
                        g->sel_state |= 0x200000;
                        g->sel_drag.x = 205.0f;
                        g->sel_drag.w = 80.0f;
                        g->sel_drag.h = 60.0f;
                        g->input_guard++;
                        goto done_cfec;
                    }
                } else {
                    snd_play(SE_ERROR);
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, PAD_BUTTON_B) != 0) {
                if (g->phase == MAP_PHASE_LIST_SEND) {
                    snd_play(SE_CANCEL);
                    if (g->sel_count != 0) {
                        g->sel_state |= 0x200000;
                        g->sel_drag.x = 205.0f;
                        g->sel_drag.w = 80.0f;
                        g->sel_drag.h = 60.0f;
                        g->input_guard++;
                    }
                    g->phase = MAP_PHASE_TOP;
                }
                if (g->phase == MAP_PHASE_LIST_STATUS) {
                    snd_play(SE_CANCEL);
                    g->phase = MAP_PHASE_TOP;
                    g->stat_flags |= 0x2000;
                    g->input_guard++;
                    g->radar_flags |= 0x400;
                    g->radar_flags |= 1;
                    g->input_guard++;
                }
                if (g->phase == MAP_PHASE_LIST_STATUS_MONSTERS) {
                    snd_play(SE_CANCEL);
                    g->phase = MAP_PHASE_LIST_STATUS;
                }
                goto done_cfec;
            }
            if (PAD_cfec(1, PAD_BUTTON_Y) != 0) {
                int ph = g->phase;
                if (ph == MAP_PHASE_LIST_STATUS && g->sel_side != MAP_SIDE_BASES) {
                    snd_play(SE_DECIDE);
                    g->phase = MAP_PHASE_LIST_STATUS_MONSTERS;
                    goto done_cfec;
                }
                if (((u32) ph <= MAP_PHASE_LIST_QUEUE || ph == MAP_PHASE_LIST_SEND) && TestBit(g->radar_flags, 0)) {
                    snd_play(SE_DECIDE);
                    g->phase = MAP_PHASE_LIST_STATUS;
                    g->stat_flags |= 0x1000;
                    g->input_guard++;
                    g->radar_flags |= 0x800;
                    g->input_guard++;
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, PAD_TRIGGER_L) != 0) {
                if (g->phase == MAP_PHASE_TOP) {
                    g->pointer.flags &= ~0x400;
                    g_map_camera.timer = 0;
                    g_map_camera.cycle_index = 0;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_LIST_STATUS_MONSTERS) {
                    snd_play(SE_SCROLL);
                    g->stat_side--;
                    if (g->stat_side == 0xFF) {
                        g->stat_side = 2;
                    }
                    goto done_cfec;
                }
            }
            if (PAD_cfec(1, PAD_TRIGGER_R) != 0) {
                if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, MAPUNIT_DEFEATED) && g->phase == MAP_PHASE_TOP) {
                    g->pointer.flags |= 0x400;
                    g_map_camera.timer = 0x1E;
                    g_map_camera.cycle_index = g->sel_unit + g->sel_side * 8 + 1;
                } else if (g->phase == MAP_PHASE_LIST_STATUS_MONSTERS) {
                    snd_play(SE_SCROLL);
                    g->stat_side++;
                    if (g->stat_side == 3) {
                        g->stat_side = 0;
                    }
                }
            }
            goto done_cfec;
        /* Mode 2: the base menu and its five commands. */
        case MAPMODE_BASE_MENU:
            /* up */
            if (PAD_cfec(2, PAD_BUTTON_UP) != 0 || PAD_cfec(2, PAD_STICK_UP) != 0) {
                if (g->phase == MAP_PHASE_TOP && MENU_NODE_cfec()->owner == MAP_OWNER_PLAYER) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_kind--;
                    if (g->menu_kind == 0xFF) {
                        g->menu_kind = BASE_MENU_HEALING;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_REFILL_UNIT || g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    if (g->menu_slot > 3) {
                        g->menu_slot -= 4;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_BUILD) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_slot--;
                    if (g->menu_slot == 0xFF) {
                        g->menu_slot = 6;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_CARDS || g->phase == MAP_PHASE_BASE_SHOP) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_item--;
                    if (g->menu_item == 0xFF) {
                        g->menu_item = 2;
                    }
                    goto done_cfec;
                }
            }
            /* down */
            if (PAD_cfec(2, PAD_BUTTON_DOWN) != 0 || PAD_cfec(2, PAD_STICK_DOWN) != 0) {
                if (g->phase == MAP_PHASE_TOP && MENU_NODE_cfec()->owner == MAP_OWNER_PLAYER) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_kind++;
                    if (g->menu_kind > BASE_MENU_HEALING) {
                        g->menu_kind = BASE_MENU_TEAM;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_REFILL_UNIT || g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    if (g->menu_slot < 4) {
                        int t = g->menu_slot + 4;
                        if (t <= (u8) (MENU_NODE_cfec()->garrison_count - 1)) {
                            g->menu_slot = t;
                        }
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_BUILD) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_slot++;
                    if (g->menu_slot > 6) {
                        g->menu_slot = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_CARDS || g->phase == MAP_PHASE_BASE_SHOP) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_item++;
                    if (g->menu_item > 2) {
                        g->menu_item = 0;
                    }
                    goto done_cfec;
                }
            }
            /* left */
            if (PAD_cfec(2, PAD_BUTTON_LEFT) != 0 || PAD_cfec(2, PAD_STICK_LEFT) != 0) {
                if (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_REFILL_UNIT || g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_slot--;
                    if (g->menu_slot == 0xFF) {
                        g->menu_slot = MENU_NODE_cfec()->garrison_count - 1;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_BUILD) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_item--;
                    if (g->menu_item == 0xFF) {
                        g->menu_item = 1;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER || g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_mon--;
                    if (g->menu_mon == 0xFF) {
                        g->menu_mon = 2;
                    }
                    goto done_cfec;
                }
            }
            /* right */
            if (PAD_cfec(2, PAD_BUTTON_RIGHT) != 0 || PAD_cfec(2, PAD_STICK_RIGHT) != 0) {
                if (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_REFILL_UNIT || g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_slot++;
                    if (g->menu_slot > (u8) (MENU_NODE_cfec()->garrison_count - 1)) {
                        g->menu_slot = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_BUILD) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_item++;
                    if (g->menu_item > 1) {
                        g->menu_item = 0;
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER || g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
                    snd_play(SE_CURSOR);
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->menu_mon++;
                    if (g->menu_mon > 2) {
                        g->menu_mon = 0;
                    }
                    goto done_cfec;
                }
            }
            /* A button */
            if (PAD_cfec(1, PAD_BUTTON_A) != 0) {
                if (g->phase == MAP_PHASE_TOP) {
                    MapNode* node = MENU_NODE_cfec();
                    if (node->owner == MAP_OWNER_PLAYER) {
                        if (g->menu_kind == BASE_MENU_TEAM) {
                            if (node->garrison_count != 0) {
                                snd_play(SE_DECIDE);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = MAP_PHASE_BASE_TEAM;
                            } else {
                                snd_play(SE_ERROR);
                            }
                        } else if (g->menu_kind == BASE_MENU_EQUIPMENT) {
                            if (node->garrison_count != 0 && g->mission != 0) {
                                snd_play(SE_DECIDE);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = MAP_PHASE_BASE_BUILD;
                            } else {
                                snd_play(SE_ERROR);
                            }
                        } else if (g->menu_kind == BASE_MENU_REPLENISH) {
                            if (node->garrison_count != 0 && (node->facility[0] == 7 || node->facility[1] == 7)) {
                                snd_play(SE_DECIDE);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = MAP_PHASE_BASE_REFILL_UNIT;
                            } else {
                                snd_play(SE_ERROR);
                            }
                        } else if (g->menu_kind == BASE_MENU_TRADER) {
                            if (node->garrison_count != 0 && (node->event != 0 || node->facility[0] == 6 || node->facility[1] == 6)) {
                                snd_play(SE_DECIDE);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = MAP_PHASE_BASE_SHOP;
                            } else {
                                snd_play(SE_ERROR);
                            }
                        } else if (g->menu_kind == BASE_MENU_HEALING) {
                            if (node->garrison_count != 0 && (node->facility[0] == 4 || node->facility[1] == 4)) {
                                snd_play(SE_DECIDE);
                                g->menu_alpha_a = 0;
                                g->menu_state |= 0x100000;
                                g->phase = MAP_PHASE_BASE_HEAL_UNIT;
                            } else {
                                snd_play(SE_ERROR);
                            }
                        }
                        goto done_cfec;
                    }
                }
                if (g->phase == MAP_PHASE_BASE_TEAM) {
                    nd = MENU_NODE_cfec();
                    gunit = nd->garrison[g->menu_slot];
                    if (TestBit(g_map_units[MAP_SIDE_PLAYER][gunit].flags, MAPUNIT_PARKED)) {
                        g_map_units[MAP_SIDE_PLAYER][gunit].flags &= ~(1 << MAPUNIT_PARKED);
                    }
                    snd_play(SE_DECIDE);
                    g->menu_alpha_a = 0;
                    g->focus_pos = g_map_units[MAP_SIDE_BASES][g->menu_base].pos;
                    g->phase = MAP_PHASE_BASE_TEAM_DEST;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_TEAM_DEST) {
                    nd = MENU_NODE_cfec();
                    gunit = nd->garrison[g->menu_slot];
                    snd_play(SE_DECIDE);
                    map_send_unit(gunit);
                    PAD_CLEAR_cfec();
                    g->phase = MAP_PHASE_BASE_TEAM;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_BUILD) {
                    if (map_facility_affordable() != 0) {
                        snd_play(SE_DECIDE);
                        g->menu_alpha_a = 0;
                        g->phase = MAP_PHASE_BASE_BUILD_ASK;
                    } else {
                        snd_play(SE_ERROR);
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_BUILD_ASK) {
                    snd_play(SE_UI_20);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = MAP_PHASE_BASE_BUILD_DONE;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_BUILD_DONE) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->menu_alpha_a = 0;
                    g->phase = MAP_PHASE_TOP;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_UNIT) {
                    snd_play(SE_DECIDE);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_REFILL_MONSTER;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER) {
                    snd_play(SE_DECIDE);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_REFILL_CARDS;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_CARDS) {
                    if (TestBit(g->menu_flags, g->menu_item) != 0 || map_refill_affordable(g->menu_item) != 0) {
                        snd_play(SE_DECIDE);
                        g->menu_flags |= 1 << g->menu_item;
                        g->menu_alpha_a = 0;
                        g->phase = MAP_PHASE_BASE_REFILL_ASK;
                    } else {
                        snd_play(SE_ERROR);
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_ASK) {
                    snd_play(SE_UI_1E);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = MAP_PHASE_BASE_REFILL_DONE;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_REFILL_DONE) {
                    snd_play(SE_CANCEL);
                    g->menu_flags = 0;
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_TOP;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_SHOP) {
                    if (TestBit(g->menu_flags, g->menu_item) != 0 || map_shop_affordable(g->menu_item) != 0) {
                        snd_play(SE_DECIDE);
                        g->menu_flags |= 1 << g->menu_item;
                        g->menu_alpha_a = 0;
                        FRAME_SNAP_cfec(g->cursor);
                        g->input_guard++;
                        g->phase = MAP_PHASE_BASE_SHOP_ASK;
                    } else {
                        snd_play(SE_ERROR);
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_SHOP_ASK) {
                    snd_play(SE_UI_1F);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = MAP_PHASE_BASE_SHOP_DONE;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_SHOP_DONE) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->menu_state |= 0x8000000;
                    g->phase = MAP_PHASE_BASE_SHOP;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                    snd_play(SE_DECIDE);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_HEAL_MONSTER;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
                    if (TestBit(g->menu_flags, g->menu_mon) != 0 || map_heal_affordable(g->menu_mon) != 0) {
                        snd_play(SE_DECIDE);
                        g->menu_flags |= 1 << g->menu_mon;
                        g->menu_alpha_a = 0;
                        g->phase = MAP_PHASE_BASE_HEAL_ASK;
                    } else {
                        snd_play(SE_ERROR);
                    }
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_HEAL_ASK) {
                    snd_play(SE_UI_0B);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x4000000;
                    g->phase = MAP_PHASE_BASE_HEAL_DONE;
                    goto done_cfec;
                }
                if (g->phase == MAP_PHASE_BASE_HEAL_DONE) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_TOP;
                    goto done_cfec;
                }
            }
            /* B button */
            if (PAD_cfec(1, PAD_BUTTON_B) != 0) {
                if (g->phase == MAP_PHASE_TOP) {
                    snd_play(SE_CANCEL);
                    g->menu_state |= 0x800;
                    g->mode = MAPMODE_PLAY;
                    g->input_guard++;
                } else if (g->phase == MAP_PHASE_BASE_TEAM_DEST) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    PAD_CLEAR_cfec();
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_BASE_TEAM;
                } else if (g->phase == MAP_PHASE_BASE_TEAM) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_TOP;
                } else if (g->phase == MAP_PHASE_BASE_BUILD) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_TOP;
                } else if (g->phase == MAP_PHASE_BASE_BUILD_ASK) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->phase = MAP_PHASE_BASE_BUILD;
                } else if (g->phase == MAP_PHASE_BASE_REFILL_UNIT) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_TOP;
                } else if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_REFILL_UNIT;
                } else if (g->phase == MAP_PHASE_BASE_REFILL_CARDS) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_REFILL_MONSTER;
                } else if (g->phase == MAP_PHASE_BASE_REFILL_ASK) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_REFILL_CARDS;
                } else if (g->phase == MAP_PHASE_BASE_SHOP) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_TOP;
                } else if (g->phase == MAP_PHASE_BASE_SHOP_ASK) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_SHOP;
                } else if (g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_state |= 0x100000;
                    g->phase = MAP_PHASE_TOP;
                } else if (g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->menu_flags = 0;
                    FRAME_SNAP_cfec(g->cursor);
                    g->input_guard++;
                    g->phase = MAP_PHASE_BASE_HEAL_UNIT;
                } else if (g->phase == MAP_PHASE_BASE_HEAL_ASK) {
                    snd_play(SE_CANCEL);
                    g->menu_alpha_a = 0;
                    g->phase = MAP_PHASE_BASE_HEAL_MONSTER;
                }
            }
            goto done_cfec;
        /* Mode 3: A closes the briefing once the script waits for it (GameData.flags 0x100). */
        case MAPMODE_INTRO:
            PAD_CLEAR_cfec();
            if ((game_get_flags() & GAME_FLAG_CAN_CLOSE) != 0 && PAD_cfec(1, PAD_BUTTON_A) != 0 && TestBit(g->popup[0].flags, 0)) {
                g->popup[0].flags |= 0x8000;
                game_set_flags(game_get_flags() & ~GAME_FLAG_CAN_CLOSE);
                ctx->pc++;
            }
            goto done_cfec;
        /* Mode 4: A after the results window's frame 80 leaves the map (bit 12); earlier it skips the timer to 80. */
        case MAPMODE_END:
            if ((game_get_flags() & GAME_FLAG_CAN_CLOSE) != 0 && PAD_cfec(1, PAD_BUTTON_A) != 0) {
                if ((u32) g->popup[0].timer > 0x50) {
                    if (!((g->story == 0 && (g->mission == 6 || g->mission == 9 || g->mission == 0x15))
                          || (g->story == 1 && (g->mission == 2 || (u32) (g->mission - 8) <= 1 || g->mission == 0xF || g->mission == 0x14))
                          || (g->story == 2 && g->mission == 9))) {
                        snd_fade(0x8704, 0x12C, 0, 0x8000);
                        snd_fade(0x8705, 0x12C, 0, 0x8000);
                    }
                    g->flags |= MAPFLAG_END_MISSION;
                } else {
                    g->popup[0].timer = 0x50;
                }
            }
            goto done_cfec;
        case MAPMODE_ENGAGE:
            PAD_CLEAR_cfec();
            goto done_cfec;
        }
    }
done_cfec:
    /* X marks or unmarks a row in the REPLENISH, TRADER and HEALING lists when it is affordable. */
    if (PAD_cfec(1, PAD_BUTTON_X) != 0 && g->mode == MAPMODE_BASE_MENU) {
        if (g->phase == MAP_PHASE_BASE_REFILL_CARDS) {
            if (TestBit(g->menu_flags, g->menu_item)) {
                snd_play(SE_PAGE);
                g->menu_flags &= ~(1 << g->menu_item);
            } else if (map_refill_affordable(g->menu_item) != 0) {
                snd_play(SE_PAGE);
                g->menu_flags |= 1 << g->menu_item;
            } else {
                snd_play(SE_ERROR);
            }
        }
        if (g->phase == MAP_PHASE_BASE_SHOP) {
            if (TestBit(g->menu_flags, g->menu_item)) {
                snd_play(SE_PAGE);
                g->menu_flags &= ~(1 << g->menu_item);
            } else if (map_shop_affordable(g->menu_item) != 0) {
                snd_play(SE_PAGE);
                g->menu_flags |= 1 << g->menu_item;
            } else {
                snd_play(SE_ERROR);
            }
        }
        if (g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
            if (TestBit(g->menu_flags, g->menu_mon)) {
                snd_play(SE_PAGE);
                g->menu_flags &= ~(1 << g->menu_mon);
            } else if (map_heal_affordable(g->menu_mon) != 0) {
                snd_play(SE_PAGE);
                g->menu_flags |= 1 << g->menu_mon;
            } else {
                snd_play(SE_ERROR);
            }
        }
    }
    /* START flips an unused flag; Z opens or closes the unit list with the status window. */
    if (g->input_guard == 0) {
        hub_get_script();
        if (PAD_cfec(1, PAD_BUTTON_START) != 0) {
            /* START toggles MapScene.flags bit 1, which no code reads. */
            if (TestBit(g->flags, MAPBIT_START_TOGGLE)) {
                g->flags &= ~MAPFLAG_START_TOGGLE;
            } else {
                g->flags |= MAPFLAG_START_TOGGLE;
            }
        }
        if (PAD_cfec(1, PAD_TRIGGER_Z) != 0) {
            if (g->mode == MAPMODE_PLAY) {
                PAD_CLEAR_cfec();
                if (g->phase == MAP_PHASE_TOP) {
                    g->stat_flags |= 1;
                    g->stat_flags |= 0x400;
                    g->input_guard++;
                    if (TestBit(g->radar_flags, 0)) {
                        g->radar_flags |= 0x1000;
                        g->input_guard++;
                    }
                    g->sel_state |= 1;
                    g->mode = MAPMODE_UNIT_LIST;
                    g->sel_state |= 0x4000;
                    g->input_guard++;
                    g->sel_state |= 0x1000;
                    g->input_guard++;
                }
            } else if (g->mode == MAPMODE_UNIT_LIST) {
                if (TestBit(g->radar_flags, 0)) {
                    g->radar_flags |= 0x2000;
                    g->input_guard++;
                    g->stat_flags |= 0x800;
                    g->input_guard++;
                } else {
                    g->stat_flags |= 0x200;
                    g->phase = MAP_PHASE_TOP;
                    g->input_guard++;
                }
                g->sel_state |= 0x8000;
                g->mode = MAPMODE_PLAY;
                g->input_guard++;
                g->sel_state |= 0x2000;
                g->input_guard++;
            }
        }
    }
    /* The sticks and triggers that move the pointer and the camera (only the camera's in debug mode). */
    if ((g->mode == MAPMODE_PLAY && g->phase < MAP_PHASE_INFO) || (g->mode == MAPMODE_BASE_MENU && g->phase == MAP_PHASE_BASE_TEAM_DEST)) {
        g_map_pad.stick_x = game_pad_get_stick(0, 0);
        g_map_pad.stick_y = game_pad_get_stick(0, 1);
        g_map_pad.cstick_x = game_pad_get_stick(0, 2);
        g_map_pad.cstick_y = game_pad_get_stick(0, 3);
        g_map_pad.analog_l = game_pad_get_analog(0, 2);
        g_map_pad.analog_r = game_pad_get_analog(0, 3);
    } else if (g->mode == MAPMODE_DEBUG) {
        g_map_pad.cstick_x = game_pad_get_stick(0, 2);
        g_map_pad.cstick_y = game_pad_get_stick(0, 3);
        g_map_pad.analog_l = game_pad_get_analog(0, 2);
        g_map_pad.analog_r = game_pad_get_analog(0, 3);
    }
}

/* @@BLOCK_8001B0B4@@ map_draw_menu_panels..map_cam_cycle and their file-scope helpers go below this line, highest address first. */

#include <game/fog.h>
double fmod(double x, double y);

/* Moves the map camera's focus toward pos (vec_step_toward steps it while the camera timer runs). Inlined into map_cam_cycle:
 * the original's own helper (it copies its camera pointer before each call). */
static void cam_track(Vec* pos)
{
    MapCamera* c = &g_map_camera;

    vec_step_toward((Vec*) c->focus, pos, (s32*) &c->timer);
}

/* Map camera input, every frame from map_update. Cycle requests step the camera through the units (0..0x18: player units, enemy
 * units, bases) and highlight the unit it is on, and the camera follows that unit while the pointer flag is set. The C stick turns
 * the camera (yaw, pitch) and the analog triggers zoom it. Finally the camera interest and eye are read back. */
void map_cam_cycle(void)
{
    MapScene* g = &g_map;
    int idx;
    int s;
    int i;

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
        g_map_camera.flags = g_map_camera.flags & ~0x400;
        for (s = 0; s < 3; s++) {
            for (i = 0; i < 8; i++) {
                if (s == (g_map_camera.cycle_index - 1) / 8 && i == (g_map_camera.cycle_index - 1) % 8) {
                    g_map_units[s][i].flags |= 1 << MAPUNIT_CURSOR;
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
        g_map_camera.flags = g_map_camera.flags & ~0x800;
        for (s = 0; s < 3; s++) {
            for (i = 0; i < 8; i++) {
                if (s == (g_map_camera.cycle_index - 1) / 8 && i == (g_map_camera.cycle_index - 1) % 8) {
                    g_map_units[s][i].flags |= 1 << MAPUNIT_CURSOR;
                } else {
                    g_map_units[s][i].flags = g_map_units[s][i].flags & ~0x400;
                }
            }
        }
    }
    if (TestBit(g->pointer.flags, 10)) {
        idx = g_map_camera.cycle_index - 1;
        if (idx / 8 == 2) {
            cam_track((Vec*) &g_map_units[idx / 8][idx % 8].x);
        } else if (TestBit(g_map_units[idx / 8][idx % 8].flags, MAPUNIT_ACTIVE)) {
            cam_track(&g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].dust_xf.pos);
        } else {
            cam_track((Vec*) &g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].x);
        }
        if (g->draw_count % 30 < 20) {
            TestBit(g->flags2, 0);
        }
    }
    if (g_map_pad.cstick_x != 0) {
        g_map_camera.yaw += 0.002f * (f32) g_map_pad.cstick_x;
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
void map_cam_update(void)
{
    MapScene* g = &g_map;
    Mtx m;
    Vec rot;
    Vec dir;
    Vec out;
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
    map_terrain_at((Vec*) g_map_camera.offset);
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
    dir = *(Vec*) g_map_camera.eye;
    map_terrain_at(&dir);
    if (g_map_camera.eye[1] < 1.0f + dir.y) {
        g_map_camera.eye[1] = 1.0f + dir.y;
    }
    cam_set_eye(0, (Vec*) g_map_camera.eye);
}

/* Picks the key (day, evening, night) of each of the first three lights from the hour, key 2 when none fits, and sets the ambient,
 * directional and point lights from it with no blend running. Light slots 4-7 are removed. */
void map_lights_init(void)
{
    MapScene* g = &g_map;
    int slot;
    int j;
    int k;

    for (j = 0; j < 3; j++) {
        for (k = 0; k < 3; k++) {
            if (g->hour >= g_map_light_keys[k][j].time[0] && g->hour < g_map_light_keys[k][j].time[2]) {
                g_map_lights[j].key = k;
                break;
            }
            g_map_lights[j].key = 2;
        }
        g_map_lights[j].time[0] = g_map_light_keys[g_map_lights[j].key][j].time[0];
        g_map_lights[j].time[1] = g_map_light_keys[g_map_lights[j].key][j].time[1];
        g_map_lights[j].time[2] = g_map_light_keys[g_map_lights[j].key][j].time[2];
        g_map_lights[j].flags = g_map_light_keys[g_map_lights[j].key][j].flags;
        g_map_lights[j].rgbf[0] = g_map_light_keys[g_map_lights[j].key][j].rgb[0];
        g_map_lights[j].rgbf[1] = g_map_light_keys[g_map_lights[j].key][j].rgb[1];
        g_map_lights[j].rgbf[2] = g_map_light_keys[g_map_lights[j].key][j].rgb[2];
        g_map_lights[j].rgb_step[0] = g_map_lights[j].rgb_step[1] = g_map_lights[j].rgb_step[2] = g_map_lights[j].pos_step[0] =
            g_map_lights[j].pos_step[1] = g_map_lights[j].pos_step[2] = 0.0f;
        g_map_lights[j].pos[0] = g_map_light_keys[g_map_lights[j].key][j].pos[0];
        g_map_lights[j].pos[1] = g_map_light_keys[g_map_lights[j].key][j].pos[1];
        g_map_lights[j].pos[2] = g_map_light_keys[g_map_lights[j].key][j].pos[2];
        g_map_lights[j].desc.ref_br = g_map_light_descs[g_map_lights[j].key].ref_br;
        g_map_lights[j].desc.ref_dist = g_map_light_descs[g_map_lights[j].key].ref_dist;
        g_map_lights[j].desc.dist_func = g_map_light_descs[g_map_lights[j].key].dist_func;
    }
    light_set_ambient(0, g_map_lights[0].flags, (GXColor*) g_map_lights[0].rgb);
    light_set_infinite(1, g_map_lights[1].flags, (GXColor*) g_map_lights[1].rgb, (Vec3*) g_map_lights[1].pos);
    light_set_point(2, g_map_lights[2].flags, (GXColor*) g_map_lights[2].rgb, (Vec3*) g_map_lights[2].pos, (HSD_LightPointDesc*) &g_map_lights[2].desc);
    for (slot = 4; slot < 8; slot++) {
        light_remove(slot);
    }
}

/* Same as map_fog_update for the first three lights of the map (ambient, directional, point): the key the light runs through is
 * picked by the clock, its colour, position and the point light parameters step toward the following key during the last
 * hours of a key, and finally the three lights are rebuilt and light slots 4-7 removed. */
void map_lights_update(void)
{
    MapScene* g = &g_map;
    int j;
    int next;
    int slot;

    for (j = 0; j < 3; j++) {
        if (g_map_lights[j].key == 2) {
            next = 0;
        } else {
            next = g_map_lights[j].key + 1;
        }
        if (g->hour == g_map_lights[j].time[2] && g->minute == 0) {
            g_map_lights[j].key = next;
            next++;
            g_map_lights[j].time[0] = g_map_light_keys[g_map_lights[j].key][j].time[0];
            g_map_lights[j].time[1] = g_map_light_keys[g_map_lights[j].key][j].time[1];
            g_map_lights[j].time[2] = g_map_light_keys[g_map_lights[j].key][j].time[2];
        }
        if (g->hour == g_map_lights[j].time[0] && g->minute == 0) {
            g_map_lights[j].rgbf[0] = g_map_light_keys[g_map_lights[j].key][j].rgb[0];
            g_map_lights[j].rgbf[1] = g_map_light_keys[g_map_lights[j].key][j].rgb[1];
            g_map_lights[j].rgbf[2] = g_map_light_keys[g_map_lights[j].key][j].rgb[2];
            g_map_lights[j].rgb_step[0] = g_map_lights[j].rgb_step[1] = g_map_lights[j].rgb_step[2] = g_map_lights[j].pos_step[0] =
                g_map_lights[j].pos_step[1] = g_map_lights[j].pos_step[2] = g_map_lights[j].desc_step[0] = g_map_lights[j].desc_step[1] = 0.0f;
            g_map_lights[j].pos[0] = g_map_light_keys[g_map_lights[j].key][j].pos[0];
            g_map_lights[j].pos[1] = g_map_light_keys[g_map_lights[j].key][j].pos[1];
            g_map_lights[j].pos[2] = g_map_light_keys[g_map_lights[j].key][j].pos[2];
            g_map_lights[j].desc.ref_br = g_map_light_descs[g_map_lights[j].key].ref_br;
            g_map_lights[j].desc.ref_dist = g_map_light_descs[g_map_lights[j].key].ref_dist;
            g_map_lights[j].desc.dist_func = g_map_light_descs[g_map_lights[j].key].dist_func;
        }
        if (g->hour == g_map_lights[j].time[2] - g_map_lights[j].time[1] && g->minute == 0) {
            g_map_lights[j].rgb_step[0] = ((f32) g_map_light_keys[next][j].rgb[0] - (f32) g_map_light_keys[g_map_lights[j].key][j].rgb[0])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].rgb_step[1] = ((f32) g_map_light_keys[next][j].rgb[1] - (f32) g_map_light_keys[g_map_lights[j].key][j].rgb[1])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].rgb_step[2] = ((f32) g_map_light_keys[next][j].rgb[2] - (f32) g_map_light_keys[g_map_lights[j].key][j].rgb[2])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].pos_step[0] = (g_map_light_keys[next][j].pos[0] - g_map_light_keys[g_map_lights[j].key][j].pos[0])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].pos_step[1] = (g_map_light_keys[next][j].pos[1] - g_map_light_keys[g_map_lights[j].key][j].pos[1])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].pos_step[2] = (g_map_light_keys[next][j].pos[2] - g_map_light_keys[g_map_lights[j].key][j].pos[2])
                                          / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].desc_step[0] = (g_map_light_descs[next].ref_br - g_map_light_descs[g_map_lights[j].key].ref_br)
                                           / (f32) (g_map_lights[j].time[1] * 0x708);
            g_map_lights[j].desc_step[1] = (g_map_light_descs[next].ref_dist - g_map_light_descs[g_map_lights[j].key].ref_dist)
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
    light_set_ambient(0, g_map_lights[0].flags, (GXColor*) g_map_lights[0].rgb);
    light_set_infinite(1, g_map_lights[1].flags, (GXColor*) g_map_lights[1].rgb, (Vec3*) g_map_lights[1].pos);
    light_set_point(2, g_map_lights[2].flags, (GXColor*) g_map_lights[2].rgb, (Vec3*) g_map_lights[2].pos, (HSD_LightPointDesc*) &g_map_lights[2].desc);
    for (slot = 4; slot < 8; slot++) {
        light_remove(slot);
    }
}

/* Advances the fog of the map with the game clock: at the hour a key ends the next one becomes current, at the hour a key
 * starts its colour and fog distance are set from it, and during the last hours of a key they step toward the following key. */
void map_fog_update(void)
{
    MapScene* g = &g_map;
    int next;
    if (g_map_fog.key == 2) {
        next = 0;
    } else {
        next = g_map_fog.key + 1;
    }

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
void map_env_unpack(void)
{
    u8 times[9] = { 7, 1, 0x11, 0x11, 1, 0x13, 0x13, 2, 7 };
    const StageDef* rec = stage_def_get(g_map.stage);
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

/* Maps a base node type to the arena a battle at that base is fought in (map_script_step opcode 34): 0 -> 13, 1 -> 7, 2 -> 6, 3 -> 11, 4 -> 8, 5 -> 9, 6 -> 12, 8 -> 10, else 14. */
int map_base_arena(u8 type)
{
    switch (type) {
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
 * 90 x 90 bytes at +0x8164 of the terrain block (map_get_terrain_file). Terrain 0x11 (water) is reported as 3 with the height 0.1. */
u8 map_terrain_at(Vec* pos)
{
    u8* t = map_get_terrain_file();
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

/* Clears the six rows (icon, glyph count, message) of the hidden menu panel. */
void map_menu_panel_clear(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        map_menu_panels[1 - map_menu_panel_cur].icon[i] = 0;
        map_menu_panels[1 - map_menu_panel_cur].len[i] = 0;
        map_menu_panels[1 - map_menu_panel_cur].msg[i] = 0;
    }
}

/* Builds row `row` of the hidden panel; once both panels agree on that row, marks it as slid in on both. */
void map_menu_panel_set_row(int row, int icon, u16 msg)
{
    hud_panel_set_row(&map_menu_panels[1 - map_menu_panel_cur], row, icon, msg);
    if (map_menu_panels[0].len[row] == map_menu_panels[1].len[row] && map_menu_panels[0].icon[row] == map_menu_panels[1].icon[row]
        && map_menu_panels[0].msg[row] == map_menu_panels[1].msg[row]) {
        map_menu_panels[0].flags |= 1 << (row + 20);
        map_menu_panels[1].flags |= 1 << (row + 20);
    }
}

/* Draws the two menu panels of the unit info window: steps the alpha of the visible one up and of the hidden one down (clearing the
 * slide flags of a panel once its fade is done), then draws the rows of the hidden panel (fading out) and of the visible one. */
void map_draw_menu_panels(void)
{
    int i;
    u8 alpha;
    GXColor color;

    if (step_up_u8(&map_menu_panels[map_menu_panel_cur].alpha, 0x80, 0x10) == 0) {
        map_menu_panels[map_menu_panel_cur].flags &= ~0x100000;
        map_menu_panels[map_menu_panel_cur].flags &= ~0x200000;
        map_menu_panels[map_menu_panel_cur].flags &= ~0x400000;
        map_menu_panels[map_menu_panel_cur].flags &= ~0x800000;
        map_menu_panels[map_menu_panel_cur].flags &= ~0x1000000;
        map_menu_panels[map_menu_panel_cur].flags &= ~0x2000000;
    }
    if (step_down_u8(&map_menu_panels[1 - map_menu_panel_cur].alpha, 0, 0x10) == 0) {
        map_menu_panels[1 - map_menu_panel_cur].flags &= ~0x100000;
        map_menu_panels[1 - map_menu_panel_cur].flags &= ~0x200000;
        map_menu_panels[1 - map_menu_panel_cur].flags &= ~0x400000;
        map_menu_panels[1 - map_menu_panel_cur].flags &= ~0x800000;
        map_menu_panels[1 - map_menu_panel_cur].flags &= ~0x1000000;
        map_menu_panels[1 - map_menu_panel_cur].flags &= ~0x2000000;
        map_menu_panels[1 - map_menu_panel_cur].flags &= ~1;
    }
    if (TestBit(map_menu_panels[1 - map_menu_panel_cur].flags, 0)) {
        for (i = 0; i < 6; i++) {
            if (map_menu_panels[1 - map_menu_panel_cur].len[i] != 0 && !TestBit(map_menu_panels[1 - map_menu_panel_cur].flags, i + 0x14)) {
                ui_draw_frame_alpha(0, (f32) map_menu_panels[1 - map_menu_panel_cur].x, (f32) (map_menu_panels[1 - map_menu_panel_cur].y + i * 0x20),
                            (f32) (map_menu_panels[1 - map_menu_panel_cur].len[i] * 0xC + 0x38), 32.0f, map_menu_panels[1 - map_menu_panel_cur].alpha);
                hud_draw_msg_fit(map_menu_panels[1 - map_menu_panel_cur].x + 0x28, map_menu_panels[1 - map_menu_panel_cur].y + 4 + i * 0x20, 6, 0x18,
                            (GXColor*) map_menu_panels[1 - map_menu_panel_cur].rgb, map_menu_panels[1 - map_menu_panel_cur].msg[i]);
                ui_draw_icon_alpha(map_menu_panels[1 - map_menu_panel_cur].icon[i], (f32) (map_menu_panels[1 - map_menu_panel_cur].x + 0x10),
                            (f32) (map_menu_panels[1 - map_menu_panel_cur].y + 0x10 + i * 0x20), 32.0f, 32.0f,
                            map_menu_panels[1 - map_menu_panel_cur].alpha);
            }
        }
    }
    if (TestBit(map_menu_panels[map_menu_panel_cur].flags, 0)) {
        for (i = 0; i < 6; i++) {
            if (map_menu_panels[map_menu_panel_cur].len[i] != 0) {
                if (TestBit(map_menu_panels[map_menu_panel_cur].flags, i + 0x14)) {
                    alpha = 0x80;
                } else {
                    alpha = map_menu_panels[map_menu_panel_cur].alpha;
                }
                ui_draw_frame_alpha(0, (f32) map_menu_panels[map_menu_panel_cur].x, (f32) (map_menu_panels[map_menu_panel_cur].y + i * 0x20),
                            (f32) (map_menu_panels[map_menu_panel_cur].len[i] * 0xC + 0x38), 32.0f, alpha);
                color = *(GXColor*) map_menu_panels[map_menu_panel_cur].rgb;
                color.a = alpha;
                hud_draw_msg_fit(map_menu_panels[map_menu_panel_cur].x + 0x28, map_menu_panels[map_menu_panel_cur].y + 4 + i * 0x20, 6, 0x18, &color,
                            map_menu_panels[map_menu_panel_cur].msg[i]);
                ui_draw_icon_alpha(map_menu_panels[map_menu_panel_cur].icon[i], (f32) (map_menu_panels[map_menu_panel_cur].x + 0x10),
                            (f32) (map_menu_panels[map_menu_panel_cur].y + 0x10 + i * 0x20), 32.0f, 32.0f, alpha);
            }
        }
    }
}

/* Starts the map scene's mission: sets up the script context (start command, mission clock from the script header, facility prices),
 * builds the bases and units, shows their models and initialises the unit rings. */
void map_on_script_loaded(void)
{
    MapScene* g = &g_map;
    HubScript* ctx = hub_get_script();
    MissionScript* script = map_get_script();
    int k;

    ctx->entry_b = map_script_offset_to_index(script->start_cmd);
    ctx->mode = SCRIPT_MODE_SETUP;
    ctx->sp = 0;
    ctx->pc = ctx->entry_b - 3;
    ctx->cmd = (HubCmd*) map_script_cmd(ctx->pc);
    game_set_flags(game_get_flags() | GAME_FLAG_SCRIPT_STARTED);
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
    g->facility_price[0] = script->header.value10[0] * 10;
    g->facility_price[1] = script->header.value10[1] * 10;
    g->facility_price[2] = script->header.value10[2] * 10;
    g->facility_price[3] = script->header.value10[3] * 10;
    g->facility_price[4] = script->header.value10[4] * 10;
    g->facility_price[5] = script->header.value10[5] * 10;
    g->facility_price[6] = script->header.value10[6] * 10;
    map_build_bases();
    map_spawn_units();
    place_models();
    map_rings_init();
}

/* Builds the eight base records of the mission from the static stage geometry and the node records of the script: position, owner, kind,
 * facilities, price, whether the event fires, the three skills on sale. Also finds the two headquarters. */
void map_build_bases(void)
{
    MapScene* g = &g_map;
    MissionScript* script = map_get_script();
    const SkillDef* sk;
    int i;
    int k;

    g_map.player_node_mask = 0;
    for (i = 0; i < 8; i++) {
        g_map_nodes.node[i].z = 2.0f * map_stage_nodes[g->stage][i].z;
        g_map_nodes.node[i].x = 2.0f * map_stage_nodes[g->stage][i].x;
        g_map_nodes.node[i].y = map_stage_nodes[g->stage][i].y;
        g_map_nodes.node[i].radius = map_stage_nodes[g->stage][i].radius;
        g_map_nodes.node[i].heading = map_stage_nodes[g->stage][i].heading;
        g_map_nodes.node[i].type = map_stage_nodes[g->stage][i].type;
        g_map_nodes.node[i].owner = script->node[i].owner;
        if (g_map_nodes.node[i].owner == MAP_OWNER_PLAYER) {
            g->player_node_mask |= 1 << i;
        }
        g_map_nodes.node[i].attitude = script->node[i].attitude;
        g_map_nodes.node[i].kind = script->node[i].kind;
        g_map_nodes.node[i].facility_a = script->node[i].facility_a;
        g_map_nodes.node[i].facility_b = script->node[i].facility_b;
        if (g_map_nodes.node[i].facility_a == 0xFF) {
            g_map_nodes.node[i].facility_a = 0;
        }
        if (g_map_nodes.node[i].facility_b == 0xFF) {
            g_map_nodes.node[i].facility_b = 0;
        }
        for (k = 0; k < 2; k++) {
            if (g_map_nodes.node[i].facility[k] == 1 || g_map_nodes.node[i].facility[k] == 2) {
                g_map_nodes.node[i].timer[k] = 0;
            }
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
        g_map_nodes.node[i].value = script->node[i].value10 * 10;
        g_map_nodes.node[i].reward_card = script->node[i].reward_card;
        g_map_nodes.node[i].chance = script->node[i].chance;
        if (g_map_nodes.node[i].facility_a == 6 || g_map_nodes.node[i].facility_b == 6
            || HSD_Rand() % 101 <= g_map_nodes.node[i].chance) {
            g_map_nodes.node[i].event = 1;
        } else {
            g_map_nodes.node[i].event = 0;
        }
        for (k = 0; k < 3; k++) {
            g_map_nodes.node[i].shop[k].skill = script->node[i].shop[k];
            g_map_nodes.node[i].shop[k].state = 0xFF;
            sk = skill_def_get(g_map_nodes.node[i].shop[k].skill);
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
            if (g_map_nodes.node[i].owner == MAP_OWNER_PLAYER) {
                g->hq_player = i;
            } else if (g_map_nodes.node[i].owner == MAP_OWNER_ENEMY) {
                g->hq_enemy = i;
            }
        }
    }
}

/* Builds the units and bases of the map from the mission script: clears all 24 map objects, sets up the eight bases from the node records,
 * then creates a unit for every live army slot of both sides, either garrisoned in a base or standing on the map at its start position
 * with the heading toward the map centre. Counts the units of each side into player_units and enemy_units. */
void map_spawn_units(void)
{
    MapScene* g = &g_map;
    MissionScript* script = map_get_script();
    f32 speed[5] = { 0.75f, 0.6f, 0.5f, 0.4f, 0.25f };
    int first_empty[2];
    int skipped[2];
    ArmySlot* a;
    Formation* fm;
    f32 dx;
    f32 dz;
    f32 len;
    int m;
    s32 k;
    int j;
    s32 b;
    int unit;
    int n;

    n = 0;
    do {
        model_set_visible(n, 0);
        n++;
    } while (n < 0x14);
    for (k = 0; k < 3; k++) {
        for (j = 0; j < 8; j++) {
            g_map_units[k][j].flags = 0;
            g_map_units[k][j].flags2 = 0;
            g_map_units[k][j].respawn_timer = 0;
            g_map_units[k][j].base = 0xFF;
            g_map_units[k][j].timer = 0;
            if (k != 2) {
                g_map_units[k][j].data = NULL;
            }
        }
    }
    g->node_count = 8;
    /* The "first free node found" flag lives in `unit` here, and the side loop's "sides done" count in `b`: the original reuses
     * the counters. */
    unit = 0;
    for (b = 0; b < 8; b++) {
        g_map_units[MAP_SIDE_BASES][b].data = &g_map_nodes.node[b];
        g_map_units[MAP_SIDE_BASES][b].flags = 0;
        g_map_units[MAP_SIDE_BASES][b].flags2 = 0;
        g_map_units[MAP_SIDE_BASES][b].hilite = 0;
        g_map_units[MAP_SIDE_BASES][b].z = ((MapNode*) g_map_units[MAP_SIDE_BASES][b].data)->z;
        g_map_units[MAP_SIDE_BASES][b].x = ((MapNode*) g_map_units[MAP_SIDE_BASES][b].data)->x;
        g_map_units[MAP_SIDE_BASES][b].y = ((MapNode*) g_map_units[MAP_SIDE_BASES][b].data)->y;
        g_map_units[MAP_SIDE_BASES][b].radius = 10.0f * (f32) ((MapNode*) g_map_units[MAP_SIDE_BASES][b].data)->radius;
        g_map_units[MAP_SIDE_BASES][b].heading = 3.1415927f * (f32) g_map_nodes.node[b].heading / 180.0f;
        if (((MapNode*) g_map_units[MAP_SIDE_BASES][b].data)->type == 0xFF) {
            if (unit == 0) {
                g->node_count = b;
                unit++;
            }
        } else {
            g_map_units[MAP_SIDE_BASES][b].flags |= 1 << MAPUNIT_ACTIVE;
            model_set_visible(b + 0x1E, 1);
            model_set_pos(b + 0x1E, (Vec*) &g_map_units[MAP_SIDE_BASES][b].x);
            model_set_rot(b + 0x1E, (Vec*) &g_map_units[MAP_SIDE_BASES][b].rot_x);
        }
    }
    b = 0;
    first_empty[1] = 8;
    first_empty[0] = 8;
    skipped[1] = 0;
    skipped[0] = 0;
    for (k = 0; k < 2; k++) {
        for (unit = 0; unit < 8; unit++) {
            a = army_slot_get(k, unit);
            g_map_units[k][unit].data = a;
            if (a == NULL) {
                if (b == k) {
                    b++;
                    first_empty[k] = unit & 0xFF;
                }
            } else {
                fm = formation_get(a->id >> 4, a->id & 0xF);
                if (fm == NULL) {
                    if (b == k) {
                        b++;
                        first_empty[k] = unit & 0xFF;
                    }
                } else {
                    g_map_units[k][unit].id = fm->marshal;
                    g_map_units[k][unit].flags = 0;
                    g_map_units[k][unit].flags2 = 0;
                    g_map_units[k][unit].hilite = 0;
                    g_map_units[k][unit].base = 0xFF;
                    g_map_units[k][unit].radius = 0.0f;
                    g_map_units[k][unit].z = 0.0f;
                    g_map_units[k][unit].x = 0.0f;
                    g_map_units[k][unit].target_z = 0.0f;
                    g_map_units[k][unit].target_x = 0.0f;
                    g_map_units[k][unit].move_kind = 0;
                    g_map_units[k][unit].speed_class = 0;
                    g_map_units[k][unit].vel_y = 0.0f;
                    g_map_units[k][unit].vel_x = 0.0f;
                    g_map_units[k][unit].vel_z = 0.0f;
                    g_map_units[k][unit].heading = 0.0f;
                    if ((a->id & 0xF) >= 10) {
                        if (b == k) {
                            b++;
                            first_empty[k] = unit & 0xFF;
                        }
                    } else if (fm->marshal >= 0x39) {
                        if (b == k) {
                            b++;
                            first_empty[k] = unit & 0xFF;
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
                        if (k == 0) {
                            map_affinity_drift(0, unit, 1);
                        }
                        g_map_units[k][unit].radius = 10.0f * (f32) (u32) ((a->monster[m].def->size_class >> 4) & 0xF);
                        if (script->placement[k * 8 + unit].mode == 0) {
                            g_map_units[k][unit].target_z = 2.0f + g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].z;
                            g_map_units[k][unit].target_x = g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].x;
                            g_map_units[k][unit].base = script->placement[k * 8 + unit].base;
                            g_map_units[k][unit].move_kind = a->monster[m].stats.move_kind;
                            g_map_units[k][unit].speed_class = a->monster[m].stats.speed;
                            ((MapNode*) g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].data)->garrison[((MapNode*) g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].data)->garrison_count] = unit;
                            ((MapNode*) g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].data)->garrison_count++;
                            model_set_default_set(k * 8 + unit, 4);
                            g_map_units[k][unit].flags &= ~(1 << MAPUNIT_ACTIVE);
                            model_set_visible(k * 8 + unit, 0);
                            g_map_units[k][unit].z = g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].z;
                            g_map_units[k][unit].x = g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].x;
                            g_map_units[k][unit].y = g_map_units[MAP_SIDE_BASES][script->placement[k * 8 + unit].base].y;
                            model_set_pos(k * 8 + unit, (Vec*) &g_map_units[k][unit].x);
                        } else {
                            if (script->placement[k * 8 + unit].mode == 1) {
                                g_map_units[k][unit].flags |= 1 << MAPUNIT_ACTIVE;
                            } else {
                                skipped[k]++;
                            }
                            g_map_units[k][unit].z = script->placement[k * 8 + unit].z;
                            g_map_units[k][unit].x = script->placement[k * 8 + unit].x;
                            g_map_units[k][unit].target_z = 0.0f;
                            g_map_units[k][unit].target_x = 0.0f;
                            g_map_units[k][unit].move_kind = a->monster[m].stats.move_kind;
                            g_map_units[k][unit].speed_class = a->monster[m].stats.speed;
                            dz = g_map_units[k][unit].target_z - g_map_units[k][unit].z;
                            dx = g_map_units[k][unit].target_x - g_map_units[k][unit].x;
                            len = sqrtf(dx * dx + dz * dz);
                            g_map_units[k][unit].vel_y = 0.0f;
                            g_map_units[k][unit].vel_x = dx / len * speed[g_map_units[k][unit].speed_class];
                            g_map_units[k][unit].vel_z = dz / len * speed[g_map_units[k][unit].speed_class];
                            g_map_units[k][unit].target_z = g_map_units[k][unit].z;
                            g_map_units[k][unit].target_x = g_map_units[k][unit].x;
                            g_map_units[k][unit].heading = atan2(g_map_units[k][unit].vel_x, g_map_units[k][unit].vel_z);
                            model_set_pos(k * 8 + unit, (Vec*) &g_map_units[k][unit].x);
                            model_set_rot(k * 8 + unit, (Vec*) &g_map_units[k][unit].rot_x);
                            model_set_visible(k * 8 + unit, 1);
                            if (k == 0) {
                                g_map_units[k][unit].flags &= ~(1 << MAPUNIT_TARGET);
                                model_set_default_set(k * 8 + unit, 0);
                                g_map_units[k][unit].terrain = map_terrain_at((Vec*) &g_map_units[k][unit].x);
                            } else {
                                g_map_units[k][unit].flags |= 1 << MAPUNIT_TARGET;
                                model_set_default_set(k * 8 + unit, 4);
                            }
                        }
                    }
                }
            }
        }
        if (b == k) {
            b++;
        }
    }
    g->player_units = first_empty[0] - skipped[0];
    g->enemy_units = first_empty[1] - skipped[1];
}

/* Per-frame upkeep of the units: a defeated unit counts down and then reappears in its headquarters with half HP; a unit resting in a base
 * heals every few game seconds (more with the right facility or marshal); the move-wait timer counts down. */
void map_units_upkeep(void)
{
    MapScene* g = &g_map;
    int s;
    s32 i;
    int n;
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
            if (TestBit(g_map_units[s][i].flags, MAPUNIT_DEFEATED)) {
                if (g_map_units[s][i].respawn_timer != 0) {
                    g_map_units[s][i].respawn_timer--;
                } else if (s == 0 && g->hq_player != 0xFF) {
                    if (node_of(&g_map_units[MAP_SIDE_BASES][g->hq_player])->owner == MAP_OWNER_PLAYER) {
                        g_map_units[s][i].base = g->hq_player;
                        map_unit_enter_base(s, i);
                        for (k = 0; k < 3; k++) {
                            if (MON_IS_ROSTER(((ArmySlot*) g_map_units[s][i].data)->monster[k].id)) {
                                ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp = (u32) ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp_max >> 1;
                            }
                        }
                        g_map_units[s][i].flags &= ~(1 << MAPUNIT_DEFEATED);
                    }
                } else if (s == 1 && g->hq_enemy != 0xFF && node_of(&g_map_units[MAP_SIDE_BASES][g->hq_enemy])->owner == MAP_OWNER_ENEMY) {
                    g_map_units[s][i].base = g->hq_enemy;
                    map_unit_enter_base(s, i);
                    for (k = 0; k < 3; k++) {
                        if (MON_IS_ROSTER(((ArmySlot*) g_map_units[s][i].data)->monster[k].id)) {
                            ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp = (u32) ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp_max >> 1;
                        }
                    }
                    g_map_units[s][i].flags &= ~(1 << MAPUNIT_DEFEATED);
                }
            } else {
                if (!TestBit(g_map_units[s][i].flags, MAPUNIT_ACTIVE) && !TestBit(g_map_units[s][i].flags, MAPUNIT_DEFEATED)
                    && ((BASE_NODE(&g_map_units[s][i])->attitude != 5 && g->second == 0)
                        || (s == 0 && BASE_NODE(&g_map_units[s][i])->attitude == 0 && g->second == 0x10)
                        || (s == 0 && BASE_NODE(&g_map_units[s][i])->attitude == 5 && g->minute % 2 == 0 && g->second == 0)
                        || (s == 1 && BASE_NODE(&g_map_units[s][i])->attitude == 5 && g->second == 0x10)
                        || (s == 1 && BASE_NODE(&g_map_units[s][i])->attitude == 0 && g->minute % 2 == 0 && g->second == 0))) {
                    for (k = 0; k < 3; k++) {
                        if (MON_IS_ROSTER(((ArmySlot*) g_map_units[s][i].data)->monster[k].id) && ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp != 0) {
                            ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp++;
                            if (BASE_NODE(&g_map_units[s][i])->facility_a == 4) {
                                ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp += 2;
                            }
                            if (BASE_NODE(&g_map_units[s][i])->facility_b == 4) {
                                ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp += 2;
                            }
                            if (((ArmySlot*) g_map_units[s][i].data)->marshal_def->ability == 3) {
                                ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp += 1;
                            }
                            if (((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp > ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp_max) {
                                ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp = ((ArmySlot*) g_map_units[s][i].data)->monster[k].stats.hp_max;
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
void map_send_unit(u8 unit)
{
    MapUnit* u = &g_map_units[MAP_SIDE_PLAYER][unit];

    u->flags |= 1 << MAPUNIT_TARGET;
    *(Vec*) &u->target_x = g_map.pointer.dest;
    u->target_radius = 1.0f;
    model_play_set(unit, 4);
    model_set_default_set(unit, 4);
    u->flags |= 1 << MAPUNIT_REAIM;
    if (!TestBit(u->flags, MAPUNIT_ACTIVE)) {
        u->queued_group = 0xFF;
        u->queued_index = 0xFF;
        u->flags |= 1 << MAPUNIT_PARKED;
    }
}

/* Sends the units queued in the selection panel (sel_queue) to the position of the selected unit or base, then clears the queue marks. */
void map_send_queue(void)
{
    MapScene* g = &g_map;
    MapUnit* q;
    int i;

    for (i = g->sel_count - 1; i > -1; i--) {
        q = &g_map_units[MAP_SIDE_PLAYER][g->sel_queue[i]];
        q->flags |= 1 << MAPUNIT_TARGET;
        *(Vec*) &q->target_x = *(Vec*) &g_map_units[g->sel_side][g->sel_unit].x;
        q->target_radius = g_map_units[g->sel_side][g->sel_unit].radius;
        model_play_set(g->sel_queue[i], 4);
        model_set_default_set(g->sel_queue[i], 4);
        q->flags |= 1 << MAPUNIT_REAIM;
        if (!TestBit(q->flags, MAPUNIT_ACTIVE)) {
            q->queued_group = g->sel_side;
            q->queued_index = g->sel_unit;
            q->flags |= 1 << MAPUNIT_PARKED;
        }
    }
    for (i = 0; i < 8; i++) {
        g_map_units[MAP_SIDE_PLAYER][i].flags &= ~(1 << MAPUNIT_IN_QUEUE);
    }
    g->sel_count = 0;
    g->sel_side = MAP_SIDE_PLAYER;
    g->sel_unit = 0;
}

/* Sends unit `unit` of group `side` out of the base it is in: finds the spot in front of the base (toward the target, or toward the
 * unit's own target when none is given) that is free of other units, puts the unit there and removes it from the garrison list.
 * Returns 1 when it left, 0 when there is no room (or when the map is in a state where it must not move). */
int map_unit_leave_base(u8 side, u8 unit, u8 tkind, u8 tidx)
{
    MapScene* g = &g_map;
    MapUnit* u = &g_map_units[side][unit];
    MapUnit* b;
    MapUnit* t;
    int found = 0;
    int pos = 0;
    Vec spawn;
    int slot;
    int i;
    int j;
    u8 v;

    if (side == MAP_SIDE_PLAYER && g->mode == MAPMODE_BASE_MENU
        && (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_TEAM_DEST || (g->phase >= MAP_PHASE_BASE_REFILL_UNIT && g->phase <= MAP_PHASE_BASE_REFILL_DONE)
            || (g->phase >= MAP_PHASE_BASE_HEAL_UNIT && g->phase <= MAP_PHASE_BASE_HEAL_DONE))) {
        return 0;
    }
    spawn = *(Vec*) &u->x;
    if (tkind == 0xFF || tidx == 0xFF) {
        vec_place_at_dist((Vec*) &u->target_x, (Vec*) &g_map_units[MAP_SIDE_BASES][u->base].x, &spawn, 1.0f + (g_map_units[MAP_SIDE_BASES][u->base].radius + u->radius));
    } else {
        vec_place_at_dist((Vec*) &g_map_units[tkind][tidx].x, (Vec*) &g_map_units[MAP_SIDE_BASES][u->base].x, &spawn, 1.0f + (g_map_units[MAP_SIDE_BASES][u->base].radius + u->radius));
    }
    if (map_terrain_at(&spawn) == 0x63) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            if (TestBit(g_map_units[i][j].flags, MAPUNIT_ACTIVE)
                && vec_distance(&spawn, (Vec*) &g_map_units[i][j].x) < 20.0f + (2.0f * u->radius + g_map_units[i][j].radius)) {
                return 0;
            }
        }
    }
    if (u->data != NULL) {
        u->flags |= 1 << MAPUNIT_ACTIVE;
        slot = unit + side * 8;
        u->flags |= 1 << MAPUNIT_TARGET;
        model_play_set(slot, 4);
        model_set_default_set(slot, 4);
        if (tkind == 0xFF || tidx == 0xFF) {
            vec_place_at_dist((Vec*) &u->target_x, (Vec*) &g_map_units[MAP_SIDE_BASES][u->base].x, (Vec*) &u->x, 1.0f + (g_map_units[MAP_SIDE_BASES][u->base].radius + u->radius));
            u->flags |= 1 << MAPUNIT_REAIM;
            u->target_group = 0xFF;
            u->target_index = 0xFF;
            u->target_radius = 1.0f;
        } else {
            t = &g_map_units[tkind][tidx];
            vec_place_at_dist((Vec*) &t->x, (Vec*) &g_map_units[MAP_SIDE_BASES][u->base].x, (Vec*) &u->x, 1.0f + (g_map_units[MAP_SIDE_BASES][u->base].radius + u->radius));
            u->flags |= 1 << MAPUNIT_REAIM;
            u->target_x = t->x;
            u->target_z = t->z;
            u->target_group = tkind;
            u->target_index = tidx;
            if (u->target_group == 2) {
                u->target_radius = t->radius;
            } else {
                u->target_radius = 0.0f;
            }
        }
        u->terrain = map_terrain_at((Vec*) &u->x);
        u->y = u->y + u->y_offset;
        model_set_pos(slot, (Vec*) &u->x);
        model_set_visible(slot, 1);
        for (j = 0; j < BASE_NODE(u)->garrison_count; j++) {
            v = BASE_NODE(u)->garrison[j];
            if (v == unit) {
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
        u->flags &= ~(1 << MAPUNIT_PARKED);
        return 1;
    }
    return 0;
}

/* The AI of the enemy units: a unit that is on the map and moving picks its next target by its behaviour type (0 walks to a fixed base,
 * 1 attacks the nearest player base or unit, 2 mixes both); a unit that sits in a base decides whether to leave it. */
void map_enemy_ai(void)
{
    MapScene* g = &g_map;
    MapUnit* u;
    f32 best;
    f32 d;
    int i;
    int idx;
    int idx2;
    int idx3;
    int k;
    int k2;
    int k3;
    int k5;

    for (i = 0; i < g->enemy_units; i++) {
        u = &g_map_units[MAP_SIDE_ENEMY][i];
        if (!TestBit(u->flags, MAPUNIT_DEFEATED)) {
            if (TestBit(u->flags, MAPUNIT_ACTIVE)) {
                if (TestBit(u->flags, MAPUNIT_TARGET)) {
                    switch (u->ai_kind) {
                    case 0:
                        if (u->ai_state == 0) {
                            set_target(u, g_map_units[MAP_SIDE_BASES], 2, u->ai_target);
                        } else {
                            u->flags &= ~(1 << MAPUNIT_TARGET);
                        }
                        break;
                    case 1:
                        best = 10000.0f;
                        idx = 0;
                        if (u->ai_state == 0) {
                            for (k = 0; k < g->node_count; k++) {
                                if (node_of(&g_map_units[MAP_SIDE_BASES][k])->owner == MAP_OWNER_PLAYER) {
                                    d = vec_distance((Vec*) &u->x, (Vec*) &g_map_units[MAP_SIDE_BASES][k].x);
                                    if (best > d) {
                                        best = d;
                                        idx = k;
                                    }
                                }
                            }
                            if (idx < g->node_count) {
                                set_target(u, g_map_units[MAP_SIDE_BASES], 2, idx);
                            }
                        } else {
                            for (k = 0; k < g->player_units; k++) {
                                if (TestBit(g_map_units[MAP_SIDE_PLAYER][k].flags, MAPUNIT_ACTIVE)) {
                                    d = vec_distance((Vec*) &u->x, (Vec*) &g_map_units[MAP_SIDE_PLAYER][k].x);
                                    if (best > d) {
                                        best = d;
                                        idx = k;
                                    }
                                }
                            }
                            if (idx < g->player_units) {
                                set_target(u, g_map_units[MAP_SIDE_PLAYER], 0, idx);
                            }
                        }
                        break;
                    case 2:
                        best = 10000.0f;
                        idx2 = 0;
                        if (u->ai_state == 0) {
                            if (node_of(&g_map_units[MAP_SIDE_BASES][u->ai_target])->owner != MAP_OWNER_NEUTRAL) {
                                set_target(u, g_map_units[MAP_SIDE_BASES], 2, u->ai_target);
                            } else {
                                for (k2 = 0; k2 < g->node_count; k2++) {
                                    if (node_of(&g_map_units[MAP_SIDE_BASES][k2])->owner == MAP_OWNER_PLAYER) {
                                        d = vec_distance((Vec*) &u->x, (Vec*) &g_map_units[MAP_SIDE_BASES][k2].x);
                                        if (best > d) {
                                            best = d;
                                            idx2 = k2;
                                        }
                                    }
                                }
                                if (idx2 < g->node_count) {
                                    u->ai_target = idx2;
                                    set_target(u, g_map_units[MAP_SIDE_BASES], 2, idx2);
                                }
                            }
                        } else if (!TestBit(g_map_units[MAP_SIDE_PLAYER][u->ai_target].flags, MAPUNIT_DEFEATED)) {
                            set_target(u, g_map_units[MAP_SIDE_PLAYER], 0, u->ai_target);
                        }
                        break;
                    }
                }
            } else {
                switch (u->ai_kind) {
                case 0:
                    if (u->ai_state == 0 && u->ai_target != u->base) {
                        map_unit_leave_base(1, i, 2, u->ai_target);
                    }
                    break;
                case 1:
                    best = 10000.0f;
                    idx3 = 0;
                    if (u->ai_state == 0) {
                        if (node_of(&g_map_units[MAP_SIDE_BASES][u->base])->garrison_count > 1 && node_of(&g_map_units[MAP_SIDE_BASES][u->ai_target])->owner != MAP_OWNER_NEUTRAL) {
                            for (k3 = 0; k3 < g->node_count; k3++) {
                                if (node_of(&g_map_units[MAP_SIDE_BASES][k3])->owner == MAP_OWNER_PLAYER) {
                                    d = vec_distance((Vec*) &u->x, (Vec*) &g_map_units[MAP_SIDE_BASES][k3].x);
                                    if (best > d) {
                                        best = d;
                                        idx3 = k3;
                                    }
                                }
                            }
                            if (idx3 < g->node_count) {
                                u->ai_target = idx3;
                                map_unit_leave_base(1, i, 2, idx3);
                            }
                        }
                    } else if (TestBit(u->flags, MAPUNIT_ACTIVE)) {
                        map_unit_leave_base(1, i, 0, u->ai_target);
                    }
                    break;
                case 2:
                    best = 10000.0f;
                    k2 = 0;
                    if (u->ai_state == 0) {
                        if (u->ai_target != u->base) {
                            if (node_of(&g_map_units[MAP_SIDE_BASES][u->ai_target])->owner != MAP_OWNER_NEUTRAL) {
                                map_unit_leave_base(1, i, 2, u->ai_target);
                            }
                        } else {
                            for (k5 = 0; k5 < g->node_count; k5++) {
                                if (node_of(&g_map_units[MAP_SIDE_BASES][k5])->owner == MAP_OWNER_PLAYER) {
                                    d = vec_distance((Vec*) &u->x, (Vec*) &g_map_units[MAP_SIDE_BASES][k5].x);
                                    if (best > d) {
                                        best = d;
                                        k2 = k5;
                                    }
                                }
                            }
                            if (k2 < g->node_count) {
                                u->ai_target = k2;
                                map_unit_leave_base(1, i, 2, k2);
                            }
                        }
                    } else if (TestBit(g_map_units[MAP_SIDE_PLAYER][u->ai_target].flags, MAPUNIT_ACTIVE)) {
                        map_unit_leave_base(1, i, 0, u->ai_target);
                    }
                    break;
                }
            }
        }
    }
}

/* Called for each unit after its step in map_units_move: when the unit's circle touches a base it stops there (flag bit 3, base
 * index kept for map_unit_arrive) and its model (model_slot) switches to the standing set. */
static void enter_node(MapUnit* unit, int model_slot)
{
    MapScene* g = &g_map;
    int k;

    for (k = 0; k < g->node_count; k++) {
        if (vec_circles_touch((Vec*) &unit->x, (Vec*) &g_map_units[MAP_SIDE_BASES][k].x, unit->radius, g_map_units[MAP_SIDE_BASES][k].radius) != 0) {
            unit->flags &= ~2;
            unit->flags |= 1 << MAPUNIT_AT_BASE;
            unit->base = k;
            model_play_set(model_slot, 0);
            model_set_default_set(model_slot, 0);
            break;
        }
    }
}

/* Per-frame movement of every unit on the map: steers toward the target at the speed of its class, avoids the other units and the map
 * border (trying a sidestep either way), enters or attacks bases, and starts engagements. */
void map_units_move(void)
{
    MapScene* g = &g_map;
    HubScript* ctx = hub_get_script();
    f32 speed[5] = { 0.75f, 0.6f, 0.5f, 0.4f, 0.25f };
    GXColor col[3] = { { 0x10, 0x80, 0x10, 0x20 }, { 0x80, 0x10, 0x10, 0x20 }, { 0x80, 0x60, 0x10, 0x20 } };
    f32 dx;
    f32 dz;
    f32 len;
    int s;
    s32 i;
    int k;

    if (TestBit(g->flags, MAPBIT_UNIT_ANIMS)) {
        for (s = 0; s < 2; s++) {
            for (i = 0; i < 8; i++) {
                if (TestBit(g_map_units[s][i].flags, MAPUNIT_ACTIVE)) {
                    if (TestBit(g_map_units[s][i].flags, MAPUNIT_TARGET)) {
                        model_set_default_set(s * 8 + i, 4);
                    } else {
                        model_set_default_set(s * 8 + i, 0);
                    }
                } else {
                    model_set_default_set(s * 8 + i, 4);
                }
            }
        }
        g->flags &= ~MAPFLAG_UNIT_ANIMS;
    }
    for (s = 0; s < 3; s++) {
        for (i = 0; i < 8; i++) {
            if (s == 2) {
                if (TestBit(g_map_units[s][i].flags, MAPUNIT_ACTIVE)) {
                    if (map_sphere_visible((Vec*) &g_map_units[s][i].x, g_map_units[s][i].radius) != 0) {
                        model_set_visible(i + 0x1E, 1);
                    } else {
                        model_set_visible(i + 0x1E, 0);
                    }
                }
                continue;
            }
            if (!TestBit(g_map_units[s][i].flags, MAPUNIT_ACTIVE)) {
                continue;
            }
            if (TestBit(g_map_units[s][i].flags, MAPUNIT_REAIM)) {
                dz = g_map_units[s][i].target_z - g_map_units[s][i].z;
                dx = g_map_units[s][i].target_x - g_map_units[s][i].x;
                len = sqrtf(dx * dx + dz * dz);
                if (len != 0.0f) {
                    g_map_units[s][i].vel_y = 0.0f;
                    g_map_units[s][i].vel_x = dx / len * speed[g_map_units[s][i].speed_class];
                    g_map_units[s][i].vel_z = dz / len * speed[g_map_units[s][i].speed_class];
                    g_map_units[s][i].heading = atan2(g_map_units[s][i].vel_x, g_map_units[s][i].vel_z);
                }
                model_set_rot(s * 8 + i, (Vec*) &g_map_units[s][i].rot_x);
                g_map_units[s][i].flags &= ~(1 << MAPUNIT_REAIM);
            }
            if (TestBit(g_map_units[s][i].flags, MAPUNIT_TARGET) && g_map_units[s][i].timer == 0) {
                if (g->mode != MAPMODE_ENGAGE && g->mode != MAPMODE_END && g->mode != MAPMODE_INTRO && (s32) ctx->pc == ctx->entry_b) {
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
                                    g_map_units[s][i].flags |= 1 << MAPUNIT_REAIM;
                                }
                            } else {
                                g_map_units[s][i].z += g_map_units[s][i].vel_x;
                                g_map_units[s][i].x -= g_map_units[s][i].vel_z;
                                if (move_blocked(&g_map_units[s][i], s * 8 + i, s, i)) {
                                    g_map_units[s][i].z -= g_map_units[s][i].vel_x;
                                    g_map_units[s][i].x += g_map_units[s][i].vel_z;
                                } else {
                                    g_map_units[s][i].flags |= 1 << MAPUNIT_REAIM;
                                }
                            }
                        } else {
                            g_map_units[s][i].flags |= 1 << MAPUNIT_REAIM;
                        }
                    } else {
                        g_map_units[s][i].z += g_map_units[s][i].vel_z;
                        g_map_units[s][i].x += g_map_units[s][i].vel_x;
                        g_map_units[s][i].flags |= 1 << MAPUNIT_REAIM;
                    }
                    if ((g_map_units[s][i].target_group == 2 || g_map_units[s][i].target_group == 0xFF) && vec_circles_touch((Vec*) &g_map_units[s][i].x, (Vec*) &g_map_units[s][i].target_x, g_map_units[s][i].radius, g_map_units[s][i].target_radius) != 0) {
                        g_map_units[s][i].flags &= ~(1 << MAPUNIT_TARGET);
                        model_play_set(s * 8 + i, 0);
                        model_set_default_set(s * 8 + i, 0);
                    }
                    enter_node(&g_map_units[s][i], s * 8 + i);
                    bounds_fail(s, i);
                }
                g_map_units[s][i].terrain = map_terrain_at((Vec*) &g_map_units[s][i].x);
                g_map_units[s][i].y += g_map_units[s][i].y_offset;
                if (g_map_units[s][i].terrain == 0x63) {
                    g_map_units[s][i].z -= g_map_units[s][i].vel_z;
                    g_map_units[s][i].terrain = map_terrain_at((Vec*) &g_map_units[s][i].x);
                    if (g_map_units[s][i].terrain == 0x63) {
                        g_map_units[s][i].z += g_map_units[s][i].vel_z;
                        g_map_units[s][i].x -= g_map_units[s][i].vel_x;
                        g_map_units[s][i].terrain = map_terrain_at((Vec*) &g_map_units[s][i].x);
                        if (g_map_units[s][i].terrain == 0x63) {
                            g_map_units[s][i].z -= g_map_units[s][i].vel_z;
                            g_map_units[s][i].flags &= ~(1 << MAPUNIT_TARGET);
                            model_play_set(s * 8 + i, 0);
                            model_set_default_set(s * 8 + i, 0);
                        }
                    }
                    g_map_units[s][i].flags |= 1 << MAPUNIT_REAIM;
                }
                model_set_pos(s * 8 + i, (Vec*) &g_map_units[s][i].x);
                goto check_attack;
            }
            if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && (s32) ctx->pc == ctx->entry_b && TestBit(g_map_units[s][i].flags, MAPUNIT_AT_BASE)
                && map_unit_arrive(s, i) != 0) {
                g_map_units[s][i].flags &= ~(1 << MAPUNIT_AT_BASE);
                break;
            }
        check_attack:
            if (g->mode != MAPMODE_INTRO && g->mode != MAPMODE_END && g->mode != MAPMODE_ENGAGE && (s32) ctx->pc == ctx->entry_b && s == 0 && map_unit_check_contact(i) != 0) {
                break;
            }
        }
    }
}

/* Checks whether player unit `unit` touches a live enemy unit: if so the engagement is staged (selection, windows and camera set up). */
int map_unit_check_contact(int unit)
{
    MapScene* g = &g_map;
    int i;

    for (i = 0; i < g->enemy_units; i++) {
        if ((g_map_units[MAP_SIDE_PLAYER][unit].timer == 0 || g_map_units[MAP_SIDE_ENEMY][i].timer == 0) && !TestBit(g_map_units[MAP_SIDE_ENEMY][i].flags, MAPUNIT_DEFEATED)
            && TestBit(g_map_units[MAP_SIDE_ENEMY][i].flags, MAPUNIT_ACTIVE)
            && vec_circles_touch((Vec*) &g_map_units[MAP_SIDE_PLAYER][unit].x, (Vec*) &g_map_units[MAP_SIDE_ENEMY][i].x, g_map_units[MAP_SIDE_PLAYER][unit].radius,
                           g_map_units[MAP_SIDE_ENEMY][i].radius)
                   != 0) {
            g->input_guard = 0;
            g->mode = MAPMODE_ENGAGE;
            g->phase = MAP_PHASE_TOP;
            g->sel_player = unit;
            g->sel_enemy = i;
            g->sel_node = 0xFF;
            map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
            g_map_camera.timer = 0xF;
            map_radar_init();
            map_sel_panel_init();
            g->sel_state &= ~1;
            map_status_init();
            g->stat_flags &= ~1;
            g_map.info_state = 0;
            g_map.info_timer = 0;
            g_map.info_flags = 0;
            g_map.info_kind = 2;
            g_map.tip_mon = 1;
            g_map.tip_skill = 0;
            g_map.info_mon = 1;
            g_map.info_alpha = 0;
            g_map.info_x = INFO_X;
            g_map.info_y = INFO_Y;
            g_map.info_w = INFO_W;
            g_map.info_h = INFO_H;
            g_map.tip_x = TIP_X;
            g_map.tip_y = TIP_Y;
            g_map.tip_w = TIP_W;
            g_map.tip_h = TIP_H;
            g_map.tip_alpha = 0;
            hud_frame_init(&g_map.info_cursor, INFO_X + INFO_TILE_X + MON_TILE_STEP, INFO_Y + INFO_TILE_Y, INFO_TILE_SIZE, INFO_TILE_SIZE);
            g_map.info_cursor.trail.blend = 1;
            g->info_state &= ~1;
            map_base_menu_init();
            g->menu_state &= ~1;
            if (TestBit(g_map_units[MAP_SIDE_PLAYER][unit].flags, MAPUNIT_TARGET)) {
                if (TestBit(g_map_units[MAP_SIDE_ENEMY][i].flags, MAPUNIT_TARGET)) {
                    vec_midpoint((Vec*) &g_map_units[MAP_SIDE_PLAYER][unit].x, (Vec*) &g_map_units[MAP_SIDE_ENEMY][i].x, (Vec*) g->battle_pos);
                    g->battle_arena = map_terrain_at((Vec*) g->battle_pos);
                } else {
                    g->battle_pos[0] = g_map_units[MAP_SIDE_ENEMY][i].x;
                    g->battle_pos[2] = g_map_units[MAP_SIDE_ENEMY][i].z;
                    g->battle_arena = map_terrain_at((Vec*) g->battle_pos);
                }
            } else {
                g->battle_pos[0] = g_map_units[MAP_SIDE_PLAYER][unit].x;
                g->battle_pos[2] = g_map_units[MAP_SIDE_PLAYER][unit].z;
                g->battle_arena = map_terrain_at((Vec*) g->battle_pos);
            }
            return 1;
        }
    }
    return 0;
}

/* A unit of group `side` has reached the base it was heading to. Own base: it moves into the garrison. Enemy base with a garrison: the
 * engagement is staged (selection, info window and camera set up, the unit's mode chosen by the terrain). Empty enemy base: it is captured. */
int map_unit_arrive(int side, s32 unit)
{
    MapScene* g = &g_map;
    GXColor col[3] = { { 0x10, 0x80, 0x10, 0x20 }, { 0x80, 0x10, 0x10, 0x20 }, { 0x80, 0x60, 0x10, 0x20 } };
    MapNode* node;
    int fac = 0;
    int slot;
    int v;

    if (g_map_units[side][unit].timer == 0 && g_map_units[side][unit].dust_alpha == 0) {
        node = BASE_NODE(&g_map_units[side][unit]);
        if (node->owner == side) {
            map_unit_enter_base(side, unit);
        } else if (node->garrison_count != 0) {
            g->input_guard = 0;
            g->mode = MAPMODE_ENGAGE;
            g->phase = MAP_PHASE_TOP;
            if (side == MAP_SIDE_PLAYER) {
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
            game_set_terrain_bonus(node->type | (((1 - side) << 4) | (fac << 5)));
            map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
            g->pointer.flags &= ~0x400;
            g_map_camera.cycle_index = 0;
            g_map_camera.timer = 0xF;
            map_radar_init();
            map_sel_panel_init();
            g->sel_state &= ~1;
            map_status_init();
            g->stat_flags &= ~1;
            g_map.info_state = 0;
            g_map.info_timer = 0;
            g_map.info_flags = 0;
            g_map.info_kind = 2;
            g_map.tip_mon = 1;
            g_map.tip_skill = 0;
            g_map.info_mon = 1;
            g_map.info_alpha = 0;
            g_map.info_x = INFO_X;
            g_map.info_y = INFO_Y;
            g_map.info_w = INFO_W;
            g_map.info_h = INFO_H;
            g_map.tip_x = TIP_X;
            g_map.tip_y = TIP_Y;
            g_map.tip_w = TIP_W;
            g_map.tip_h = TIP_H;
            g_map.tip_alpha = 0;
            hud_frame_init(&g_map.info_cursor, INFO_X + INFO_TILE_X + MON_TILE_STEP, INFO_Y + INFO_TILE_Y, INFO_TILE_SIZE, INFO_TILE_SIZE);
            g_map.info_cursor.trail.blend = 1;
            g->info_state &= ~1;
            map_base_menu_init();
            g->menu_state &= ~1;
            g->battle_pos[0] = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].x;
            g->battle_pos[2] = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].z;
            map_terrain_at((Vec*) g->battle_pos);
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
            g->battle_arena = v;
        } else {
            node->owner = side;
            g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].ring_color = col[side];
            map_unit_enter_base(side, unit);
            map_base_event(side, g_map_units[side][unit].base);
        }
        return 1;
    }
    return 0;
}

/* A unit that reached its base moves into it: it is added to the garrison list, put on the base position and hidden. */
int map_unit_enter_base(int side, s32 unit)
{
    {
        u8* gar = BASE_NODE(&g_map_units[side][unit])->garrison;
        gar[BASE_NODE(&g_map_units[side][unit])->garrison_count] = unit;
    }
    BASE_NODE(&g_map_units[side][unit])->garrison_count++;
    g_map_units[side][unit].z = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].z;
    g_map_units[side][unit].x = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].x;
    g_map_units[side][unit].y = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].y;
    g_map_units[side][unit].target_z = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].z;
    g_map_units[side][unit].target_x = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].x;
    g_map_units[side][unit].target_y = g_map_units[MAP_SIDE_BASES][g_map_units[side][unit].base].y;
    model_set_default_set(unit + side * 8, 4);
    g_map_units[side][unit].flags &= ~(1 << MAPUNIT_ACTIVE);
    model_set_visible(unit + side * 8, 0);
    return 1;
}

/* An event at base `base` (kind 1: it can't be taken, otherwise the base is captured and its gold and skill prize are paid out,
 * or the prize was already taken): opens message window 1. Returns 1 when the prize was paid out. */
int map_base_event(int kind, int base)
{
    MapScene* g = &g_map;

    if (kind == 1) {
        snd_play(SE_UI_08);
        g->flags |= MAPFLAG_ACTIVE;
        map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
        g->popup[1].flags |= 1;
        g->popup[1].flags |= 0x4000;
        g->popup[1].mode = 3;
        g->popup[1].id[2] = base;
    } else if (!TestBit(g->player_node_mask, base)) {
        snd_play(SE_REWARD);
        g->flags |= MAPFLAG_ACTIVE;
        map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
        g->popup[1].flags |= 1;
        g->popup[1].flags |= 0x4000;
        g->popup[1].mode = 1;
        g->popup[1].value = g_map_nodes.node[base].value;
        g->gold += g->popup[1].value;
        g->popup[1].id[0] = g_map_nodes.node[base].reward_card;
        if (g->popup[1].id[0] < 0x3D) {
            skill_card_add(g->popup[1].id[0]);
        }
        g->popup[1].id[2] = base;
        g->player_node_mask |= 1 << base;
        return 1;
    } else {
        snd_play(SE_REWARD);
        g->flags |= MAPFLAG_ACTIVE;
        map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
        g->popup[1].flags |= 1;
        g->popup[1].flags |= 0x4000;
        g->popup[1].mode = 2;
        g->popup[1].id[2] = base;
    }
    return 0;
}

/* Draws a marker (and text) over a unit or base on the screen. mode 0 is the plain flag, 1 blinks. */
void map_draw_marker(int mode, u8 side, u8 unit, const char* text)
{
    MapUnit* u;
    Vec screen;
    u32 frame;
    int icon;

    frame = sys_frame_count_get();
    u = &g_map_units[side][unit];
    map_world_to_screen(&u->dust_xf.pos, &screen);
    if (TestBit(u->flags, MAPUNIT_ACTIVE)) {
        if (mode == 0) {
            icon = 0x3C;
        } else if (mode == 1) {
            if (frame % 10 < 5) {
                icon = 0x2A;
            } else {
                icon = 0x32;
            }
        }
        ui_draw_icon_alpha(icon, (320.0f + screen.x) - 12.0f, (240.0f - screen.y) - 12.0f, 24.0f, 24.0f, 0x80);
        MAP_NUM_A(0, 320.0f + screen.x, 240.0f - screen.y, 18.0f, 18.0f, 4.0f, 0x80, text);
    }
}

/* Finds the units and bases under the pointer (the ones within its radius), fades their highlight in and out, tints the unit models
 * and records which one is pointed at; alpha limits and steps come from the caller. */
void map_hover_update(u8 hi, u8 lo, u8 out_step, u8 step)
{
    MapScene* g = &g_map;
    GXColor c = { 0, 0, 0, 0 };
    f32 r;
    f32 gr;
    f32 f;
    f32 b;
    int s;
    int i;

    g->prev_side = g->hover_side;
    g->prev_unit = g->hover_unit;
    g->prev_count = g->hover_count;
    g->hover_side = MAP_SIDE_PLAYER;
    g->hover_unit = 0;
    g->hover_count = 0;
    for (s = 0; s < 3; s++) {
        for (i = 0; i < 8; i++) {
            if (TestBit(g_map_units[s][i].flags, MAPUNIT_ACTIVE)) {
                f = (f32) g_map_units[s][i].hilite / 128.0f;
                if (s == 0) {
                    r = 32.0f * f;
                    gr = 128.0f * f;
                    b = 16.0f * f;
                } else if (s == 1) {
                    r = 128.0f * f;
                    gr = 16.0f * f;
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
                if (vec_circles_touch(&g->pointer.pos, (Vec*) &g_map_units[s][i].x, g->pointer.margin, g_map_units[s][i].radius) != 0) {
                    if (!TestBit(g_map_units[s][i].flags, MAPUNIT_HOVER)) {
                        g_map_units[s][i].flags |= 1 << MAPUNIT_HOVER;
                    } else if (!TestBit(g_map_units[s][i].flags, MAPUNIT_HILITE_UP)) {
                        if (step_down_u8(&g_map_units[s][i].hilite, lo, step) == 0) {
                            g_map_units[s][i].flags |= 1 << MAPUNIT_HILITE_UP;
                        }
                    } else if (step_up_u8(&g_map_units[s][i].hilite, hi, step) == 0) {
                        g_map_units[s][i].flags &= ~(1 << MAPUNIT_HILITE_UP);
                    }
                } else {
                    g_map_units[s][i].flags &= ~(1 << MAPUNIT_HOVER);
                    g_map_units[s][i].flags &= ~(1 << MAPUNIT_HILITE_UP);
                    step_down_u8(&g_map_units[s][i].hilite, 0, out_step);
                }
                if (TestBit(g_map_units[s][i].flags, MAPUNIT_HOVER)) {
                    g->hover_side = s;
                    g->hover_unit = i;
                    g->hover_count++;
                }
            }
        }
    }
    if (g->prev_side != g->hover_side || g->prev_count != g->hover_count) {
        map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
    }
}

/* Draws the range circle of a base under the pointer: a ring of 32 points of radius 250 (500 with facility 5) around the base, pushed onto
 * the ground and clamped to the map, drawn in a random colour, then the unclamped points are restored. */
void map_draw_range_ring(void)
{
    MapScene* g = &g_map;
    Vec saved[32];
    Vec p;
    int ang;
    int i;

    if (g->hover_count == 1 && g->hover_side == MAP_SIDE_BASES
        && (((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->facility_a == 1 || ((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->facility_a == 2 || ((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->facility_b == 1 || ((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->facility_b == 2)) {
        if (((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->facility_a == 5 || ((MapNode*) g_map_units[MAP_SIDE_BASES][g->hover_unit].data)->facility_b == 5) {
            g->range_radius = 500.0f;
        } else {
            g->range_radius = 250.0f;
        }
        g->range_ring.color.r = HSD_Rand() % 128;
        g->range_ring.color.g = HSD_Rand() % 128;
        g->range_ring.color.b = HSD_Rand() % 128;
        g->range_center = g_map_units[MAP_SIDE_BASES][g->hover_unit].pos;
        g->range_center.y = 0.0f;
        for (i = 0; i < 0x20; i++) {
            saved[i] = g->range_ring.pt[i];
            ang = (int) (32768.0f * (0.2026834f * (f32) i) / 3.1415927f);
            g->range_ring.pt[i].x = g->range_radius * math_sin(ang);
            g->range_ring.pt[i].z = g->range_radius * math_sin(ang + 0x4000);
            g->range_ring.pt[i].y = 0.0f;
            p.x = g->range_ring.pt[i].x + g->range_center.x;
            p.z = g->range_ring.pt[i].z + g->range_center.z;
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
            if (map_terrain_at(&p) == 2 && p.y < 0.0f) {
                p.y = 0.0f;
            }
            g->range_ring.pt[i].y = p.y + g->range_height;
        }
        hud_draw_line_strip(&g->range_ring, g->range_view);
        for (i = 0; i < 0x20; i++) {
            g->range_ring.pt[i] = saved[i];
        }
    }
}

/* Per-frame check for battles: a facility of a base (an arrow tower or a ground trap) that has a hostile unit in range starts an engagement;
 * and the staged sequence once one has started (camera moves to the target, the damage tick, the camera moves back). */
void map_cannon_update(void)
{
    MapScene* g = &g_map;
    MapUnit* p;
    int n;
    int owner;
    s32 b;
    int k;
    int i;
    f32 range;
    MapNode* nn;

    if (!TestBit(g->flags, MAPBIT_ACTIVE)) {
        for (b = 0; b < g->node_count; b++) {
            for (k = 0; k < 2; k++) {
                if (node_of(&g_map_units[MAP_SIDE_BASES][b])->facility[k] == 1 || node_of(&g_map_units[MAP_SIDE_BASES][b])->facility[k] == 2) {
                    if (node_of(&g_map_units[MAP_SIDE_BASES][b])->timer[k] != 0) {
                        node_of(&g_map_units[MAP_SIDE_BASES][b])->timer[k]--;
                    } else {
                        owner = node_of(&g_map_units[MAP_SIDE_BASES][b])->owner;
                        if (owner == MAP_OWNER_PLAYER) {
                            n = g->enemy_units;
                        } else if (owner == MAP_OWNER_ENEMY) {
                            n = g->player_units;
                        }
                        for (i = 0; i < n; i++) {
                            p = &g_map_units[1 - owner][i];
                            if (((node_of(&g_map_units[MAP_SIDE_BASES][b])->facility[k] == 1 && p->move_kind == 0)
                                 || (node_of(&g_map_units[MAP_SIDE_BASES][b])->facility[k] == 2 && p->move_kind == 1))
                                && TestBit(p->flags, 0) && !TestBit(p->flags, 4)) {
                                if (node_of(&g_map_units[MAP_SIDE_BASES][b])->facility[1 - k] == 5) {
                                    range = 500.0f;
                                } else {
                                    range = 250.0f;
                                }
                                if (vec_distance((Vec*) &g_map_units[MAP_SIDE_BASES][b].x, (Vec*) &p->x) <= range + p->radius) {
                                    g_map_camera.timer = 0x14;
                                    *(Vec*) g->engage_pos = *(Vec*) g_map_camera.focus;
                                    g->engage_state = 0;
                                    g->engage_unit = b;
                                    g->engage_slot = k;
                                    nn = node_of(&g_map_units[MAP_SIDE_BASES][b]);
                                    g->engage_event = nn->facility[k] - 1;
                                    g->engage_side = 1 - owner;
                                    g->engage_target = i;
                                    g->flags |= MAPFLAG_ACTIVE;
                                    if (owner == MAP_OWNER_ENEMY) {
                                        g->cannon_flags |= 0x800;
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
    if (!TestBit(g->popup[1].flags, 0) && TestBit(g->flags, MAPBIT_ACTIVE)) {
        for (b = 0; b < 8; b++) {
            if (TestBit(g_map_units[MAP_SIDE_BASES][b].flags, MAPUNIT_ACTIVE)) {
                if (map_sphere_visible((Vec*) &g_map_units[MAP_SIDE_BASES][b].x, g_map_units[MAP_SIDE_BASES][b].radius) != 0) {
                    model_set_visible(b + 0x1E, 1);
                } else {
                    model_set_visible(b + 0x1E, 0);
                }
            }
        }
        switch (g->engage_state) {
        case 0:
            if (g_map_camera.timer != 0) {
                vec_step_toward((Vec*) g_map_camera.focus, (Vec*) &g_map_units[g->engage_side][g->engage_target].x, (s32*) &g_map_camera.timer);
                map_cam_update();
                return;
            }
            nn = (MapNode*) g_map_units[MAP_SIDE_BASES][g->engage_unit].data;
            nn->timer[g->engage_slot] = 0xE10;
            evt_start(g->engage_event);
            g->flags |= MAPFLAG_CANNON_LABEL;
            g->engage_state++;
            return;
        case 1: {
            Vec small = { 2.0f, 2.0f, 2.0f };
            Vec big = { 5.0f, 5.0f, 5.0f };
            if (evt_is_running() == 0) {
                evt_stop();
                g->flags |= MAPFLAG_CLOCK_RESYNC;
                for (b = 0; b < 8; b++) {
                    if (TestBit(g_map_units[MAP_SIDE_BASES][b].flags, MAPUNIT_ACTIVE)) {
                        model_set_pos(b + 0x1E, (Vec*) &g_map_units[MAP_SIDE_BASES][b].x);
                        model_set_rot(b + 0x1E, (Vec*) &g_map_units[MAP_SIDE_BASES][b].rot_x);
                        model_set_scale(b + 0x1E, &small);
                    }
                }
                model_set_scale(0x27, &big);
                g->engage_wait = 0x1E;
                g->engage_state++;
                return;
            }
            break;
        }
        case 2: {
            ArmySlot* a = army_slot_get(g->engage_side, g->engage_target);
            if (g->engage_wait != 0) {
                g->engage_wait--;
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
                    g_map_units[g->engage_side][g->engage_target].flags &= ~(1 << MAPUNIT_ACTIVE);
                    g_map_units[g->engage_side][g->engage_target].flags &= ~(1 << MAPUNIT_TARGET);
                    g_map_units[g->engage_side][g->engage_target].flags |= 1 << MAPUNIT_DEFEATED;
                    g_map_units[g->engage_side][g->engage_target].respawn_timer = 0x2328;
                    model_set_visible(g->engage_target + g->engage_side * 8, 0);
                }
            }
            g_map_camera.timer = 0x14;
            g->engage_state++;
            return;
        }
        case 3:
            if (g_map_camera.timer != 0) {
                vec_step_toward((Vec*) g_map_camera.focus, (Vec*) g->engage_pos, (s32*) &g_map_camera.timer);
                map_cam_update();
                return;
            }
            g->flags &= ~MAPFLAG_CANNON_LABEL;
            g->engage_state++;
            g->flags &= ~MAPFLAG_ACTIVE;
            break;
        }
    }
}

/* Total rating of the monsters of the player's units below the unit count (in a base or on the map, alive or not) divided by ten
 * (the rating shown for the army). */
u16 map_army_rating(void)
{
    u32 total = 0;
    int i;
    int j;
    ArmySlot* a;

    for (i = 0; i < g_map.player_units; i++) {
        a = army_slot_get(0, i);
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
int map_affinity_drift(int side, int unit, int amount)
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
void map_pointer_init(void)
{
    MapScene* g = &g_map;
    Vec scale = { 5.0f, 5.0f, 5.0f };
    int ang;
    int i;

    model_set_visible(0x27, 1);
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
    light_set_point_attn(3, 4, &g_map.pointer.fx_color, &g_map.pointer.fx_pos, (HSD_LightAttn*) g_map.pointer.fx_attn);
    g_map.pointer.ring_flags = 0;
    g_map.pointer.ring_draw_count = 0;
    g_map.pointer.ring_width = 0x18;
    g_map.pointer.ring_blend = 1;
    g_map.pointer.ring_color.r = 0x80;
    g_map.pointer.ring_color.g = 0x80;
    g_map.pointer.ring_color.b = 0x80;
    g_map.pointer.ring_color.a = 0x20;
    g_map.pointer.ring_radius = 10.0f;
    for (i = 0; i < 0x20; i++) {
        ang = (int) (32768.0f * (0.2026834f * (f32) i) / 3.1415927f);
        g_map.pointer.ring[i].x = g->pointer.ring_radius * math_sin(ang);
        g_map.pointer.ring[i].z = g->pointer.ring_radius * math_sin(ang + 0x4000);
        g_map.pointer.ring[i].y = 0.0f;
    }
    g->pointer.ring_pulse = 0.5f;
}

/* Initialises the ground ring of every unit and base on the map: the colour of its side and the 32 points around it. */
void map_rings_init(void)
{
    MapScene* g = &g_map;
    GXColor col[3] = { { 0x10, 0x80, 0x10, 0x20 }, { 0x80, 0x10, 0x10, 0x20 }, { 0x80, 0x60, 0x10, 0x20 } };
    int s;
    int i;
    f32* rp;
    int n;
    int ang;
    int k;

    for (s = 0; s < 3; s++) {
        if (s == 0) {
            n = g->player_units;
        } else if (s == 1) {
            n = g->enemy_units;
        } else if (s == 2) {
            n = g->node_count;
        }
        for (i = 0; i < n; i++) {
            g_map_units[s][i].ring_flags = 0;
            g_map_units[s][i].ring_draw_count = 0;
            g_map_units[s][i].ring_width = 0x24;
            g_map_units[s][i].ring_blend = 0;
            if (s == 2) {
                g_map_units[s][i].ring_color = col[((MapNode*) g_map_units[s][i].data)->owner];
            } else {
                g_map_units[s][i].ring_color = col[s];
            }
            rp = &g_map_units[s][i].ring_radius;
            g_map_units[s][i].ring_radius = g_map_units[s][i].radius;
            for (k = 0; k < 0x20; k++) {
                ang = (int) (32768.0f * (0.2026834f * (f32) k) / 3.1415927f);
                g_map_units[s][i].ring[k].x = *rp * math_sin(ang);
                g_map_units[s][i].ring[k].z = *rp * math_sin(ang + 0x4000);
                g_map_units[s][i].ring[k].y = 0.0f;
            }
            g_map_units[s][i].ring_pulse = 0.5f;
        }
    }
}

#ifdef TARGET_PC
/* The pointer's box on screen: in the PC build it is a variable set before each call: wider on a
 * widescreen display, and the whole screen while the mouse moves the pointer. */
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
void map_pointer_update(void)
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
        g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].flags &= ~(1 << MAPUNIT_CURSOR);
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
            g_map_units[(g_map_camera.cycle_index - 1) / 8][(g_map_camera.cycle_index - 1) % 8].flags &= ~(1 << MAPUNIT_CURSOR);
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
        g->pointer.delta.x = g->pointer.delta.x - g->pointer.pos.x;
        g->pointer.delta.y = 0.0f;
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
    g->pointer.terrain = map_terrain_at(&p);
    g->pointer.height = p.y;
    if (moved != 0 || TestBit(g->flags, MAPBIT_CAMERA_MOVE)) {
        map_world_to_screen(&g->pointer.pos, (Vec*) &g->pointer.screen_x);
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
    light_set_point_attn(3, g->pointer.fx_flags, &g->pointer.fx_color, &g->pointer.fx_pos, (HSD_LightAttn*) g->pointer.fx_attn);
}

/* Draws the arrow marker of the pointer: two crossed triangles standing on the ground, turning around their axis (t is the view). */
void map_draw_pointer_arrow(HudXform* t)
{
    gfx_get_ot();
    {
        MapCursor* pp = &g_map.pointer;
        Vec pts[2][4] = {
            { { 0.0f, 0.0f, 0.0f }, { -10.0f, 30.0f, 0.0f }, { 10.0f, 30.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
            { { 0.0f, 0.0f, 0.0f }, { 0.0f, 30.0f, -10.0f }, { 0.0f, 30.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
        };
        HudQuadC q;
        f32 depth[4];
        int i;
        int j;

        for (i = 0; i < 2; i++) {
            for (j = 0; j < 4; j++) {
                pts[i][j].y += pp->height;
            }
        }
        t->rot.x = 0.0f;
        t->rot.z = 0.0f;
        t->rot.y += 0.2f;
        q.flags = 0x82;
        q.tag = 0x58;
        q.layers = 3;
        q.extra = 0;
        q.vtx_prog_lo = 0x9B9B9B9B;
        q.vtx_prog_hi = 0;
        q.next = 0;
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
void map_clock_init(void)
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
void map_draw_clock(void)
{
    MapScene* g = &g_map;
    f32 len;
    f32 frac;

    g->clock_bar.c[3][3] = g->clock_alpha;
    g->clock_bar.c[2][3] = g->clock_alpha;
    g->clock_bar.c[1][3] = g->clock_alpha;
    g->clock_bar.c[0][3] = g->clock_alpha;
    g->clock[0].s.color[3] = g->clock_alpha;
    g->clock[1].s.color[3] = g->clock_alpha;
    g->clock[2].s.color[3] = g->clock_alpha;
    hud_draw_sprite(&g->clock[2].s);
    g_map.clock[1].angle = 0.008726646f * (60.0f * (f32) g_map.hour + (f32) g_map.minute);
    hud_draw_rot_sprite(&g_map.clock[1]);
    g_map.clock[0].angle = 0.10471976f * (f32) g_map.minute;
    hud_draw_rot_sprite(&g_map.clock[0]);
    frac = (f32) g_map.time_left / (f32) g_map.time_total;
    g_map.clock_bar.c[1][0] = g_map.clock_bar.c[2][0] = 0x80 - (int) (96.0f * frac);
    g_map.clock_bar.c[1][1] = g_map.clock_bar.c[2][1] = (int) (96.0f * ((f32) g_map.time_left / (f32) g_map.time_total)) + 0x20;
    len = 162.0f;
    len *= frac;
    len = 74.0f + len;
    g_map.clock_bar.v[2].x = g_map.clock_bar.v[1].x = len;
    hud_draw_bar(&g_map.clock_bar, NULL);
    if (g_map.mode == MAPMODE_INTRO || g->mode == MAPMODE_ENGAGE) {
        step_down_u8(&g->clock_alpha, 0, 8);
    } else {
        step_up_u8(&g->clock_alpha, 0x80, 8);
    }
}

/* Draws the second message window (popup 1): the text of a unit or base event, or the gold and skill prize of a stage. */
void map_draw_event_popup(void)
{
    MapScene* g = &g_map;
    GXColor c = { 0x80, 0x80, 0x80, 0 };

    if (TestBit(g->popup[1].flags, 14) && step_up_u8(&g->popup[1].alpha, 0x80, 0x10) == 0) {
        g->popup[1].flags &= ~0x4000;
    }
    if (TestBit(g->popup[1].flags, 15) && step_down_u8(&g->popup[1].alpha, 0, 0x10) == 0) {
        g->popup[1].flags &= ~0x8000;
        g->popup[1].flags &= ~1;
        g->flags &= ~MAPFLAG_ACTIVE;
        map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
    }
    if (g->popup[1].mode < 2) {
        ui_draw_frame_alpha(1, (f32) g->popup[1].x, (f32) g->popup[1].y, (f32) g->popup[1].w, (f32) g->popup[1].h, g->popup[1].alpha);
        ui_draw_frame_alpha(2, (f32) (g->popup[1].x + 6), (f32) (g->popup[1].y + 6), (f32) (g->popup[1].w - 0xC), (f32) (g->popup[1].h - 0xC),
                    g->popup[1].alpha);
    }
    c.a = g->popup[1].alpha;
    if (g->popup[1].mode == 0) {
        c.b = 0x10;
        hud_draw_msg_fit(g->popup[1].x + 0x10, g->popup[1].y + 0x19, 0xC, 0x18, &c, MON_MSG(g->popup[1].value, g->popup[1].value + 0xB7));
        c.b = 0x80;
        hud_draw_msg_wrapped(g->popup[1].x + 0x10, g->popup[1].y + 0x40, 1, 0xC, 0x18, &c, 0x5BB);
    } else if (g->popup[1].mode == 1) {
        ui_draw_frame_alpha(1, (f32) g->popup[1].x, (f32) (g->popup[1].y - 0x42), (f32) g->popup[1].w, 66.0f, g->popup[1].alpha);
        hud_draw_msg2_wrapped(g->popup[1].x + 0x10, g->popup[1].y - 0x3A, 2, 0xC, 0x18, &c, g->stage * 8 + 0x856 + g->popup[1].id[2], 0x5C1);
        ui_draw_icon_alpha(0x49, (f32) (g->popup[1].x + 0x1C), (f32) (g->popup[1].y + 0x1C), 24.0f, 24.0f, g->popup[1].alpha);
        MAP_NUM_C(0, (f32) (g->popup[1].x + 0x2C), (f32) (g->popup[1].y + 0x10), 24.0f, 24.0f, 4.0f, &c, "%dＧ", g->popup[1].value);
        if (g->popup[1].id[0] != 0xFF) {
            ui_draw_icon_alpha(skill_icon(g->popup[1].id[0]), (f32) (g->popup[1].x + 0x1C), (f32) (g->popup[1].y + 0x3C), 24.0f, 24.0f,
                        g->popup[1].alpha);
            hud_draw_msg_fit(g->popup[1].x + 0x2C, g->popup[1].y + 0x30, 9, 0x18, &c, g->popup[1].id[0] + 0x552);
        }
        hud_draw_msg_wrapped(g->popup[1].x + 0x10, g->popup[1].y + 0x56, 1, 0xC, 0x18, &c, 0x5BA);
    } else if (g->popup[1].mode == 2) {
        ui_draw_frame_alpha(1, (f32) g->popup[1].x, (f32) g->popup[1].y, (f32) g->popup[1].w, 66.0f, g->popup[1].alpha);
        hud_draw_msg2_wrapped(g->popup[1].x + 0x10, g->popup[1].y + 8, 2, 0xC, 0x18, &c, g->stage * 8 + 0x856 + g->popup[1].id[2], 0x5C1);
    } else if (g->popup[1].mode == 3) {
        ui_draw_frame_alpha(1, (f32) g->popup[1].x, (f32) g->popup[1].y, (f32) g->popup[1].w, 66.0f, g->popup[1].alpha);
        hud_draw_msg2_wrapped(g->popup[1].x + 0x10, g->popup[1].y + 8, 2, 0xC, 0x18, &c, g->stage * 8 + 0x856 + g->popup[1].id[2], 0x5C2);
    }
}

/* The mission briefing window (popup 0): the victory and defeat conditions from the script, or the reward page
 * (gold coins and up to three skills) that follows it. */
void map_draw_briefing(void)
{
    MapScene* g = &g_map;
    MissionScript* s = map_get_script();
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    int i;
    int n;

    if (TestBit(g_map.popup[0].flags, 14) && step_up_u8(&g->popup[0].alpha, 0x80, 0x10) == 0) {
        g->popup[0].flags &= ~0x4000;
        g->popup[0].timer = 0;
    }
    if (TestBit(g->popup[0].flags, 15) && step_down_u8(&g->popup[0].alpha, 0, 0x10) == 0) {
        g->popup[0].flags &= ~0x8000;
        g->popup[0].flags &= ~1;
    }
    ui_draw_frame_alpha(1, (f32) g->popup[0].x, (f32) g->popup[0].y, (f32) g->popup[0].w, (f32) g->popup[0].h, g->popup[0].alpha);
    c.a = g->popup[0].alpha;
    if (g->popup[0].mode == 0) {
        ui_draw_frame_alpha(2, (f32) (g->popup[0].x + 0x14), (f32) (g->popup[0].y + 0x28), 380.0f, 91.0f, g->popup[0].alpha);
        for (i = 0; i < 2; i++) {
            ui_draw_icon_alpha(0x3B, (f32) (g->popup[0].x + 0x2C + i * 0x52), (f32) (g->popup[0].y + 0x1C), 24.0f, 24.0f, g->popup[0].alpha);
        }
        hud_draw_msg_centered(g->popup[0].x + 0x55, g->popup[0].y + 0x12, 0x16, 0x12, &c, 0x88);
        for (i = 0; i < 3; i++) {
            if (s->win_msg[i] != 0xFFFF) {
                hud_draw_msg_fit(g->popup[0].x + 0x1C, g->popup[0].y + 0x30 + i * 0x19, 0xF, 0x18, &c, s->win_msg[i]);
            }
        }
        ui_draw_frame_alpha(2, (f32) (g->popup[0].x + 0x14), (f32) (g->popup[0].y + 0xA3), 380.0f, 91.0f, g->popup[0].alpha);
        for (i = 0; i < 2; i++) {
            ui_draw_icon_alpha(0x3C, (f32) (g->popup[0].x + 0x2C + i * 0x52), (f32) (g->popup[0].y + 0x97), 24.0f, 24.0f, g->popup[0].alpha);
        }
        hud_draw_msg_centered(g->popup[0].x + 0x55, g->popup[0].y + 0x8D, 0x16, 0x12, &c, 0x89);
        for (i = 0; i < 3; i++) {
            if (s->lose_msg[i] != 0xFFFF) {
                hud_draw_msg_fit(g->popup[0].x + 0x1C, g->popup[0].y + 0xAB + i * 0x19, 0xF, 0x18, &c, s->lose_msg[i]);
            }
        }
    } else {
        hud_draw_msg_fit(g->popup[0].x + 0x1C, g->popup[0].y + 0x12, 0xF, 0x16, &c, 0x8A);
        n = g->popup[0].value / 50;
        if (!TestBit(g->popup[0].flags, 14)) {
            for (i = 0; i < n; i++) {
                if (i * 2 < g->popup[0].timer) {
                    ui_draw_icon(0x49, &c, (f32) (g->popup[0].x + 0x2C + ((i % 10) * 32 + i / 10 * 16)),
                                (f32) (g->popup[0].y + 0x38 + i / 10 * 16), 32.0f, 32.0f);
                }
            }
            c.b = 0x20;
            if (n * 2 < g->popup[0].timer) {
                MAP_NUM_C(0, (f32) (g->popup[0].x + 0x11C), (f32) (g->popup[0].y + 0x70), 24.0f, 24.0f, 4.0f, &c, "%4dＧ", g->popup[0].value);
            }
        }
        ui_draw_frame_alpha(2, (f32) (g->popup[0].x + 0x14), (f32) (g->popup[0].y + 0xA3), 380.0f, 91.0f, g->popup[0].alpha);
        c.b = 0x80;
        hud_draw_msg_fit(g->popup[0].x + 0x1C, g->popup[0].y + 0x8D, 0xF, 0x16, &c, 0x8B);
        if (!TestBit(g->popup[0].flags, 14)) {
            for (i = 0; i < 3; i++) {
                if (g->popup[0].id[i] != 0xFF && i * 10 < g->popup[0].timer) {
                    ui_draw_icon_alpha(skill_icon(g->popup[0].id[i]), (f32) (g->popup[0].x + 0x28), (f32) (g->popup[0].y + 0xB5 + i * 0x1A), 24.0f, 24.0f,
                                g->popup[0].alpha);
                    hud_draw_msg_fit(g->popup[0].x + 0x38, g->popup[0].y + 0xA9 + i * 0x1A, 9, 0x18, &c, g->popup[0].id[i] + 0x552);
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
void map_radar_init(void)
{
    TplDescriptor* im;
    f32 fw;
    f32 fh;
    f32 ua;
    f32 va;
    f32 ub;
    f32 vb;

    g_map.radar_flags = 0;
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
    va = 32.0f / fh;
    ub = 160.0f / fw;
    vb = 48.0f / fh;
    g_map.radar_sprite[1].s.u0 = ua;
    g_map.radar_sprite[1].s.v0 = va;
    g_map.radar_sprite[1].s.u1 = ub;
    g_map.radar_sprite[1].s.v1 = vb;
    g_map.radar_sprite[1].s.color[0] = 0x10;
    g_map.radar_sprite[1].s.color[1] = 0x80;
    g_map.radar_sprite[1].s.color[2] = 0x10;
    g_map.radar_sprite[1].s.color[3] = 0x60;
    g_map.radar_sprite[1].s.x = -296.0f;
    g_map.radar_sprite[1].s.y = -216.0f;
    g_map.radar_sprite[1].s.w = 8.0f;
    g_map.radar_sprite[1].s.h = 8.0f;

    g_map.radar_sprite[2].s.flags = 0x80000;
    g_map.radar_sprite[2].s.draw_count = 0;
    g_map.radar_sprite[2].s.blend = 0;
    g_map.radar_sprite[2].s.group = 0;
    g_map.radar_sprite[2].s.index = 0;
    g_map.radar_sprite[2].s.sub = 7;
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
    ua = 176.0f / fw;
    g_map.radar_sprite[3].s.u0 = ub;
    g_map.radar_sprite[3].s.v0 = va;
    g_map.radar_sprite[3].s.u1 = ua;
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
    g_map.radar_sprite[4].s.u0 = ua;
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
void map_radar_update(void)
{
    MapScene* g = &g_map;
    f32 hw;
    f32 by;
    f32 ox;
    f32 oy;
    f32 half;
    f32 hp;
    f32 inv;
    int i;

    if (TestBit(g->radar_flags, 0xB)) {
        if (step_down_f32(&g->radar_sprite[0].s.y, -520.0f, 30.1f) == 0) {
            g->radar_flags &= ~0x800;
            g->input_guard--;
            g->radar_flags &= ~1;
        }
        g->radar_y = (int) (235.0f + g->radar_sprite[0].s.y);
    }
    if (TestBit(g->radar_flags, 0xA)) {
        if (step_up_f32(&g->radar_sprite[0].s.y, -219.0f, 30.1f) == 0) {
            g->radar_flags &= ~0x400;
            g->input_guard--;
        }
        g->radar_y = (int) (235.0f + g->radar_sprite[0].s.y);
    }
    if (TestBit(g->radar_flags, 0xC)) {
        step_up_f32(&g->radar_sprite[0].s.w, 270.0f, 18.0f);
        if (step_up_f32(&g->radar_sprite[0].s.h, 270.0f, 18.0f) == 0) {
            g->radar_sprite[1].s.w = 16.0f;
            g->radar_sprite[1].s.h = 16.0f;
            g->radar_sprite[2].s.w = 16.0f;
            g->radar_sprite[2].s.h = 16.0f;
            g->radar_sprite[3].s.w = 16.0f;
            g->radar_sprite[3].s.h = 16.0f;
            g->radar_sprite[4].s.w = 32.0f;
            g->radar_sprite[4].s.h = 32.0f;
            g->radar_flags &= ~0x1000;
            g->input_guard--;
        }
    }
    if (TestBit(g->radar_flags, 0xD)) {
        g->radar_sprite[1].s.w = 8.0f;
        g->radar_sprite[1].s.h = 8.0f;
        g->radar_sprite[2].s.w = 8.0f;
        g->radar_sprite[2].s.h = 8.0f;
        g->radar_sprite[3].s.w = 8.0f;
        g->radar_sprite[3].s.h = 8.0f;
        g->radar_sprite[4].s.w = 16.0f;
        g->radar_sprite[4].s.h = 16.0f;
        step_down_f32(&g->radar_sprite[0].s.w, 90.0f, 18.0f);
        if (step_down_f32(&g->radar_sprite[0].s.h, 90.0f, 18.0f) == 0) {
            g->radar_flags &= ~0x2000;
            g->input_guard--;
        }
    }
    if (TestBit(g->radar_flags, 0xE)) {
        if (step_up_u8(&g->radar_alpha, 0x80, 0x20) == 0) {
            g->radar_flags &= ~0x4000;
        }
        g->radar_sprite[0].s.color[3] = g->radar_sprite[1].s.color[3] = g->radar_sprite[2].s.color[3] = g->radar_sprite[3].s.color[3] =
            g->radar_sprite[4].s.color[3] = (g->radar_alpha / 4) * 3;
    }
    if (TestBit(g->radar_flags, 0xF)) {
        if (step_down_u8(&g->radar_alpha, 0, 0x20) == 0) {
            g->radar_flags &= ~0x8000;
        }
        g->radar_sprite[0].s.color[3] = g->radar_sprite[1].s.color[3] = g->radar_sprite[2].s.color[3] = g->radar_sprite[3].s.color[3] =
            g->radar_sprite[4].s.color[3] = (g->radar_alpha / 4) * 3;
    }
    ox = -320.0f + (f32) (g->radar_x + 5) + g->radar_sprite[0].s.w / 2.0f;
    hw = g->radar_sprite[0].s.w / 2.0f;
    inv = 1440.0f / hw;
    half = g->radar_sprite[1].s.w / 2.0f;
    oy = (g->radar_sprite[0].s.h / 2.0f) + (-240.0f + (f32) (g->radar_y + 5));
    ui_draw_frame_alpha(1, (f32) g->radar_x, (f32) g->radar_y, (f32) ((int) g->radar_sprite[0].s.w + 0xA), (f32) ((int) g->radar_sprite[0].s.h + 0xA),
                g->radar_alpha);
    g->radar_sprite[0].s.image = asset_get_image(g->radar_sprite[0].s.group, g->radar_sprite[0].s.index, g->radar_sprite[0].s.sub);
    hud_draw_sprite(&g->radar_sprite[0].s);
    hw = ox - half;
    by = oy - half;
    for (i = 0; i < g->node_count; i++) {
        g->radar_sprite[3].s.x = (f32) (int) (hw + g_map_units[MAP_SIDE_BASES][i].x / inv);
        g->radar_sprite[3].s.y = (f32) (int) (by + g_map_units[MAP_SIDE_BASES][i].z / inv);
        hud_draw_sprite(&g->radar_sprite[3].s);
    }
    for (i = 0; i < g->player_units; i++) {
        g->radar_sprite[1].s.x = (f32) (int) (hw + g_map_units[MAP_SIDE_PLAYER][i].x / inv);
        g->radar_sprite[1].s.y = (f32) (int) (by + g_map_units[MAP_SIDE_PLAYER][i].z / inv);
        if (TestBit(g_map_units[MAP_SIDE_PLAYER][i].flags, MAPUNIT_IN_QUEUE)) {
            if (g->draw_count % 30 < 15) {
                g->radar_sprite[1].s.blend = 1;
            } else {
                g->radar_sprite[1].s.blend = 0;
            }
        } else {
            g->radar_sprite[1].s.blend = 0;
        }
        if (!TestBit(g_map_units[MAP_SIDE_PLAYER][i].flags, MAPUNIT_DEFEATED)) {
            if (TestBit(g_map_units[MAP_SIDE_PLAYER][i].flags, MAPUNIT_TARGET)) {
                hp = g->radar_sprite[1].s.w / 2.0f + (f32) (int) (hw + g_map_units[MAP_SIDE_PLAYER][i].x / inv);
                g->radar_line_pts[0].x = hp;
                g->radar_line_pts[0].y = g->radar_sprite[1].s.h / 2.0f + (f32) (int) (by + g_map_units[MAP_SIDE_PLAYER][i].z / inv);
                g->radar_line_pts[1].x = g->radar_sprite[1].s.w / 2.0f + (f32) (int) (hw + g_map_units[MAP_SIDE_PLAYER][i].target_x / inv);
                g->radar_line_pts[1].y = g->radar_sprite[1].s.h / 2.0f + (f32) (int) (by + g_map_units[MAP_SIDE_PLAYER][i].target_z / inv);
                g->radar_line.c0.a = g->radar_line.c1.a = g->radar_alpha;
                hud_draw_polyline(&g->radar_line);
            }
            hud_draw_sprite(&g->radar_sprite[1].s);
        }
    }
    for (i = 0; i < g->enemy_units; i++) {
        g->radar_sprite[2].s.x = (f32) (int) (hw + g_map_units[MAP_SIDE_ENEMY][i].x / inv);
        g->radar_sprite[2].s.y = (f32) (int) (by + g_map_units[MAP_SIDE_ENEMY][i].z / inv);
        if (!TestBit(g_map_units[MAP_SIDE_ENEMY][i].flags, MAPUNIT_DEFEATED)) {
            hud_draw_sprite(&g->radar_sprite[2].s);
        }
    }
    hp = g->radar_sprite[4].s.w / 2.0f;
    g->radar_sprite[4].s.x = (f32) (int) ((ox - hp) + g->pointer.pos.x / inv);
    g->radar_sprite[4].s.y = (f32) (int) ((oy - hp) + g->pointer.pos.z / inv);
    g->radar_sprite[4].s.color[3] = (f32) map_radar_blink * ((f32) g->radar_alpha / 128.0f);
    hud_draw_sprite(&g->radar_sprite[4].s);
    if (g->draw_count % 15 < 8) {
        step_down_u8(&map_radar_blink, 0x20, 7);
    } else {
        step_up_u8(&map_radar_blink, 0x80, 7);
    }
}

/* Initialises the status window: its rectangle and slide animation, the affinity icon, the monster sprite, the HP bar, the
 * marshal portrait and the two ribbons (ruled lines and the outline of the selected monster). */
void map_status_init(void)
{
    MapScene* g = &g_map;
    int i;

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
    g->stat_bar.c[0][1] = g->stat_bar.c[1][1] = 0x20;
    g->stat_bar.c[2][1] = g->stat_bar.c[3][1] = 0x80;
    for (i = 0; i < 4; i++) {
        g->stat_bar.c[i][0] = 0;
        g->stat_bar.c[i][2] = 0;
        g->stat_bar.c[i][3] = 0x80;
        g->stat_bar.v[i].x = 0.0f;
        g->stat_bar.v[i].y = 0.0f;
    }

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
void map_status_update(void)
{
    MapScene* g = &g_map;
    int fac = 0;

    if (g->sel_side != MAP_SIDE_BASES) {
        Formation* f = formation_get(((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->id >> 4,
                                   ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->id & 0xF);
        if (f != NULL) {
            g_map_units[g->sel_side][g->sel_unit].id = f->marshal;
        }
        game_set_terrain(g_map_units[g->sel_side][g->sel_unit].terrain);
        if (!TestBit(g_map_units[g->sel_side][g->sel_unit].flags, MAPUNIT_DEFEATED) && !TestBit(g_map_units[g->sel_side][g->sel_unit].flags, MAPUNIT_ACTIVE)) {
            MapNode* n = (MapNode*) g_map_units[MAP_SIDE_BASES][g_map_units[g->sel_side][g->sel_unit].base].data;
            if (n->facility_a == 3 || n->facility_b == 3) {
                fac = 1;
            }
            game_set_terrain_bonus(n->type | (((g->sel_side << 4) & 0xFF0) | (fac << 5)));
        }
        army_slot_refresh(g->sel_side, g->sel_unit, -1, 0);
    }
    if (TestBit(g->stat_flags, 9)) {
        if (step_down_f32(&g->stat_anim[0], -280.0f, 29.6f) == 0) {
            g->stat_flags &= ~0x200;
            g->input_guard--;
            g->stat_flags &= ~1;
            map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
            g->stat_anim[0] = 16.0f;
            g->stat_anim[1] = 480.0f;
            g->stat_anim[2] = 280.0f;
            g->stat_anim[3] = 162.0f;
            g->stat_side = 0;
            g->stat_mon = 1;
            g->radar_flags |= 1;
            g->radar_flags |= 0x4000;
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
        if (step_down_f32(&g->stat_anim[1], 302.0f, 17.8f) == 0) {
            g->stat_flags &= ~0x400;
            g->input_guard--;
        }
        g->stat_y = (int) g->stat_anim[1];
    }
    if (TestBit(g->stat_flags, 11)) {
        if (step_up_f32(&g->stat_anim[1], 480.0f, 17.8f) == 0) {
            g->stat_flags &= ~0x800;
            g->input_guard--;
            g->stat_flags &= ~1;
        }
        g->stat_y = (int) g->stat_anim[1];
    }
    if (TestBit(g->stat_flags, 12)) {
        if (step_down_f32(&g->stat_anim[1], 16.0f, 28.6f) == 0) {
            g->stat_flags &= ~0x1000;
            g->input_guard--;
        }
        g->stat_y = (int) g->stat_anim[1];
        g->stat_prog = 0x1D0 - g->stat_y;
    }
    if (TestBit(g->stat_flags, 13)) {
        if (step_up_f32(&g->stat_anim[1], 302.0f, 28.6f) == 0) {
            g->stat_flags &= ~0x2000;
            g->input_guard--;
        }
        g->stat_y = (int) g->stat_anim[1];
        g->stat_prog = 0x1D0 - g->stat_y;
    }
    ui_draw_frame_alpha(1, (f32) g->stat_x, (f32) g->stat_y, (f32) g->stat_w, (f32) g->stat_prog, 0x80);
    if (g->stat_y == 0x10) {
        step_up_u8(&g->stat_portrait.s.color[3], 0x10, 4);
    } else {
        step_down_u8(&g->stat_portrait.s.color[3], 0, 4);
    }
    if (g->sel_side == MAP_SIDE_BASES) {
        g->stat_portrait.s.image = asset_get_image(6, ((MapNode*) g_map_units[MAP_SIDE_BASES][g->sel_unit].data)->type, 0);
    } else {
        g->stat_portrait.s.image = asset_get_image(5, g_map_units[g->sel_side][g->sel_unit].id, 0);
    }
    g->stat_portrait.s.x = -320.0f + (f32) (g->stat_x + 5);
    g->stat_portrait.s.y = -240.0f + (f32) (g->stat_y + 5);
    hud_draw_sprite(&g->stat_portrait.s);
    g->stat_trail_pts[0].x = -320.0f + (f32) (g->stat_x + 0xA);
    g->stat_trail_pts[1].x = 260.0f + g->stat_trail_pts[0].x;
    if (g->phase == MAP_PHASE_LIST_STATUS_MONSTERS) {
        map_draw_monster_status(0x80);
    } else if (g->sel_side == MAP_SIDE_BASES) {
        map_draw_base_status(0x80);
    } else {
        map_draw_marshal_status(0x80);
    }
    map_draw_status_portraits(0x80);
}


/* The portraits of the status window: the three monsters of a unit (with HP gauges) or the facilities of a base
 * (with build timers), the frames around them, the outline of the selected monster, and the monsters' levels. */
void map_draw_status_portraits(u8 alpha)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };
    f32 f;
    int i;
    MapUnit* base;

    base = &g_map_units[MAP_SIDE_BASES][g->sel_unit];
    if (g->sel_side == MAP_SIDE_PLAYER || g->sel_side == MAP_SIDE_ENEMY) {
    {
        f32 y0 = 4.0f + (-240.0f + (f32) (g->stat_y + g->stat_prog - 0x1E));
        f32 y1 = 4.0f + y0;
        i = 0;
        g->stat_bar.v[0].y = g->stat_bar.v[1].y = y0;
        g->stat_bar.v[2].y = g->stat_bar.v[3].y = y1;
        do {
            if (ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, hud_mon_order(i)).id != MONSTER_NONE) {
                f32 hpm;
                f32 bx;
                f32 len;
                f32 q;
                g->stat_sprite.image = asset_get_image(1, ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, hud_mon_order(i)).id, 0);
                g->stat_sprite.x = -320.0f + (f32) (g->stat_x + 0x11 + i * MON_TILE_STEP);
                g->stat_sprite.y = -240.0f + (f32) (g->stat_y + g->stat_prog - 0x72);
                hud_draw_sprite(&g->stat_sprite);
                hpm = (f32) ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, hud_mon_order(i)).stats.hp_max;
                q = (f32) ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, hud_mon_order(i)).stats.hp / hpm;
                len = 72.0f * q;
                bx = 4.0f + (-320.0f + (f32) (g->stat_x + 0xD + i * MON_TILE_STEP));
                g->stat_bar.v[3].x = bx;
                g->stat_bar.v[0].x = bx;
                g->stat_bar.v[2].x = bx + len;
                g->stat_bar.v[1].x = bx + len;
                if (len > 0.0f) {
                    hud_draw_bar(&g->stat_bar, NULL);
                }
            }
            ui_draw_frame_alpha(2, (f32) (g->stat_x + 0xD + i * MON_TILE_STEP), (f32) (g->stat_y + g->stat_prog - 0x76), 80.0f, 80.0f, alpha);
            ui_draw_frame_alpha(2, (f32) (g->stat_x + 0xD + i * MON_TILE_STEP), (f32) (g->stat_y + g->stat_prog - 0x1E), 80.0f, 16.0f, alpha);
            i++;
        } while (i < 3);
    }
    } else if (g->sel_side == MAP_SIDE_BASES) {
        i = 0;
        do {
            if (node_of(base)->facility[i] != 0) {
                if (node_of(base)->facility[i] == 1 || node_of(base)->facility[i] == 2) {
                    timer_bar(g->stat_x, i * MON_TILE_STEP, g->stat_y, MENU_NODE(base)->timer[i], alpha);
                }
                if (MENU_NODE(base)->timer[i] == 0) {
                    g->stat_sprite.color[0] = g->stat_sprite.color[1] = g->stat_sprite.color[2] = 0x80;
                } else {
                    g->stat_sprite.color[0] = g->stat_sprite.color[1] = g->stat_sprite.color[2] = 0x40;
                }
                g->stat_sprite.image = asset_get_image(6, (u8) (node_of(base)->facility[i] + 0xA), 0);
                g->stat_sprite.x = -320.0f + (f32) (g->stat_x + 0x11 + i * MON_TILE_STEP);
                g->stat_sprite.y = -240.0f + (f32) (g->stat_y + g->stat_prog - 0x72);
                hud_draw_sprite(&g->stat_sprite);
            }
            ui_draw_frame_alpha(2, (f32) (g->stat_x + 0xD + i * MON_TILE_STEP), (f32) (g->stat_y + g->stat_prog - 0x76), 80.0f, 80.0f, alpha);
            i++;
        } while (i < 2);
        c.r = c.g = c.b = 0x80;
        if ((MENU_NODE(base)->event == 0) && MENU_NODE(base)->facility_a != 6 && MENU_NODE(base)->facility_b != 6) {
            MAP_NUM_C(0, (f32) (g->stat_x + 0xC3), (f32) (g->stat_y + g->stat_prog - 0x36), 12.0f, 12.0f, 4.0f, &c, "\x81\x40ＣＬＯＳＥＤ");
            g->stat_sprite.color[0] = g->stat_sprite.color[1] = g->stat_sprite.color[2] = 0x40;
        } else {
            MAP_NUM_C(0, (f32) (g->stat_x + 0xC3), (f32) (g->stat_y + g->stat_prog - 0x36), 12.0f, 12.0f, 4.0f, &c, "ＯＮ\x81\x40ＳＡＬＥ！");
            g->stat_sprite.color[0] = g->stat_sprite.color[1] = g->stat_sprite.color[2] = 0x80;
        }
        g->stat_sprite.image = asset_get_image(6, 0xA, 0);
        f = -320.0f + (f32) (g->stat_x + 0xC7);
        g->stat_sprite.x = f;
        g->stat_sprite.y = -240.0f + (f32) (g->stat_y + g->stat_prog - 0x72);
        g->stat_sprite.w = 56.0f;
        g->stat_sprite.h = 56.0f;
        hud_draw_sprite(&g->stat_sprite);
        ui_draw_frame_alpha(2, (f32) (g->stat_x + 0xC3), (f32) (g->stat_y + g->stat_prog - 0x76), 64.0f, 64.0f, alpha);
        g->stat_sprite.w = 72.0f;
        g->stat_sprite.h = 72.0f;
        g->stat_sprite.color[0] = g->stat_sprite.color[1] = g->stat_sprite.color[2] = 0x80;
    }
    /* MAP_PHASE_CARD_TARGET is a mode 0 phase: this test is shared with the info window's */
    if (g->input_guard == 0 && (g->phase == MAP_PHASE_LIST_STATUS_MONSTERS || g->phase == MAP_PHASE_CARD_TARGET)) {
        hud_draw_tile_cursor(1, g->stat_x + 0xD, g->stat_y + g->stat_prog - 0x76, 0xFE, 0x50, alpha);
    }
    if (g->input_guard == 0 && g->phase == MAP_PHASE_LIST_STATUS_MONSTERS) {
        f32 d;
        f32 x0;
        f32 x1;
        if (g->sel_side == MAP_SIDE_PLAYER) {
            g->stat_trail2.color.r = 0x10;
            g->stat_trail2.color.g = 0x80;
            g->stat_trail2.color.b = 0x10;
        } else if (g->sel_side == MAP_SIDE_ENEMY) {
            g->stat_trail2.color.r = 0x80;
            g->stat_trail2.color.g = 0x10;
            g->stat_trail2.color.b = 0x10;
        } else {
            g->stat_trail2.color.r = 0x80;
            g->stat_trail2.color.g = 0x60;
            g->stat_trail2.color.b = 0x10;
        }
        d = 87.0f * (f32) g->stat_mon;
        set_box(g->stat_trail2_pts, -289.0f + d, -213.0f + d, 108.0f, 184.0f);
        hud_draw_trail(&g->stat_trail2);
    }
    if (g->sel_side != MAP_SIDE_BASES) {
        i = 0;
        do {
            if (ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, hud_mon_order(i)).id != MONSTER_NONE) {
                MAP_NUM_A(0, (f32) (g->stat_x + 0x3F + i * MON_TILE_STEP), (f32) (g->stat_y + g->stat_prog - 0x3A), 16.0f, 16.0f, 6.0f, 0x80, "%2d", ARMY_MON(g_map_units[g->sel_side][g->sel_unit].data, hud_mon_order(i)).stats.level);
            }
            i++;
        } while (i < 3);
    }
}

/* The base status window (the base selected in the selection panel): its name, the empty garrison cells,
 * the garrisoned units, and the comment text, each part appearing as stat_prog grows. */
void map_draw_base_status(u8 alpha)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };
    Sprite2D spr;
    f32 ys[8];
    MapUnit* base;
    int j;
    int i;
    u8 n;
    u8 v;

    base = &g_map_units[MAP_SIDE_BASES][g->sel_unit];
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
    d.a = c.a = alpha;
    ys[0] = -240.0f + (f32) (g->stat_y + 0x2C);
    ys[1] = -240.0f + (f32) (g->stat_y + 0x52);
    ys[2] = -240.0f + (f32) (g->stat_y + 0x55);
    ys[3] = -240.0f + (f32) (g->stat_y + 0x58);
    ys[4] = -240.0f + (f32) (g->stat_y + 0xC6);
    ys[5] = -240.0f + (f32) (g->stat_y + 0xC9);
    ys[6] = -240.0f + (f32) (g->stat_y + 0xCC);
    for (i = 0; i < 7; i++) {
        g->stat_trail_pts[0].y = g->stat_trail_pts[1].y = ys[i];
        if (ys[i] < 100.0f) {
            hud_draw_trail(&g->stat_trail);
        }
    }
    if (MENU_NODE(base)->owner == MAP_OWNER_PLAYER) {
        d.r = 0x10;
        d.g = 0x80;
        d.b = 0x10;
    } else if (MENU_NODE(base)->owner == MAP_OWNER_ENEMY) {
        d.r = 0x80;
        d.g = 0x10;
        d.b = 0x10;
    } else {
        d.r = 0x80;
        d.g = 0x60;
        d.b = 0x10;
    }
    ui_draw_icon(0x1E, &d, (f32) (g->stat_x + 0x18), (f32) (g->stat_y + 0x18), 32.0f, 32.0f);
    d.r = d.g = d.b = 0x80;
    hud_draw_msg_fit(g->stat_x + 0x30, g->stat_y + 0xC, 9, 0x18, &c, g->stage * 8 + 0x856 + g->sel_unit);
    if (g->stat_prog >= 0xCE) {
        v = MENU_NODE(base)->type;
        n = 7 - v;
        if (v < 4) {
            n = 4 - v;
        }
        if (v < 7) {
            for (i = 0; i < n; i++) {
                ui_draw_icon_alpha(0x3B, (f32) (g->stat_x + 0x14 + i * 0x18), (f32) (g->stat_y + 0x40), 24.0f, 24.0f, alpha);
            }
        }
        j = MENU_NODE(base)->attitude;
        c.r = j * 0x10 + 0x30;
        c.g = 0x80 - j * 0x18;
        c.b = 0x80 - j * 0x10;
        hud_draw_msg_fit(g->stat_x + 0xC0, g->stat_y + 0x32, 3, 0x18, &c, MENU_NODE(base)->attitude + 0x5B4);
        i = 0;
        do {
            if (i < 5 - MENU_NODE(base)->attitude) {
                d.r = d.g = d.b = alpha;
            } else {
                d.r = d.g = d.b = alpha >> 1;
            }
            ui_draw_icon(0x20, &d, (f32) (g->stat_x + 0x94 + (i % 3 + i / 3) * 0x10), (f32) (g->stat_y + 0x36 + i / 3 * 0x10), 16.0f, 16.0f);
            i++;
        } while (i < 5);
        d.a = alpha;
    }
    if (g->stat_prog >= 0xD2) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x6E), (f32) (g->stat_y + 0x4D), 18.0f, 18.0f, 4.0f, alpha, "ＴＥＡＭ");
    }
    if (g->stat_prog >= i / 4 * 0x30 + 0xFE) {
        i = 0;
        while (i < MENU_NODE(base)->garrison_count) {
            if (node_of(base)->garrison[i] != 0xFF) {
                spr.image = asset_get_image(5, g_map_units[MENU_NODE(base)->owner][node_of(&g_map_units[MAP_SIDE_BASES][g->sel_unit])->garrison[i]].id, 0);
                spr.color[3] = alpha;
                spr.x = -320.0f + (f32) (g->stat_x + 0x11 + i % 4 * 0x40);
                spr.y = -240.0f + (f32) (g->stat_y + 0x64 + i / 4 * 0x30);
                hud_draw_sprite(&spr);
            }
            i++;
        }
        i = 0;
        do {
            ui_draw_frame_alpha(2, (f32) (g->stat_x + 0xD + i % 4 * 0x40), (f32) (g->stat_y + 0x60 + i / 4 * 0x30), 64.0f, 48.0f, alpha);
            i++;
        } while (i < 8);
    }
    if (g->stat_prog >= 0x14D) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x59), (f32) (g->stat_y + 0xC1), 18.0f, 18.0f, 4.0f, alpha, "ＣＯＭＭＥＮＴ");
    }
    c.b = c.r = c.g = 0x60;
    if (g->stat_prog >= 0x1B8) {
        hud_draw_msg_wrapped(g->stat_x + 9, g->stat_y + 0xD8, 4, 0xB, 0x18, &c, g->stage * 8 + 0x90E + g->sel_unit);
    }
}

/* The marshal status window: name, move kind, level and experience, the three point bars (battle, life, action,
 * ten pips each) and the affinity icon and ability, each row appearing as stat_prog grows. */
void map_draw_marshal_status(u8 alpha)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0 };
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    GXColor shadow = { 0, 0, 0x30, 0 };
    f32 ys[5];
    ArmySlot* a;
    int i;

    d.a = c.a = alpha;
    ys[0] = -240.0f + (f32) (g_map.stat_y + 0x2C);
    ys[1] = -240.0f + (f32) (g_map.stat_y + 0x50);
    ys[2] = -240.0f + (f32) (g_map.stat_y + 0xE2);
    ys[3] = -240.0f + (f32) (g_map.stat_y + 0xE5);
    ys[4] = -240.0f + (f32) (g_map.stat_y + 0xE8);
    for (i = 0; i < 5; i++) {
        g->stat_trail_pts[0].y = g->stat_trail_pts[1].y = ys[i];
        if (ys[i] < 100.0f) {
            hud_draw_trail(&g->stat_trail);
        }
    }
    hud_draw_msg_fit(g->stat_x + 0x30, g->stat_y + 0xC, 6, 0x18, &c, g_map_units[g->sel_side][g->sel_unit].id + 0x172);
    ui_draw_icon_alpha(g_map_units[g->sel_side][g->sel_unit].move_kind + 0x44, (f32) (g->stat_x + 0x18), (f32) (g->stat_y + 0x18), 32.0f, 32.0f,
                alpha);
    ui_draw_icon_alpha(0x3F, (f32) (g->stat_x + 0xDC), (f32) (g->stat_y + 0x18), 40.0f, 24.0f, alpha);
    MAP_NUM_A(0, (f32) (g->stat_x + 0xF0), (f32) (g->stat_y + 0x10), 20.0f, 20.0f, 6.0f, alpha, "%d", ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal.level);
    if (g->stat_prog >= 0xBA) {
        ui_draw_icon_alpha(0x40, (f32) (g->stat_x + 0x34), (f32) (g->stat_y + 0x3C), 48.0f, 24.0f, alpha);
        MAP_NUM_A(0, (f32) (g->stat_x + 0x50), (f32) (g->stat_y + 0x34), 20.0f, 20.0f, 6.0f, alpha, "%d", ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal.exp);
    }
    if (g->stat_prog >= 0x108) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x14), (f32) (g->stat_y + 0x58), 18.0f, 18.0f, 4.0f, alpha, "ＢＡＴＴＬＥ\x81\x7CＰ");
        for (i = 0; i < 10; i++) {
            if (i < ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal_rec->stat_a) {
                d.r = d.g = d.b = 0x80;
            } else {
                d.r = d.g = d.b = 0x40;
            }
            ui_draw_icon(0x39, &d, (f32) (g->stat_x + 0x20 + (i % 5 * 0x14 + i / 5 * 0xA)), (f32) (g->stat_y + 0x74 + i / 5 * 0x14), 20.0f,
                        20.0f);
        }
    }
    if (g->stat_prog >= 0x108) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x96), (f32) (g->stat_y + 0x58), 18.0f, 18.0f, 4.0f, alpha, "ＬＩＦＥ\x81\x7CＰ");
        for (i = 0; i < 10; i++) {
            if (i < ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal_rec->stat_b) {
                d.r = d.g = d.b = 0x80;
            } else {
                d.r = d.g = d.b = 0x40;
            }
            ui_draw_icon(0x34, &d, (f32) (g->stat_x + 0xA2 + (i % 5 * 0x14 + i / 5 * 0xA)), (f32) (g->stat_y + 0x74 + i / 5 * 0x14), 20.0f,
                        20.0f);
        }
    }
    if (g->stat_prog >= 0x14C) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x3C), (f32) (g->stat_y + 0x9C), 18.0f, 18.0f, 4.0f, alpha, "ＡＣＴＩＯＮ\x81\x7CＰ");
        for (i = 0; i < 10; i++) {
            if (i < ((ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data)->marshal_rec->stat_c) {
                d.r = d.g = d.b = 0x80;
            } else {
                d.r = d.g = d.b = 0x40;
            }
            ui_draw_icon(0x38, &d, (f32) (g->stat_x + 0x48 + (i % 5 * 0x14 + i / 5 * 0xA)), (f32) (g->stat_y + 0xB8 + i / 5 * 0x14), 20.0f,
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
        hud_draw_sprite(&g->stat_icon);
    }
    if (g->draw_count % 30 < 0xF) {
        step_down_u8(&g->stat_icon.color[3], 0x60, 2);
    } else {
        step_up_u8(&g->stat_icon.color[3], 0x80, 2);
    }
    if (g->stat_prog >= 0x165) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x59), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "ＡＢＩＬＩＴＹ");
    }
    /* The ability rows, written for a list (one entry for a marshal, as in hud.c's marshal panel): row i sits
       0x1C lower and appears 0x1C steps of stat_prog later. */
    for (i = 0; i < 1; i++) {
        if (g->stat_prog >= 0x182 + i * 0x1C) {
            a = (ArmySlot*) g_map_units[g->sel_side][g->sel_unit].data;
            if (a->marshal_def->ability_level != 0 && a->marshal.level >= a->marshal_def->ability_level) {
                hud_draw_msg_fit(g->stat_x + 8, g->stat_y + 0xF2 + i * 0x1C, 0xB, 0x18, &c, a->marshal_def->ability + 0x29);
            }
        }
    }
}

/* The monster status window: the move kind, name, the ability / battle arts / item page selected by stat_side,
 * and the numbers (level, experience, HP, attack, defence, energy, rating) with the affinity icon. */
void map_draw_monster_status(u8 alpha)
{
    MapScene* g = &g_map;
    ArmySlotMonster* m = &((ArmySlot*) g_map_units[g_map.sel_side][g_map.sel_unit].data)->monster[hud_mon_order(g_map.stat_mon)];
    GXColor d = { 0x80, 0x80, 0x80, 0 };
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    GXColor shadow = { 0, 0, 0x30, 0 };
    f32 ys[5];
    int i;
    u32 req;

    d.a = c.a = alpha;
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
            hud_draw_trail(&g->stat_trail);
        }
        g->stat_trail.blend = 1;
        g->stat_trail.color.r = 0x80;
        g->stat_trail.color.g = 0x80;
        g->stat_trail.color.b = 0x80;
    }
    if (m->id != MONSTER_NONE) {
        ui_draw_icon_alpha(m->stats.move_kind + 0x44, (f32) (g->stat_x + 0x18), (f32) (g->stat_y + 0x18), 32.0f, 32.0f, alpha);
        hud_draw_msg_fit(g->stat_x + 0x30, g->stat_y + 0xC, 9, 0x18, &c, MON_MSG(m->id, m->id + 0xB7));
    }
    if (g->stat_side == 0) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x59), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "ＡＢＩＬＩＴＹ");
        if (m->id != MONSTER_NONE) {
            i = 0;
            do {
                req = m->def->trait[i].req_level;
                if (req != 0 && m->stats.level >= req) {
                    hud_draw_msg_fit(g->stat_x + 8, g->stat_y + 0xF2 + i * 0x1C, 0xB, 0x18, &c, MON_MSG(m->id, m->id * 3 + 0x321 + i));
                }
                i++;
            } while (i < 3);
        }
    } else if (g->stat_side == 1) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x3E), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "ＢＡＴＴＬＥＡＲＴＳ");
        ui_draw_icon_alpha(0x36, (f32) (g->stat_x + 0x14), (f32) (g->stat_y + 0xFE), 24.0f, 24.0f, alpha);
        if (m->id != MONSTER_NONE) {
            req = ((u8*) m->def)[0x26];  /* x64-safe: pointer-free */
            if (req != 0 && m->stats.level >= req) {
                ui_draw_icon_alpha(0x35, (f32) (g->stat_x + 0x14), (f32) (g->stat_y + 0x11A), 24.0f, 24.0f, alpha);
            }
            i = 0;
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
                    hud_draw_msg_fit(g->stat_x + 0x20, g->stat_y + 0xF2 + i * 0x1C, 0xA, 0x18, &c, MON_MSG(m->id, m->id + 0x1AB));
                } else {
                    d.r = 0x80;
                    d.g = 0x80;
                    d.b = 0x80;
                    req = ((u8*) m->def)[0x26];  /* x64-safe: pointer-free */
                    if (req != 0 && m->stats.level >= req) {
                        hud_draw_msg_fit(g->stat_x + 0x20, g->stat_y + 0xF2 + i * 0x1C, 0xA, 0x18, &c, MON_MSG(m->id, m->id + 0x266));
                    }
                }
                i++;
            } while (i < 2);
        }
    } else {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x74), (f32) (g->stat_y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "ＩＴＥＭ");
        if (m->id != MONSTER_NONE) {
            i = 0;
            do {
                if (m->stats.skill[i].id != 0xFF) {
                    ui_draw_icon_alpha(skill_icon(m->stats.skill[i].id), (f32) (g->stat_x + 0x14), (f32) (g->stat_y + 0xFE + i * 0x1C), 24.0f, 24.0f, alpha);
                    if (skill_icon(m->stats.skill[i].id) == 0x41 || skill_icon(m->stats.skill[i].id) == 0x43) {
                        MAP_NUM_A(0, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0xF8 + i * 0x1C), 18.0f, 18.0f, 4.0f, alpha, "%d", m->stats.skill[i].uses);
                    } else {
                        MAP_NUM_A(0, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0xF8 + i * 0x1C), 18.0f, 18.0f, 4.0f, alpha, "\x81\x7C");
                    }
                    hud_draw_msg_fit(g->stat_x + 0x38, g->stat_y + 0xF2 + i * 0x1C, 9, 0x18, &d, m->stats.skill[i].id + 0x552);
                }
                i++;
            } while (i < 3);
        }
    }
    ui_draw_icon_alpha(0x40, (f32) (g->stat_x + 0x34), (f32) (g->stat_y + 0x3C), 48.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x50), (f32) (g->stat_y + 0x34), 20.0f, 20.0f, 6.0f, alpha, "%d", m->stats.exp);
    }
    ui_draw_icon_alpha(0x3F, (f32) (g->stat_x + 0xC8), (f32) (g->stat_y + 0x3C), 40.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0xDC), (f32) (g->stat_y + 0x34), 20.0f, 20.0f, 6.0f, alpha, "%d", m->stats.level);
    }
    ui_draw_icon_alpha(0x34, (f32) (g->stat_x + 0x34), (f32) (g->stat_y + 0x64), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x44), (f32) (g->stat_y + 0x58), 24.0f, 24.0f, 6.0f, alpha, "%4d／%4d", m->stats.hp, m->stats.hp_max);
    }
    ui_draw_icon_alpha(0x36, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0x88), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x30), (f32) (g->stat_y + 0x7C), 24.0f, 24.0f, 6.0f, alpha, "%4d", m->stats.atk);
    }
    ui_draw_icon_alpha(0x37, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0xA8), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x30), (f32) (g->stat_y + 0x9C), 24.0f, 24.0f, 6.0f, alpha, "%4d", m->stats.def);
    }
    ui_draw_icon_alpha(0x38, (f32) (g->stat_x + 0x20), (f32) (g->stat_y + 0xC8), 24.0f, 24.0f, alpha);
    if (m->id != MONSTER_NONE) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0x30), (f32) (g->stat_y + 0xBC), 24.0f, 24.0f, 6.0f, alpha, "%2d", m->stats.energy_max);
    }
    ui_draw_icon_alpha(0x49, (f32) (g->stat_x + 0xA4), (f32) (g->stat_y + 0x90), 32.0f, 32.0f, alpha);
    if (m->id != MONSTER_NONE) {
        MAP_NUM_A(0, (f32) (g->stat_x + 0xB8), (f32) (g->stat_y + 0x84), 24.0f, 24.0f, 6.0f, alpha, "%4d", m->stats.rating);
    }
    if (m->id != MONSTER_NONE) {
        ui_draw_icon_alpha(m->def->class_id + 0xB, (f32) (g->stat_x + 0xAC), (f32) (g->stat_y + 0xC0), 32.0f, 32.0f, alpha);
        g->stat_icon.color[0] = m->stats.aff[0];
        g->stat_icon.color[1] = m->stats.aff[1];
        g->stat_icon.color[2] = m->stats.aff[2];
        g->stat_icon.x = -320.0f + (f32) (g->stat_x + 0xCC);
        g->stat_icon.y = -240.0f + (f32) (g->stat_y + 0xA8);
        hud_draw_sprite(&g->stat_icon);
        if (g->draw_count % 30 < 0xF) {
            step_down_u8(&g->stat_icon.color[3], 0x60, 2);
            return;
        }
        step_up_u8(&g->stat_icon.color[3], 0x80, 2);
    }
}

/* Initialises the unit selection panel: the queue, the panel position and its icons, tag and outline. */
void map_sel_panel_init(void)
{
    MapScene* g = &g_map;
    int i;

    g->sel_state = 0;
    g->unkA5C = 0;
    g->sel_side = MAP_SIDE_PLAYER;
    g->sel_unit = 0;
    g->sel_alpha = 0;
    for (i = 0; i < 8; i++) {
        g->sel_queue[i] = 0;
    }
    g->sel_alpha_b = 0x80;
    g->sel_count = 0;
    g->sel_x = 0x12E;
    g->sel_y = 0x48;
    g->unkA78 = 0;
    g->sel_step = 0;

    g->sel_side_icon.flags = 0x80000;
    g->sel_side_icon.draw_count = 0;
    g->sel_side_icon.blend = 0;
    g->sel_side_icon.group = 5;
    g->sel_side_icon.index = 0;
    g->sel_side_icon.sub = 0;
    g->sel_side_icon.image = asset_get_image(5, 0, 0);
    g->sel_side_icon.u0 = 0.0f;
    g->sel_side_icon.v0 = 0.0f;
    g->sel_side_icon.u1 = 1.0f;
    g->sel_side_icon.v1 = 1.0f;
    g->sel_side_icon.color[0] = 0x80;
    g->sel_side_icon.color[1] = 0x80;
    g->sel_side_icon.color[2] = 0x80;
    g->sel_side_icon.color[3] = 0;
    g->sel_side_icon.x = -320.0f + (f32) (g->sel_x + 0x50);
    g->sel_side_icon.y = -240.0f + (f32) (g->sel_y + 0x40);
    g->sel_side_icon.w = 128.0f;
    g->sel_side_icon.h = 96.0f;

    g->sel_unit_icon.flags = 0x80000;
    g->sel_unit_icon.draw_count = 0;
    g->sel_unit_icon.blend = 0;
    g->sel_unit_icon.group = 5;
    g->sel_unit_icon.index = 0;
    g->sel_unit_icon.sub = 0;
    g->sel_unit_icon.image = asset_get_image(5, 0, 0);
    g->sel_unit_icon.u0 = 0.0f;
    g->sel_unit_icon.v0 = 0.0f;
    g->sel_unit_icon.u1 = 1.0f;
    g->sel_unit_icon.v1 = 1.0f;
    g->sel_unit_icon.color[0] = 0x80;
    g->sel_unit_icon.color[1] = 0x80;
    g->sel_unit_icon.color[2] = 0x80;
    g->sel_unit_icon.color[3] = 0;
    g->sel_unit_icon.x = 207.0f;
    g->sel_unit_icon.y = -104.0f;
    g->sel_unit_icon.w = 80.0f;
    g->sel_unit_icon.h = 60.0f;

    g->sel_drag.flags = 0x80000;
    g->sel_drag.draw_count = 0;
    g->sel_drag.blend = 0;
    g->sel_drag.group = 5;
    g->sel_drag.index = 0;
    g->sel_drag.sub = 0;
    g->sel_drag.image = asset_get_image(5, 0, 0);
    g->sel_drag.u0 = 0.0f;
    g->sel_drag.v0 = 0.0f;
    g->sel_drag.u1 = 1.0f;
    g->sel_drag.v1 = 1.0f;
    g->sel_drag.color[0] = 0x80;
    g->sel_drag.color[1] = 0x80;
    g->sel_drag.color[2] = 0x80;
    g->sel_drag.color[3] = 0;
    g->sel_drag.x = -320.0f + (f32) (g->sel_x + 0x50);
    g->sel_drag.y = -240.0f + (f32) (g->sel_y + 0x40);
    g->sel_drag.w = 128.0f;
    g->sel_drag.h = 96.0f;

    g->sel_row.flags = 0x80000;
    g->sel_row.draw_count = 0;
    g->sel_row.blend = 0;
    g->sel_row.group = 5;
    g->sel_row.index = 0;
    g->sel_row.sub = 0;
    g->sel_row.image = asset_get_image(5, 0, 0);
    g->sel_row.u0 = 0.0f;
    g->sel_row.v0 = 0.0f;
    g->sel_row.u1 = 1.0f;
    g->sel_row.v1 = 1.0f;
    g->sel_row.color[0] = 0x80;
    g->sel_row.color[1] = 0x80;
    g->sel_row.color[2] = 0x80;
    g->sel_row.color[3] = 0;
    g->sel_row.x = -14.0f;
    g->sel_row.y = -156.0f;
    g->sel_row.w = 56.0f;
    g->sel_row.h = 40.0f;

    g->sel_tag.flags = 0x80000;
    g->sel_tag.draw_count = 0;
    g->sel_tag.blend = 0;
    g->sel_tag.group = 0;
    g->sel_tag.index = 1;
    g->sel_tag.sub = 6;
    g->sel_tag.image = asset_get_image(0, 1, 6);
    g->sel_tag.u0 = 0.0f;
    g->sel_tag.v0 = 0.0f;
    g->sel_tag.u1 = 1.0f;
    g->sel_tag.v1 = 1.0f;
    g->sel_tag.color[0] = 0x80;
    g->sel_tag.color[1] = 0x80;
    g->sel_tag.color[2] = 0x80;
    g->sel_tag.color[3] = 0;
    g->sel_tag.x = 208.0f;
    g->sel_tag.y = -34.0f;
    g->sel_tag.w = 64.0f;
    g->sel_tag.h = 24.0f;

    g->sel_trail.flags = 0x10000000;
    g->sel_trail.draw_count = 0;
    g->sel_trail.blend = 1;
    g->sel_trail.width = 0x30;
    g->sel_trail.count = 5;
    g->sel_trail.group = 0;
    g->sel_trail.index = 1;
    g->sel_trail.sub = 4;
    g->sel_trail.tex = (GameTexBuf*) asset_get_image(0, 1, 4);
    g->sel_trail.length = 8.0f;
    g->sel_trail.phase = 0.1f;
    g->sel_trail.u0 = 0.0f;
    g->sel_trail.v0 = 0.0f;
    g->sel_trail.u1 = 0.0f;
    g->sel_trail.v1 = 1.0f;
    g->sel_trail.color.r = 0x10;
    g->sel_trail.color.g = 0x80;
    g->sel_trail.color.b = 0x10;
    g->sel_trail.color.a = 0x80;
    g->sel_trail.pts = g->sel_trail_pts;
    g->sel_trail_pts[0].x = -16.0f;
    g->sel_trail_pts[0].y = -158.0f;
    g->sel_trail_pts[0].z = 0.0f;
    g->sel_trail_pts[1].x = 44.0f;
    g->sel_trail_pts[1].y = -158.0f;
    g->sel_trail_pts[1].z = 0.0f;
    g->sel_trail_pts[2].x = 44.0f;
    g->sel_trail_pts[2].y = -114.0f;
    g->sel_trail_pts[2].z = 0.0f;
    g->sel_trail_pts[3].x = -16.0f;
    g->sel_trail_pts[3].y = -114.0f;
    g->sel_trail_pts[3].z = 0.0f;
    g->sel_trail_pts[4].x = -16.0f;
    g->sel_trail_pts[4].y = -158.0f;
    g->sel_trail_pts[4].z = 0.0f;
}

/* The unit selection panel on the right of the map: the side icon, the rows of the units of one group (with the
 * defeated / selected / headquarters marks), the queue of dragged units, and the two rectangles that mark the
 * selected group and unit. */
void map_draw_sel_panel(void)
{
    MapScene* g = &g_map;
    GXColor col;
    u32 frame;
    f32 d;
    f32 d2;
    int i;
    int j;

    /* The open and close animations (rows sliding, panel fading); each finished one releases input_guard. */
    frame = sys_frame_count_get();
    if (TestBit(g->sel_state, 12) && step_up_s32(&g->sel_step, 0x30, 5) == 0) {
        g->sel_state &= ~0x1000;
        g->input_guard--;
    }
    if (TestBit(g->sel_state, 13) && step_down_s32(&g->sel_step, 0, 5) == 0) {
        g->sel_state &= ~0x2000;
        g->input_guard--;
    }
    if (TestBit(g->sel_state, 14) && step_up_u8(&g->sel_alpha, 0x80, 0xD) == 0) {
        g->sel_state &= ~0x4000;
        g->input_guard--;
    }
    if (TestBit(g->sel_state, 15) && step_down_u8(&g->sel_alpha, 0, 0xD) == 0) {
        g->sel_state &= ~0x8000;
        g->input_guard--;
        g->sel_state &= ~1;
        g->phase = MAP_PHASE_TOP;
        g->sel_side = MAP_SIDE_PLAYER;
        g->sel_unit = 0;
        for (i = 0; i < 8; i++) {
            g->sel_queue[i] = 0;
            g_map_units[MAP_SIDE_PLAYER][i].flags &= ~(1 << MAPUNIT_IN_QUEUE);
        }
        g->sel_count = 0;
    }
    /* The send queue: a unit's picture flies into the queue (bit 20) or out of it (bit 21). */
    if (TestBit(g->sel_state, 20)) {
        step_down_f32(&g->sel_drag.w, 80.0f, 9.6f);
        step_down_f32(&g->sel_drag.h, 60.0f, 7.2f);
        if (step_up_f32(&g->sel_drag.x, 205.0f, 28.6f) == 0) {
            g->sel_state &= ~0x100000;
            g->input_guard--;
            g->sel_count++;
        }
    }
    if (frame % 30 > 0xF) {
        step_down_u8(&g->sel_alpha_b, 0x40, 5);
    } else {
        step_up_u8(&g->sel_alpha_b, 0x80, 5);
    }
    if (g->sel_side == MAP_SIDE_PLAYER) {
        g->sel_last = g->player_units - 1;
    } else if (g->sel_side == MAP_SIDE_ENEMY) {
        g->sel_last = g->enemy_units - 1;
    } else {
        g->sel_last = g->node_count - 1;
    }
    if (TestBit(g->sel_state, 21)) {
        step_up_f32(&g->sel_drag.w, 128.0f, 9.6f);
        step_up_f32(&g->sel_drag.h, 96.0f, 7.2f);
        if (step_down_f32(&g->sel_drag.x, 62.0f, 28.6f) == 0) {
            g_map_units[MAP_SIDE_PLAYER][g->sel_queue[0]].flags &= ~(1 << MAPUNIT_IN_QUEUE);
            for (i = 0; i < 7; i++) {
                g->sel_queue[i] = g->sel_queue[i + 1];
            }
            g->sel_count--;
            g->sel_state &= ~0x200000;
            g->input_guard--;
        }
    }
    if (g->sel_count != 0 && (g->sel_count != 1 || TestBit(g->sel_state, 21) == 0)) {
        for (j = g->sel_count - 1; j > -1; j--) {
            ui_draw_frame_alpha(1, (f32) (j * 2 + 0x208), (f32) (0x83 - j * 3), 90.0f, 70.0f, g->sel_alpha);
        }
        if (TestBit(g->sel_state, 20) || TestBit(g->sel_state, 21)) {
            g->sel_unit_icon.image = asset_get_image(5, g_map_units[MAP_SIDE_PLAYER][g->sel_queue[1]].id, 0);
        } else {
            g->sel_unit_icon.image = asset_get_image(5, g_map_units[MAP_SIDE_PLAYER][g->sel_queue[0]].id, 0);
        }
        g->sel_unit_icon.color[3] = g->sel_alpha;
        hud_draw_sprite(&g->sel_unit_icon);
    }
    if (g->phase == MAP_PHASE_LIST_SEND) {
        ui_draw_icon_alpha(0x1F, 560.0f, 218.0f, 48.0f, 32.0f, g->sel_alpha);
    }
    if (TestBit(g->sel_state, 20) || TestBit(g->sel_state, 21)) {
        ui_draw_frame_alpha(1, (f32) (s32) (315.0f + g->sel_drag.x), (f32) (s32) (235.0f + g->sel_drag.y), (f32) (s32) (10.0f + g->sel_drag.w),
                    (f32) (s32) (10.0f + g->sel_drag.h), g->sel_alpha);
        g->sel_drag.color[3] = g->sel_alpha;
        g->sel_drag.image = asset_get_image(5, g_map_units[MAP_SIDE_PLAYER][g->sel_queue[0]].id, 0);
        hud_draw_sprite(&g->sel_drag);
    }
    /* The picture of the selected unit or base, and its line to the radar. */
    ui_draw_frame_alpha(1, (f32) (g->sel_x + 0x4B), (f32) (g->sel_y + 0x3B), 138.0f, 106.0f, g->sel_alpha);
    g->sel_side_icon.color[0] = g->sel_side_icon.color[1] = g->sel_side_icon.color[2] = 0x80;
    g->sel_side_icon.color[3] = g->sel_alpha;
    if (g->sel_side == MAP_SIDE_BASES) {
        g->sel_side_icon.image = asset_get_image(6, ((MapNode*) g_map_units[MAP_SIDE_BASES][g->sel_unit].data)->type, 0);
    } else {
        g->sel_side_icon.image = asset_get_image(5, g_map_units[g->sel_side][g->sel_unit].id, 0);
    }
    hud_draw_sprite(&g->sel_side_icon);
    if (TestBit(g->radar_flags, 0)) {
        g->outline.color.a = g->sel_alpha;
        if (g->phase != MAP_PHASE_LIST_STATUS) {
            sel_outline_update();
        }
    }
    /* The three tabs (P, E, C) and one row per unit of the chosen tab. */
    for (i = 0; i < 3; i++) {
        ui_draw_frame_alpha(1, (f32) (i * g->sel_step + 0x17A), 72.0f, 48.0f, 48.0f, g->sel_alpha);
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
        ui_draw_icon(i + 0x1C, &col, (f32) (i * g->sel_step + 0x192), 96.0f, 32.0f, 32.0f);
    }
    g->sel_row.color[3] = g->sel_alpha;
    for (i = 0; i < g->sel_last + 1; i++) {
        ui_draw_frame_alpha(1, 302.0f, (f32) (i * g->sel_step + 0x50), 64.0f, 48.0f, g->sel_alpha);
        g->sel_row.y = -156.0f + (f32) (i * g->sel_step);
        if (g->sel_side == MAP_SIDE_BASES) {
            g->sel_row.image = asset_get_image(6, ((MapNode*) g_map_units[MAP_SIDE_BASES][i].data)->type, 0);
        } else {
            g->sel_row.image = asset_get_image(5, g_map_units[g->sel_side][i].id, 0);
        }
        if (TestBit(g_map_units[g->sel_side][i].flags, MAPUNIT_IN_QUEUE)) {
            g->sel_row.color[0] = g->sel_alpha_b;
            g->sel_row.color[1] = 0x80;
            g->sel_row.color[2] = g->sel_alpha_b;
            hud_draw_sprite(&g->sel_row);
            col.r = 0x10;
            col.g = 0x80;
            col.b = 0x10;
            col.a = g->sel_alpha;
            MAP_NUM_C(0, 306.0f, (f32) (i * g->sel_step + 0x54), 18.0f, 18.0f, 4.0f, &col, "\x82r");
        } else if (TestBit(g_map_units[g->sel_side][i].flags, MAPUNIT_DEFEATED)) {
            g->sel_row.color[0] = 0x80;
            g->sel_row.color[1] = g->sel_alpha_b;
            g->sel_row.color[2] = g->sel_alpha_b;
            hud_draw_sprite(&g->sel_row);
            col.r = 0x80;
            col.g = 0x10;
            col.b = 0x10;
            col.a = g->sel_alpha;
            MAP_NUM_C(0, 306.0f, (f32) (i * g->sel_step + 0x54), 56.0f, 40.0f, 4.0f, &col, "\x82w");
        } else if (TestBit(g_map_units[g->sel_side][i].flags, MAPUNIT_ACTIVE) == 0) {
            g->sel_row.color[0] = 0x40;
            g->sel_row.color[1] = 0x40;
            g->sel_row.color[2] = 0x40;
            hud_draw_sprite(&g->sel_row);
        } else {
            g->sel_row.color[0] = g->sel_row.color[1] = g->sel_row.color[2] = 0x80;
            hud_draw_sprite(&g->sel_row);
        }
        if (g->sel_side == MAP_SIDE_BASES) {
            if (i == g->hq_player) {
                col.r = 0x10;
                col.g = 0x80;
                col.b = 0x10;
                col.a = g->sel_alpha;
                MAP_NUM_C(0, 306.0f, (f32) (i * g->sel_step + 0x54), 18.0f, 18.0f, 4.0f, &col, "\x82q");
            } else if (i == g->hq_enemy) {
                col.r = 0x80;
                col.g = 0x10;
                col.b = 0x10;
                col.a = g->sel_alpha;
                MAP_NUM_C(0, 306.0f, (f32) (i * g->sel_step + 0x54), 18.0f, 18.0f, 4.0f, &col, "\x82q");
            }
        }
    }
    /* The cursors on the tab and on the unit. */
    if (g->input_guard == 0 && (g->phase == MAP_PHASE_TOP || (u32) (g->phase - MAP_PHASE_LIST_QUEUE) <= 1U || g->phase == MAP_PHASE_LIST_STATUS)) {
        hud_draw_tile_cursor(1, 0x17A, 0x48, 0x90, 0x30, g->sel_alpha);
        hud_draw_tile_cursor(0, 0x12E, 0x50, 0x40, (g->sel_last + 1) * 0x30, g->sel_alpha);
    }
    if (g->input_guard == 0 && g->phase != MAP_PHASE_LIST_STATUS_MONSTERS) {
        g->sel_trail.color.a = g->sel_alpha;
        if (g->sel_side == MAP_SIDE_PLAYER) {
            g->sel_trail.color.r = 0x10;
            g->sel_trail.color.g = 0x80;
            g->sel_trail.color.b = 0x10;
        } else if (g->sel_side == MAP_SIDE_ENEMY) {
            g->sel_trail.color.r = 0x80;
            g->sel_trail.color.g = 0x10;
            g->sel_trail.color.b = 0x10;
        } else {
            g->sel_trail.color.r = 0x80;
            g->sel_trail.color.g = 0x60;
            g->sel_trail.color.b = 0x10;
        }
        d = 48.0f * (f32) g->sel_side;
        set_box(g->sel_trail_pts, 60.0f + d, 104.0f + d, -166.0f, -122.0f);
        hud_draw_trail(&g->sel_trail);
        d2 = 48.0f * (f32) g->sel_unit;
        set_box(g->sel_trail_pts, -16.0f, 44.0f, -158.0f + d2, -114.0f + d2);
        hud_draw_trail(&g->sel_trail);
    }
    for (i = 0; i < g->sel_count; i++) {
    }
}

/* Initialises the unit info window and its info box rectangle. */
void map_unit_info_init(void)
{
    g_map.info_state = 0;
    g_map.info_timer = 0;
    g_map.info_flags = 0;
    g_map.info_kind = 2;
    g_map.tip_mon = 1;
    g_map.tip_skill = 0;
    g_map.info_mon = 1;
    g_map.info_alpha = 0;
    g_map.info_x = INFO_X;
    g_map.info_y = INFO_Y;
    g_map.info_w = INFO_W;
    g_map.info_h = INFO_H;
    g_map.tip_x = TIP_X;
    g_map.tip_y = TIP_Y;
    g_map.tip_w = TIP_W;
    g_map.tip_h = TIP_H;
    g_map.tip_alpha = 0;
    hud_frame_init(&g_map.info_cursor, INFO_X + INFO_TILE_X + MON_TILE_STEP, INFO_Y + INFO_TILE_Y, INFO_TILE_SIZE, INFO_TILE_SIZE);
    g_map.info_cursor.trail.blend = 1;
}

/* The unit info window of the map (opened on a unit): the unit page with its monsters, the skill rows
 * with their uses, the frame and the info box (map_draw_info_box). Phases 0xB..0x16 select what is shown. */
void map_draw_unit_info(void)
{
    MapScene* g = &g_map;
    GXColor icon_col = { 0x80, 0x80, 0x80, 0 };
    GXColor col = { 0x80, 0x80, 0x80, 0 };
    u32 frame;
    ArmySlot* a;
    int mon;
    int page;
    int i;

    frame = sys_frame_count_get();
    if (TestBit(g->info_state, 14) && step_up_u8(&g->info_alpha, 0x80, 0x20) == 0) {
        g->info_state &= ~0x4000;
        g->input_guard--;
        g->info_state |= 0x80000;
    }
    if (TestBit(g->info_state, 15) && step_down_u8(&g->info_alpha, 0, 0x20) == 0) {
        g->info_state &= ~0x8000;
        g->info_state &= ~1;
        g->input_guard--;
    }
    if (TestBit(g->info_state, 19)) {
        hud_frame_init(&g->info_cursor, g->info_x + INFO_TILE_X + MON_TILE_STEP, g->info_y + INFO_TILE_Y, INFO_TILE_SIZE, INFO_TILE_SIZE);
        g->info_cursor.trail.blend = 1;
        g->info_cursor.trail.color.a = 0;
        g->info_state &= ~0x80000;
    }
    game_set_terrain(g_map_units[g->pick_side][g->pick_unit].terrain);
    a = army_slot_refresh(g->pick_side, g->pick_unit, -1, 0);
    if (g->phase == MAP_PHASE_CARD_USED) {
        if (g->info_timer != 0) {
            g->info_timer--;
        }
        if (g->info_timer == 0) {
            snd_play(SE_CANCEL);
            g->info_cursor.flags |= 2;
            g->info_cursor.ix = g->info_cursor.jx;
            g->info_cursor.iy = g->info_cursor.jy;
            g->info_cursor.iw = g->info_cursor.jw;
            g->info_cursor.ih = g->info_cursor.jh;
            g->input_guard++;
            g->info_flags = 0;
            map_menu_panels[1 - map_menu_panel_cur].flags |= 0x80000000;
            g->phase = MAP_PHASE_CARD_ROWS;
        }
    }
    if (g->phase >= MAP_PHASE_INFO_MONSTERS) {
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
    if (g->phase == MAP_PHASE_CARD_ROWS || g->phase == MAP_PHASE_CARD_TARGET || g->phase == MAP_PHASE_CARD_USED) {
        if (g->info_kind == 2) {
            page = 3;
        }
    } else {
        page = g->info_kind;
    }
    if (g->phase == MAP_PHASE_CARD_TARGET || g->phase == MAP_PHASE_CARD_USED) {
        hud_draw_unit_panel(a, g->info_x, g->info_y, hud_mon_order(g->info_mon), page, g->info_alpha);
    } else {
        hud_draw_unit_panel(a, g->info_x, g->info_y, mon, page, g->info_alpha);
    }
    if (page == 3) {
        col.a = g->info_alpha;
        icon_col.a = g->info_alpha;
        i = 0;
        do {
            if (((HudMonView*) ((u8*) a + mon * sizeof(ArmySlotMonster)))->m.stats.skill[i].id != 0xFF) {
                if (TestBit(g->info_flags, i)) {
                    col.r = 0x40;
                    col.g = 0x80;
                    col.b = 0x40;
                } else {
                    int ok = map_item_usable(g->pick_unit, g->tip_mon, i);
                    if (ok == 0) {
                        col.r = col.g = col.b = 0x40;
                    } else {
                        col.r = col.g = col.b = 0x80;
                    }
                }
                ui_draw_icon(skill_icon(((HudMonView*) ((u8*) a + mon * sizeof(ArmySlotMonster)))->m.stats.skill[i].id), &col, (f32) (g->info_x + 0x14), (f32) (g->info_y + 0xFE + i * 0x1C), 24.0f, 24.0f);
                if (skill_icon(((HudMonView*) ((u8*) a + mon * sizeof(ArmySlotMonster)))->m.stats.skill[i].id) == 0x41 || skill_icon(((HudMonView*) ((u8*) a + mon * sizeof(ArmySlotMonster)))->m.stats.skill[i].id) == 0x43) {
                    MAP_NUM_C(0, (f32) (g->info_x + 0x20), (f32) (g->info_y + 0xF8 + i * 0x1C), 18.0f, 18.0f, 4.0f, &col, "%d", ((HudMonView*) ((u8*) a + mon * sizeof(ArmySlotMonster)))->m.stats.skill[i].uses);
                } else {
                    MAP_NUM_C(0, (f32) (g->info_x + 0x20), (f32) (g->info_y + 0xF8 + i * 0x1C), 18.0f, 18.0f, 4.0f, &col, "\x81\x7C");
                }
                hud_draw_msg_fit(g->info_x + 0x38, g->info_y + 0xF2 + i * 0x1C, 9, 0x18, &col, ((HudMonView*) ((u8*) a + mon * sizeof(ArmySlotMonster)))->m.stats.skill[i].id + 0x552);
            }
            i++;
        } while (i < 3);
        if (frame % 30 > 0xF) {
            step_down_u8(&g->info_alpha_b, 0x40, 5);
        } else {
            step_up_u8(&g->info_alpha_b, 0x80, 5);
        }
        i = 0;
        do {
            hud_draw_picture_framed(2, 1, ARMY_MON(a, hud_mon_order(i)).id, g->info_x + 0xD + i * MON_TILE_STEP, g->info_y + g->info_h - 0x76, 0x50, 0x50,
                        &icon_col);
            i++;
        } while (i < 3);
    }
    map_draw_info_box();
    if (g->phase == MAP_PHASE_INFO_MONSTERS || g->phase == MAP_PHASE_CARD_TARGET) {
        hud_draw_tile_cursor(1, g->info_x + 0xD, g->info_y + g->info_h - 0x76, 0xFE, 0x50, g->info_alpha);
    }
    if (g->phase == MAP_PHASE_CARD_ROWS || g->phase == MAP_PHASE_TRAIT_ROWS || g->phase == MAP_PHASE_SPECIAL_ROWS) {
        hud_draw_tile_cursor(0, g->info_x + 8, g->info_y + 0xF2, 0x18, 0x50, g->info_alpha);
    }
    if (TestBit(g->info_cursor.flags, 1)) {
        if (g->phase == MAP_PHASE_INFO_MONSTERS) {
            g->info_cursor.jx = g->info_x + INFO_TILE_X + g->tip_mon * MON_TILE_STEP;
            g->info_cursor.jy = g->info_y + INFO_TILE_Y;
            g->info_cursor.jw = INFO_TILE_SIZE;
            g->info_cursor.jh = INFO_TILE_SIZE;
        }
        if (g->phase == MAP_PHASE_CARD_ROWS) {
            g->info_cursor.jx = g->info_x + 8;
            g->info_cursor.jy = g->info_y + 0xF2 + g->tip_skill * 0x1C;
            g->info_cursor.jw = 0x108;
            g->info_cursor.jh = 0x18;
        }
        if (g->phase == MAP_PHASE_CARD_TARGET) {
            g->info_cursor.jx = g->info_x + INFO_TILE_X + g->info_mon * MON_TILE_STEP;
            g->info_cursor.jy = g->info_y + INFO_TILE_Y;
            g->info_cursor.jw = INFO_TILE_SIZE;
            g->info_cursor.jh = INFO_TILE_SIZE;
        }
        if (g->phase == MAP_PHASE_TRAIT_ROWS) {
            g->info_cursor.jx = g->info_x + 8;
            g->info_cursor.jy = g->info_y + 0xF2 + g->tip_skill * 0x1C;
            g->info_cursor.jw = 0x108;
            g->info_cursor.jh = 0x18;
        }
        if (g->phase == MAP_PHASE_SPECIAL_ROWS) {
            g->info_cursor.jx = g->info_x + 8;
            g->info_cursor.jy = g->info_y + 0xF2 + g->tip_skill * 0x1C;
            g->info_cursor.jw = 0x108;
            g->info_cursor.jh = 0x18;
        }
        if (map_frame_step(&g->info_cursor) == 0) {
            g->info_cursor.flags &= ~2;
            g->input_guard--;
        }
    } else if (g->phase == MAP_PHASE_INFO_MONSTERS || (u32) (g->phase - MAP_PHASE_CARD_ROWS) <= 1U || (u32) (g->phase - 0x14) <= 1U || g->phase == MAP_PHASE_SPECIAL_ROWS) {
        /* 0x14 is no mode 0 phase; the range takes it with MAP_PHASE_TRAIT_ROWS */
        step_up_u8(&g->info_cursor.trail.color.a, 0x80, 0x10);
    } else {
        step_down_u8(&g->info_cursor.trail.color.a, 0, 0x10);
    }
    if (g->pick_side == MAP_SIDE_PLAYER) {
        g->info_cursor.trail.color.r = 0x10;
        g->info_cursor.trail.color.g = 0x80;
        g->info_cursor.trail.color.b = 0x10;
    } else if (g->pick_side == MAP_SIDE_ENEMY) {
        g->info_cursor.trail.color.r = 0x80;
        g->info_cursor.trail.color.g = 0x10;
        g->info_cursor.trail.color.b = 0x10;
    }
    if (g->info_cursor.trail.color.a > g->info_alpha) {
        g->info_cursor.trail.color.a = g->info_alpha;
    }
    hud_frame_draw(&g->info_cursor);
}

/* The info box of the hovered unit: the marshal ability (MAP_PHASE_INFO), a card (MAP_PHASE_CARD_ROWS), a monster trait
 * (MAP_PHASE_TRAIT_ROWS) and the two special rows of a monster (MAP_PHASE_SPECIAL_ROWS). The box fades out when the row has
 * nothing to show. */
void map_draw_info_box(void)
{
    MapScene* g = &g_map;
    GXColor name_col = { 0x80, 0x80, 0x80, 0 };
    GXColor desc_col = { 0x60, 0x60, 0x60, 0 };
    ArmySlot* a;
    u32 req;

    ui_draw_frame_alpha(1, 304.0f, 88.0f, 320.0f, 156.0f, g_map.tip_alpha);
    if (g->phase == MAP_PHASE_INFO) {
        a = (ArmySlot*) g_map_units[g->pick_side][g->pick_unit].data;
        if (a->marshal_def->ability_level != 0 && a->marshal.level >= a->marshal_def->ability_level) {
            step_up_u8(&g->tip_alpha, 0x80, 0x10);
            name_col.a = desc_col.a = g->tip_alpha;
            hud_draw_msg_fit(g->tip_x + 0x18, g->tip_y + 0xC, 0xB, 0x18, &name_col, a->marshal_def->ability + 0x29);
            hud_draw_msg_wrapped(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col, a->marshal_def->ability + 0x814);
            return;
        }
        step_down_u8(&g->tip_alpha, 0, 0x10);
        return;
    }
    if (g->phase == MAP_PHASE_CARD_ROWS) {
        a = (ArmySlot*) g_map_units[g->pick_side][g->pick_unit].data;
        if (a->monster[hud_mon_order(g->tip_mon)].stats.skill[g->tip_skill].id < 0x3D) {
            step_up_u8(&g->tip_alpha, 0x80, 0x10);
            name_col.a = desc_col.a = g->tip_alpha;
            ui_draw_icon(skill_icon(a->monster[hud_mon_order(g->tip_mon)].stats.skill[g->tip_skill].id), &name_col,
                        (f32) (g->tip_x + 0x19), (f32) (g->tip_y + 0x19), 26.0f, 26.0f);
            hud_draw_msg_fit(g->tip_x + 0x26, g->tip_y + 0xC, 9, 0x1A, &name_col,
                        a->monster[hud_mon_order(g->tip_mon)].stats.skill[g->tip_skill].id + 0x552);
            hud_draw_msg_wrapped(g->tip_x + 0xC, g->tip_y + 0x2C, 5, 0xF, 0x14, &desc_col,
                        a->monster[hud_mon_order(g->tip_mon)].stats.skill[g->tip_skill].id + 0x819);
            return;
        }
        step_down_u8(&g->tip_alpha, 0, 0x10);
        return;
    }
    if (g->phase == MAP_PHASE_TRAIT_ROWS) {
        a = (ArmySlot*) g_map_units[g->pick_side][g->pick_unit].data;
        if (a->monster[hud_mon_order(g->tip_mon)].id < MONSTER_NONE) {
            if (a->monster[hud_mon_order(g->tip_mon)].def->trait[g->tip_skill].req_level != 0) {
                req = a->monster[hud_mon_order(g->tip_mon)].def->trait[g->tip_skill].req_level;
                if (a->monster[hud_mon_order(g->tip_mon)].stats.level >= req) {
                    step_up_u8(&g->tip_alpha, 0x80, 0x10);
                    name_col.a = desc_col.a = g->tip_alpha;
                    hud_draw_msg_fit(g->tip_x + 0x18, g->tip_y + 0xC, 0xB, 0x18, &name_col,
                                MON_MSG(a->monster[hud_mon_order(g->tip_mon)].id, 0x321 + a->monster[hud_mon_order(g->tip_mon)].id * 3 + g->tip_skill));
                    hud_draw_msg_wrapped(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col,
                                a->monster[hud_mon_order(g->tip_mon)].def->trait[g->tip_skill].kind + 0x7FE);
                    return;
                }
            }
            step_down_u8(&g->tip_alpha, 0, 0x10);
            return;
        }
        step_down_u8(&g->tip_alpha, 0, 0x10);
        return;
    }
    if (g->phase == MAP_PHASE_SPECIAL_ROWS) {
        a = (ArmySlot*) g_map_units[g->pick_side][g->pick_unit].data;
        if (a->monster[hud_mon_order(g->tip_mon)].id < MONSTER_NONE) {
            if (g->tip_skill == 0) {
                if (((u8*) a->monster[hud_mon_order(g->tip_mon)].def)[0x22] != 0) {  /* x64-safe: pointer-free */
                    req = ((u8*) a->monster[hud_mon_order(g->tip_mon)].def)[0x22];  /* x64-safe: pointer-free */
                    if (a->monster[hud_mon_order(g->tip_mon)].stats.level >= req) {
                        step_up_u8(&g->tip_alpha, 0x80, 0x10);
                        name_col.a = desc_col.a = g->tip_alpha;
                        ui_draw_icon_alpha(0x36, (f32) (g->tip_x + 0x18), (f32) (g->tip_y + 0x18), 24.0f, 24.0f, g->tip_alpha);
                        hud_draw_msg_fit(g->tip_x + 0x24, g->tip_y + 0xC, 0xA, 0x18, &name_col,
                                    MON_MSG(a->monster[hud_mon_order(g->tip_mon)].id, a->monster[hud_mon_order(g->tip_mon)].id + 0x1AB));
                        hud_draw_msg_wrapped(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col,
                                    MON_MSG(a->monster[hud_mon_order(g->tip_mon)].id, a->monster[hud_mon_order(g->tip_mon)].id + 0x690));
                        return;
                    }
                }
                step_down_u8(&g->tip_alpha, 0, 0x10);
                return;
            }
            if (g->tip_skill == 1) {
                if (((u8*) a->monster[hud_mon_order(g->tip_mon)].def)[0x26] != 0) {  /* x64-safe: pointer-free */
                    req = ((u8*) a->monster[hud_mon_order(g->tip_mon)].def)[0x26];  /* x64-safe: pointer-free */
                    if (a->monster[hud_mon_order(g->tip_mon)].stats.level >= req) {
                        step_up_u8(&g->tip_alpha, 0x80, 0x10);
                        name_col.a = desc_col.a = g->tip_alpha;
                        ui_draw_icon_alpha(0x35, (f32) (g->tip_x + 0x18), (f32) (g->tip_y + 0x18), 24.0f, 24.0f, g->tip_alpha);
                        hud_draw_msg_fit(g->tip_x + 0x20, g->tip_y + 0xC, 0xA, 0x18, &name_col,
                                    MON_MSG(a->monster[hud_mon_order(g->tip_mon)].id, a->monster[hud_mon_order(g->tip_mon)].id + 0x266));
                        hud_draw_msg_wrapped(g->tip_x + 0xC, g->tip_y + 0x2C, 4, 0xC, 0x18, &desc_col,
                                    MON_MSG(a->monster[hud_mon_order(g->tip_mon)].id, a->monster[hud_mon_order(g->tip_mon)].id + 0x747));
                        return;
                    }
                }
                step_down_u8(&g->tip_alpha, 0, 0x10);
                return;
            }
            step_down_u8(&g->tip_alpha, 0, 0x10);
            return;
        }
        step_down_u8(&g->tip_alpha, 0, 0x10);
        return;
    }
    step_down_u8(&g->tip_alpha, 0, 0x10);
}

/* Builds the outline ribbon of the menu: a trail through seven points around a rectangle. */
void map_menu_outline_init(void)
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

/* Draws the unit list's leader line, from the selected unit's spot on the radar (its map position / 10.7) to the panel; a beaten
 * unit's line collapses to the panel end. Called from map_draw_sel_panel while the radar is open. */
static void sel_outline_update(void)
{
    MapScene* g = &g_map;

    if (TestBit(g_map_units[g->sel_side][g->sel_unit].flags, MAPUNIT_DEFEATED) == 0) {
        f32 px;
        f32 py;
        py = g_map_units[g->sel_side][g->sel_unit].z / 10.7f;
        px = -164.0f + g_map_units[g->sel_side][g->sel_unit].x / 10.7f;
        g->outline_pts[0].x = g->outline_pts[6].x = px;
        g->outline_pts[0].y = g->outline_pts[6].y = -84.0f + py;
    } else {
        g->outline_pts[6].x = 54.0f;
        g->outline_pts[0].x = 54.0f;
        g->outline_pts[6].y = -106.0f;
        g->outline_pts[0].y = -106.0f;
    }
    hud_draw_trail(&g->outline);
}

/* Initialises the menu state, the list and window rectangles and the HUD widgets of the base menu
 * (the ribbon under the list header, the unit icon, the portrait, the menu sprite and the gauge bar). */
void map_base_menu_init(void)
{
    MapScene* g = &g_map;
    int i;

    g_map.menu_state = 0;
    g_map.unkC38 = 0;
    g_map.menu_flags = 0;
    g_map.menu_kind = BASE_MENU_TEAM;
    g_map.menu_slot = 0;
    g_map.menu_item = 0;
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
    g_map.list_anim_ywh[0] = 16.0f;
    g_map.list_anim_ywh[1] = 280.0f;
    g_map.list_anim_ywh[2] = 448.0f;
    g_map.win_x = -0x118;
    g_map.win_y = 0x58;
    g_map.win_w = 0x88;
    g_map.win_h = 0x9C;
    g_map.win_xf = -280.0f;
    g_map.win_yf = 88.0f;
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
    hud_frame_init(&g_map.cursor, g_map.win_x + 8, g_map.win_y + 8, 0x78, 0x18);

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
    for (i = 0; i < 4; i++) {
        g->hp_bar.c[i][0] = 0;
        g->hp_bar.c[i][2] = 0;
        g->hp_bar.c[i][3] = 0x80;
        g->hp_bar.v[i].x = 0.0f;
        g->hp_bar.v[i].y = 0.0f;
    }
}

/* The garrison list screen of a base: unit icons, monster portraits and HP bars, the facility icons, the item and
 * comment pages, and the selection frame (cursor) that follows the current row. */
void map_draw_base_list(void)
{
    MapScene* g = &g_map;
    GXColor d = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };
    u32 frame;
    MapUnit* base;
    MapUnit* unit;
    ArmySlotMonster* mon;
    f32 ys[8];
    f32 f;
    int i;
    int j;
    int found;
    MapNode* node0;
    void** pd;
    u8 v;

    frame = sys_frame_count_get();
    base = &g_map_units[MAP_SIDE_BASES][g_map.menu_base];
    node0 = MENU_NODE(base);
    unit = &g_map_units[node0->owner][node0->garrison[g_map.menu_slot]];
    mon = &((ArmySlot*) unit->data)->monster[hud_mon_order(g_map.menu_mon)];

    /* The open and close animations of the list and its cursor frame. */
    if (TestBit(g->menu_state, 10)) {
        if (step_up_f32(&g->list_anim, 16.0f, 26.4f) == 0) {
            g->menu_state &= ~0x400;
            g->input_guard--;
            g->menu_state |= 0x80000;
        }
        g->list_x = (s32) g->list_anim;
        f = g->win_anim_x / 2.0f + (-1.0f * g->list_anim + 640.0f - 280.0f);
        g->win_xf = f;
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
        if (step_down_f32(&g->list_anim, -280.0f, 26.4f) == 0) {
            g->menu_state &= ~0x800;
            g->radar_flags |= 1;
            g->input_guard--;
            g->menu_state &= ~1;
            g->phase = MAP_PHASE_TOP;
            g->menu_slot = 0;
            g->menu_item = 0;
            g->menu_mon = 1;
            g->radar_flags |= 0x4000;
        }
        g->list_x = (s32) g->list_anim;
        f = g->win_anim_x / 2.0f + (-1.0f * g->list_anim + 640.0f - 280.0f);
        g->win_xf = f;
        g->win_x = (s32) f;
        g->cursor.x = 8.0f + (-320.0f + f);
    }
    if (TestBit(g->menu_state, 19)) {
        hud_frame_init(&g->cursor, g->win_x + 8, g->win_y + 8 + g->menu_kind * 0x1C, 0x78, 0x18);
        g->menu_state &= ~0x80000;
    }
    if (TestBit(g->menu_state, 26)) {
        if (g->phase == MAP_PHASE_BASE_BUILD_DONE) {
            g->gold -= facility_price();
            node_of(base)->facility[g->menu_item] = g->menu_slot + 1;
            if (node_of(base)->facility[g->menu_item] == 1 || node_of(base)->facility[g->menu_item] == 2) {
                node_of(base)->timer[g->menu_item] = 0x708;
            }
        }
        if (g->phase == MAP_PHASE_BASE_REFILL_DONE) {
            for (j = 0; j < 3; j++) {
                if (TestBit(g->menu_flags, j)) {
                    refill_uses(j);
                }
            }
            g->gold = g->menu_amount;
        }
        if (g->phase == MAP_PHASE_BASE_SHOP_DONE) {
            g->gold = g->menu_amount;
        }
        if (g->phase == MAP_PHASE_BASE_HEAL_DONE) {
            node0 = (MapNode*) g_map_units[MAP_SIDE_BASES][g->menu_base].data;
            pd = &g_map_units[MAP_SIDE_PLAYER][node0->garrison[g->menu_slot]].data;
            for (i = 0; i < 3; i++) {
                if (TestBit(g->menu_flags, i)) {
                    ((ArmySlot*) *pd)->monster[hud_mon_order(i)].stats.hp = ((ArmySlot*) *pd)->monster[hud_mon_order(i)].stats.hp_max;
                }
            }
            g->gold = g->menu_amount;
        }
        g->menu_state &= ~0x4000000;
    }
    if (TestBit(g->menu_state, 27)) {
        for (i = 0; i < 3; i++) {
            if (TestBit(g->menu_flags, i)) {
                skill_card_add(MENU_NODE(base)->shop[i].skill);
            }
        }
        g->menu_flags = 0;
        g->menu_state &= ~0x8000000;
    }
    if (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_TEAM_DEST) {
        i = 0;
        while (i < MENU_NODE(base)->garrison_count) {
            if (TestBit(g_map_units[MAP_SIDE_PLAYER][node_of(base)->garrison[i]].flags, MAPUNIT_PARKED)) {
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
                    g->input_guard++;
                }
            } else {
                g->menu_state |= 0x100000;
                g->phase = MAP_PHASE_TOP;
            }
            g->menu_state &= ~0x2000000;
        }
    }
    if (g->phase == MAP_PHASE_BASE_TEAM_DEST) {
        step_down_u8(&g->list_alpha, 0, 0x10);
    } else {
        step_up_u8(&g->list_alpha, 0x80, 0x10);
    }
    d.a = c.a = g->list_alpha;
    ui_draw_frame_alpha(1, (f32) g->list_x, (f32) g->list_y, (f32) g->list_w, (f32) g->list_h, g->list_alpha);

    /* the ruled lines under the header */
    g->trail.color.a = g->list_alpha;
    g->trail_pts[0].x = -320.0f + (f32) (g->list_x + 0xA);
    g->trail_pts[1].x = 260.0f + g->trail_pts[0].x;
    ys[0] = -240.0f + (f32) (g->list_y + 0x2C);
    ys[1] = -240.0f + (f32) (g->list_y + 0x52);
    ys[2] = -240.0f + (f32) (g->list_y + 0x55);
    ys[3] = -240.0f + (f32) (g->list_y + 0x58);
    ys[4] = -240.0f + (f32) (g->list_y + 0xC6);
    ys[5] = -240.0f + (f32) (g->list_y + 0xC9);
    ys[6] = -240.0f + (f32) (g->list_y + 0xCC);
    for (i = 0; i < 7; i++) {
        g->trail_pts[0].y = g->trail_pts[1].y = ys[i];
        if (ys[i] < 100.0f) {
            hud_draw_trail(&g->trail);
        }
    }

    /* owner colour of the header icon */
    if (MENU_NODE(base)->owner == MAP_OWNER_PLAYER) {
        d.r = 0x10;
        d.g = 0x80;
        d.b = 0x10;
    } else if (MENU_NODE(base)->owner == MAP_OWNER_ENEMY) {
        d.r = 0x80;
        d.g = 0x10;
        d.b = 0x10;
    } else {
        d.r = 0x80;
        d.g = 0x60;
        d.b = 0x10;
    }
    ui_draw_icon(0x1E, &d, (f32) (g->list_x + 0x18), (f32) (g->list_y + 0x18), 32.0f, 32.0f);
    d.r = d.g = d.b = 0x80;
    hud_draw_msg_fit(g->list_x + 0x30, g->list_y + 0xC, 9, 0x18, &c, g->stage * 8 + 0x856 + g->menu_base);

    /* the empty garrison cells */
    if (MENU_NODE(base)->type <= 6) {
        if (MENU_NODE(base)->type < 4) {
            for (i = 0; i < 4 - MENU_NODE(base)->type; i++) {
                ui_draw_icon_alpha(0x3B, (f32) (g->list_x + 0x14 + i * 0x18), (f32) (g->list_y + 0x40), 24.0f, 24.0f, g->list_alpha);
            }
        } else {
            for (i = 0; i < 7 - MENU_NODE(base)->type; i++) {
                ui_draw_icon_alpha(0x3B, (f32) (g->list_x + 0x14 + i * 0x18), (f32) (g->list_y + 0x40), 24.0f, 24.0f, g->list_alpha);
            }
        }
    }
    j = MENU_NODE(base)->attitude;
    c.r = j * 0x10 + 0x30;
    c.g = 0x80 - j * 0x18;
    c.b = 0x80 - j * 0x10;
    hud_draw_msg_fit(g->list_x + 0xC0, g->list_y + 0x32, 3, 0x18, &c, MENU_NODE(base)->attitude + 0x5B4);
    c.r = c.g = c.b = 0x80;
    for (i = 0; i < 5; i++) {
        if (i < 5 - MENU_NODE(base)->attitude) {
            v = g->list_alpha;
            d.r = d.g = d.b = v;
        } else {
            v = g->list_alpha / 2;
            d.r = d.g = d.b = v;
        }
        ui_draw_icon(0x20, &d, (f32) (g->list_x + 0x94 + (i % 3 + i / 3) * 0x10), (f32) (g->list_y + 0x36 + i / 3 * 0x10), 16.0f, 16.0f);
    }
    d.a = g->list_alpha;
    MAP_NUM_A(0, (f32) (g->list_x + 0x6E), (f32) (g->list_y + 0x4D), 18.0f, 18.0f, 4.0f, g->list_alpha, "ＴＥＡＭ");

    /* the garrisoned units */
    for (i = 0; i < MENU_NODE(base)->garrison_count; i++) {
        if (node_of(base)->garrison[i] != 0xFF) {
            g->unit_icon.image = asset_get_image(5, g_map_units[MENU_NODE(base)->owner][node_of(&g_map_units[MAP_SIDE_BASES][g->menu_base])->garrison[i]].id, 0);
            f = -320.0f + (f32) (g->list_x + 0x11 + i % 4 * 0x40);
            g->unit_icon.x = f;
            g->unit_icon.color[3] = g->list_alpha;
            g->unit_icon.y = -240.0f + (f32) (g->list_y + 0x64 + i / 4 * 0x30);
            if (TestBit(g_map_units[MAP_SIDE_PLAYER][node_of(base)->garrison[i]].flags, MAPUNIT_PARKED)) {
                g->unit_icon.color[0] = g->unit_icon.color[1] = g->unit_icon.color[2] = 0x40;
            } else {
                g->unit_icon.color[0] = g->unit_icon.color[1] = g->unit_icon.color[2] = 0x80;
            }
            hud_draw_sprite(&g->unit_icon);
        }
    }
    for (i = 0; i < 8; i++) {
        ui_draw_frame_alpha(2, (f32) (g->list_x + 0xD + i % 4 * 0x40), (f32) (g->list_y + 0x60 + i / 4 * 0x30), 64.0f, 48.0f, g->list_alpha);
    }
    g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x80;
    g->portrait.color[3] = g->list_alpha;
    g->portrait.w = 72.0f;
    g->portrait.h = 72.0f;
    if (g->phase == MAP_PHASE_BASE_TEAM || (u32) (g->phase - MAP_PHASE_BASE_REFILL_UNIT) <= 3U || g->phase == MAP_PHASE_BASE_REFILL_DONE || (u32) (g->phase - MAP_PHASE_BASE_HEAL_UNIT) <= 2U || g->phase == MAP_PHASE_BASE_HEAL_DONE) {
        /* the three monsters of the selected unit */
        f32 y0 = 4.0f + (-240.0f + (f32) (g->list_y + g->list_h - 0x1E));
        g->hp_bar.v[0].y = g->hp_bar.v[1].y = y0;
        g->hp_bar.v[3].y = 4.0f + y0;
        g->hp_bar.v[2].y = 4.0f + y0;
        if (frame % 30 > 0xF) {
            step_down_u8(&g->list_alpha_b, 0x40, 5);
        } else {
            step_up_u8(&g->list_alpha_b, 0x80, 5);
        }
        for (i = 0; i < 3; i++) {
            ArmySlot* a = (ArmySlot*) g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[g->menu_slot]].data;
            if (a != NULL) {
                g->portrait.image = asset_get_image(1, ARMY_MON(a, hud_mon_order(i)).id, 0);
                g->portrait.x = -320.0f + (f32) (g->list_x + 0x11 + i * MON_TILE_STEP);
                g->portrait.y = -240.0f + (f32) (g->list_y + g->list_h - 0x72);
                if (g->phase == MAP_PHASE_BASE_HEAL_MONSTER || g->phase == MAP_PHASE_BASE_HEAL_ASK) {
                    if (TestBit(g->menu_flags, i)) {
                        g->portrait.color[0] = g->list_alpha_b;
                        g->portrait.color[1] = 0x80;
                        g->portrait.color[2] = g->list_alpha_b;
                    } else {
                        /* map_heal_affordable(i), written out */
                        MapScene* hg;
                        int lack;
                        int ok;

                        hg = &g_map;
                        pd = &g_map_units[MAP_SIDE_PLAYER][((MapNode*) g_map_units[MAP_SIDE_BASES][hg->menu_base].data)->garrison[hg->menu_slot]].data;
                        lack = ((ArmySlot*) *pd)->monster[hud_mon_order((u8) i)].stats.hp_max - ((ArmySlot*) *pd)->monster[hud_mon_order((u8) i)].stats.hp;
                        if (lack != 0 && lack <= hg->menu_amount) {
                            ok = 1;
                        } else {
                            ok = 0;
                        }
                        if (ok == 0) {
                            g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x40;
                            c.r = 0x80;
                            c.g = 0x10;
                            c.b = 0x10;
                        } else {
                            g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x80;
                        }
                    }
                }
                if (ARMY_MON(g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[g->menu_slot]].data, hud_mon_order(i)).id < MONSTER_NONE) {
                    hud_draw_sprite(&g->portrait);
                }
            }
            if (g->phase == MAP_PHASE_BASE_HEAL_MONSTER || g->phase == MAP_PHASE_BASE_HEAL_ASK) {
                int missing = missing_hp(i);
                /* map_heal_affordable(i), written out */
                MapScene* hg;
                int lack;
                int ok;

                c.a = g->list_alpha;
                hg = &g_map;
                pd = &g_map_units[MAP_SIDE_PLAYER][((MapNode*) g_map_units[MAP_SIDE_BASES][hg->menu_base].data)->garrison[hg->menu_slot]].data;
                lack = ((ArmySlot*) *pd)->monster[hud_mon_order((u8) i)].stats.hp_max - ((ArmySlot*) *pd)->monster[hud_mon_order((u8) i)].stats.hp;
                if (lack != 0 && lack <= hg->menu_amount) {
                    ok = 1;
                } else {
                    ok = 0;
                }
                if (ok == 0) {
                    c.r = 0x80;
                    c.g = 0x10;
                    c.b = 0x10;
                } else {
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x10;
                }
                if (missing != 0) {
                    MAP_NUM_C(0, (f32) (g->list_x + 0x19 + i * MON_TILE_STEP), (f32) (g->list_y + g->list_h - 0x3A), 16.0f, 16.0f, 4.0f, &c, "%4d\x82\x66", missing);
                }
                c.r = c.g = c.b = 0x80;
            }
            ui_draw_frame(2, (GXColor*) g->portrait.color, (f32) (g->list_x + 0xD + i * MON_TILE_STEP), (f32) (g->list_y + g->list_h - 0x76), 80.0f, 80.0f);
            g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x80;
            {
                f32 len = 72.0f * ((f32) ARMY_MON(g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[g->menu_slot]].data, hud_mon_order(i)).stats.hp / (f32) ARMY_MON(g_map_units[MENU_NODE(base)->owner][MENU_NODE(base)->garrison[g->menu_slot]].data, hud_mon_order(i)).stats.hp_max);
                g->hp_bar.v[3].x = 4.0f + (-320.0f + (f32) (g->list_x + 0xD + i * MON_TILE_STEP));
                g->hp_bar.v[0].x = g->hp_bar.v[3].x;
                g->hp_bar.v[2].x = g->hp_bar.v[3].x + len;
                g->hp_bar.v[1].x = g->hp_bar.v[3].x + len;
                if (len > 0.0f) {
                    hud_draw_bar(&g->hp_bar, NULL);
                }
            }
            ui_draw_frame_alpha(2, (f32) (g->list_x + 0xD + i * MON_TILE_STEP), (f32) (g->list_y + g->list_h - 0x1E), 80.0f, 16.0f, 0x80);
        }
    } else {
        /* Otherwise the base's two facilities with their build timers. */
        i = 0;
        do {
            if (node_of(base)->facility[i] != 0) {
                if (node_of(base)->facility[i] == 1 || node_of(base)->facility[i] == 2) {
                    timer_bar(g->list_x, i * MON_TILE_STEP, g->list_y, MENU_NODE(base)->timer[i], g->list_alpha);
                }
                if (MENU_NODE(base)->timer[i] == 0) {
                    g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x80;
                } else {
                    g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x40;
                }
                g->portrait.image = asset_get_image(6, (u8) (node_of(base)->facility[i] + 0xA), 0);
                g->portrait.x = -320.0f + (f32) (g->list_x + 0x11 + i * MON_TILE_STEP);
                g->portrait.y = -240.0f + (f32) (g->list_y + g->list_h - 0x72);
                hud_draw_sprite(&g->portrait);
            }
            ui_draw_frame_alpha(2, (f32) (g->list_x + 0xD + i * MON_TILE_STEP), (f32) (g->list_y + g->list_h - 0x76), 80.0f, 80.0f, g->list_alpha);
            i++;
        } while (i < 2);
        c.r = c.g = c.b = 0x80;
        if ((MENU_NODE(base)->event == 0) && MENU_NODE(base)->facility_a != 6 && MENU_NODE(base)->facility_b != 6) {
            MAP_NUM_C(0, (f32) (g->list_x + 0xC3), (f32) (g->list_y + g->list_h - 0x36), 12.0f, 12.0f, 4.0f, &c, "\x81\x40ＣＬＯＳＥＤ");
            g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x40;
        } else {
            MAP_NUM_C(0, (f32) (g->list_x + 0xC3), (f32) (g->list_y + g->list_h - 0x36), 12.0f, 12.0f, 4.0f, &c, "ＯＮ\x81\x40ＳＡＬＥ！");
            g->portrait.color[0] = g->portrait.color[1] = g->portrait.color[2] = 0x80;
        }
        g->portrait.image = asset_get_image(6, 0xA, 0);
        f = -320.0f + (f32) (g->list_x + 0xC7);
        g->portrait.x = f;
        g->portrait.y = -240.0f + (f32) (g->list_y + g->list_h - 0x72);
        g->portrait.w = 56.0f;
        g->portrait.h = 56.0f;
        hud_draw_sprite(&g->portrait);
        ui_draw_frame_alpha(2, (f32) (g->list_x + 0xC3), (f32) (g->list_y + g->list_h - 0x76), 64.0f, 64.0f, g->list_alpha);
    }
    c.r = c.g = c.b = 0x60;
    /* The lower box: the monster's cards (REPLENISH), the shop item (TRADER) or the base's comment. */
    if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER || g->phase == MAP_PHASE_BASE_REFILL_CARDS || g->phase == MAP_PHASE_BASE_REFILL_ASK) {
        MAP_NUM_A(0, (f32) (g->list_x + 0x74), (f32) (g->list_y + 0xC1), 18.0f, 18.0f, 4.0f, g->list_alpha, "ＩＴＥＭ");
        i = 0;
        j = 0;
        do {
            if (mon->stats.skill[i].id != 0xFF) {
                if (TestBit(g->menu_flags, i)) {
                    c.r = 0x40;
                    c.g = 0x80;
                    c.b = 0x40;
                } else if (map_refill_affordable(i) == 0) {
                    c.r = c.g = c.b = 0x30;
                } else {
                    c.r = c.g = c.b = 0x60;
                }
                ui_draw_icon(skill_icon(mon->stats.skill[i].id), &c, (f32) (g->list_x + 0x14), (f32) (g->list_y + 0xE2 + i * 0x1C), 24.0f, 24.0f);
                if (skill_icon(mon->stats.skill[i].id) == 0x41 || skill_icon(mon->stats.skill[i].id) == 0x43) {
                    MAP_NUM_C(0, (f32) (g->list_x + 0x20), (f32) (g->list_y + 0xDC + i * 0x1C), 18.0f, 18.0f, 4.0f, &c, "%d", mon->stats.skill[i].uses);
                } else {
                    MAP_NUM_C(0, (f32) (g->list_x + 0x20), (f32) (g->list_y + 0xDC + i * 0x1C), 18.0f, 18.0f, 4.0f, &c, "\x81\x7C");
                }
                hud_draw_msg_fit(g->list_x + 0x34, g->list_y + 0xD6 + i * 0x1C, 9, 0x18, &c, mon->stats.skill[i].id + 0x552);
            }
            i++;
        } while (i < 3);
        c.r = 0x80;
        c.g = 0x80;
        c.b = 0x10;
        if (g->phase == MAP_PHASE_BASE_REFILL_CARDS) {
            if (map_refill_affordable(g->menu_item) != 0) {
                MAP_NUM_C(0, (f32) (g->list_x + 0xBC), (f32) (g->list_y + 0x12A), 20.0f, 20.0f, 4.0f, &c, "%4d\x82\x66", refill_cost(g->menu_item));
            }
        }
    } else if (g->phase == MAP_PHASE_BASE_SHOP) {
        MAP_NUM_A(0, (f32) (g->list_x + 0x52), (f32) (g->list_y + 0xC1), 18.0f, 18.0f, 4.0f, g->list_alpha, "ＰＲＯＰＥＲＴＹ");
        if (node_of(base)->shop[g->menu_item].skill != 0xFF) {
            ui_draw_icon(skill_icon(node_of(base)->shop[g->menu_item].skill), &c, (f32) (g->list_x + 0x14), (f32) (g->list_y + 0xE0), 24.0f, 24.0f);
            hud_draw_msg_fit(g->list_x + 0x24, g->list_y + 0xD4, 9, 0x18, &c, node_of(base)->shop[g->menu_item].skill + 0x552);
            hud_draw_msg_wrapped(g->list_x + 8, g->list_y + 0xEC, 4, 0xC, 0x16, &c, node_of(base)->shop[g->menu_item].skill + 0x819);
        }
    } else {
        MAP_NUM_A(0, (f32) (g->list_x + 0x59), (f32) (g->list_y + 0xC1), 18.0f, 18.0f, 4.0f, g->list_alpha, "ＣＯＭＭＥＮＴ");
        hud_draw_msg_wrapped(g->list_x + 9, g->list_y + 0xD4, 4, 0xB, 0x18, &c, g->stage * 8 + 0x90E + g->menu_base);
    }
    /* A player base also gets the command window and the tile cursors. */
    if (MENU_NODE(base)->owner == MAP_OWNER_PLAYER) {
        map_draw_base_menu();
        if (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_REFILL_UNIT || g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
            hud_draw_tile_cursor(1, g->list_x + 0xD, g->list_y + 0x60, 0x100, 0x60, g->list_alpha);
        }
        if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER || g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
            hud_draw_tile_cursor(1, g->list_x + 0xD, g->list_y + g->list_h - 0x76, 0xFE, 0x50, g->list_alpha);
        }
        if (g->phase == MAP_PHASE_BASE_BUILD) {
            hud_draw_tile_cursor(1, g->list_x + 0xD, g->list_y + g->list_h - 0x76, 0xA7, 0x50, g->list_alpha);
        }
        if (g->phase == MAP_PHASE_BASE_REFILL_CARDS) {
            hud_draw_tile_cursor(0, g->list_x + 8, g->list_y + 0xD6, 0x18, 0x50, g->list_alpha);
        }
        if (TestBit(g->cursor.flags, 1)) {
            if (g->phase == MAP_PHASE_TOP) {
                g->cursor.jx = g->win_x + 8;
                g->cursor.jy = g->win_y + 8 + g->menu_kind * 0x1C;
                g->cursor.jw = 0x78;
                g->cursor.jh = 0x18;
            } else if (g->phase == MAP_PHASE_BASE_TEAM) {
                g->cursor.jx = g->list_x + 0xF + g->menu_slot % 4 * 0x40;
                g->cursor.jy = g->list_y + 0x62 + g->menu_slot / 4 * 0x30;
                g->cursor.jw = 0x3C;
                g->cursor.jh = 0x2C;
            } else if (g->phase == MAP_PHASE_BASE_BUILD) {
                g->cursor.jx = g->list_x + 0xF + g->menu_item * MON_TILE_STEP;
                g->cursor.jy = g->list_y + g->list_h - 0x74;
                g->cursor.jw = 0x4C;
                g->cursor.jh = 0x4C;
            } else if (g->phase == MAP_PHASE_BASE_REFILL_UNIT) {
                g->cursor.jx = g->list_x + 0xF + g->menu_slot % 4 * 0x40;
                g->cursor.jy = g->list_y + 0x62 + g->menu_slot / 4 * 0x30;
                g->cursor.jw = 0x3C;
                g->cursor.jh = 0x2C;
            } else if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER) {
                g->cursor.jx = g->list_x + 0xF + g->menu_mon * MON_TILE_STEP;
                g->cursor.jy = g->list_y + g->list_h - 0x74;
                g->cursor.jw = 0x4C;
                g->cursor.jh = 0x4C;
            } else if (g->phase == MAP_PHASE_BASE_REFILL_CARDS) {
                g->cursor.jx = g->list_x + 8;
                g->cursor.jy = g->list_y + 0xD6 + g->menu_item * 0x1C;
                g->cursor.jw = 0x108;
                g->cursor.jh = 0x18;
            } else if (g->phase == MAP_PHASE_BASE_SHOP) {
                g->cursor.jx = g->win_x + 8;
                g->cursor.jy = g->win_y + 0x45 + g->menu_item * 0x1C;
                g->cursor.jw = 0x130;
                g->cursor.jh = 0x18;
            } else if (g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                g->cursor.jx = g->list_x + 0xF + g->menu_slot % 4 * 0x40;
                g->cursor.jy = g->list_y + 0x62 + g->menu_slot / 4 * 0x30;
                g->cursor.jw = 0x3C;
                g->cursor.jh = 0x2C;
            } else if (g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
                g->cursor.jx = g->list_x + 0xF + g->menu_mon * MON_TILE_STEP;
                g->cursor.jy = g->list_y + g->list_h - 0x74;
                g->cursor.jw = 0x4C;
                g->cursor.jh = 0x4C;
            }
            if (map_frame_step(&g->cursor) == 0) {
                g->cursor.flags &= ~2;
                g->input_guard--;
            }
        } else if (g->phase == MAP_PHASE_BASE_SHOP_ASK || g->phase == MAP_PHASE_BASE_BUILD_DONE || g->phase == MAP_PHASE_BASE_REFILL_ASK || g->phase == MAP_PHASE_BASE_REFILL_DONE || g->phase == MAP_PHASE_BASE_SHOP_DONE || g->phase == MAP_PHASE_BASE_HEAL_ASK
                   || g->phase == MAP_PHASE_BASE_HEAL_DONE) {
            step_down_u8(&g->cursor.trail.color.a, 0, 0x10);
        } else {
            step_up_u8(&g->cursor.trail.color.a, 0x80, 0x10);
        }
        if (g->cursor.trail.color.a > g->list_alpha) {
            g->cursor.trail.color.a = g->list_alpha;
        }
        hud_frame_draw(&g->cursor);
    }
}


/* Recomputes the rectangle of the menu window from its animation phase. */
#define WIN_FOLLOW_ANIM(g)                                         \
    do {                                                           \
        (g)->win_xf = (320.0f - (g)->win_anim_x) / 2.0f + 304.0f; \
        (g)->win_x = (s32) (g)->win_xf;                           \
        (g)->win_w = (s32) (g)->win_anim_x;                       \
    } while (0)

#define MENU_NODE(base) ((MapNode*) (base)->data)

/* Draws the base menu's window beside the garrison list of a player base (from map_draw_base_list): the five commands at the top phase, then the page of the
 * chosen command (team, build, replenish, trader, healing), its question and done windows, and the card count and gold boxes. */
void map_draw_base_menu(void)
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
    int gold;
    u8 id;

    base = &g_map_units[MAP_SIDE_BASES][g->menu_base];
    d.a = c.a = g->menu_alpha_a;
    /* Opening a command (state bit 20): reset the rows and start the window's resize. */
    if (TestBit(g->menu_state, 20)) {
        g->cursor.flags |= 2;
        g->cursor.ix = g->cursor.jx;
        g->cursor.iy = g->cursor.jy;
        g->cursor.iw = g->cursor.jw;
        g->cursor.ih = g->cursor.jh;
        g->input_guard++;
        g->menu_slot = 0;
        g->menu_item = 0;
        g->menu_mon = 1;
        switch (g->menu_kind) {
        case BASE_MENU_TEAM:
            g->menu_state |= 0x200000;
            g->menu_state |= 0x400000;
            break;
        case BASE_MENU_EQUIPMENT:
            g->menu_state |= 0x200000;
            break;
        case BASE_MENU_REPLENISH:
            g->menu_state |= 0x200000;
            break;
        case BASE_MENU_TRADER:
            g->cursor.trail.color.a = 0;
            g->menu_state |= 0x200000;
            break;
        case BASE_MENU_HEALING:
            g->menu_state |= 0x200000;
            break;
        }
        g->menu_state &= ~0x100000;
    }
    ui_draw_frame_alpha(1, (f32) g->win_x, (f32) g->win_y, (f32) g->win_w, (f32) g->win_h, 0x80);
    /* The five commands, greyed when the base cannot offer them. */
    if (g->phase == MAP_PHASE_TOP) {
        if (TestBit(g->menu_state, 21)) {
            if (step_down_f32(&g->win_anim_x, 136.0f, 36.8f) == 0) {
                g->menu_state &= ~0x200000;
            }
            WIN_FOLLOW_ANIM(g);
        }
        if (TestBit(g->menu_state, 22)) {
            if (step_up_f32(&g->win_anim_y, 156.0f, 23.2f) == 0) {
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
            hud_draw_msg_fit(g->win_x + 8, g->win_y + 8 + k * 0x1C, 5, 0x18, &c, k + 0x58F);
        }
    } else if (g->phase == MAP_PHASE_BASE_TEAM || g->phase == MAP_PHASE_BASE_TEAM_DEST) {
        /* TEAM COMMAND: the garrison tiles. */
        if (TestBit(g->menu_state, 21)) {
            if (step_up_f32(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                g->menu_state &= ~0x200000;
            }
            WIN_FOLLOW_ANIM(g);
        }
        if (TestBit(g->menu_state, 22)) {
            if (step_down_f32(&g->win_anim_y, 40.0f, 23.2f) == 0) {
                g->menu_state &= ~0x400000;
            }
            g->win_h = (s32) g->win_anim_y;
        }
        if (TestBit(g->menu_state, 21) == 0 && TestBit(g->menu_state, 22) == 0) {
            if (g->phase == MAP_PHASE_BASE_TEAM) {
                hud_draw_msg_centered(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x5A4);
            } else if (g->phase == MAP_PHASE_BASE_TEAM_DEST) {
                hud_draw_msg_centered(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x5A7);
            }
        }
    } else if (g->phase == MAP_PHASE_BASE_BUILD || g->phase == MAP_PHASE_BASE_BUILD_ASK) {
        /* EQUIPMENT: the seven facilities, the base's two slots and the question. */
        if (TestBit(g->menu_state, 21)) {
            if (step_up_f32(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                g->menu_state &= ~0x200000;
            }
            WIN_FOLLOW_ANIM(g);
        } else {
            if (g->phase == MAP_PHASE_BASE_BUILD) {
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                hud_draw_msg_centered(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x8C);
                g->menu_sprite.image = asset_get_image(6, g->menu_slot + 0xB, 0);
                g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0xC);
                g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0x34);
                g->menu_sprite.w = 88.0f;
                g->menu_sprite.h = 88.0f;
                g->menu_sprite.color[3] = g->menu_alpha_a;
                if (map_facility_affordable()) {
                    g->menu_sprite.color[0] = 0x80;
                    g->menu_sprite.color[1] = 0x80;
                    g->menu_sprite.color[2] = 0x80;
                } else {
                    g->menu_sprite.color[0] = 0x40;
                    g->menu_sprite.color[1] = 0x40;
                    g->menu_sprite.color[2] = 0x40;
                }
                hud_draw_sprite(&g->menu_sprite);
                g->menu_sprite.color[0] = 0x80;
                g->menu_sprite.color[1] = 0x80;
                g->menu_sprite.color[2] = 0x80;
                ui_draw_frame_alpha(2, (f32) (g->win_x + 8), (f32) (g->win_y + 0x30), 96.0f, 96.0f, g->menu_alpha_a);
                hud_draw_tile_cursor(0, g->win_x + 8, g->win_y + 0x30, 0x60, 0x60, g->menu_alpha_a);
                if (map_facility_affordable()) {
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x10;
                } else {
                    c.r = 0x80;
                    c.g = 0x10;
                    c.b = 0x10;
                }
                c.a = g->menu_alpha_a;
                MAP_NUM_C(0, (f32) (g->win_x + 0xE), (f32) (g->win_y + 0x78), 20.0f, 20.0f, 4.0f, &c, "%4d\x82\x66", facility_price());
                if (map_facility_affordable()) {
                    c.r = 0x10;
                    c.g = 0x80;
                    c.b = 0x40;
                } else {
                    c.r = 8;
                    c.g = 0x40;
                    c.b = 0x20;
                }
                hud_draw_msg_fit(g->win_x + 0x80, g->win_y + 0x28, 5, 0x18, &c, g->menu_slot + 0x594);
                hud_draw_msg_wrapped(g->win_x + 0x6C, g->win_y + 0x4C, 3, 0xA, 0x14, &c, g->menu_slot + 0x9C6);
            }
            if (g->phase == MAP_PHASE_BASE_BUILD_ASK) {
                if (node_of(base)->facility[g->menu_item] != 0) {  /* x64-safe: pointer-free */
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    hud_draw_msg_centered(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x8D);
                } else {
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    hud_draw_msg_centered(g->win_x + g->win_w / 2, g->win_y + 8, 0xC, 0x18, &c, 0x8E);
                }
                id = node_of(base)->facility[g->menu_item];  /* x64-safe: pointer-free */
                if (id != 0) {
                    g->menu_sprite.image = asset_get_image(6, id + 0xA, 0);
                    g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0x14);
                    g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0x34);
                    g->menu_sprite.w = 56.0f;
                    g->menu_sprite.h = 56.0f;
                    g->menu_sprite.color[3] = g->menu_alpha_a;
                    hud_draw_sprite(&g->menu_sprite);
                }
                ui_draw_frame_alpha(2, (f32) (g->win_x + 0x10), (f32) (g->win_y + 0x30), 64.0f, 64.0f, g->menu_alpha_a);
                g->menu_sprite.image = asset_get_image(6, g->menu_slot + 0xB, 0);
                g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0x5C);
                g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0x34);
                g->menu_sprite.w = 88.0f;
                g->menu_sprite.h = 88.0f;
                g->menu_sprite.color[3] = g->menu_alpha_a;
                hud_draw_sprite(&g->menu_sprite);
                ui_draw_frame_alpha(2, (f32) (g->win_x + 0x58), (f32) (g->win_y + 0x30), 96.0f, 96.0f, g->menu_alpha_a);
                hud_draw_system_icon(g->win_x + 0x28, g->win_y + 0x70, g->menu_alpha_a);
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                hud_draw_msg_fit(g->win_x + 0xC0, g->win_y + 0x40, 4, 0x18, &c, g->menu_slot + 0x594);
                c.r = 0x80;
                c.g = 0x60;
                c.b = 0x10;
                MAP_NUM_C(0, (f32) (g->win_x + 0xD0), (f32) (g->win_y + 0x68), 24.0f, 24.0f, 4.0f, &c, "%4d\x82\x66", facility_price());
            }
        }
    } else if (g->phase == MAP_PHASE_BASE_BUILD_DONE) {
        /* A facility was built: its picture, name and message. */
        d.r = d.g = d.b = 0x80;
        g->menu_sprite.image = asset_get_image(6, g->menu_slot + 0xB, 0);
        g->menu_sprite.x = -320.0f + (f32) (g->win_x + 0xC);
        g->menu_sprite.y = -240.0f + (f32) (g->win_y + 0xC);
        g->menu_sprite.w = 132.0f;
        g->menu_sprite.h = 132.0f;
        g->menu_sprite.color[0] = 0x80;
        g->menu_sprite.color[1] = 0x80;
        g->menu_sprite.color[2] = 0x80;
        g->menu_sprite.color[3] = g->menu_alpha_a;
        hud_draw_sprite(&g->menu_sprite);
        ui_draw_frame_alpha(2, (f32) (g->win_x + 8), (f32) (g->win_y + 8), 140.0f, 140.0f, g->menu_alpha_a);
        c.r = 0x10;
        c.g = 0x80;
        c.b = 0x40;
        hud_draw_msg_fit(g->win_x + 0xB0, g->win_y + 0x28, 3, 0x20, &c, g->menu_slot + 0x594);
        c.r = 0x80;
        c.g = 0x80;
        c.b = 0x80;
        hud_draw_msg_wrapped(g->win_x + 0x9D, g->win_y + 0x75, 1, 8, 0x16, &c, 0x5BA);
    } else {
        /* REPLENISH, TRADER and HEALING pages; menu_amount is the gold left after the marked rows. */
        if ((u32) (g->phase - MAP_PHASE_BASE_REFILL_UNIT) <= 2U || g->phase == MAP_PHASE_BASE_REFILL_ASK) {
            total = 0;
            if (TestBit(g->menu_state, 21)) {
                if (step_up_f32(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                    g->menu_state &= ~0x200000;
                }
                g->menu_alpha_b = 0;
                WIN_FOLLOW_ANIM(g);
            } else {
                g->menu_amount = g->gold;
                for (k = 0; k < 3; k++) {
                    if (TestBit(g->menu_flags, k)) {
                        g->menu_amount = g->menu_amount - refill_cost(k);
                        total++;
                    }
                }
                g->menu_sprite.image = asset_get_image(6, 0x11, 0);
                g->menu_sprite.x = -320.0f + (f32) (g->win_x + 9);
                g->menu_sprite.y = -240.0f + (f32) (g->win_y + 9);
                g->menu_sprite.w = 56.0f;
                g->menu_sprite.h = 56.0f;
                g->menu_sprite.color[3] = g->menu_alpha_b;
                hud_draw_sprite(&g->menu_sprite);
                ui_draw_frame_alpha(2, (f32) (g->win_x + 5), (f32) (g->win_y + 5), 64.0f, 64.0f, g->menu_alpha_b);
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                d.a = c.a = g->menu_alpha_b;
                hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 5, 1, 0xC, 0x14, &c, 0x59A);
                c.r = 0x10;
                c.g = 0x80;
                c.b = 0x40;
                d.a = c.a = g->menu_alpha_a;
                if (g->phase == MAP_PHASE_BASE_REFILL_UNIT) {
                    hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A4);
                } else if (g->phase == MAP_PHASE_BASE_REFILL_MONSTER) {
                    hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A5);
                } else if (g->phase == MAP_PHASE_BASE_REFILL_CARDS) {
                    hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A6);
                } else if (g->phase == MAP_PHASE_BASE_REFILL_ASK) {
                    hud_draw_msg_value(g->win_x + 0x47, g->win_y + 0x1A, 0x14, &c, 0x59F, g->gold - g->menu_amount, 0x5A0);
                    hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x2F, 2, 0xC, 0x14, &c, 0x5A1);
                }
            }
            c.r = 0x80;
            c.g = 0x80;
            c.b = 0x80;
            d.a = c.a = g->menu_alpha_a;
            hud_draw_msg_value(g->win_x + 0x20, g->win_y + 0x49, 0x16, &c, 0x8F, total, 0x90);
            hud_draw_msg_value(g->win_x + 0x20, g->win_y + 0x7D, 0x16, &c, 0x91, g->gold - g->menu_amount, 0x92);
        } else {
            if (g->phase == MAP_PHASE_BASE_REFILL_DONE) {
                d.r = d.g = d.b = 0x80;
                for (k = 0; k < 3; k++) {
                    id = ARMY_MON(g_map_units[MAP_SIDE_PLAYER][MENU_NODE(base)->garrison[g->menu_slot]].data, hud_mon_order(g->menu_mon)).stats.skill[k].id;
                    if (id != 0xFF) {
                        if (TestBit(g->menu_flags, k)) {
                            d.a = g->menu_alpha_a;
                        } else {
                            d.a = 0;
                        }
                        ui_draw_icon(skill_icon(id), &d, (f32) (g->win_x + 0x18), (f32) (g->win_y + 0x18 + k * 0x1C), 24.0f, 24.0f);
                        hud_draw_msg_fit(g->win_x + 0x28, g->win_y + 0xC + k * 0x1C, 0xB, 0x18, &d, id + 0x552);
                    }
                    d.a = g->menu_alpha_a;
                }
                c.r = 0x80;
                c.g = 0x80;
                c.b = 0x80;
                hud_draw_msg_wrapped(g->win_x + 0x20, g->win_y + 0x7D, 1, 8, 0x16, &c, 0x93);
            } else if (g->phase == MAP_PHASE_BASE_SHOP || g->phase == MAP_PHASE_BASE_SHOP_ASK) {
                if (TestBit(g->menu_state, 21)) {
                    if (step_up_f32(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                        g->menu_state &= ~0x200000;
                    }
                    g->menu_alpha_b = 0;
                    WIN_FOLLOW_ANIM(g);
                } else {
                    g->menu_amount = g->gold;
                    for (k = 0; k < 3; k++) {
                        if (TestBit(g->menu_flags, k)) {
                            g->menu_amount = g->menu_amount - shop_price(MENU_NODE(&g_map_units[MAP_SIDE_BASES][g->menu_base]), k);
                        }
                    }
                    g->menu_sprite.image = asset_get_image(6, 0xA, 0);
                    g->menu_sprite.x = -320.0f + (f32) (g->win_x + 9);
                    g->menu_sprite.y = -240.0f + (f32) (g->win_y + 9);
                    g->menu_sprite.w = 56.0f;
                    g->menu_sprite.h = 56.0f;
                    g->menu_sprite.color[3] = g->menu_alpha_b;
                    hud_draw_sprite(&g->menu_sprite);
                    ui_draw_frame_alpha(2, (f32) (g->win_x + 5), (f32) (g->win_y + 5), 64.0f, 64.0f, g->menu_alpha_b);
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    c.a = g->menu_alpha_b;
                    hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 5, 1, 0xC, 0x14, &c, 0x592);
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x10;
                    c.a = g->menu_alpha_a;
                    if (g->phase == MAP_PHASE_BASE_SHOP) {
                        hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x59D);
                    } else if (g->phase == MAP_PHASE_BASE_SHOP_ASK) {
                        hud_draw_msg_value(g->win_x + 0x47, g->win_y + 0x1A, 0x14, &c, 0x59F, g->gold - g->menu_amount, 0x5A0);
                        hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x2F, 2, 0xC, 0x14, &c, 0x5A1);
                    }
                    for (k = 0; k < 3; k++) {
                        if (MENU_NODE(base)->shop[k].skill != 0xFF) {
                            if (TestBit(g->menu_flags, k)) {
                                d.r = 0x40;
                                d.g = 0x80;
                                d.b = 0x40;
                            } else if (map_shop_affordable(k) == 0) {
                                d.r = d.g = d.b = 0x40;
                            } else {
                                d.r = d.g = d.b = 0x80;
                            }
                            ui_draw_icon(skill_icon(MENU_NODE(base)->shop[k].skill), &d, (f32) (g->win_x + 0x14),
                                        (f32) (g->win_y + 0x51 + k * 0x1C), 24.0f, 24.0f);
                            hud_draw_msg_fit(g->win_x + 0x24, g->win_y + 0x45 + k * 0x1C, 9, 0x18, &d,
                                        MENU_NODE(base)->shop[k].skill + 0x552);
                            MAP_NUM_C(0, (f32) (g->win_x + 0xFC), (f32) (g->win_y + 0x4B + k * 0x1C), 18.0f, 18.0f, 4.0f, &d, "%4d", shop_price(MENU_NODE(&g_map_units[MAP_SIDE_BASES][g->menu_base]), k));
                            d.r = d.g = d.b = 0x80;
                        }
                    }
                }
            } else if (g->phase == MAP_PHASE_BASE_SHOP_DONE) {
                d.r = d.g = d.b = 0x80;
                for (k = 0; k < 3; k++) {
                    if (MENU_NODE(base)->shop[k].skill != 0xFF) {
                        if (TestBit(g->menu_flags, k)) {
                            d.a = g->menu_alpha_a;
                        } else {
                            d.a = 0;
                        }
                        ui_draw_icon(skill_icon(MENU_NODE(base)->shop[k].skill), &d, (f32) (g->win_x + 0x18),
                                    (f32) (g->win_y + 0x18 + k * 0x1C), 24.0f, 24.0f);
                        hud_draw_msg_fit(g->win_x + 0x28, g->win_y + 0xC + k * 0x1C, 9, 0x18, &d, MENU_NODE(base)->shop[k].skill + 0x552);
                    }
                    d.a = g->menu_alpha_a;
                }
                hud_draw_msg_wrapped(g->win_x + 0x85, g->win_y + 0x75, 1, 8, 0x16, &c, 0x5BA);
            } else {
                if ((u32) (g->phase - MAP_PHASE_BASE_HEAL_UNIT) <= 1U || g->phase == MAP_PHASE_BASE_HEAL_ASK) {
                    total = 0;
                    shown = 0;
                    if (TestBit(g->menu_state, 21)) {
                        if (step_up_f32(&g->win_anim_x, 320.0f, 36.8f) == 0) {
                            g->menu_state &= ~0x200000;
                        }
                        g->menu_alpha_b = 0;
                        WIN_FOLLOW_ANIM(g);
                    } else {
                        g->menu_amount = g->gold;
                        for (k = 0; k < 3; k++) {
                            if (TestBit(g->menu_flags, k)) {
                                missing = missing_hp(k);
                                shown++;
                                g->menu_amount = g->menu_amount - missing;
                                total += missing;
                            }
                        }
                        g->menu_sprite.image = asset_get_image(6, 0xE, 0);
                        g->menu_sprite.x = -320.0f + (f32) (g->win_x + 9);
                        g->menu_sprite.y = -240.0f + (f32) (g->win_y + 9);
                        g->menu_sprite.w = 56.0f;
                        g->menu_sprite.h = 56.0f;
                        g->menu_sprite.color[3] = g->menu_alpha_b;
                        hud_draw_sprite(&g->menu_sprite);
                        ui_draw_frame_alpha(2, (f32) (g->win_x + 5), (f32) (g->win_y + 5), 64.0f, 64.0f, g->menu_alpha_b);
                        c.r = 0x80;
                        c.g = 0x80;
                        c.b = 0x80;
                        c.a = g->menu_alpha_b;
                        hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 5, 1, 0xC, 0x14, &c, 0x597);
                        c.r = 0x10;
                        c.g = 0x80;
                        c.b = 0x80;
                        c.a = g->menu_alpha_a;
                        if (g->phase == MAP_PHASE_BASE_HEAL_UNIT) {
                            hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A4);
                        } else if (g->phase == MAP_PHASE_BASE_HEAL_MONSTER) {
                            hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x1A, 2, 0xC, 0x14, &c, 0x5A5);
                        } else if (g->phase == MAP_PHASE_BASE_HEAL_ASK) {
                            hud_draw_msg_value(g->win_x + 0x47, g->win_y + 0x1A, 0x14, &c, 0x59F, g->gold - g->menu_amount, 0x5A0);
                            hud_draw_msg_wrapped(g->win_x + 0x47, g->win_y + 0x2F, 2, 0xC, 0x14, &c, 0x5A1);
                        }
                    }
                    d.r = d.g = d.b = 0x80;
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    d.a = c.a = g->menu_alpha_a;
                    hud_draw_msg_value(g->win_x + 0x20, g->win_y + 0x49, 0x16, &c, 0x94, shown, 0x95);
                    hud_draw_msg_value(g->win_x + 0x20, g->win_y + 0x63, 0x16, &c, 0x96, total, 0x97);
                    hud_draw_msg_value(g->win_x + 0x20, g->win_y + 0x7D, 0x16, &c, 0x98, g->gold - g->menu_amount, 0x99);
                } else if (g->phase == MAP_PHASE_BASE_HEAL_DONE) {
                    d.r = d.g = d.b = 0x80;
                    for (k = 0; k < 3; k++) {
                        if (TestBit(g->menu_flags, k)) {
                            v = ARMY_MON(g_map_units[MAP_SIDE_PLAYER][MENU_NODE(&g_map_units[MAP_SIDE_BASES][g->menu_base])->garrison[g->menu_slot]].data, hud_mon_order(k)).id;
                            d.a = g->menu_alpha_a;
                        } else {
                            v = 0;
                            d.a = 0;
                        }
                        hud_draw_msg_fit(g->win_x + 0xC, g->win_y + 0xC + k * 0x1C, 0xC, 0x18, &d, MON_MSG(v, v + 0xB7));
                        d.a = g->menu_alpha_a;
                    }
                    c.r = 0x80;
                    c.g = 0x80;
                    c.b = 0x80;
                    hud_draw_msg_wrapped(g->win_x + 0x20, g->win_y + 0x7D, 1, 8, 0x16, &c, 0x9A);
                }
            }
        }
    }
    /* The card count box (trader) and the gold box (the commands that cost gold), faded in away from the top phase. */
    if (g->menu_kind == BASE_MENU_TRADER) {
        ui_draw_frame_alpha(1, 304.0f, (f32) (g->win_y + 0xA4), 160.0f, 48.0f, g->menu_alpha_d);
        ui_draw_icon_alpha(0x41, 328.0f, (f32) (g->win_y + 0xBC), 32.0f, 32.0f, g->menu_alpha_d);
        c.r = 0x80;
        c.g = 0x80;
        c.b = 0x10;
        c.a = g->menu_alpha_d;
        MAP_NUM_C(0, 348.0f, (f32) (g->win_y + 0xB0), 24.0f, 24.0f, 6.0f, &c, "%3d", skill_card_count());
        MAP_NUM_A(0, 402.0f, (f32) (g->win_y + 0xB4), 18.0f, 18.0f, 6.0f, g->menu_alpha_d, "/512");
    }
    if (g->phase == MAP_PHASE_TOP) {
        step_down_u8(&g->menu_alpha_d, 0, 0x10);
    } else {
        step_up_u8(&g->menu_alpha_d, 0x80, 0x10);
    }
    if (g->menu_kind == BASE_MENU_EQUIPMENT || (u8) (g->menu_kind - BASE_MENU_REPLENISH) <= 1 || g->menu_kind == BASE_MENU_HEALING) {
        ui_draw_frame_alpha(1, 464.0f, (f32) (g->win_y + 0xA4), 160.0f, 48.0f, g->menu_alpha_c);
        ui_draw_icon_alpha(0x49, 488.0f, (f32) (g->win_y + 0xBC), 32.0f, 32.0f, g->menu_alpha_c);
        gold = g->gold;
        if (gold < 100000) {
            MAP_NUM_A(0, 512.0f, (f32) (g->win_y + 0xB0), 24.0f, 24.0f, 6.0f, g->menu_alpha_c, "%5d", gold);
        } else {
            v = gold;
            k = 0;
            while (v > 9) {
                k++;
                v = v / 10;
            }
            MAP_NUM_A(0, 512.0f, (f32) (g->win_y + 0xB0), (f32) ((k * 6 + 0x60) / (k + 1)), 24.0f, 6.0f, g->menu_alpha_c, "%d", gold);
        }
    }
    if (g->phase == MAP_PHASE_TOP) {
        step_down_u8(&g->menu_alpha_c, 0, 0x10);
    } else {
        step_up_u8(&g->menu_alpha_c, 0x80, 0x10);
    }
    if (TestBit(g->menu_state, 21) == 0) {
        step_up_u8(&g->menu_alpha_a, 0x80, 0x10);
        step_up_u8(&g->menu_alpha_b, 0x80, 0x10);
    }
}

/* Returns 1 when the facility under the build cursor (menu_slot + 1) is not already in one of the base's slots and the gold covers
 * its price. */
int map_facility_affordable(void)
{
    MapScene* g = &g_map;
    MapNode* node;

    node = (MapNode*) g_map_units[MAP_SIDE_BASES][g->menu_base].data;
    if (node->facility_a != g->menu_slot + 1 && node->facility_b != g->menu_slot + 1) {
        if (facility_price() <= g->gold) {
            return 1;
        }
    }
    return 0;
}

/* Returns 1 when skill card `slot` of monster `mon` of player unit `unit` can be used on the map: an item card (category 1 or 3)
 * with uses left. */
int map_item_usable(u8 unit, u8 mon, u8 slot)
{
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;

    u = &g_map_units[MAP_SIDE_PLAYER][unit];
    if (u != NULL) {
        m = &((ArmySlot*) u->data)->monster[hud_mon_order(mon)];
        if (m != NULL) {
            sk = skill_def_get(m->stats.skill[slot].id);
            if (sk != NULL && (sk->category == 1 || sk->category == 3) && m->stats.skill[slot].uses != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Returns how a map card picks its target, from its target mode: 1 one monster, 2 the whole team, 3 mode 2 (revive cards);
 * 0 for no card. */
int map_item_use(u8 unit, u8 mon, u8 slot)
{
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;

    u = &g_map_units[MAP_SIDE_PLAYER][unit];
    if (u != NULL && (m = &((ArmySlot*) u->data)->monster[hud_mon_order(mon)]) != NULL
        && (sk = skill_def_get(m->stats.skill[slot].id)) != NULL) {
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

/* Uses skill card `slot` of monster `mon` of player unit `unit` on monster `target`, or on all three: a heal adds value percent of
 * the maximum HP to living monsters, a revive brings a beaten monster back at half. Spends one use and returns 1 (one target) or
 * 2 (all), 0 when nothing happened. */
int map_item_apply(u8 unit, u8 mon, u8 slot, u8 target)
{
    MapUnit* u;
    ArmySlotMonster* m;
    ArmySlotMonster* t;
    const SkillDef* sk;
    int i;

    u = &g_map_units[MAP_SIDE_PLAYER][unit];
    if (u != NULL && (m = &((ArmySlot*) u->data)->monster[hud_mon_order(mon)]) != NULL
        && (sk = skill_def_get(m->stats.skill[slot].id)) != NULL) {
        switch (sk->effect) {
        case 0:
            if (sk->target_mode == 0) {
                t = &((ArmySlot*) u->data)->monster[hud_mon_order(target)];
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
                    t = &((ArmySlot*) u->data)->monster[hud_mon_order(i)];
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
            t = &((ArmySlot*) u->data)->monster[hud_mon_order(target)];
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

/* REPLENISH: returns 1 when card `slot` of the selected garrison monster has uses missing and the refill price for them fits in
 * menu_amount (the gold not yet spent on marked rows). */
int map_refill_affordable(u8 slot)
{
    MapScene* g = &g_map;
    MapUnit* base;
    MapNode* node;
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;
    u8 missing;
    u16 cost;

    base = &g_map_units[MAP_SIDE_BASES][g->menu_base];
    if (base != NULL && (node = base->data, u = &g_map_units[node->owner][node->garrison[g->menu_slot]], u != NULL)
        && (m = &((ArmySlot*) u->data)->monster[hud_mon_order(g->menu_mon)], m != NULL)
        && (sk = skill_def_get(m->stats.skill[slot].id), sk != NULL)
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

/* TRADER: returns 1 when shop row `slot`'s price fits in menu_amount and the card box (512) has room for it beside the rows already
 * marked. */
int map_shop_affordable(u8 slot)
{
    MapScene* g = &g_map;
    MapNode* node;
    int free_slots;
    int a;
    int b;
    int c;
    u16 price;

    a = TestBit(g->menu_flags, 1);
    b = TestBit(g->menu_flags, 0);
    c = TestBit(g->menu_flags, 2);
    free_slots = 0x200 - (b + a + c);
    node = (MapNode*) g_map_units[MAP_SIDE_BASES][g->menu_base].data;
    price = shop_price(node, slot);
    if (price <= g->menu_amount && skill_card_count() < free_slots) {
        return 1;
    }
    return 0;
}

/* HEALING: returns 1 when monster `mon` of the selected garrison unit is missing HP and one gold a missing point fits in menu_amount. */
int map_heal_affordable(u8 mon)
{
    MapScene* g = &g_map;
    MapNode* node;
    void** pdata;
    HudMonView* m;
    int hp_max;
    int missing;

    node = (MapNode*) g_map_units[MAP_SIDE_BASES][g->menu_base].data;
    pdata = (void**) ((u8*) &g_map_units[MAP_SIDE_PLAYER][0].data + node->garrison[g->menu_slot] * sizeof(MapUnit));
    m = (HudMonView*) ((u8*) *pdata + hud_mon_order(mon) * sizeof(ArmySlotMonster));
    hp_max = m->m.stats.hp_max;
    m = (HudMonView*) ((u8*) *pdata + hud_mon_order(mon) * sizeof(ArmySlotMonster));
    missing = hp_max - m->m.stats.hp;
    if (missing != 0 && missing <= g->menu_amount) {
        return 1;
    }
    return 0;
}

/* Glides a cursor frame from its start rectangle (i values) to its target (j values) by a fifth of the distance a frame. Returns
 * nonzero while any edge is still moving. */
int map_frame_step(HudFrame* frame)
{
    int n;
    f32 dx;
    f32 dy;
    f32 dw;
    f32 dh;

    n = 0;
    dx = (f32) (frame->jx - frame->ix);
    dy = (f32) (frame->jy - frame->iy);
    dw = (f32) (frame->jw - frame->iw);
    dh = (f32) (frame->jh - frame->ih);
    if (dx > 0.0f) {
        if (step_up_f32(&frame->x, -320.0f + (f32) frame->jx, dx / 5.0f) == 0) {
            n = 1;
        }
    } else if (dx < 0.0f) {
        if (step_down_f32(&frame->x, -320.0f + (f32) frame->jx, -dx / 5.0f) == 0) {
            n = 1;
        }
    } else {
        n = 1;
    }
    if (dy > 0.0f) {
        if (step_up_f32(&frame->y, -240.0f + (f32) frame->jy, dy / 5.0f) == 0) {
            n += 1;
        }
    } else if (dy < 0.0f) {
        if (step_down_f32(&frame->y, -240.0f + (f32) frame->jy, -dy / 5.0f) == 0) {
            n += 1;
        }
    } else {
        n += 1;
    }
    if (dw > 0.0f) {
        if (step_up_f32(&frame->w, (f32) frame->jw, dw / 5.0f) == 0) {
            n += 1;
        }
    } else if (dw < 0.0f) {
        if (step_down_f32(&frame->w, (f32) frame->jw, -dw / 5.0f) == 0) {
            n += 1;
        }
    } else {
        n += 1;
    }
    if (dh > 0.0f) {
        if (step_up_f32(&frame->h, (f32) frame->jh, dh / 5.0f) == 0) {
            n += 1;
        }
    } else if (dh < 0.0f) {
        if (step_down_f32(&frame->h, (f32) frame->jh, -dh / 5.0f) == 0) {
            n += 1;
        }
    } else {
        n += 1;
    }
    return n != 4;
}

/* Sets up the engagement overlay's sprites at map entry, all transparent: the slanted band (sprite 4) and the green player
 * and red enemy panels (sprites 0-3). */
void map_engage_init(void)
{
    MapScene* g = &g_map;
    TplDescriptor* im;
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
    g_map.sprite[4].s.image = asset_get_image(0, 0, 7);
    im = g_map.sprite[4].s.image;
    fw = (f32) im->image->width;
    fh = (f32) im->image->height;
    g_map.sprite[4].s.u0 = 0.0f;
    g_map.sprite[4].s.v0 = 176.0f / fh;
    g_map.sprite[4].s.u1 = 47.0f / fw;
    g_map.sprite[4].s.color[0] = 0x80;
    g_map.sprite[4].s.color[1] = 0x80;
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

/* A unit step is blocked when the ground there is a wall cell (terrain 0x63), when it would leave the map (the unit is then reset), or
 * when it would overlap another live unit of the same group. */
static int move_blocked(MapUnit* unit, int slot, int side, s32 self)
{
    MapScene* g = &g_map;
    int n;
    int j;

    if (side == MAP_SIDE_PLAYER) {
        n = g->player_units;
    } else if (side == MAP_SIDE_ENEMY) {
        n = g->enemy_units;
    }
    if (map_terrain_at((Vec*) &unit->x) == 0x63) {
        return 1;
    }
    if (bounds_fail(side, self)) {
        return 1;
    }
    for (j = 0; j < n; j++) {
        if (!TestBit(g_map_units[side][j].flags, MAPUNIT_DEFEATED) && TestBit(g_map_units[side][j].flags, MAPUNIT_ACTIVE) && j != self
            && vec_circles_touch((Vec*) &unit->x, (Vec*) &g_map_units[side][j].x, 1.2f * unit->radius, 1.2f * g_map_units[side][j].radius) != 0) {
            return 1;
        }
    }
    return 0;
}

/* After the battle of an engagement when the option byte is 0 (mode type 0, map_engage_step from frame 110): every unit pushed
 * aside steps toward its push target; a step onto a wall cell (terrain 0x63) is undone and ends the push. */
static void push_step(void)
{
    MapScene* g = &g_map;
    Vec save;
    MapUnit* p;
    u8 t;
    int grp;
    int i;
    int count;

    for (grp = 0; grp < 2; grp++) {
        if (grp == 0) {
            count = g->player_units;
        } else if (grp == 1) {
            count = g->enemy_units;
        }
        for (i = 0; i < count; i++) {
            p = &g_map_units[grp][i];
            if (p->push_timer != 0) {
                save = *(Vec*) &p->x;
                vec_step_toward((Vec*) &p->x, (Vec*) &p->push_x, &p->push_timer);
                t = map_terrain_at((Vec*) &p->x);
                if (t != 0x63) {
                    p->terrain = t;
                    p->y = p->y + p->y_offset;
                    model_set_pos(grp * 8 + i, (Vec*) &p->x);
                    p->flags |= 1 << MAPUNIT_REAIM;
                } else {
                    *(Vec*) &p->x = save;
                    p->push_timer = 0;
                }
            }
        }
    }
}

/* The engagement and post-battle step, every frame from map_update while the map is in mode 9. Runs the battle intro, asks for the
 * battle at frame 90 (flags bit 10), and after the battle (frame 110) removes beaten units, hands over a base whose garrison is gone,
 * and moves the units apart: map_push_units_apart when the option byte (fn_800A6D40) is 0, else the two units back off from each
 * other. Returns 1 when it puts the map back into play. */
int map_engage_step(void)
{
    MapScene* g = &g_map;
    GXColor colors[3] = { { 0x10, 0x80, 0x10, 0x20 }, { 0x80, 0x10, 0x10, 0x20 }, { 0x80, 0x60, 0x10, 0x20 } };
    Vec tmp;
    MapUnit* a;
    MapUnit* b;
    MapNode* node;
    ArmySlot* sa;
    u8 mode_type;
    int grp;
    int i;
    int count;

    mode_type = fn_800A6D40();
    if (g->mode == MAPMODE_ENGAGE) {
        if (g->engage_frame == 5) {
            battle_side_set_army_slot(0, g->sel_player);
            battle_side_set_army_slot(1, g->sel_enemy);
            battle_intro_reset(0);
            snd_play(SE_BATTLE_START);
        }
        if (g->engage_frame >= 5) {
            battle_intro_update();
        }
        if (g->sel_player != 0xFF) {
            a = &g_map_units[MAP_SIDE_PLAYER][g->sel_player];
        }
        if (g->sel_enemy != 0xFF) {
            b = &g_map_units[MAP_SIDE_ENEMY][g->sel_enemy];
        }
        vec_step_toward((Vec*) &g_map_camera.focus[0], (Vec*) &g->battle_pos[0], (s32*) &g_map_camera.timer);
        if (g->engage_frame == 0x5A) {
            g->flags |= MAPFLAG_BATTLE_NEXT;
        }
        /* Frame 110, back from the battle: a unit whose three monsters are beaten leaves its base (an emptied base changes owner) and
         * waits to respawn. */
        if (g->engage_frame == 0x6E && (sa = (ArmySlot*) a->data) != NULL && b->data != NULL) {
            if (g->sel_player < g->player_units && SLOT_DEAD(sa)) {
                if (TestBit(a->flags, 0) == 0) {
                    BASE_NODE(a)->garrison[BASE_NODE(a)->garrison_count - 1] = 0xFF;
                    BASE_NODE(a)->garrison_count--;
                    node = BASE_NODE(a);
                    if (node->garrison_count == 0) {
                        node->owner = MAP_OWNER_ENEMY;
                        g_map_units[MAP_SIDE_BASES][a->base].ring_color = colors[1];
                        map_unit_enter_base(1, g->sel_enemy);
                        map_base_event(1, a->base);
                    }
                    a->base = 0xFF;
                }
                a->flags &= ~1;
                a->flags &= ~2;
                a->flags |= 0x10;
                a->respawn_timer = 0x2328;
                model_set_visible(g->sel_player, 0);
                g->retreat_a_timer = 0;
            }
            if (g->sel_enemy < g->enemy_units) {
                if (SLOT_DEAD((ArmySlot*) b->data)) {
                    if (TestBit(b->flags, 0) == 0) {
                        BASE_NODE(b)->garrison[BASE_NODE(b)->garrison_count - 1] = 0xFF;
                        BASE_NODE(b)->garrison_count--;
                        node = BASE_NODE(b);
                        if (node->garrison_count == 0) {
                            node->owner = MAP_OWNER_PLAYER;
                            g_map_units[MAP_SIDE_BASES][b->base].ring_color = colors[0];
                            map_unit_enter_base(0, g->sel_player);
                            map_base_event(0, b->base);
                        }
                        b->base = 0xFF;
                    }
                    b->flags &= ~1;
                    b->flags &= ~2;
                    b->flags |= 0x10;
                    b->respawn_timer = 0x2328;
                    model_set_visible(g->sel_enemy + 8, 0);
                    g->retreat_b_timer = 0;
                }
            } else if (g->sel_enemy >= g->enemy_units) {
                if (SLOT_DEAD((ArmySlot*) b->data)) {
                    b->flags |= 0x10;
                    g->retreat_b_timer = 0;
                }
            }
            /* Then the survivors are pushed apart or set to back off (150-frame timer). */
            if (mode_type == 0) {
                map_push_units_apart();
            } else {
                if (TestBit(a->flags, 0) != 0) {
                    if (battle_get_winner() != 0 || g->sel_node != 0xFF) {
                        g->retreat_a.x = a->x + (a->x - b->x);
                        g->retreat_a.z = a->z + (a->z - b->z);
                        map_terrain_at(&g->retreat_a);
                        a->timer = 0x96;
                        g->retreat_a_timer = 10;
                        a->flags &= ~(1 << MAPUNIT_AT_BASE);
                        a->base = 0xFF;
                    } else {
                        g->retreat_a_timer = 0;
                        a->timer = 0;
                    }
                }
                if (TestBit(b->flags, 0) != 0) {
                    if (battle_get_winner() != 1 || g->sel_node != 0xFF) {
                        g->retreat_b.x = b->x + (b->x - a->x);
                        g->retreat_b.z = b->z + (b->z - a->z);
                        map_terrain_at(&g->retreat_b);
                        b->timer = 0x96;
                        g->retreat_b_timer = 10;
                        b->flags &= ~(1 << MAPUNIT_AT_BASE);
                        b->base = 0xFF;
                    } else {
                        g->retreat_b_timer = 0;
                        b->timer = 0;
                    }
                }
            }
        }
        /* From frame 110: step the push or the back-off; a step into another unit, a wall cell or the border ends it. */
        if (g->engage_frame >= 0x6E) {
            if (mode_type == 0) {
                push_step();
            } else {
                if (g->retreat_a_timer != 0) {
                    tmp = *(Vec*) &a->x;
                    vec_step_toward(&tmp, &g->retreat_a, &g->retreat_a_timer);
                    for (grp = 0; grp < 3; grp++) {
                        if (grp == 0) {
                            count = g->player_units;
                        } else if (grp == 1) {
                            count = g->enemy_units;
                        } else {
                            count = g->node_count;
                        }
                        for (i = 0; i < count; i++) {
                            if (TestBit(g_map_units[grp][i].flags, MAPUNIT_ACTIVE) && (grp != 0 || i != g->sel_player)
                                && (g->sel_node != 0xFF || grp != 1 || i != g->sel_enemy) && (grp != 2 || i != g->sel_node)
                                && vec_circles_touch(&tmp, (Vec*) &g_map_units[grp][i].x, a->radius, 1.2f * g_map_units[grp][i].radius)) {
                                g->retreat_a_timer = 0;
                                goto done_a;
                            }
                        }
                    }
                    if (map_terrain_at(&tmp) == 0x63 || bounds_fail(0, g->sel_player) != 0) {
                        g->retreat_a_timer = 0;
                    } else {
                        *(Vec*) &a->x = tmp;
                        a->terrain = map_terrain_at((Vec*) &a->x);
                        a->y = a->y + a->y_offset;
                        model_set_pos(g->sel_player, (Vec*) &a->x);
                        a->flags |= 1 << MAPUNIT_REAIM;
                    }
                }
            done_a:
                if (g->retreat_b_timer != 0) {
                    tmp = *(Vec*) &b->x;
                    vec_step_toward(&tmp, &g->retreat_b, &g->retreat_b_timer);
                    for (grp = 0; grp < 3; grp++) {
                        if (grp == 0) {
                            count = g->player_units;
                        } else if (grp == 1) {
                            count = g->enemy_units;
                        } else {
                            count = g->node_count;
                        }
                        for (i = 0; i < count; i++) {
                            if (TestBit(g_map_units[grp][i].flags, MAPUNIT_ACTIVE) && (g->sel_node != 0xFF || grp != 0 || i != g->sel_player)
                                && (grp != 1 || i != g->sel_enemy) && (grp != 2 || i != g->sel_node)
                                && vec_circles_touch(&tmp, (Vec*) &g_map_units[grp][i].x, b->radius, 1.2f * g_map_units[grp][i].radius)) {
                                g->retreat_b_timer = 0;
                                goto done_b;
                            }
                        }
                    }
                    if (map_terrain_at(&tmp) == 0x63 || bounds_fail(1, g->sel_enemy) != 0) {
                        g->retreat_b_timer = 0;
                    } else {
                        *(Vec*) &b->x = tmp;
                        b->terrain = map_terrain_at((Vec*) &b->x);
                        b->y = b->y + b->y_offset;
                        model_set_pos(g->sel_enemy + 8, (Vec*) &b->x);
                        b->flags |= 1 << MAPUNIT_REAIM;
                    }
                }
            }
        }
    done_b:
        /* The end (frame 120, or once both back-offs ended): units walk on and the map returns to play. */
        if ((mode_type == 0 && g->engage_frame == 0x78)
            || (mode_type == 1
                && (g->engage_frame == 0x78 || (g->engage_frame >= 0x6E && g->retreat_a_timer == 0 && g->retreat_b_timer == 0)))) {
            if (g->sel_player < g->player_units) {
                a->flags |= 2;
                model_play_set(g->sel_player, 4);
                model_set_default_set(g->sel_player, 4);
            }
            if (g->sel_enemy < g->enemy_units) {
                b->flags |= 2;
                model_play_set(g->sel_enemy + 8, 4);
                model_set_default_set(g->sel_enemy + 8, 4);
            }
            g->sel_player = 0xFF;
            g->sel_enemy = 0xFF;
            g->sel_node = 0xFF;
            g->mode = MAPMODE_PLAY;
            g->engage_frame = 0;
            return 1;
        }
        if (TestBit(g->flags, MAPBIT_ENGAGE_BLOCK) == 0) {
            g->engage_frame++;
        }
    }
    return 0;
}

/* The build timer bar of a facility cell (base status window and base menu): 72 units long for a full hour (3600 frames). */
static void timer_bar(int x, int off, int y, u16 timer, u8 alpha)
{
    HubBar bar;
    int k;

    bar.flags = 0x180000;
    bar.draw_count = 0;
    bar.blend = 0;
    bar.c[0][0] = bar.c[1][0] = 0x20;
    bar.c[2][0] = bar.c[3][0] = 0x80;
    for (k = 0; k < 4; k++) {
        bar.c[k][2] = bar.c[k][1] = 0;
        bar.c[k][3] = alpha;
        bar.v[k].x = bar.v[k].y = 0.0f;
    }
    bar.v[0].y = bar.v[1].y = 4.0f + (-240.0f + (f32) (y + 0x1A2));
    bar.v[2].y = bar.v[3].y = 4.0f + bar.v[0].y;
    if (timer <= 0xE10) {
        f32 len = 72.0f * ((f32) (0xE10 - timer) / 3600.0f);
        bar.v[0].x = bar.v[3].x = 4.0f + (-320.0f + (f32) (x + 0xD + off));
        bar.v[1].x = bar.v[2].x = bar.v[0].x + len;
        if (len > 0.0f) {
            hud_draw_bar(&bar, NULL);
        }
    }
    ui_draw_frame_alpha(2, (f32) (x + 0xD + off), (f32) (y + 0x1A2), 80.0f, 16.0f, alpha);
}

/* Sets the five corner points (closed outline) of a rectangle. */
static void set_box(Vec* pts, f32 x0, f32 x1, f32 y0, f32 y1)
{
    pts[0].x = x0;
    pts[1].x = x1;
    pts[2].x = x1;
    pts[3].x = x0;
    pts[4].x = x0;
    pts[0].y = y0;
    pts[1].y = y0;
    pts[2].y = y1;
    pts[3].y = y1;
    pts[4].y = y0;
}

/* The engagement overlay (map mode 9): the screen frame and, during the approach, the battle start flash. */
static void engage_overlay(void)
{
    MapScene* g = &g_map;
    GXColor c = { 0x80, 0x80, 0x80, 0x80 };
    GXColor c2 = { 0x10, 0x80, 0x10, 0x80 };
    GXColor shadow = { 0, 0, 0x30, 0x80 };

    if (g->mode == MAPMODE_ENGAGE) {
        hud_draw_tint(&c);
        if (g->engage_frame >= 6 && g->engage_frame < 0x5C) {
            battle_intro_draw();
        }
    }
}

/* Draws the three bottom plates (messages 0xA6-0xA8 with their icons) and fades each in or out by the map mode and phase; all
 * three fade out while flags bit 0 holds the map. */
void map_draw_gauges(void)
{
    MapScene* g = &g_map;
    GXColor c = { 0x80, 0x80, 0x80, 0 };

    c.a = g->gauge[0];
    ui_draw_frame_alpha(1, 86.0f, 416.0f, 144.0f, 48.0f, g->gauge[0]);
    hud_draw_msg_centered(0xAE, 0x1A8, 3, 0x1E, &c, 0xA6);
    ui_draw_icon_alpha(7, 110.0f, 440.0f, 32.0f, 32.0f, g->gauge[0]);
    c.a = g_map.gauge[1];
    ui_draw_frame_alpha(1, 246.0f, 416.0f, 144.0f, 48.0f, g_map.gauge[1]);
    hud_draw_msg_centered(0x14E, 0x1A8, 3, 0x1E, &c, 0xA7);
    ui_draw_icon_alpha(9, 270.0f, 440.0f, 32.0f, 32.0f, g_map.gauge[1]);
    c.a = g_map.gauge[2];
    ui_draw_frame_alpha(1, 406.0f, 416.0f, 144.0f, 48.0f, g_map.gauge[2]);
    hud_draw_msg_centered(0x1EE, 0x1A8, 3, 0x1E, &c, 0xA8);
    ui_draw_icon_alpha(8, 430.0f, 440.0f, 32.0f, 32.0f, g_map.gauge[2]);
    if (TestBit(g_map.flags, 0)) {
        step_down_u8(&g->gauge[0], 0, 0x10);
        step_down_u8(&g->gauge[1], 0, 0x10);
        step_down_u8(&g->gauge[2], 0, 0x10);
        return;
    }
    switch (g->mode) {
    case MAPMODE_PLAY:
        if (g->phase == MAP_PHASE_INFO) {
            step_down_u8(&g->gauge[0], 0, 0x10);
            step_down_u8(&g->gauge[1], 0, 0x10);
            step_down_u8(&g->gauge[2], 0, 0x10);
        } else if (g->phase < MAP_PHASE_INFO) {
            step_up_u8(&g->gauge[0], 0x80, 0x10);
            step_up_u8(&g->gauge[1], 0x80, 0x10);
            step_down_u8(&g->gauge[2], 0, 0x10);
        } else if (g->phase > MAP_PHASE_INFO) {
            step_down_u8(&g->gauge[0], 0, 0x10);
            step_down_u8(&g->gauge[1], 0, 0x10);
            step_up_u8(&g->gauge[2], 0x80, 0x10);
        }
        break;
    case MAPMODE_UNIT_LIST:
        step_down_u8(&g->gauge[0], 0, 0x10);
        step_down_u8(&g->gauge[1], 0, 0x10);
        step_up_u8(&g->gauge[2], 0x80, 0x10);
        break;
    case MAPMODE_BASE_MENU:
        if (g->phase == MAP_PHASE_BASE_TEAM_DEST) {
            step_up_u8(&g->gauge[0], 0x80, 0x10);
            step_up_u8(&g->gauge[1], 0x80, 0x10);
            step_down_u8(&g->gauge[2], 0, 0x10);
        } else {
            step_down_u8(&g->gauge[0], 0, 0x10);
            step_down_u8(&g->gauge[1], 0, 0x10);
            if (((MapNode*) g_map_units[MAP_SIDE_BASES][g->pick_unit].data)->owner != MAP_OWNER_PLAYER) {
                step_down_u8(&g->gauge[2], 0, 0x10);
            } else {
                step_up_u8(&g->gauge[2], 0x80, 0x10);
            }
        }
        break;
    case MAPMODE_INTRO:
    case MAPMODE_END:
    case MAPMODE_ENGAGE:
    case MAPMODE_DEBUG:
        step_down_u8(&g->gauge[0], 0, 0x10);
        step_down_u8(&g->gauge[1], 0, 0x10);
        step_down_u8(&g->gauge[2], 0, 0x10);
        break;
    }
}

/* Sets up spark emitter a (64 dim sparks, used on terrain 5) at map entry: random points on a circle of radius 10 on the ground,
 * each starting after a random delay of up to 7 frames. */
void map_spark_a_init(void)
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
        g_map.fx.spark_a_parts[i].pos.z = radius * math_sin(ang + GAME_ANGLE_HALF_PI);
        g_map.fx.spark_a_parts[i].pos.x = radius * math_sin(ang);
        g->fx.spark_a.color.a = 0;
        g_map.fx.spark_a_parts[i].alpha = 0;
        g_map.fx.spark_a_parts[i].pos.y = zero;
        g_map.fx.spark_a_parts[i].age = -(rand() % 8);
    }
}

/* Sets up spark emitter b (128 bright sparks, used on terrain 2 and 3) at map entry, the same way as emitter a. */
void map_spark_b_init(void)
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
        g_map.fx.spark_b_parts[i].pos.z = radius * math_sin(ang + GAME_ANGLE_HALF_PI);
        g_map.fx.spark_b_parts[i].pos.x = radius * math_sin(ang);
        g->fx.spark_b.color.a = 0;
        g_map.fx.spark_b_parts[i].alpha = 0;
        g_map.fx.spark_b_parts[i].pos.y = zero;
        g_map.fx.spark_b_parts[i].age = -(rand() % 8);
    }
}

/* Sets up spark emitter c (128 small sparks, used on terrain 1) at map entry: points on circles of radius 5 to 9 at height 20. */
void map_spark_c_init(void)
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
        g_map.fx.spark_c_parts[i].pos.z = (base_r + (f32) (i % 5)) * math_sin(ang + GAME_ANGLE_HALF_PI);
        g_map.fx.spark_c_parts[i].pos.x = (base_r + (f32) (i % 5)) * math_sin(ang);
        g->fx.spark_c.color.a = 0;
        g_map.fx.spark_c_parts[i].alpha = 0;
        g_map.fx.spark_c_parts[i].pos.y = height;
        g_map.fx.spark_c_parts[i].age = -(rand() % 8);
    }
}

/* Sets up the dust puff drawn under a unit that has stopped (map_fx_update): 64 billboards with random rotations. */
void map_dust_init(void)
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

/* Per-frame update of the four particle groups (map_update): rising sparks fade and respawn at the base, the ring sparks drift
 * outward and respawn on a circle, the dust motes turn. */
static void spark_a_update(void)
{
    MapScene* g = &g_map;
    int i;

    for (i = 0; i < g->fx.spark_a.count; i++) {
        if (g->fx.spark_a_parts[i].age > 0) {
            g->fx.spark_a_parts[i].pos.y += 0.4f;
            if (step_down_u8(&g->fx.spark_a_parts[i].alpha, 0, 1) == 0) {
                g->fx.spark_a_parts[i].pos.y = 0.0f;
                g->fx.spark_a_parts[i].age = -(rand() % 8);
                g->fx.spark_a_parts[i].alpha = g->fx.spark_a.color.a;
            }
        }
    }
}

/* Emitter b: like emitter a, fading four times as fast. */
static void spark_b_update(void)
{
    MapScene* g = &g_map;
    int i;

    for (i = 0; i < g->fx.spark_b.count; i++) {
        if (g->fx.spark_b_parts[i].age > 0) {
            g->fx.spark_b_parts[i].pos.y += 0.4f;
            if (step_down_u8(&g->fx.spark_b_parts[i].alpha, 0, 4) == 0) {
                g->fx.spark_b_parts[i].pos.y = 0.0f;
                g->fx.spark_b_parts[i].age = -(rand() % 8);
                g->fx.spark_b_parts[i].alpha = g->fx.spark_b.color.a;
            }
        }
    }
}

/* Emitter c: the sparks spread outward and upward and respawn on their circle when they have faded. */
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
            if (step_down_u8(&g->fx.spark_c_parts[k].alpha, 0, 8) == 0) {
                ang = rand() % 0x10000;
                ang *= 2;
                cz = math_sin(ang + 0x4000);
                rad = 5.0f + (f32) (k % 5);
                g->fx.spark_c_parts[k].pos.z = rad * cz;
                g->fx.spark_c_parts[k].pos.x = rad * math_sin(ang);
                g->fx.spark_c_parts[k].pos.y = 20.0f;
                g->fx.spark_c_parts[k].age = -(rand() % 8);
                g->fx.spark_c_parts[k].alpha = g->fx.spark_c.color.a;
            }
        }
    }
}

/* Turns every dust billboard a little each frame. */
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

/* Draws the ground effects of every unit from the 3D pass: the dust puff of a unit with no target (growing and fading), and
 * the spark emitter of the terrain under it, faded in through spark_alpha. Then ages every spark. */
void map_fx_update(void)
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
            if (TestBit(u->flags, MAPUNIT_TARGET) == 0) {
                g->fx.dust.rgba.a = u->dust_alpha;
                if (model_is_in_view(slot, NULL, NULL, 1.0f) != 0) {
                    hud_draw_billboards(&g->fx.dust, u->dust_xf.m);
                }
                step_up_f32(&u->dust_xf.scale.x, 3.0f, 0.2f);
                step_up_f32(&u->dust_xf.scale.y, 3.0f, 0.2f);
                step_up_f32(&u->dust_xf.scale.z, 3.0f, 0.2f);
                step_down_u8(&u->dust_alpha, 0, 2);
            } else {
                u->dust_xf.scale.x = 0.2f;
                u->dust_xf.scale.y = 0.2f;
                u->dust_xf.scale.z = 0.2f;
                u->dust_alpha = 0x30;
            }
            if (model_is_in_view(slot, NULL, NULL, 1.0f) != 0) {
                if (u->terrain == 5) {
                    step_up_u8(&u->spark_alpha, 0x20, 2);
                    g->fx.spark_a.color.a = u->spark_alpha;
                    hud_draw_sparks(&g->fx.spark_a, u->spark_xf.m);
                } else if (u->terrain == 2 || u->terrain == 3) {
                    step_up_u8(&u->spark_alpha, 0x80, 8);
                    g->fx.spark_b.color.a = u->spark_alpha;
                    hud_draw_sparks(&g->fx.spark_b, u->spark_xf.m);
                } else if (u->terrain == 1) {
                    step_up_u8(&u->spark_alpha, 0x80, 8);
                    g->fx.spark_c.color.a = u->spark_alpha;
                    hud_draw_sparks(&g->fx.spark_c, u->spark_xf.m);
                } else {
                    step_down_u8(&u->spark_alpha, 0, 8);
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

/* Placeholder: the original had a stripped function here whose literals -1440.0, 32.0 and the
 * signed int-to-float constant sit between map_push_units_apart's and map_fx_update's in .rodata. The map grid is 90 cells of 32 units from
 * -1440 (map_terrain_at is the inverse). Nothing calls it; the linker drops it.
 * Written this way to match the original build; see docs/hard-functions.md, map_dead_cell_pos. */
void map_dead_cell_pos(Vec* out, int gx, int gz)
{
    out->x = -1440.0f + 32.0f * (f32) gx;
    out->z = -1440.0f + 32.0f * (f32) gz;
}

/* Sets the push targets that separate the two units of an engagement after the battle (map_engage_step at frame 110 when the
 * option byte is 0; push_step then moves them). At a base the attacker is pushed out to the base's edge; in the field each unit
 * is pushed away from the other, and the larger one leads. Units the pushed one would land on are pushed on in a chain, and the
 * whole group is shifted off any base it would overlap. A moved unit that did not win gets the 150-frame timer. Always returns 0. */
int map_push_units_apart(void)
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
    int i0;
    int s1;
    MapUnit* a;
    f32 dx;
    MapUnit* cur;
    MapScene* g = &g_map;
    int i3;
    int i1;
    int n;
    MapUnit* o;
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
        a = &g_map_units[MAP_SIDE_PLAYER][g->sel_player];
    }
    if (g->sel_enemy != 0xFF) {
        b = &g_map_units[MAP_SIDE_ENEMY][g->sel_enemy];
    }
    /* At a base: only the attacking unit moves, out of the base's circle. */
    if (g->sel_node != 0xFF) {
        owner = ((MapNode*) g_map_units[MAP_SIDE_BASES][g->sel_node].data)->owner;
        switch (owner) {
        case MAP_OWNER_PLAYER:
            a = &g_map_units[MAP_SIDE_BASES][g->sel_node];
            dz = b->z - a->z;
            dx = b->x - a->x;
            len = sqrtf(dx * dx + dz * dz);
            b->push_z = (dz / len) * (2.0f * a->radius + b->radius) + a->z;
            b->push_x = (dx / len) * (2.0f * a->radius + b->radius) + a->x;
            clamp_push(b);
            map_terrain_at((Vec*) &b->push_x);
            b->flags |= 0x40000;
            b->push_timer = 10;
            if (battle_get_winner() == 1) {
                b->timer = 0;
            } else {
                b->timer = 0x96;
            }
            stack[0].side = MAP_SIDE_ENEMY;
            stack[0].idx = g->sel_enemy;
            break;
        case MAP_OWNER_ENEMY:
            b = &g_map_units[MAP_SIDE_BASES][g->sel_node];
            dz = a->z - b->z;
            dx = a->x - b->x;
            len = sqrtf(dx * dx + dz * dz);
            a->push_z = (dz / len) * (2.0f * b->radius + a->radius) + b->z;
            a->push_x = (dx / len) * (2.0f * b->radius + a->radius) + b->x;
            clamp_push(a);
            map_terrain_at((Vec*) &a->push_x);
            a->flags |= 0x40000;
            a->push_timer = 10;
            if (battle_get_winner() == 0) {
                a->timer = 0;
            } else {
                a->timer = 0x96;
            }
            stack[0].side = MAP_SIDE_PLAYER;
            stack[0].idx = g->sel_player;
            break;
        default:
            return 0;
        }
        printf("type %d\nb %x\np %f\ne %f\n", owner, g->sel_node, a->radius, b->radius);
    }
    /* In the field: both units move apart; the larger one starts the chain below (none when they are the same size). */
    if (g->sel_node == 0xFF) {
        dz = b->z - a->z;
        dx = b->x - a->x;
        len = sqrtf(dx * dx + dz * dz);
        a->push_z = 2.0f * (b->radius * (dz / len)) + a->z;
        a->push_x = 2.0f * (b->radius * (dx / len)) + a->x;
        map_terrain_at((Vec*) &a->push_x);
        a->flags |= 0x40000;
        a->push_timer = 10;
        if (battle_get_winner() == 0) {
            a->timer = 0;
        } else {
            a->timer = 0x96;
        }
        dz = a->z - b->z;
        dx = a->x - b->x;
        len = sqrtf(dx * dx + dz * dz);
        b->push_z = 2.0f * (a->radius * (dz / len)) + b->z;
        b->push_x = 2.0f * (a->radius * (dx / len)) + b->x;
        map_terrain_at((Vec*) &b->push_x);
        b->flags |= 0x40000;
        b->push_timer = 10;
        if (battle_get_winner() == 1) {
            b->timer = 0;
        } else {
            b->timer = 0x96;
        }
        if (a->radius != b->radius) {
            if (a->radius > b->radius) {
                stack[0].side = MAP_SIDE_PLAYER;
                stack[0].idx = g->sel_player;
            } else if (b->radius > a->radius) {
                stack[0].side = MAP_SIDE_ENEMY;
                stack[0].idx = g->sel_enemy;
            }
        } else {
            stack[0].idx = 0xFF;
            stack[0].side = 0xFF;
        }
    }
    if ((g->sel_node == 0xFF && a->radius != b->radius) || g->sel_node != 0xFF) {
        /* The chain: each unit the current one would land on is pushed beyond it, depth first on a 16-entry stack. */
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
                        && vec_circles_touch((Vec*) &cur->push_x, (Vec*) &g_map_units[s1][i1].x, cur->radius, g_map_units[s1][i1].radius)) {
                        dz = g_map_units[s1][i1].z - cur->push_z;
                        dx = g_map_units[s1][i1].x - cur->push_x;
                        len = sqrtf(dx * dx + dz * dz);
                        top[1].side = s1;
                        n++;
                        top[1].idx = i1;
                        top++;
                        g_map_units[s1][i1].push_z = (dz / len) * (cur->radius + g_map_units[s1][i1].radius) + cur->push_z;
                        g_map_units[s1][i1].push_x = (dx / len) * (cur->radius + g_map_units[s1][i1].radius) + cur->push_x;
                        g_map_units[s1][i1].flags |= 1 << MAPUNIT_PUSHED;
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
        /* Sum the overlap of every pushed unit with the bases (with development printfs) ... */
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
                        for (j = 0; j < g->node_count; j++) {
                            if (vec_circles_touch((Vec*) &g_map_units[s2][i2].push_x, (Vec*) &g_map_units[MAP_SIDE_BASES][j].x, g_map_units[s2][i2].radius, g_map_units[MAP_SIDE_BASES][j].radius)) {
                                dz = g_map_units[s2][i2].push_z - g_map_units[MAP_SIDE_BASES][j].z;
                                dx = g_map_units[s2][i2].push_x - g_map_units[MAP_SIDE_BASES][j].x;
                                len = sqrtf(dx * dx + dz * dz);
                                d.z = (dz / len) * (g_map_units[MAP_SIDE_BASES][j].radius + g_map_units[s2][i2].radius);
                                d.x = (dx / len) * (g_map_units[MAP_SIDE_BASES][j].radius + g_map_units[s2][i2].radius);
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
        /* ... and shift every pushed unit by that sum. */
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
                        map_terrain_at((Vec*) &o->push_x);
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
                g_map_units[s4][i4].flags &= ~(1 << MAPUNIT_PUSHED);
            }
        }
    }
    return 0;
}

/* Sends unit u to entry idx of the side array `side` (the bases for kind 2, the player units for kind 0): the target position,
 * and for a base its radius. The index is a byte: the callers pass int indices, which are cut to a byte only for the address. */
static void set_target(MapUnit* u, MapUnit* side, int kind, u8 idx)
{
    MapUnit* t = &side[idx];

    u->flags |= 1 << MAPUNIT_REAIM;
    u->target_x = t->x;
    u->target_z = t->z;
    u->target_group = kind;
    u->target_index = idx;
    if (u->target_group == 2) {
        u->target_radius = t->radius;
    } else {
        u->target_radius = 0.0f;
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

/* True when the unit stands outside the map (1408 minus its radius from the centre); it then loses its target and stands. Used by
 * the movement step and by the post-battle back-off. */
static int bounds_fail(int side, s32 unit)
{
    f32 lim = 1408.0f - g_map_units[side][unit].radius;
    if (g_map_units[side][unit].x > lim || g_map_units[side][unit].x < -lim || g_map_units[side][unit].z > lim || g_map_units[side][unit].z < -lim) {
        g_map_units[side][unit].flags &= ~(1 << MAPUNIT_TARGET);
        model_play_set(side * 8 + unit, 0);
        model_set_default_set(side * 8 + unit, 0);
        return 1;
    }
    return 0;
}

/* The price of the facility under the build cursor (menu_slot): the mission's price, three quarters when a marshal with ability 1
 * is in the base's garrison. */
static u16 facility_price(void)
{
    MapScene* g = &g_map;
    MapNode* node = MENU_NODE(&g_map_units[MAP_SIDE_BASES][g->menu_base]);
    int cheap = 0;
    int i;
    for (i = 0; i < node->garrison_count; i++) {
        if (((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][node->garrison[i]].data)->marshal_def->ability == 1) {
            cheap = 1;
            break;
        }
    }
    if (cheap) {
        return g->facility_price[g->menu_slot] * 3 / 4;
    }
    return g->facility_price[g->menu_slot];
}

/* The price of shop row `slot` of base `node`, three quarters when a marshal with ability 2 is in its garrison. */
static u16 shop_price(MapNode* node, u8 slot)
{
    int cheap = 0;
    int i;
    for (i = 0; i < node->garrison_count; i++) {
        if (((ArmySlot*) g_map_units[MAP_SIDE_PLAYER][node->garrison[i]].data)->marshal_def->ability == 2) {
            cheap = 1;
            break;
        }
    }
    if (cheap) {
        return node->shop[slot].price * 3 / 4;
    }
    return node->shop[slot].price;
}

/* The price to refill skill card `slot` of the selected garrison monster: the skill's refill price times the uses missing (0 when
 * none are). */
static u16 refill_cost(u8 slot)
{
    MapScene* g = &g_map;
    MapUnit* base = &g_map_units[MAP_SIDE_BASES][g->menu_base];
    MapNode* node;
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;
    u8 missing;
    u16 cost;

    if (base != NULL && (node = base->data, u = &g_map_units[node->owner][node->garrison[g->menu_slot]], u != NULL)
        && (m = &((ArmySlot*) u->data)->monster[hud_mon_order(g->menu_mon)], m != NULL)
        && (sk = skill_def_get(m->stats.skill[slot].id), sk != NULL)
        && (missing = sk->max_uses - m->stats.skill[slot].uses, missing != 0)) {
        cost = sk->refill_price * missing;
    } else {
        cost = 0;
    }
    return cost;
}

/* HP the garrisoned unit menu_slot's monster `mon` is missing (the heal price check of map_heal_affordable without the gold test). */
static int missing_hp(u8 mon)
{
    void** pdata;

    pdata = &g_map_units[MAP_SIDE_PLAYER][((MapNode*) g_map_units[MAP_SIDE_BASES][g_map.menu_base].data)->garrison[g_map.menu_slot]].data;
    return ARMY_MON(*pdata, hud_mon_order(mon)).stats.hp_max - ARMY_MON(*pdata, hud_mon_order(mon)).stats.hp;
}

/* Refills skill card `slot` of the monster the base menu has selected (unit menu_slot of `base`, monster menu_mon). */
static void refill_uses(u8 slot)
{
    MapScene* g = &g_map;
    MapUnit* base = &g_map_units[MAP_SIDE_BASES][g->menu_base];
    MapNode* node;
    MapUnit* u;
    ArmySlotMonster* m;
    const SkillDef* sk;

    if (base != NULL && (node = base->data, u = &g_map_units[node->owner][node->garrison[g->menu_slot]], u != NULL)
        && (m = &((ArmySlot*) u->data)->monster[hud_mon_order(g->menu_mon)], m != NULL)
        && (sk = skill_def_get(m->stats.skill[slot].id), sk != NULL)) {
        m->stats.skill[slot].uses = sk->max_uses;
    }
}

/* The base node of a base object. */
static MapNode* node_of(MapUnit* base)
{
    return (MapNode*) base->data;
}


