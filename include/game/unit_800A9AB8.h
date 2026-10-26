/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * HUD drawing helpers built on the 2D layer (src/game/gxstate.c) and the
 * text layer (src/game/text.c), 0x800A9AB8-0x800ACDB8:
 *   - the selection-rectangle animator (a dashed outline that glides from one
 *     rectangle to the next),
 *   - the dialog text block (four pages of eight message slots) and its drawing,
 *   - the analog clock, the icon sprites and the small "icon font" text,
 *   - the nine-patch window frame and the palette helpers of the system images.
 * All coordinates are screen pixels of the 640 x 480 HUD, origin top-left;
 * the helpers subtract (320, 240) to get HUD camera space.
 */
#ifndef GAME_UNIT_800A9AB8_H
#define GAME_UNIT_800A9AB8_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <game/asset_path.h>
#include <game/gxstate.h>

/*
 * One animated selection rectangle. The animator keeps 32 of them
 * (SelRectState). frames counts down from 5 (a new entry) to 0 (free);
 * every draw interpolates from `from` to `to` by frames / 5 and, for a moving
 * rectangle, leaves a static copy behind that fades out the same way.
 */
typedef struct SelRect {
    /* 0x00 */ u32 color; /* RGBA, the alpha byte is scaled for the fade-out */
    /* 0x04 */ s16 from[4]; /* x, y, w, h */
    /* 0x0C */ s16 to[4];
    /* 0x14 */ u8 frames;
    /* 0x15 */ u8 group; /* owner id, passed to ui_boxes_draw / ui_box_moving as a filter (< 0 = any) */
    /* 0x16 */ u8 pad[2];
} SelRect; /* size 0x18 */

typedef struct SelRectState {
    /* 0x000 */ SelRect rect[32];
    /* 0x300 */ u8 phase; /* 0..3, advanced once per frame by ui_dash_step: scrolls the dashed texture */
    /* 0x301 */ u8 pad[7];
} SelRectState; /* size 0x308, at 0x801BF3E8 */

extern SelRectState ui_boxes;

/*
 * One message slot of a dialog text block (ui_text_block_set_msg / ui_text_block_set_text fill it).
 * text is a u16 glyph code array when len has bit 0x4000 set (the low 13 bits
 * are the count), otherwise len & 0x1FFF is a message index (text_get_message) or,
 * when that is zero, text is a printf-style string (text_format_codes).
 */
typedef struct TextSlot {
    /* 0x00 */ void* text;
    /* 0x04 */ u16 len;
    /* 0x06 */ u8 color; /* alpha of the shadow colour */
    /* 0x07 */ u8 style : 6; /* equal styles on two pages merge their frames (ui_draw_icon icon id) */
    u8 lit : 1;            /* 1 = bright text (0x80), 0 = dim (0x20) */
    u8 valid : 1;
} TextSlot; /* size 8 */

/* Four pages of eight slots; ui_text_block_draw cross-draws two pages, a slot-wise transition. */
typedef struct TextBlock {
    /* 0x00 */ TextSlot slot[4][8];
} TextBlock; /* size 0x100 */

/* A slot laid out by ui_text_block_draw (0x214 bytes, 16 per two pages on its stack). */
typedef struct TextLine {
    /* 0x000 */ u16 codes[0x100];
    /* 0x200 */ int count;
    /* 0x204 */ int width; /* pixels, 12 per glyph, at most 0xC0 */
    /* 0x208 */ f32 scale; /* horizontal glyph scale, shrinks long lines to fit */
    /* 0x20C */ GXColor tint[2]; /* [0]: grey level, alpha = slot color (shadow / fading text); [1]: grey level, alpha 0x80 */
} TextLine; /* size 0x214 */

/* A textured rectangle prim (two corners): header, one colour, then (uv, position) per corner; tag 0x48 (same layout as DrawQuad). */
typedef struct HudQuad2Prim {
    GfxPrim hdr;
    GXColor color;
    GfxUV uv0;
    Vec p0;
    GfxUV uv1;
    Vec p1;
    GfxPrimTex tex;
    u32 pad;
} HudQuad2Prim; /* size 0x48 */

/* A 4-vertex textured prim: header, one colour, then (uv, position) per corner (tag 0x70). */
typedef struct HudQuad4Prim {
    GfxPrim hdr;
    GXColor color;
    struct {
        GfxUV uv;
        Vec pos;
    } v[4];
    GfxPrimTex tex;
    u32 pad;
} HudQuad4Prim; /* size 0x70 */

/* Style table of the nine-patch window frames: column widths and row heights of the three cells per axis. */
typedef struct FrameStyle {
    u16 col[3];
    u16 row[3];
} FrameStyle; /* size 0xC */

