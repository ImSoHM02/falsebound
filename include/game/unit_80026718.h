/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * HUD helper library of region A (src/game/unit_80026718.c,
 * 0x80026718-0x8002D674): sprite, window and text-box drawing, the status
 * windows of the map scene (monster and marshal pages), line/trail widgets,
 * step-toward-limit counters, small vector helpers, the script arena
 * accessors and TestBit. Most of it is called from the map scene
 * (unit_800060C8.c), the hub (unit_8002D674.c) and region D (save.c).
 *
 * All coordinates are the virtual 640 x 480 screen of the HUD camera
 * (hud.h); the "centre origin" positions add -320 / -240 to the top-left
 * pixel coordinates the callers pass in.
 */
#ifndef GAME_UNIT_80026718_H
#define GAME_UNIT_80026718_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <game/camera.h>
#include <game/card.h>
#include <game/gxstate.h>
#include <game/hud.h>
#include <game/map.h>
#include <game/marshal.h>
#include <game/math.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/unit_8002D674.h>

/* A record whose only used field is a message id (u16 at +8): the caption box of fn_800269FC. */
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
 * vertices, then the 0xC byte texture block that fn_8009F7DC fills in.
 */
typedef struct HudQuad4 {
    /* 0x00 */ u32 tag : 8;     /* 0x70 */
    /* 0x00 */ u32 layers : 2;  /* 3: vertex count - 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ GXColor color;
    /* 0x14 */ HudVtx v[4];
    /* 0x64 */ u8 tex[0xC];
} ATTRIBUTE_ALIGN(8) HudQuad4; /* size 0x70 */
GAME_STATIC_ASSERT(assert_sizeof_HudQuad4, sizeof(HudQuad4) == 0x70);

/* Textured quad of two vertices (flags low nibble 7, vtx_prog 0x9D9DB), the sprite prim of fn_8002B1D4; size 0x48 like DrawQuad. */
typedef struct HudQuad2 {
    /* 0x00 */ u32 tag : 8;     /* 0x48 */
    /* 0x00 */ u32 layers : 2;  /* 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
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
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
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
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ GXColor color;
    /* 0x14 */ Vec p[2];
} ATTRIBUTE_ALIGN(8) HudLineQ; /* size 0x30 */
GAME_STATIC_ASSERT(assert_sizeof_HudLineQ, sizeof(HudLineQ) == 0x30);

/* A polyline of 32 points drawn as 31 segments of one colour and width (fn_8002B59C). */
typedef struct HudLineStrip {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ u8 blend;
    /* 0x09 */ u8 width;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ GXColor color;
    /* 0x10 */ Vec pt[32];
} HudLineStrip; /* size 0x190 */

/* Line strip of two vertices with a colour each (flags 0x82, vtx_prog 0x9B9B); size 0x38. */
typedef struct HudLineC {
    /* 0x00 */ u32 tag : 8;     /* 0x38 */
    /* 0x00 */ u32 layers : 2;  /* 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ struct {
        GXColor color;
        Vec pos;
    } v[2];
    /* 0x30 */ u8 tail[8];
} ATTRIBUTE_ALIGN(8) HudLineC; /* size 0x38 */

/* A polyline of count points with a colour at each end, drawn as count - 1 coloured segments (fn_8002A63C). */
typedef struct HudPolyline {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ u16 count;
    /* 0x0A */ u8 width;
    /* 0x0B */ u8 blend;
    /* 0x0C */ GXColor c0;
    /* 0x10 */ GXColor c1;
    /* 0x14 */ Vec* pts;
} HudPolyline;

/*
 * A textured ribbon through count points (fn_8002A048 draws it directly, fn_8002A350 through a view
 * matrix). Bit 28 of flags scrolls the texture along the ribbon (phase advances by 0.1 per frame unless
 * bit 29 freezes it).
 */
typedef struct HudTrail {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ u16 count;
    /* 0x0E */ u8 width;
    /* 0x0F */ u8 blend;
    /* 0x10 */ u8 group;   /* image lookup arguments of fn_8008FC84(group, index, sub) */
    /* 0x11 */ u8 index;
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ s32 sub;
    /* 0x18 */ f32 length;  /* distance covered by one texture repeat */
    /* 0x1C */ f32 phase;   /* v offset of the scroll */
    /* 0x20 */ f32 u0;
    /* 0x24 */ f32 v0;
    /* 0x28 */ f32 u1;
    /* 0x2C */ f32 v1;
    /* 0x30 */ GXColor color;
    /* 0x34 */ Vec* pts;
} HudTrail;

