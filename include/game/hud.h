/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * HUD helper library of region A (src/game/hud.c,
 * 0x80026718-0x8002D674): sprite, window and text-box drawing, the status
 * windows of the map scene (monster and marshal pages), line/trail widgets,
 * step-toward-limit counters, small vector helpers, the script arena
 * accessors and TestBit. Most of it is called from the map scene
 * (map.c), the hub (hub.c) and region D (save.c).
 *
 * All coordinates are the virtual 640 x 480 screen of the HUD camera
 * (hud_types.h); the "centre origin" positions add -320 / -240 to the top-left
 * pixel coordinates the callers pass in.
 */
#ifndef GAME_HUD_H
#define GAME_HUD_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <game/camera.h>
#include <game/card.h>
#include <game/gxstate.h>
#include <game/hud_fx.h>
#include <game/hud_types.h>
#include <game/map_types.h>
#include <game/marshal.h>
#include <game/math.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/hub.h>

/* A record whose only used field is a message id (u16 at +8): the caption box of hud_draw_msg_window. */
typedef struct HudMsgRef {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u16 msg;
} HudMsgRef;

/* One vertex of a textured prim: texture coordinate then position (vtx_prog nibbles 0xD, 0x9). */
typedef struct HudVtx {
    /* 0x00 */ GfxUV uv;
    /* 0x08 */ Vec pos;
} HudVtx; /* size 0x14 */

/*
 * Textured quad of four vertices as the HUD builds it on the stack (flags low
 * nibble 6, vtx_prog 0xD9D9D9DB): header, one colour, four (uv, position)
 * vertices, then the 0xC byte texture block that prim_set_tex fills in.
 */
typedef struct HudQuad4 {
    /* 0x00 */ u32 tag : 8;     /* 0x70 */
    /* 0x00 */ u32 layers : 2;  /* 3: vertex count - 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
    /* 0x10 */ GXColor color;
    /* 0x14 */ HudVtx v[4];
    /* 0x64 */ u8 tex[0xC];
} ATTRIBUTE_ALIGN(8) HudQuad4; /* size 0x70 */
GAME_STATIC_ASSERT(assert_sizeof_HudQuad4, sizeof(HudQuad4) == 0x70);

/* Textured quad of two vertices (flags low nibble 7, vtx_prog 0x9D9DB), the sprite prim of hud_draw_sprite; size 0x48 like DrawQuad. */
typedef struct HudQuad2 {
    /* 0x00 */ u32 tag : 8;     /* 0x48 */
    /* 0x00 */ u32 layers : 2;  /* 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
    /* 0x10 */ GXColor color;
    /* 0x14 */ HudVtx v[2];
    /* 0x3C */ u8 tex[0xC];
} ATTRIBUTE_ALIGN(8) HudQuad2; /* size 0x48 */
GAME_STATIC_ASSERT(assert_sizeof_HudQuad2, sizeof(HudQuad2) == 0x48);

/* Four-vertex quad with one colour per vertex (flags 0x86, vtx_prog 0x9B9B9B9B), the gradient bar prim; size 0x58. */
typedef struct HudQuadC {
    /* 0x00 */ u32 tag : 8;     /* 0x58 */
    /* 0x00 */ u32 layers : 2;  /* 3 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
    /* 0x10 */ struct {
        GXColor color;
        Vec pos;
    } v[4];
    /* 0x50 */ u8 tail[8];
} ATTRIBUTE_ALIGN(8) HudQuadC; /* size 0x58 */
GAME_STATIC_ASSERT(assert_sizeof_HudQuadC, sizeof(HudQuadC) == 0x58);

/* Line strip of two vertices with one colour (flags 2, vtx_prog 0x99B); size 0x30. */
typedef struct HudLineQ {
    /* 0x00 */ u32 tag : 8;     /* 0x30 */
    /* 0x00 */ u32 layers : 2;  /* 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
    /* 0x10 */ GXColor color;
    /* 0x14 */ Vec p[2];
} ATTRIBUTE_ALIGN(8) HudLineQ; /* size 0x30 */
GAME_STATIC_ASSERT(assert_sizeof_HudLineQ, sizeof(HudLineQ) == 0x30);

/* Line strip of two vertices with a colour each (flags 0x82, vtx_prog 0x9B9B); size 0x38. */
typedef struct HudLineC {
    /* 0x00 */ u32 tag : 8;     /* 0x38 */
    /* 0x00 */ u32 layers : 2;  /* 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
    /* 0x10 */ struct {
        GXColor color;
        Vec pos;
    } v[2];
    /* 0x30 */ u8 tail[8];
} ATTRIBUTE_ALIGN(8) HudLineC; /* size 0x38 */

/* Four-vertex quad with colour, texture coordinate and position per vertex (flags 0x886); size 0x78. */
typedef struct HudQuadCT {
    /* 0x00 */ u32 tag : 8;     /* 0x78 */
    /* 0x00 */ u32 layers : 2;  /* 3 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
    /* 0x10 */ struct {
        GXColor color;
        GfxUV uv;
        Vec pos;
    } v[4];
    /* 0x70 */ u8 tail[8];
} ATTRIBUTE_ALIGN(8) HudQuadCT; /* size 0x78 */
GAME_STATIC_ASSERT(assert_sizeof_HudQuadCT, sizeof(HudQuadCT) == 0x78);

