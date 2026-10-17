/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Map scene (SCENE_MAP = 6), the large first unit of region A
 * (src/game/unit_800060C8.c, 0x800060C8-0x80026718): unit movement and
 * collision, mission script commands, battle triggers, HUD and the five
 * scene hooks (leave, update, draw, second draw, enter).
 */
#ifndef GAME_UNIT_800060C8_H
#define GAME_UNIT_800060C8_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/card.h>
#include <game/map.h>
#include <game/marshal.h>
#include <game/asset_path.h>
#include <game/unit_80026718.h>
#include <game/unit_800A9AB8.h>

/*
 * Objects of the unit's .bss (symbols.txt names; the proposed names are g_map,
 * g_map_units, g_map_nodes and g_map_camera). They are separate objects in the
 * compiled unit, although together they make up one region.
 */
extern MapScene lbl_8018E280;
extern MapUnit lbl_80190DA8[3][MAP_UNITS_PER_SIDE]; /* [0] player units, [1] enemy units, [2] bases */
extern MapStageNode lbl_80181540[25][8]; /* .data, 0x80181540: static stage geometry, 25 stages x 8 bases (0xC80 bytes) */
extern u8 lbl_801821C0; /* .data, 0x801821C0: blink alpha of the radar pointer (starts at 0x80, faded between 0x20 and 0x80) */
extern MapNodes lbl_801958A8;
extern MapFogState lbl_80195A48;         /* time-of-day environment, MapScene + 0x77C8 .. 0x7AAC (see map.h) */
extern MapFogKey lbl_80195A80[3];
extern MapLightState lbl_80195AE0[3];
extern MapLightDesc lbl_80195BE8[3];
extern MapLightKey lbl_80195C0C[3][3];
extern MapCamera lbl_80195D2C;
extern MapPadSnap lbl_80195DB0;
#define g_map lbl_8018E280
#define g_map_units lbl_80190DA8
#define g_map_nodes lbl_801958A8
#define g_map_fog lbl_80195A48
#define g_map_fog_keys lbl_80195A80
#define g_map_lights lbl_80195AE0
#define g_map_light_descs lbl_80195BE8
#define g_map_light_keys lbl_80195C0C
#define g_map_camera lbl_80195D2C
#define g_map_pad lbl_80195DB0

/* Bits of MapUnit.flags. */
#define MAPUNIT_ACTIVE 0       /* bit 0: out on the map */
#define MAPUNIT_ENEMY 1        /* bit 1: enemy side */
#define MAPUNIT_PUSHED 18      /* bit 18 (0x40000): the unit has a push-out target this frame */

/* One entry of the work stack of the collision push-out (fn_800060C8): which unit (side, index) is being pushed. 0xFF = empty. */
typedef struct PushEntry {
    u8 side;
    u8 idx;
} PushEntry;

/* Prototypes of this unit (names are the symbols.txt names). */
int fn_800060C8(void);
void fn_80006C80(void);
void fn_80006F20(void);
void fn_80007108(void);
void fn_800072EC(void);
void fn_80007480(void);
void fn_80007618(void);
int fn_800079D4(void);
void fn_80009414(void);
void fn_80008668(void);
int fn_800088DC(HudFrame* f);
int fn_80008C50(u8 mon);
int fn_80008D10(u8 slot);
int fn_80008E58(u8 slot);
int fn_80008F64(u8 unit, u8 mon, u8 slot, u8 target);
int fn_800091B0(u8 unit, u8 mon, u8 slot);
int fn_80009274(u8 unit, u8 mon, u8 slot);
int fn_8000932C(void);
void fn_8000BBA8(void);
void fn_8000E210(void);
void fn_8000E5C8(void);
void fn_8000E704(void);
void fn_8000EEA4(void);
void fn_8000F748(void);
void fn_8000F808(void);
void fn_8001068C(void);
void fn_80010B28(u8 alpha);
void fn_80011988(u8 alpha);
void fn_8001236C(u8 alpha);
void fn_80012AF4(u8 alpha);

/* Functions of this unit, batch 3. */
void fn_80013614(void);
void fn_80013C84(void);
void fn_800140D0(void);
void fn_80014D94(void);
void fn_80015464(void);
void fn_80015A24(void);
void fn_80015C20(void);
void fn_80015E98(HudXform* t);
void fn_80016058(void);
void fn_800164C0(void);
void fn_800166B8(void);
int fn_800168E0(int side, int unit, int amount);
u16 fn_80016A48(void);
void fn_80016B04(void);
void fn_80014950(void);
void fn_8001C74C(void);
void fn_80017780(int mode, u8 side, u8 unit, const char* text);
int fn_800178B8(int kind, int base);
int fn_80017A6C(int side, int unit);
int fn_80017B94(int side, int unit);
int fn_80018070(int unit);
void fn_80018318(void);
void fn_80018F50(void);
void fn_80019AAC(void);
void fn_8001A27C(void);
void fn_8001AAF0(void);
void fn_8001AE84(void);
void fn_80019CE0(void);
void fn_80019C14(u8 unit);
int fn_80019638(u8 side, u8 unit, u8 tkind, u8 tidx);
void fn_800174AC(u8 hi, u8 lo, u8 out_step, u8 step);
void fn_800170C0(void);

/* Functions of other units. */
int fn_800D02FC(void);
int fn_800D3480(void);
int fn_800D34AC(int index);
u8 fn_8001B768(Vec* pos);    /* terrain id at the position, 0x63 = outside the map; stores the height in pos->y */
s32 fn_800AE710(s32 side, s32 slot); /* defined in effect.c: 1 if set, 0 if out of range */
s32 fn_800AEE20(s32 load);
s32 fn_800AEDA0(void);
s32 fn_800AE69C(void);
u32 sys_frame_count_get(void);   /* GameSysState.frame_count (unit_8009C110.h) */

#endif /* GAME_UNIT_800060C8_H */