/* 0x800A9AB8: dashed rectangle outline (four segments, texture 0/1/4 scrolled by the phase). color is RGBA. */
void ui_draw_dashed_rect(int x, int y, int w, int h, u32 color);
/* 0x800A9F10: 1 when an entry of the group (< 0: any) is still moving. */
int ui_box_moving(int group);
/* 0x800AA010: draws and ages every entry (oldest first) of the group (< 0: any); returns 1 when something was drawn. */
int ui_boxes_draw(int group);
/* 0x800AA320: queues a rectangle move (now == 0 and from == to draws at once). Returns 0 when all 32 entries are in use. */
int ui_box_queue(int now, int group, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1, u32 color);
/* 0x800AA404: ui_box_queue with now == 0. */
void ui_box_queue_now(int group, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1, u32 color);
/* 0x800AA484: next dash phase (0..3). */
void ui_dash_step(void);
/* 0x800AA4B0: frees every entry and resets the phase. */
void ui_boxes_reset(void);

/* 0x800AA4FC: draws the text lines of two pages of a block, with frames and shadows. */
void ui_text_block_draw(TextBlock* block, int x, int y, int page_a, int page_b);
/* 0x800AADB0: fills a slot with a message index. */
void ui_text_block_set_msg(TextBlock* block, int page, int slot, u16 msg, int style, int lit, u8 color);
/* 0x800AAE38: fills a slot with a text pointer; the packed argument is slot | (len << 8) (len 0 = string). */
void ui_text_block_set_text(TextBlock* block, int page, int slot_len, void* text, int style, int lit, u8 color);
/* 0x800AAED8: marks all 32 slots of a block as unused. */
void ui_text_block_clear(TextBlock* block);

/* 0x800AB06C: analog clock showing secs (mod 12 h) with the hour and minute hands, centred at (x, y); returns 0 when an image is missing. */
int ui_draw_clock(u32 secs, int x, int y, GXColor* color);
/* 0x800AB618: ui_draw_clock with the neutral colour and an alpha. */
void ui_draw_clock_alpha(u32 secs, int x, int y, int alpha);

/* 0x800AB654: draws icon `icon` (0..0x4C) of the icon atlas centred at (x, y), scaled sx / sy (< 0: natural size), rotated by rot radians. */
int ui_draw_icon_rot(int icon, int layer, GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 rot);
void ui_draw_icon_layer(int icon, int layer, GXColor* color, f32 x, f32 y, f32 sx, f32 sy);
void ui_draw_icon(int icon, GXColor* color, f32 x, f32 y, f32 sx, f32 sy);
/* 0x800ABB84: icon with a neutral colour of the given alpha (alpha is last in the prototype, it travels in r4). */
void ui_draw_icon_alpha(int icon, f32 x, f32 y, f32 sx, f32 sy, u8 alpha);

/* 0x800ABBC4: formats (fmt, ...) and converts the text to cells of the icon font; returns the cell count (bit 0x8000 of flags selects the second digit row). */
int ui_cells_format(int flags, int max, u8* out, const char* fmt, ...);
/* 0x800ABF40: draws count font cells, right to left. */
int ui_cells_draw_layer(int flags, int layer, GXColor* color, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing);
void ui_cells_draw(int flags, GXColor* color, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing);
void ui_cells_draw_alpha(int flags, u8 alpha, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing);
/* A unit that calls these through a float-first console prototype (effect.c) defines UNIT_800A9AB8_TEXT_FLOAT_FIRST and declares them itself. */
#ifndef UNIT_800A9AB8_TEXT_FLOAT_FIRST
int ui_num_printf(int flags, GXColor* color, const char* fmt, f32 x, f32 y, f32 w, f32 h, f32 spacing, ...);
int ui_num_printf_alpha(int flags, int alpha, const char* fmt, f32 x, f32 y, f32 w, f32 h, f32 spacing, ...);
#endif

/* 0x800AC534: palette entries 0, 14 and 15 of the font image `flags & 0x7FFF`; returns the palette format or -1. */
int ui_font_get_palette(int flags, u16* c0, u16* c14, u16* c15);
/* 0x800AC5FC: sets palette entries 0, 14, 15 (< 0: default); returns 0 when the image is missing. */
int ui_font_set_palette(int flags, int c0, int c14, int c15);
/* 0x800AC6F8: nine-patch window frame of the style (0..2) with the corner at (x, y). */
int ui_draw_frame_layer(int style, int layer, GXColor* color, f32 x, f32 y, f32 w, f32 h);
void ui_draw_frame(int style, GXColor* color, f32 x, f32 y, f32 w, f32 h);
/* 0x800ACB0C: window frame with a neutral colour of the given alpha (alpha is last in the prototype, it travels in r4). */
void ui_draw_frame_alpha(int style, f32 x, f32 y, f32 w, f32 h, u8 alpha);
/* 0x800ACB4C: palette entries 0..3 of the window image `style`; returns the palette format or -1. */
int ui_frame_get_palette(int style, u16* c3, u16* c0, u16* c1, u16* c2);
/* 0x800ACC30: sets palette entries 0..3 of the window image (< 0: default); returns 0 when the image is missing. */
int ui_frame_set_palette(int style, int c3, int c0, int c1, int c2);
/* 0x800ACD48: 1 when the images the clock and the windows use are loaded. */
int ui_images_loaded(void); /* takes no arguments: the only caller (scene_switch) passes none, r3/r4 hold its store constants */

#endif /* GAME_UNIT_800A9AB8_H */