/*
 * An ArmySlot seen from the start of monster i (ArmySlot + i * sizeof(ArmySlotMonster)): the status pages index the three
 * monsters this way. ArmySlot and ArmySlotMonster hold pointers, so on x64 the stride is 0x2C and m sits at 0x18, never at a
 * literal 0x24 / 0x10 (the GameCube values, which is what the sizes below give there).
 */
typedef struct HudMonView {
    /* 0x00 */ u8 pad0[GAME_OFFSETOF(ArmySlot, monster)];
    /* 0x10 */ ArmySlotMonster m;
} HudMonView;

/* One wrapped line of a text box: start index and glyph count (hud_draw_msg_wrapped). */
typedef struct HudLine {
    /* 0x00 */ int start;
    /* 0x04 */ int count;
} HudLine; /* size 8 */

/* A transform record: a matrix followed by the scale, rotation and translation vectors it is built from (hud_xform_build / hud_xform_reset). */
typedef struct HudXform {
    /* 0x00 */ Mtx m;
    /* 0x30 */ Vec scale;
    /* 0x3C */ Vec rot;
    /* 0x48 */ Vec pos;
} HudXform; /* size 0x54 */
GAME_STATIC_ASSERT(assert_sizeof_HudXform, sizeof(HudXform) == 0x54);

/* Prototypes of this unit (names are the symbols.txt names). */
int hud_konami_step(u8* state);
void hud_draw_msg_window(HudMsgRef* w);
void hud_draw_system_icon(int x, int y, u8 alpha);
void hud_draw_picture_framed(int a, u8 group, u8 index, int x, int y, int w, int h, GXColor* color);
void hud_draw_sprite(Sprite2D* s);
void hud_draw_tile_cursor(int mode, int x, int y, int w, int h, u8 alpha);
int skill_icon(u8 id);
int map_script_fetch(MapScriptCtx* s);
int map_script_offset_to_index(u16 offset);
u16 map_script_index_to_offset(int index);
void* save_get_ctx(void);
ScriptCmd* map_script_cmd(int index);
MissionScript* map_get_script(void);
void* map_get_world_file(void);
void* map_get_terrain_file(void);
void hud_draw_billboards(HudBillboards* w, MtxPtr view);
void hud_draw_sparks(HudSparks* w, MtxPtr view);
void hud_draw_rot_sprite(HudRotSprite* r);
int hud_draw_unit_panel(ArmySlot* a, int x, int y, int mode, int page, u8 alpha);
int hud_draw_unit_monster(ArmySlot* a, int x, int y, int mon, int page, u8 alpha, Sprite2D* spr);
int hud_draw_unit_marshal(ArmySlot* a, int x, int y, u8 alpha, Sprite2D* spr);
void hud_frame_draw(HudFrame* f);
void hud_frame_init(HudFrame* f, int x, int y, int w, int h);
void hud_draw_trail(HudTrail* t);
void hud_draw_trail_3d(HudTrail* t, MtxPtr view);
void hud_draw_polyline(HudPolyline* pl);
void hud_draw_tint(GXColor* color);
void hud_draw_fade(HubFade* fade);
void hud_draw_bar(HubBar* bar, MtxPtr view);
void hud_draw_line_strip(HudLineStrip* ls, MtxPtr view);
void hud_panel_draw(HudPanel* p);
void hud_panel_set_row(HudPanel* panel, int row, int icon, u16 msg);
void hud_panel_init(HudPanel* panel, int x, int y, int alpha);
void hud_draw_msg2_wrapped(int x, int y, int maxlines, int w, int h, GXColor* color, int msg1, int msg2);
void hud_draw_msg_wrapped(int x, int y, int maxlines, int w, int h, GXColor* color, int msg);
void hud_draw_msg_value(int x, int y, int size, GXColor* color, int msg1, int value, int msg2);
f32 hud_draw_msg_centered(int x, int y, int a, int b, GXColor* color, int msg);
void hud_draw_msg_fit(int x, int y, int half, int h, GXColor* color, int msg);
int step_down_f32(f32* p, f32 limit, f32 step);
int step_down_s32(s32* p, s32 limit, s32 step);
int step_down_u8(u8* p, u8 limit, u8 step);
int step_up_f32(f32* p, f32 limit, f32 step);
int step_up_s32(s32* p, s32 limit, s32 step);
int step_up_u8(u8* p, u8 limit, u8 step);
int vec_step_toward(Vec* a, Vec* b, s32* n);
int hud_mon_order(int x);
int map_sphere_visible(Vec* center, f32 radius);
void vec_place_at_dist(Vec* a, Vec* b, Vec* out, f32 dist);
int vec_circles_touch(Vec* a, Vec* b, f32 r1, f32 r2);
void vec_midpoint(Vec* a, Vec* b, Vec* out);
f32 vec_distance(Vec* a, Vec* b);
f32 map_world_to_screen(Vec* world, Vec* out);
void hud_xform_build(HudXform* t);
void hud_xform_reset(HudXform* t);
void dbg_format_flags(int a, int b, u32 flags);
int TestBit(u32 flags, int bit);

#endif /* GAME_HUD_H */
