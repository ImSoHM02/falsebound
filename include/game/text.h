/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Text layer (src/game/text.c, 0x80090BC4-0x80091BF4): printf-style text to
 * glyph codes, the glyph-quad drawing routines of the 2D layer and the
 * message table decoder.
 *
 * Glyph codes: a text is an array of u16 glyph codes. The low 13 bits select
 * a 24x24 cell in the font textures (page = code / 100, column = code % 10,
 * row = code / 10 % 10, 10 x 10 cells per page, fetched with asset_get_image(8, 0,
 * page)); bit 0x2000 marks a half-width glyph (12 px instead of 24 px). The
 * code recorded by text_init as TextState.newline_code ends a line.
 *
 * Messages: text_msg_index is a table of u32 indices (in u16 units) into the
 * u16 text blob text_bank (blob and table are rodata of a data-only unit
 * that sits between math and light). A message is a run of 16-bit nodes:
 *   bit 15 (0x8000)  last node of the message / of the sub-run
 *   bit 14 (0x4000)  reference node: bits 0..5 = number of u16 to expand,
 *                    bits 6..12 = start offset (in u16) inside the target,
 *                    next u16 (bits 0..13) = index of the target message;
 *                    the target is expanded recursively (text_expand_node)
 *   otherwise        glyph node, bits 0..13 = the glyph code
 * Messages 0 to 3 are special: the first glyph of 0 and 1 are the codes kept
 * in TextState, the first glyph of 2 and 3 are the base glyph codes for
 * ASCII and Shift-JIS text converted by text_format_codes.
 */
#ifndef GAME_TEXT_H
#define GAME_TEXT_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <game/gxstate.h>

/*
 * Flat coloured rectangle record of the 2D layer (gfx_draw_prim with the
 * variant flags 7; a DrawQuad is the textured variant). Built on the stack
 * by text_draw_box and passed to prim_set_blend_mode / prim_set_mtx / gfx_draw_prim. The
 * first word is the same bit field as DrawQuad.
 */
typedef struct DrawRect {
    /* 0x00 */ u32 tag : 8;     /* 0x30 */
    /* 0x00 */ u32 layers : 2;  /* 1 */
    /* 0x00 */ u32 extra : 2;   /* 0 */
    /* 0x00 */ u32 flags : 20;  /* 7: flat rectangle */
    /* 0x04 */ u32 next;     /* ordering-table link (GfxPrim.next), 0 when built */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;        /* 0x99B */
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;        /* 0x99B */
#endif
    /* 0x10 */ GXColor color;
    /* 0x14 */ f32 x0;          /* top-left, HUD space (640 x 480 centred on the origin) */
    /* 0x18 */ f32 y0;
    /* 0x1C */ f32 z0;
    /* 0x20 */ f32 x1;          /* bottom-right */
    /* 0x24 */ f32 y1;
    /* 0x28 */ f32 z1;
} ATTRIBUTE_ALIGN(8) DrawRect;  /* size 0x30 */

/*
 * State of the text layer, one instance at 0x801B74A0 (.bss, 0x60 bytes).
 * Only the fields below are touched by the unit; the rest is never accessed
 * (confidence: high for the offsets, the first 0x38 bytes and the tail are
 * unused).
 */
typedef struct TextState {
    /* 0x00 */ u8 unused0[0x38];
    /* 0x38 */ u16 screen_w;      /* text_set_screen_size: screen width rounded up to 32 (640) */
    /* 0x3A */ u16 screen_h;      /* screen height rounded up to 32 (480) */
    /* 0x3C */ u16 newline_code;  /* glyph code that ends a line (first glyph of message 0) */
    /* 0x3E */ u16 space_code;    /* first glyph of message 1 */
    /* 0x40 */ f32 depth;         /* cam_hud_depth(0), see text_set_depth */
    /* 0x44 */ u8 unused44[0x1C];
} TextState;                      /* size 0x60 */

extern TextState text_state;

/* 0x80090BC4: draws a filled rectangle at (x, y) of size (w, h) in screen pixels; a NULL colour uses the default dark colour. Returns 1. */
int text_draw_box(int x, int y, int w, int h, GXColor* color);

/*
 * 0x80090D1C: printf-style formatting into glyph codes. Formats (fmt, ...)
 * into a 256 byte buffer, then converts it (ASCII and Shift-JIS, a Shift-JIS
 * full-width Latin letter maps to the glyph of the ASCII letter) into at most
 * max codes in out. style 0 selects the base glyph of message 2 (half-width
 * bit set), anything else that of message 3. Returns the number of codes, or
 * 0 for a NULL format.
 */
int text_format_codes(int max, u16* out, int style, const char* fmt, ...);

/* 0x80090FE8: formats (fmt, ...), converts it with text_format_codes(0x100, ..., style, ...) and draws it with text_draw_codes_alpha_at at (x, y) with alpha. Returns 0 for a NULL format. */
int text_printf(u8 alpha, int style, const char* fmt, f32 x, f32 y, ...);

/* 0x800910E0: expands one node of a message into glyph codes (see the format above); returns the number of u16 the node occupies. */
int text_expand_node(u16* node, int max, int* count, u16* out);

/* 0x800911B8: expands message index into at most max glyph codes; returns the number written. */
int text_get_message(int max, u16* out, int index);

/* 0x80091250: measures count glyphs. sx / sy are the glyph size scale (negative: natural size, 24 px high); spacing is subtracted from every advance. Returns 0 if nothing to measure, else 1 and the extent in *w / *h. */
int text_measure(int count, u16* codes, f32* w, f32* h, f32 sx, f32 sy, f32 spacing);

/* 0x800913E0: draws count glyph codes at (x, y) (screen pixels, origin top-left); layer is passed on to prim_set_blend_mode. Returns 0 if color, count or codes is empty, else 1. */
int text_draw_codes_layer(int layer, GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing);

int text_draw_codes(GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing); /* text_draw_codes_layer on layer 0 */
int text_draw_codes_alpha(u8 alpha, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing);        /* same with a white colour of the given alpha */
int text_draw_codes_at(GXColor* color, int count, u16* codes, f32 x, f32 y);                              /* natural glyph size, no spacing */
int text_draw_codes_alpha_at(u8 alpha, int count, u16* codes, f32 x, f32 y);                                    /* white, natural glyph size, no spacing */

/* 0x80091938: draws message msg (decoded with text_get_message). */
int text_draw_msg_layer(int layer, GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing);
int text_draw_msg(GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing);
int text_draw_msg_at(GXColor* color, int msg, f32 x, f32 y);
int text_draw_msg_alpha_at(u8 alpha, int msg, f32 x, f32 y);

/* 0x80091A84: fills count words at dst with value. */
void game_fill_words(u32* dst, u32 value, u32 count);

/* 0x80091ADC: sets the screen size used by the text layer, rounded up to a multiple of 32. */
void text_set_screen_size(int w, int h);

/* 0x80091B00: stores cam_hud_depth(arg) as the depth of the text quads. */
void text_set_depth(int arg);

/* 0x80091B2C: registers the message/text asset table (asset_register(8, 0, 0, font_image)). */
void text_register_font(void);

u16 text_space_code(void); /* TextState.space_code */
u16 text_newline_code(void); /* TextState.newline_code */

/* 0x80091B80: text layer init (returns 0): depth of camera 0, screen 640 x 480, the two special glyph codes from messages 0 and 1. */
int text_init(void);

#endif /* GAME_TEXT_H */