/*
 * A rectangle outline made of a HudTrail through five corner points
 * (fn_80029CB4 builds it, fn_80029C1C moves it and draws the trail). x, y, w, h are the pixel
 * position (centre-origin x, y) as floats, and the original integers are kept twice.
 */
typedef struct HudFrame {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 w;
    /* 0x14 */ f32 h;
    /* 0x18 */ int ix, iy, iw, ih;
    /* 0x28 */ int jx, jy, jw, jh;
    /* 0x38 */ HudTrail trail;
    /* 0x70 */ Vec pts[5];
} HudFrame; /* size 0xAC */
GAME_STATIC_ASSERT(assert_HudFrame_trail, GAME_OFFSETOF(HudFrame, trail) == 0x38);
GAME_STATIC_ASSERT(assert_HudFrame_pts, GAME_OFFSETOF(HudFrame, pts) == 0x70);

/* Four-vertex quad with colour, texture coordinate and position per vertex (flags 0x886); size 0x78. */
typedef struct HudQuadCT {
    /* 0x00 */ u32 tag : 8;     /* 0x78 */
    /* 0x00 */ u32 layers : 2;  /* 3 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ struct {
        GXColor color;
        GfxUV uv;
        Vec pos;
    } v[4];
    /* 0x70 */ u8 tail[8];
} ATTRIBUTE_ALIGN(8) HudQuadCT; /* size 0x78 */
GAME_STATIC_ASSERT(assert_sizeof_HudQuadCT, sizeof(HudQuadCT) == 0x78);

/* A batch of count textured quads that share a colour, texture rectangle and corner offsets, each rotated by its own Euler angles (fn_80029EA4). */
typedef struct HudBillboards {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ int count;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u32 color;
    /* 0x1C */ f32 u0;
    /* 0x20 */ f32 v0;
    /* 0x24 */ f32 u1;
    /* 0x28 */ f32 v1;
    /* 0x2C */ Vec corners[4];
    /* 0x5C */ Vec* rots;
} HudBillboards;

/* One particle of a HudSparks: position, fade alpha and age in frames (negative = not started). */
typedef struct HudParticle {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 alpha;
    /* 0x0D */ u8 padD;
    /* 0x0E */ s16 age;
} HudParticle; /* size 0x10 */

/*
 * A particle emitter: count sprites of one texture rectangle, drawn as screen-facing quads of size
 * (sx, sy) * 0.1 that grow with age when bit 27 of flags is set (fn_8002A7B0).
 */
typedef struct HudSparks {
    /* 0x00 */ u32 flags;          /* bit 28: rotate the particles once by rot, bit 29: frozen, bit 27: grow */
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ u8 count;
    /* 0x0D */ u8 blend;
    /* 0x0E */ u8 padE[6];
    /* 0x14 */ f32 sx;
    /* 0x18 */ f32 sy;
    /* 0x1C */ f32 grow;
    /* 0x20 */ GfxUV uv0;
    /* 0x28 */ GfxUV uv1;
    /* 0x30 */ GXColor color;
    /* 0x34 */ Vec rot;
    /* 0x40 */ HudParticle* parts;
} HudSparks;

/* A Sprite2D that is drawn rotated by angle (radians) around its (x, y), w and h being the full size (fn_8002AE84). */
typedef struct HudRotSprite {
    /* 0x00 */ Sprite2D s;
    /* 0x3C */ f32 angle;
} HudRotSprite;

/* An ArmySlot seen from the start of monster i (ArmySlot + i * 0x24): the status pages index the three monsters this way. */
typedef struct HudMonView {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ ArmySlotMonster m;
} HudMonView;

/* One wrapped line of a text box: start index and glyph count (fn_8002C2B0). */
typedef struct HudLine {
    /* 0x00 */ int start;
    /* 0x04 */ int count;
} HudLine; /* size 8 */

/* A transform record: a matrix followed by the scale, rotation and translation vectors it is built from (fn_8002D210 / fn_8002D260). */
typedef struct HudXform {
    /* 0x00 */ Mtx m;
    /* 0x30 */ Vec scale;
    /* 0x3C */ Vec rot;
    /* 0x48 */ Vec pos;
} HudXform; /* size 0x54 */
GAME_STATIC_ASSERT(assert_sizeof_HudXform, sizeof(HudXform) == 0x54);

/* Prototypes of this unit (names are the symbols.txt names). */
int fn_80026718(u8* state);
void fn_800269FC(HudMsgRef* w);
void fn_80026A70(int x, int y, u8 alpha);
void fn_80026BBC(int a, u8 group, u8 index, int x, int y, int w, int h, GXColor* color);
void fn_8002B1D4(Sprite2D* s);
void fn_80026D88(int mode, int x, int y, int w, int h, u8 alpha);
int fn_8002B6D0(u8 id);
int fn_8002B758(MapScriptCtx* s);
int fn_8002B7C8(u16 offset);
u16 fn_8002B7DC(int index);
void* fn_8002B7EC(void);
ScriptCmd* fn_8002B818(int index);
MissionScript* fn_8002B848(void);
void* fn_8002B86C(void);
void* fn_8002B888(void);
void fn_80029EA4(HudBillboards* w, MtxPtr view);
void fn_8002A7B0(HudSparks* w, MtxPtr view);
void fn_8002AE84(HudRotSprite* r);
int fn_800293D0(ArmySlot* a, int x, int y, int mode, int page, u8 alpha);
int fn_80027218(ArmySlot* a, int x, int y, int mon, int page, u8 alpha, Sprite2D* spr);
int fn_80028848(ArmySlot* a, int x, int y, u8 alpha, Sprite2D* spr);
void fn_80029C1C(HudFrame* f);
void fn_80029CB4(HudFrame* f, int x, int y, int w, int h);
void fn_8002A048(HudTrail* t);
void fn_8002A350(HudTrail* t, MtxPtr view);
void fn_8002A63C(HudPolyline* pl);
void fn_8002AB14(GXColor* color);
void fn_8002ACF0(HubFade* fade);
void fn_8002B388(HubBar* bar, MtxPtr view);
void fn_8002B59C(HudLineStrip* ls, MtxPtr view);
void fn_8002B8A0(HudPanel* p);
void fn_8002BBE4(HudPanel* panel, int row, int icon, u16 msg);
void fn_8002BC50(HudPanel* panel, int x, int y, int alpha);
void fn_8002BE78(int x, int y, int maxlines, int w, int h, GXColor* color, int msg1, int msg2);
void fn_8002C2B0(int x, int y, int maxlines, int w, int h, GXColor* color, int msg);
void fn_8002BCCC(int x, int y, int size, GXColor* color, int msg1, int value, int msg2);
f32 fn_8002C6C4(int x, int y, int a, int b, GXColor* color, int msg);
void fn_8002C8CC(int x, int y, int half, int h, GXColor* color, int msg);
int fn_8002CB6C(f32* p, f32 limit, f32 step);
int fn_8002CB9C(s32* p, s32 limit, s32 step);
int fn_8002CBC8(u8* p, u8 limit, u8 step);
int fn_8002CBFC(f32* p, f32 limit, f32 step);
int fn_8002CC2C(s32* p, s32 limit, s32 step);
int fn_8002CC58(u8* p, u8 limit, u8 step);
int fn_8002CC8C(Vec* a, Vec* b, s32* n);
int fn_8002CD64(int x);
int fn_8002CD8C(Vec* center, f32 radius);
void fn_8002CF28(Vec* a, Vec* b, Vec* out, f32 dist);
int fn_8002CFE0(Vec* a, Vec* b, f32 r1, f32 r2);
void fn_8002D088(Vec* a, Vec* b, Vec* out);
f32 fn_8002D0E4(Vec* a, Vec* b);
f32 fn_8002D188(Vec* world, Vec* out);
void fn_8002D210(HudXform* t);
void fn_8002D260(HudXform* t);
void fn_8002D298(int a, int b, u32 flags);
int TestBit(u32 flags, int bit);

#endif /* GAME_UNIT_80026718_H */
