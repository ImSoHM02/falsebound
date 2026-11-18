/*
 * HUD helper library of region A (0x80026718-0x8002D674). See
 * include/game/hud.h for the structures.
 */
#include <math.h>
#include <string.h>
#include <game/pad.h>
/*
 * text_draw_codes (text.c) takes the colour, the code count and the codes first. The original's calls evaluate every
 * float argument before the count and the codes (as in ui.c's ui_text_block_draw). So the console build sees it with
 * the floats first (the same argument registers either way), and the calls are written TEXT_CODES(color, x, y, sx, sy,
 * spacing, count, codes). The PC build uses text.h and TEXT_CODES puts the arguments back in the definition's order.
 */
#ifndef TARGET_PC
#define text_draw_codes text_draw_codes_hdr
#define UI_TEXT_FLOAT_FIRST /* ui_num_printf_alpha: the console view below */
#endif
#include <game/hud.h>
#include <game/asset_path.h>
#include <game/card_data.h>
#include <game/ui.h>
#include <game/scene.h>
#ifdef TARGET_PC
#define TEXT_CODES(color, x, y, sx, sy, sp, count, codes) text_draw_codes(color, count, codes, x, y, sx, sy, sp)
#else
#undef text_draw_codes
int text_draw_codes(GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 spacing, int count, u16* codes);
#define TEXT_CODES text_draw_codes
#endif

/*
 * The alpha of ui_draw_frame_alpha / ui_draw_icon_alpha is a u8 in their definitions too (ui.h; both bodies match only
 * so). The alpha of ui_num_printf_alpha is an int in its definition. It is declared u8 here because the original call
 * sites pass the byte without re-extending it. An int prototype adds a narrowing per call. ui_num_printf_alpha takes
 * the alpha second in its definition (ui). The original's calls evaluate the float arguments before alpha and the
 * format (the float literals enter the pool before the string). So the console build declares it with the floats first
 * (the same argument registers either way). The calls are written HUD_TEXT(flags, x, y, w, h, spacing, alpha, fmt,
 * ...). On PC the int prototypes are used and HUD_TEXT puts the arguments back in the definition's order.
 */
#ifdef TARGET_PC
#define HUD_TEXT(flags, x, y, w, h, sp, alpha, fmt, ...) ui_num_printf_alpha(flags, alpha, fmt, x, y, w, h, sp, ##__VA_ARGS__)
#else
int ui_num_printf_alpha(int flags, f32 x, f32 y, f32 w, f32 h, f32 spacing, u8 alpha, const char* fmt, ...);
#define HUD_TEXT ui_num_printf_alpha
#endif

/* .data: the pulse level of the two status windows (starts at the full 0x80). */
u8 hud_marshal_blink = 0x80;
u8 hud_monster_blink = 0x80;

/* .bss: the frame counters of the two windows (+1 per drawn frame, blink every 30). */
u32 hud_monster_blink_timer;
u32 hud_marshal_blink_timer;

/*
 * Placeholder: the unit's .rodata ends with +-pi/2, literals of a function that the linker stripped. Nothing calls
 * this; the linker drops it.
 * Matching shape: docs/hard-functions.md, hud_dead_halfpi.
 */
f32 hud_dead_halfpi(f32 v)
{
    if (v > 1.5707964f) {
        v = 1.5707964f;
    }
    if (v < -1.5707964f) {
        v = -1.5707964f;
    }
    return v;
}

/* Returns whether bit `bit` of `flags` is set. */
int TestBit(u32 flags, int bit)
{
    return (flags & (1 << bit)) != 0;
}

/* Debug helper: writes `flags` as four groups of eight O/X characters into a local buffer that nothing reads. `a` and
   `b` are not read. */
void dbg_format_flags(int a, int b, u32 flags)
{
    char bits[32];
    char text[40];
    int j;

    for (j = 0; j < 32; j++) {
        if (flags & (1 << j)) {
            bits[j] = 'O';
        } else {
            bits[j] = 'X';
        }
    }
    for (j = 0; j < 10; j++) {
        if (j == 9) {
            text[j] = 0;
        } else if (j == 4) {
            text[j] = ' ';
        } else if (j < 4) {
            text[j] = bits[0x1F - j];
        } else {
            text[j] = bits[0x20 - j];
        }
    }
    for (j = 0; j < 10; j++) {
        if (j == 9) {
            text[10 + j] = 0;
        } else if (j == 4) {
            text[10 + j] = ' ';
        } else if (j < 4) {
            text[10 + j] = bits[0x17 - j];
        } else {
            text[10 + j] = bits[0x18 - j];
        }
    }
    for (j = 0; j < 10; j++) {
        if (j == 9) {
            text[20 + j] = 0;
        } else if (j == 4) {
            text[20 + j] = ' ';
        } else if (j < 4) {
            text[20 + j] = bits[0xF - j];
        } else {
            text[20 + j] = bits[0x10 - j];
        }
    }
    for (j = 0; j < 10; j++) {
        if (j == 9) {
            text[30 + j] = 0;
        } else if (j == 4) {
            text[30 + j] = ' ';
        } else if (j < 4) {
            text[30 + j] = bits[7 - j];
        } else {
            text[30 + j] = bits[8 - j];
        }
    }
}

/* Sets the transform to unit scale, no rotation and the origin. */
void hud_xform_reset(HudXform* t)
{
    t->scale.x = t->scale.y = t->scale.z = 1.0f;
    t->rot.x = t->rot.y = t->rot.z = 0.0f;
    t->pos.x = t->pos.y = t->pos.z = 0.0f;
}

/* Builds the transform's matrix: the camera view times its scale, rotation and position. */
void hud_xform_build(HudXform* t)
{
    Mtx srt;

    cam_copy_view_mtx(t->m);
    math_build_srt(srt, &t->scale, &t->rot, &t->pos);
    PSMTXConcat(t->m, srt, t->m);
}

/* Projects a world point to screen coordinates around the screen centre with camera 0. Returns the view depth. */
f32 map_world_to_screen(Vec* world, Vec* out)
{
    Mtx view;
    f32 depth;

    cam_copy_slot_view_mtx(0, view);
    math_world_to_view(world, view, out, &depth);
    out->x *= 633.0f / depth;
    out->y *= 633.0f / depth;
    return depth;
}

/* Distance between two points. */
f32 vec_distance(Vec* a, Vec* b)
{
    f32 sx;
    f32 diff;
    f32 sy;
    f32 sz;

    sx = b->x - a->x;
    sx *= sx;
    diff = b->y - a->y;
    sy = diff * diff;
    diff = b->z - a->z;
    sz = diff * diff;
    diff = sx + sy;
    diff = sz + diff;
    return sqrtf(diff);
}

/* Point halfway between a and b. */
void vec_midpoint(Vec* a, Vec* b, Vec* out)
{
    Vec half;

    half.x = b->x - a->x;
    half.y = b->y - a->y;
    half.z = b->z - a->z;
    half.x /= 2.0f;
    half.y /= 2.0f;
    half.z /= 2.0f;
    out->x = a->x + half.x;
    out->y = a->y + half.y;
    out->z = a->z + half.z;
}

/* Whether two circles on the ground plane (x and z) with the given radii overlap. */
int vec_circles_touch(Vec* a, Vec* b, f32 r1, f32 r2)
{
    f32 dz = b->z - a->z;
    f32 dx = b->x - a->x;
    f32 sz = dz * dz;
    f32 sx = dx * dx;
    f32 dist = sqrtf(sz + sx);

    if (dist < r1 + r2) {
        return 1;
    }
    return 0;
}

/* Places out on the ground plane at `dist` from b, in the direction of a. Leaves out alone when a and b coincide. */
void vec_place_at_dist(Vec* a, Vec* b, Vec* out, f32 dist)
{
    f32 dx = a->x - b->x;
    f32 dz = a->z - b->z;
    f32 len = sqrtf(dx * dx + dz * dz);

    if (len != 0.0f) {
        out->x = dist * (dx / len) + b->x;
        out->z = dist * (dz / len) + b->z;
    }
}

/* Whether the centre or any of five points at `radius` around it (left, right, front, back, above) falls on screen. */
int map_sphere_visible(Vec* center, f32 radius)
{
    f32 depth;
    Mtx view;
    Vec out;
    Vec* p;
    int hit;
    int i;
    Vec pts[6];

    hit = 0;
    p = pts;
    pts[0] = *center;
    pts[1] = *center;
    pts[2] = *center;
    pts[3] = *center;
    pts[4] = *center;
    pts[5] = *center;
    pts[1].x -= radius;
    pts[2].x += radius;
    pts[3].z -= radius;
    pts[4].z += radius;
    pts[5].y += radius;
    cam_copy_view_mtx(view);
    i = 0;
    do {
        f32 scale;
        math_world_to_view(p, view, &out, &depth);
        scale = 633.0f / depth;

        out.x = out.x * scale;
        out.y = out.y * scale;
        if (out.x > -320.0f && out.x < 320.0f && out.y > -240.0f && out.y < 240.0f) {
            hit = 1;
            break;
        }
        p++;
        i++;
    } while (i < 6);
    if (hit != 0) {
        return 1;
    }
    return 0;
}

/* Swaps 0 and 1: the display order of an army's monsters puts monster 1 first. */
int hud_mon_order(int x)
{
    if (x == 0) {
        return 1;
    }
    if (x == 1) {
        return 0;
    }
    return x;
}

/* Moves a one n-th of the way to b and counts *n down; at 0 it snaps a onto b. Returns 1 while still moving. */
int vec_step_toward(Vec* a, Vec* b, s32* n)
{
    s32 steps = *n;

    if (steps != 0) {
        f32 dx = b->x - a->x;
        f32 dy = b->y - a->y;
        f32 dz = b->z - a->z;
        dx /= (f32) steps;
        dy /= (f32) steps;
        dz /= (f32) steps;
        a->x = a->x + dx;
        a->y = a->y + dy;
        a->z = a->z + dz;
        *n = *n - 1;
        return 1;
    }
    a->x = b->x;
    a->y = b->y;
    a->z = b->z;
    return 0;
}

/* Raises *p by step without passing limit. Returns 0 once it stops at the limit. The five siblings below do the same
   for other types or downwards. */
int step_up_u8(u8* p, u8 limit, u8 step)
{
    if (*p <= limit - step) {
        *p += step;
        return 1;
    }
    *p = limit;
    return 0;
}

int step_up_s32(s32* p, s32 limit, s32 step)
{
    if (*p <= limit - step) {
        *p = *p + step;
        return 1;
    }
    *p = limit;
    return 0;
}

int step_up_f32(f32* p, f32 limit, f32 step)
{
    if (*p <= limit - step) {
        *p = *p + step;
        return 1;
    }
    *p = limit;
    return 0;
}

int step_down_u8(u8* p, u8 limit, u8 step)
{
    if (*p >= limit + step) {
        *p -= step;
        return 1;
    }
    *p = limit;
    return 0;
}

int step_down_s32(s32* p, s32 limit, s32 step)
{
    if (*p >= limit + step) {
        *p = *p - step;
        return 1;
    }
    *p = limit;
    return 0;
}

int step_down_f32(f32* p, f32 limit, f32 step)
{
    if (*p >= limit + step) {
        *p = *p - step;
        return 1;
    }
    *p = limit;
    return 0;
}

/* Draws a message with a shadow, squeezed sideways when it is longer than max_chars characters of `size` pixels. */
void hud_draw_msg_fit(int x, int y, int max_chars, int size, GXColor* color, int msg)
{
    GXColor shadow = { 0, 0, 0x30, 0 };
    u16 buf[0x64];
    u16 ft[2];
    int len;
    int i;
    f32 scale;

    shadow.a = color->a;
    len = text_get_message(0x64, buf, msg);
    text_get_message(1, &ft[0], 0);
    text_get_message(1, &ft[1], 1);
    for (i = 0; i < 0x64; i++) {
        if (ft[0] == buf[i]) {
            buf[i] = ft[1];
        }
    }
    if (len > max_chars * 2) {
        scale = (f32) (size * max_chars * 2) / (f32) len;
    } else {
        scale = (f32) size;
    }
    TEXT_CODES(&shadow, (f32) (x + 2), (f32) (y + 2), scale, (f32) size, 0.0f, len, buf);
    TEXT_CODES(color, (f32) x, (f32) y, scale, (f32) size, 0.0f, len, buf);
}

/* Draws a message centred on x, squeezed like hud_draw_msg_fit. Returns half the drawn width. */
f32 hud_draw_msg_centered(int x, int y, int max_chars, int size, GXColor* color, int msg)
{
    GXColor shadow = { 0, 0, 0x30, 0 };
    u16 buf[0x28];
    int len;
    f32 scale;
    f32 off;

    shadow.a = color->a;
    len = text_get_message(0x28, buf, msg);
    if (len > max_chars * 2) {
        scale = (f32) (size * max_chars * 2) / (f32) len;
        off = (f32) (size * max_chars) / 2.0f;
    } else {
        scale = (f32) size;
        off = (f32) size / 2.0f * (f32) len / 2.0f;
    }
    TEXT_CODES(&shadow, (f32) (x + 2) - off, (f32) (y + 2), scale, (f32) size, 0.0f, len, buf);
    TEXT_CODES(color, (f32) x - off, (f32) y, scale, (f32) size, 0.0f, len, buf);
    return off;
}

/* Draws a message word-wrapped at w characters, with a shadow. When it needs more than maxlines lines, the line height
   shrinks to fit. */
void hud_draw_msg_wrapped(int x, int y, int maxlines, int w, int h, GXColor* color, int msg)
{
    u16 buf[0x100];
    HudLine lines[10];
    u16 dead1[2];
    u16 dead0[2];
    GXColor shadow = { 0, 0, 0x30, 0 };
    int limit;
    int len;
    int lim1;
    int nl;
    int sp;
    int j;
    int i;
    int n;
    int width;
    f32 fh;
    int word;
    f32 scale;

    nl = text_newline_code();
    sp = text_space_code();
    shadow.a = color->a;
    i = n = width = word = 0;
    for (j = 0; j < 10; j++) {
        lines[j].start = 0;
        lines[j].count = 0;
    }
    lines[0].start = 0;
    text_get_message(2, dead0, 4);
    text_format_codes(2, dead1, 1, "!?");
    len = text_get_message(0x100, buf, msg);
    limit = w * 2;
    lim1 = limit - 1;
    while (i < len) {
        int code = buf[i] & 0x1FFF;

        if (nl == code) {
            lines[n].count = width;
            i++;
            n++;
            width = 0;
            lines[n].start = i;
            word = 0;
        } else if (sp == code) {
            if (width > limit) {
                i -= word;
                lines[n].count = width - word;
                n++;
                width = 0;
                word = 0;
                lines[n].start = i;
            } else if (width == limit) {
                lines[n].count = width;
                i++;
                n++;
                width = 0;
                lines[n].start = i;
                word = 0;
            } else if (width == lim1) {
                lines[n].count = width;
                i++;
                n++;
                width = 0;
                lines[n].start = i;
                word = 0;
            } else {
                word = 0;
                i++;
                width++;
            }
        } else {
            width++;
            word++;
            i++;
        }
        if (i == len && width > limit) {
            i -= word;
            lines[n].count = width - word;
            n++;
            width = 0;
            word = 0;
            lines[n].start = i;
        }
    }
    lines[n].count = width;
    if (n + 1 > maxlines) {
        scale = (f32) (h * maxlines / (n + 1));
    } else {
        scale = (f32) h;
    }
    fh = (f32) h;
    for (j = 0; j < n + 1; j++) {
        TEXT_CODES(&shadow, (f32) (x + 2), 2.0f + (f32) y + (1.0f + scale) * (f32) j, fh, scale, 0.0f, lines[j].count, &buf[lines[j].start]);
        TEXT_CODES(color, (f32) x, (f32) y + (1.0f + scale) * (f32) j, fh, scale, 0.0f, lines[j].count, &buf[lines[j].start]);
    }
}

/*
 * Placeholder: a sixth shadow-text sibling ({0, 0, 0x30, 0} template) of
 * hud_draw_msg_wrapped/hud_draw_msg2_wrapped/hud_draw_msg_fit/hud_draw_msg_centered/ hud_draw_msg_value whose code the
 * linker stripped; only its template is in the original .rodata. Matching shape: docs/hard-functions.md,
 * hud_dead_shadow.
 */
int hud_dead_shadow(GXColor* color, int len, u16* buf, f32 x, f32 y, f32 size, f32 spacing)
{
    GXColor shadow = { 0, 0, 0x30, 0 };

    shadow.a = color->a;
    return TEXT_CODES(&shadow, x, y, size, size, spacing, len, buf);
}

/* Same as hud_draw_msg_wrapped for two messages drawn one after the other. */
void hud_draw_msg2_wrapped(int x, int y, int maxlines, int w, int h, GXColor* color, int msg1, int msg2)
{
    u16 buf[0x100];
    HudLine lines[10];
    u16 dead1[2];
    u16 dead0[2];
    GXColor shadow = { 0, 0, 0x30, 0 };
    int limit;
    int nl;
    int sp;
    f32 fh;
    f32 scale;
    int lim1;
    int len;
    int i;
    int n;
    int j;
    int width;
    int word;

    nl = text_newline_code();
    sp = text_space_code();
    shadow.a = color->a;
    i = n = width = word = 0;
    for (j = 0; j < 10; j++) {
        lines[j].start = 0;
        lines[j].count = 0;
    }
    lines[0].start = 0;
    text_get_message(2, dead0, 4);
    text_format_codes(2, dead1, 1, "!?");
    len = text_get_message(0x100, buf, msg1);
    len += text_get_message(0x100 - len, &buf[len], msg2);
    limit = w * 2;
    lim1 = limit - 1;
    while (i < len) {
        int code = buf[i] & 0x1FFF;

        if (nl == code) {
            lines[n].count = width;
            i++;
            n++;
            width = 0;
            lines[n].start = i;
            word = 0;
        } else if (sp == code) {
            if (width > limit) {
                i -= word;
                lines[n].count = width - word;
                n++;
                width = 0;
                word = 0;
                lines[n].start = i;
            } else if (width == limit) {
                lines[n].count = width;
                i++;
                n++;
                width = 0;
                lines[n].start = i;
                word = 0;
            } else if (width == lim1) {
                lines[n].count = width;
                i++;
                n++;
                width = 0;
                lines[n].start = i;
                word = 0;
            } else {
                word = 0;
                i++;
                width++;
            }
        } else {
            width++;
            word++;
            i++;
        }
        if (i == len && width > limit) {
            i -= word;
            lines[n].count = width - word;
            n++;
            width = 0;
            word = 0;
            lines[n].start = i;
        }
    }
    lines[n].count = width;
    if (n + 1 > maxlines) {
        scale = (f32) (h * maxlines / (n + 1));
    } else {
        scale = (f32) h;
    }
    fh = (f32) h;
    for (j = 0; j < n + 1; j++) {
        TEXT_CODES(&shadow, (f32) (x + 2), 2.0f + (f32) y + (1.0f + scale) * (f32) j, fh, scale, 0.0f, lines[j].count, &buf[lines[j].start]);
        TEXT_CODES(color, (f32) x, (f32) y + (1.0f + scale) * (f32) j, fh, scale, 0.0f, lines[j].count, &buf[lines[j].start]);
    }
}

/* Draws msg1, a number and msg2 on one line with a shadow. A msg1 that is a single space is left out. */
void hud_draw_msg_value(int x, int y, int size, GXColor* color, int msg1, int value, int msg2)
{
    GXColor shadow = { 0, 0, 0x30, 0 };
    u16 buf[0x64];
    int space;
    int len;

    space = text_space_code();
    shadow.a = color->a;
    len = text_get_message(0x64, buf, msg1);
    if (len == 1 && (buf[0] & 0x1FFF) == space) {
        len = 0;
    }
    len += text_format_codes(0x64, &buf[len], 0, "%d", value);
    len += text_get_message(0x64 - len, &buf[len], msg2);
    TEXT_CODES(&shadow, (f32) (x + 2), (f32) (y + 2), (f32) size, (f32) size, 0.0f, len, buf);
    TEXT_CODES(color, (f32) x, (f32) y, (f32) size, (f32) size, 0.0f, len, buf);
}

/* Empties the six rows of a panel and sets its position and alpha. */
void hud_panel_init(HudPanel* panel, int x, int y, int alpha)
{
    int i;

    panel->flags = 0;
    panel->draw_count = 0;
    panel->x = x;
    panel->y = y;
    panel->unk10 = 0;
    panel->unk14 = 0;
    panel->rgb[0] = 0x80;
    panel->rgb[1] = 0x80;
    panel->rgb[2] = 0x80;
    panel->alpha = alpha;
    for (i = 0; i < 6; i++) {
        panel->icon[i] = 0;
        panel->len[i] = 0;
        panel->msg[i] = 0;
    }
}

/* Sets a panel row's icon and message and measures its length. */
void hud_panel_set_row(HudPanel* panel, int row, int icon, u16 msg)
{
    u16 buf[0x14];

    panel->msg[row] = msg;
    panel->len[row] = text_get_message(0x14, buf, msg);
    panel->icon[row] = icon;
}

/*
 * Placeholder: literals 426, 466 and 442 of a stripped function; they sit in the original .rodata after the -32.0 of
 * hud_panel_draw.
 * Matching shape: docs/hard-functions.md, hud_dead_span.
 */
f32 hud_dead_span(f32 v)
{
    if (v < 426.0f) {
        v = 426.0f;
    }
    if (v > 466.0f) {
        v = 466.0f;
    }
    return v + 442.0f;
}

/* Draws each non-empty panel row as a frame sized to its text, with the icon at the left. */
void hud_panel_draw(HudPanel* p)
{
    GXColor color = { 0x80, 0x80, 0x80, 0x80 };
    int i;
    int w;

    for (i = 0; i < 6; i++) {
        if (p->len[i] != 0) {
            color.a = p->alpha;
            w = 0x90;
            if (p->len[i] <= 0xC) {
                w = p->len[i] * 0xC;
            }
            ui_draw_frame_alpha(0, (f32) p->x, (f32) (p->y + i * 0x20), (f32) (w + 0x38), 32.0f, p->alpha);
            hud_draw_msg_fit(p->x + 0x28, p->y + 4 + i * 0x20, 6, 24, &color, p->msg[i]);
            ui_draw_icon_alpha(p->icon[i], (f32) (p->x + 0x10), (f32) (p->y + 0x10 + i * 0x20), -32.0f, -32.0f, p->alpha);
        }
    }
}

/* Arena addresses of the loaded map files: the terrain, the world file and the mission script. */
void* map_get_terrain_file(void)
{
    return game_arena_base + 0x148000;
}

void* map_get_world_file(void)
{
    return (void*) (((uintptr_t) game_arena_base + 0x15213F) & ~0x1F);
}

MissionScript* map_get_script(void)
{
    return (MissionScript*) ((((uintptr_t) game_arena_base + 0x15213F) & ~0x1F) + 0x61F & ~0x1F);
}

/* Command `index` of the loaded mission script. */
ScriptCmd* map_script_cmd(int index)
{
    return (ScriptCmd*) ((uintptr_t) map_get_script() + GAME_OFFSETOF(MissionScript, cmd) + index * sizeof(ScriptCmd));
}

/* The memory card work context, in the arena after the map files. */
void* save_get_ctx(void)
{
#ifdef TARGET_PC
    /* PC: a host block with room for a save image larger than the arena leaves after the context (0x7640 bytes) */
    return port_save_ctx();
#else
    return (void*) (((((((uintptr_t) game_arena_base + 0x15213F) & ~0x1F) + 0x61F) & ~0x1F) + 0x414F) & ~0x1F);
#endif
}

/* Converts between a script command's index and its byte offset in the script. */
u16 map_script_index_to_offset(int index)
{
    return index * sizeof(ScriptCmd) + GAME_OFFSETOF(MissionScript, cmd);
}

int map_script_offset_to_index(u16 offset)
{
    return (offset - 0x130) / 16; /* x64-safe: MissionScript is a pointer-free file image (0x130 = cmd, 16 =
                                     sizeof(ScriptCmd)) */
}

/* Loads the command at the script context's pc. Returns its opcode, SCRIPT_FETCH_MARKER for a block marker,
   SCRIPT_FETCH_SKIP for a skip record and 0 for any other kind. */
int map_script_fetch(MapScriptCtx* s)
{
    u8 kind;

#ifdef TARGET_PC
    /* PC: the offset is signed, as pc can be "negative" for a map without a script (32-bit arithmetic wraps). */
    s->cmd = (ScriptCmd*) ((uintptr_t) map_get_script() + GAME_OFFSETOF(MissionScript, cmd) + (intptr_t) (s32) (s->pc * (u32) sizeof(ScriptCmd)));
#else
    s->cmd = (ScriptCmd*) ((uintptr_t) map_get_script() + GAME_OFFSETOF(MissionScript, cmd) + s->pc * sizeof(ScriptCmd));
#endif
    kind = s->cmd->kind;
    if (kind == SCRIPT_KIND_MARKER) {
        return SCRIPT_FETCH_MARKER;
    }
    if (kind == SCRIPT_KIND_CMD) {
        return s->cmd->op;
    }
    return kind == SCRIPT_KIND_SKIP ? SCRIPT_FETCH_SKIP : 0;
}

/* System icon of a skill by its category. Ids from 0x3D up get the default icon. */
int skill_icon(u8 id)
{
    if (id < 0x3D) {
        switch (skill_def_get(id)->category) {
        case 0:
            return 0x36;
        case 1:
        case 2:
        case 3:
            return 0x41;
        case 4:
            return 0x42;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            return 0x43;
        default:
            return 0x41;
        }
    }
    return 0x41;
}

/* Draws the 31 segments of a 3D line strip. */
void hud_draw_line_strip(HudLineStrip* ls, MtxPtr view)
{
    HudLineQ q;
    u8* cursor;
    GfxOT* ot;
    f32 depth;
    int i;

    cursor = gfx_group_begin();
    ot = gfx_get_ot();
    q.flags = GFX_PRIM_LINE_STRIP;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    gfx_queue_line_width(ls->width, 5, NULL, 0);
    prim_set_blend_mode((GfxPrim*) &q, ls->blend);
    prim_set_mtx((GfxPrim*) &q, 1);
    q.color.r = ls->color.r;
    q.color.g = ls->color.g;
    q.color.b = ls->color.b;
    q.color.a = ls->color.a;
    for (i = 0; i < 0x1F; i++) {
        if (math_prim_to_view(&ls->pt[i], view, (GfxPrim*) &q, &depth)) {
            gfx_submit((GfxPrim*) &q, NULL, 0);
        }
    }
    gfx_queue_line_width(-1, 5, NULL, 0);
    gfx_group_end((GfxPrim*) cursor, ot, -1);
}

/* Draws a four-colour quad: in screen space with an optional mirrored copy below it (flag 0x100000), or in 3D through
   the view matrix. */
void hud_draw_bar(HubBar* bar, MtxPtr view)
{
    HudQuadC q;
    GfxOT* ot;
    f32 depth[3];

    ot = gfx_get_ot();
    q.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.layers = 3;
    q.extra = 0;
    q.vtx_prog_lo = 0x9B9B9B9B;
    q.vtx_prog_hi = 0;
    q.next = 0;
    prim_set_blend_mode((GfxPrim*) &q, bar->blend);
    q.v[0].color = *(GXColor*) bar->c[0];
    q.v[1].color = *(GXColor*) bar->c[1];
    q.v[2].color = *(GXColor*) bar->c[2];
    q.v[3].color = *(GXColor*) bar->c[3];
    if (bar->flags & HUD_SCREEN) {
        prim_set_mtx((GfxPrim*) &q, 2);
        q.v[0].pos.x = bar->v[0].x;
        q.v[0].pos.y = bar->v[0].y;
        q.v[0].pos.z = 633.0f;
        q.v[1].pos.x = bar->v[1].x;
        q.v[1].pos.y = bar->v[1].y;
        q.v[1].pos.z = 633.0f;
        q.v[2].pos.x = bar->v[2].x;
        q.v[2].pos.y = bar->v[2].y;
        q.v[2].pos.z = 633.0f;
        q.v[3].pos.x = bar->v[3].x;
        q.v[3].pos.y = bar->v[3].y;
        q.v[3].pos.z = 633.0f;
        gfx_draw_prim((GfxPrim*) &q);
        if (bar->flags & HUD_BAR_MIRROR) {
            q.v[0].pos.x = bar->v[0].x;
            q.v[0].pos.y = bar->v[3].y + (bar->v[3].y - bar->v[0].y);
            q.v[0].pos.z = 633.0f;
            q.v[1].pos.x = bar->v[1].x;
            q.v[1].pos.y = bar->v[2].y + (bar->v[2].y - bar->v[1].y);
            q.v[1].pos.z = 633.0f;
            q.v[2].pos.x = bar->v[2].x;
            q.v[2].pos.y = bar->v[2].y;
            q.v[2].pos.z = 633.0f;
            q.v[3].pos.x = bar->v[3].x;
            q.v[3].pos.y = bar->v[3].y;
            q.v[3].pos.z = 633.0f;
            gfx_draw_prim((GfxPrim*) &q);
        }
    } else {
        prim_set_mtx((GfxPrim*) &q, 1);
        if (math_prim_to_view((Vec*) &bar->v[0], view, (GfxPrim*) &q, depth)) {
            gfx_submit((GfxPrim*) &q, ot, (u32) (4.0f * depth[0]));
        }
    }
    bar->draw_count++;
}

/* Draws a 2D sprite, its image or the slot texture when it has none. Flag 0x80000 draws it at once instead of queueing
   it. */
void hud_draw_sprite(Sprite2D* s)
{
    HudQuad2 q;
    GfxOT* ot;

    ot = gfx_get_ot();
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    if (s->image != NULL) {
        q.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_tex((GfxPrim*) &q, s->image, 0, 0, 0, (s->flags >> HUD_BIT_LINEAR) & 1, (s->flags >> HUD_BIT_LINEAR) & 1);
    } else {
        q.flags |= GFX_PRIM_Z_ALWAYS | GFX_PRIM_EFB_COPY;
        prim_set_slot_tex_keep_mode((GfxPrim*) &q, 1, 0);
    }
    prim_set_blend_mode((GfxPrim*) &q, s->blend);
    prim_set_mtx((GfxPrim*) &q, 2);
    q.color.r = s->color[0];
    q.color.g = s->color[1];
    q.color.b = s->color[2];
    q.color.a = s->color[3];
    q.v[0].uv = *(GfxUV*) &s->u0;
    q.v[0].pos.x = s->x;
    q.v[0].pos.y = s->y;
    q.v[0].pos.z = 633.0f;
    q.v[1].uv = *(GfxUV*) &s->u1;
    q.v[1].pos.x = s->x + s->w;
    q.v[1].pos.y = s->y + s->h;
    q.v[1].pos.z = 633.0f;
    if (s->flags & HUD_SCREEN) {
        gfx_draw_prim((GfxPrim*) &q);
    } else {
        gfx_submit((GfxPrim*) &q, ot, 0);
    }
    s->draw_count++;
}

/* Draws a 2D sprite turned by its angle around its centre. */
void hud_draw_rot_sprite(HudRotSprite* r)
{
    HudQuad4 q;
    Mtx m;
    Vec rot;
    Vec corner;
    GfxOT* ot;
    f32 hw;
    f32 hh;

    ot = gfx_get_ot();
    hw = r->s.w / 2.0f;
    hh = r->s.h / 2.0f;
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.tag = 0x70;
    q.layers = 3;
    q.extra = 0;
    q.vtx_prog_lo = 0xD9D9D9DB;
    q.vtx_prog_hi = 9;
    q.next = 0;
    if (r->s.image != NULL) {
        q.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_tex((GfxPrim*) &q, r->s.image, 0, 0, 0, (r->s.flags >> HUD_BIT_LINEAR) & 1, (r->s.flags >> HUD_BIT_LINEAR) & 1);
        prim_set_blend_mode((GfxPrim*) &q, r->s.blend);
    }
    prim_set_mtx((GfxPrim*) &q, 2);
    q.color.r = r->s.color[0];
    q.color.g = r->s.color[1];
    q.color.b = r->s.color[2];
    q.color.a = r->s.color[3];
    rot.y = 0.0f;
    rot.x = 0.0f;
    rot.z = r->angle;
    math_mtx_euler(m, &rot);
    corner.z = 633.0f;
    corner.x = -hw;
    corner.y = -hh;
    PSMTXMultVec(m, &corner, &corner);
    corner.x += r->s.x;
    corner.y += r->s.y;
    q.v[0].pos = corner;
    corner.x = hw;
    corner.y = -hh;
    corner.z = 633.0f;
    PSMTXMultVec(m, &corner, &corner);
    corner.x += r->s.x;
    corner.y += r->s.y;
    q.v[1].pos = corner;
    corner.x = hw;
    corner.y = hh;
    corner.z = 633.0f;
    PSMTXMultVec(m, &corner, &corner);
    corner.x += r->s.x;
    corner.y += r->s.y;
    q.v[2].pos = corner;
    corner.x = -hw;
    corner.y = hh;
    corner.z = 633.0f;
    PSMTXMultVec(m, &corner, &corner);
    corner.x += r->s.x;
    corner.y += r->s.y;
    q.v[3].pos = corner;
    q.v[0].uv.u = r->s.u0;
    q.v[0].uv.v = r->s.v0;
    q.v[1].uv.u = r->s.u1;
    q.v[1].uv.v = r->s.v0;
    q.v[2].uv.u = r->s.u1;
    q.v[2].uv.v = r->s.v1;
    q.v[3].uv.u = r->s.u0;
    q.v[3].uv.v = r->s.v1;
    if (r->s.flags & HUD_SCREEN) {
        gfx_draw_prim((GfxPrim*) &q);
    } else {
        gfx_submit((GfxPrim*) &q, ot, 0);
    }
    r->s.draw_count++;
}

/* Steps a full-screen fade in or out and draws it. */
void hud_draw_fade(HubFade* fade)
{
    DrawRect rect;

    gfx_get_ot();
    if (fade->flags & FADE_IN) {
        if (!step_down_u8(&fade->alpha, 0, fade->step)) {
            fade->flags &= ~FADE_IN;
            fade->flags &= ~FADE_ACTIVE;
        }
    }
    if (fade->flags & FADE_OUT) {
        if (!step_up_u8(&fade->alpha, 0x80, fade->step)) {
            fade->flags &= ~FADE_OUT;
        }
    }
    rect.flags = GFX_PRIM_RECT;
    rect.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    rect.layers = 1;
    rect.extra = 0;
    rect.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    rect.vtx_prog_hi = 0;
    rect.next = 0;
    prim_set_mtx((GfxPrim*) &rect, 2);
    rect.color.r = fade->rgb[0];
    rect.color.g = fade->rgb[1];
    rect.color.b = fade->rgb[2];
    rect.color.a = fade->alpha;
    rect.x0 = -320.0f;
    rect.y0 = -240.0f;
    rect.z0 = 633.0f;
    rect.x1 = 320.0f;
    rect.y1 = 240.0f;
    rect.z1 = 633.0f;
    prim_set_blend_mode((GfxPrim*) &rect, 0);
    gfx_draw_prim((GfxPrim*) &rect);
}

/* Tints the whole screen with a colour, then draws texture slot 3 over it. */
void hud_draw_tint(GXColor* color)
{
    DrawRect rect;
    DrawQuad q;

    gfx_get_ot();
    rect.flags = GFX_PRIM_RECT;
    rect.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    rect.layers = 1;
    rect.extra = 0;
    rect.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    rect.vtx_prog_hi = 0;
    rect.next = 0;
    prim_set_mtx((GfxPrim*) &rect, 2);
    rect.color.r = color->r;
    rect.color.g = color->g;
    rect.color.b = color->b;
    rect.color.a = color->a;
    rect.x0 = -320.0f;
    rect.y0 = -240.0f;
    rect.z0 = 633.0f;
    rect.x1 = 320.0f;
    rect.y1 = 240.0f;
    rect.z1 = 633.0f;
    prim_set_blend_mode((GfxPrim*) &rect, 3);
    gfx_draw_prim((GfxPrim*) &rect);
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS | GFX_PRIM_EFB_COPY;
    prim_set_slot_tex_keep_mode((GfxPrim*) &q, 3, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    q.tex0.color.r = 0x80;
    q.tex0.color.g = 0x80;
    q.tex0.color.b = 0x80;
    q.tex0.color.a = 0x80;
    q.tex0.u = 0.0f;
    q.tex0.v = 0.0f;
    q.x0 = -320.0f;
    q.y0 = -240.0f;
    q.z0 = 633.0f;
    q.uv1.u = 1.0f;
    q.uv1.v = 1.0f;
    q.x1 = 320.0f;
    q.y1 = 240.0f;
    q.z1 = 633.0f;
    prim_set_blend_mode((GfxPrim*) &q, 0);
    gfx_draw_prim((GfxPrim*) &q);
}

/* Draws a cloud of 3D sprite particles, optionally rotated once by the effect's rotation and growing with age. */
void hud_draw_sparks(HudSparks* w, MtxPtr view)
{
    HudQuad2 q;
    Mtx m;
    Vec pos;
    f32 depth;
    GfxOT* ot;
    int i;
    f32 scale;
    f32 dx;
    f32 dy;

    ot = gfx_get_ot();
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    prim_set_mtx((GfxPrim*) &q, 1);
    prim_set_blend_mode((GfxPrim*) &q, w->blend);
    *(u32*) &q.color = *(u32*) &w->color;
    q.v[0].uv = w->uv0;
    q.v[1].uv = w->uv1;
    prim_set_tex((GfxPrim*) &q, w->tex, 0, 0, 0, 0, 0);
    if (w->flags & HUD_SPARKS_ROTATE) {
        math_mtx_euler(m, &w->rot);
        for (i = 0; i < w->count; i++) {
            pos.x = w->parts[i].pos.x;
            pos.y = w->parts[i].pos.y;
            pos.z = w->parts[i].pos.z;
            PSMTXMultVec(m, &pos, &pos);
            w->parts[i].pos.x = pos.x;
            w->parts[i].pos.y = pos.y;
            w->parts[i].pos.z = pos.z;
        }
    }
    scale = 0.1f;
    for (i = 0; i < w->count; i++) {
        if (w->parts[i].alpha < w->color.a) {
            q.color.a = w->parts[i].alpha;
        } else {
            q.color.a = w->color.a;
        }
        dx = scale * w->sx;
        dy = scale * w->sy;
        if (w->parts[i].age >= 0) {
            if (math_world_to_view(&w->parts[i].pos, view, &q.v[0].pos, &depth)) {
                w->flags |= HUD_SPARK_IN_VIEW;
            }
            if (w->flags & HUD_SPARKS_GROW) {
                dx += 0.01f * (w->sx * w->grow * (f32) w->parts[i].age);
                dy += 0.01f * (w->sy * w->grow * (f32) w->parts[i].age);
            }
            q.v[1].pos.x = q.v[0].pos.x + dx;
            q.v[1].pos.y = q.v[0].pos.y - dy;
            q.v[1].pos.z = q.v[0].pos.z;
            q.v[0].pos.x -= dx;
            q.v[0].pos.y += dy;
            if ((w->flags & HUD_SPARK_IN_VIEW) && w->parts[i].age >= 0) {
                gfx_submit((GfxPrim*) &q, ot, (u32) (4.0f * depth));
            }
            w->flags &= ~HUD_SPARK_IN_VIEW;
        }
        if (!(w->flags & HUD_FROZEN)) {
            w->parts[i].age++;
        }
    }
    if (!(w->flags & HUD_FROZEN)) {
        w->draw_count++;
    }
}

/* Draws a 2D polyline with two end colours. */
void hud_draw_polyline(HudPolyline* pl)
{
    HudLineC q;
    u8* cursor;
    GfxOT* ot;
    int i;

    cursor = gfx_group_begin();
    ot = gfx_get_ot();
    q.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_LINE_STRIP;
    q.tag = GFX_PRIM_SIZE_COLOR_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_COLOR_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    gfx_queue_line_width(pl->width, 5, NULL, 0);
    prim_set_blend_mode((GfxPrim*) &q, pl->blend);
    q.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_mtx((GfxPrim*) &q, 2);
    q.v[0].color = pl->c0;
    q.v[1].color = pl->c1;
    for (i = 0; i < pl->count - 1; i++) {
        q.v[0].pos.x = pl->pts[i].x;
        q.v[0].pos.y = pl->pts[i].y;
        q.v[0].pos.z = 633.0f;
        q.v[1].pos.x = pl->pts[i + 1].x;
        q.v[1].pos.y = pl->pts[i + 1].y;
        q.v[1].pos.z = 633.0f;
        gfx_draw_prim((GfxPrim*) &q);
    }
    gfx_queue_line_width(-1, 5, NULL, 0);
    gfx_group_end((GfxPrim*) cursor, ot, -1);
}

/* Draws a textured 3D trail; with flag 0x10000000 the texture scrolls along it. */
void hud_draw_trail_3d(HudTrail* t, MtxPtr view)
{
    HudQuad2 q;
    u8* cursor;
    GfxOT* ot;
    f32 depth[3];
    int i;
    Vec* p0;
    Vec* p1;
    f32 seg_len;
    f32 dy;
    f32 dx;
    f32 dz;
    f32 sx;
    f32 sy;
    f32 sz;

    cursor = gfx_group_begin();
    ot = gfx_get_ot();
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_LINE_STRIP;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_mtx((GfxPrim*) &q, 1);
    gfx_queue_line_width(t->width, 5, NULL, 0);
    prim_set_blend_mode((GfxPrim*) &q, t->blend);
    q.color.r = t->color.r;
    q.color.g = t->color.g;
    q.color.b = t->color.b;
    q.color.a = t->color.a;
    if (t->flags & HUD_TRAIL_SCROLL) {
        prim_set_tex((GfxPrim*) &q, t->tex, 0, 1, 1, 0, 0);
        if (!(t->flags & HUD_FROZEN)) {
            t->phase += 0.1f;
        }
        if (t->phase >= 1.0f) {
            t->phase = 0.0f;
        }
        q.v[0].uv.u = t->u0;
        q.v[1].uv.u = t->u1;
    } else {
        prim_set_tex((GfxPrim*) &q, t->tex, 0, 0, 0, 0, 0);
        q.v[0].uv.u = t->u0;
        q.v[0].uv.v = t->v0;
        q.v[1].uv.u = t->u1;
        q.v[1].uv.v = t->v1;
    }
    for (i = 0; i < t->count - 1; i++) {
        if (t->flags & HUD_TRAIL_SCROLL) {
            q.v[0].uv.v = t->phase;
            p1 = &t->pts[i + 1];
            p0 = &t->pts[i];
            dx = p1->x - p0->x;
            dy = p1->y - p0->y;
            dz = p1->z - p0->z;
            sx = dx * dx;
            sy = dy * dy;
            sz = dz * dz;
            seg_len = sqrtf(sx + sy + sz);
            q.v[1].uv.v = t->phase + seg_len / t->length;
        }
        if (math_prim_to_view(&t->pts[i], view, (GfxPrim*) &q, depth)) {
            gfx_submit((GfxPrim*) &q, NULL, 0);
        }
    }
    gfx_queue_line_width(-1, 5, NULL, 0);
    gfx_group_end((GfxPrim*) cursor, ot, -1);
}

/* Draws a textured 2D trail; with flag 0x10000000 the texture scrolls along it. */
void hud_draw_trail(HudTrail* t)
{
    HudQuad2 q;
    Vec* pp[2];
    u8* cursor;
    GfxOT* ot;
    int i;
    f32 seg_len;
    f32 dy;
    f32 dx;
    f32 dz;
    f32 sx;
    f32 sy;
    f32 sz;

    cursor = gfx_group_begin();
    ot = gfx_get_ot();
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_LINE_STRIP;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_mtx((GfxPrim*) &q, 2);
    gfx_set_line_width(t->width, 5);
    prim_set_blend_mode((GfxPrim*) &q, t->blend);
    q.color.r = t->color.r;
    q.color.g = t->color.g;
    q.color.b = t->color.b;
    q.color.a = t->color.a;
    if (t->flags & HUD_TRAIL_SCROLL) {
        prim_set_tex((GfxPrim*) &q, t->tex, 0, 1, 1, 0, 0);
        if (!(t->flags & HUD_FROZEN)) {
            t->phase += 0.1f;
        } else {
            t->phase = 0.0f;
        }
        if (t->phase >= 1.0f) {
            t->phase = 0.0f;
        }
        q.v[0].uv.u = t->u0;
        q.v[1].uv.u = t->u1;
    } else {
        prim_set_tex((GfxPrim*) &q, t->tex, 0, 0, 0, 0, 0);
        q.v[0].uv.u = t->u0;
        q.v[0].uv.v = t->v0;
        q.v[1].uv.u = t->u1;
        q.v[1].uv.v = t->v1;
    }
    for (i = 0; i < t->count - 1; i++) {
        if (t->flags & HUD_TRAIL_SCROLL) {
            q.v[0].uv.v = t->phase;
            pp[0] = t->pts;
            pp[1] = &pp[0][i + 1];
            pp[0] = &pp[0][i];
            dx = pp[1]->x - pp[0]->x;
            dy = pp[1]->y - pp[0]->y;
            dz = pp[1]->z - pp[0]->z;
            sx = dx * dx;
            sy = dy * dy;
            sz = dz * dz;
            seg_len = sqrtf(sx + sy + sz);
            q.v[1].uv.v = t->phase + seg_len / t->length;
        }
        q.v[0].pos.x = t->pts[i].x;
        q.v[0].pos.y = t->pts[i].y;
        q.v[0].pos.z = 633.0f;
        q.v[1].pos.x = t->pts[i + 1].x;
        q.v[1].pos.y = t->pts[i + 1].y;
        q.v[1].pos.z = 633.0f;
        gfx_draw_prim((GfxPrim*) &q);
    }
    gfx_set_line_width(-1, 5);
    gfx_group_end((GfxPrim*) cursor, ot, -1);
}

/* Draws textured 3D quads, each turned by its own rotation. */
void hud_draw_billboards(HudBillboards* w, MtxPtr view)
{
    HudQuadCT q;
    Vec pts[4];
    Mtx m;
    f32 depth[4];
    int off;
    GfxOT* ot;
    int i;
    int k;

    ot = gfx_get_ot();
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.tag = 0x78;
    q.layers = 3;
    q.extra = 0;
    q.vtx_prog_lo = 0xDB9DB9DB;
    q.vtx_prog_hi = 0x9DB9;
    q.next = 0;
    prim_set_mtx((GfxPrim*) &q, 1);
    prim_set_tex((GfxPrim*) &q, w->tex, 0, 0, 0, 1, 1);
    prim_set_blend_mode((GfxPrim*) &q, 1);
    i = 0;
    off = 0;
    *(u32*) &q.v[0].color = *(u32*) &q.v[1].color = *(u32*) &q.v[2].color = *(u32*) &q.v[3].color = w->color;
    q.v[0].uv.u = w->u0;
    q.v[0].uv.v = w->v0;
    q.v[1].uv.u = w->u1;
    q.v[1].uv.v = w->v0;
    q.v[2].uv.u = w->u1;
    q.v[2].uv.v = w->v1;
    q.v[3].uv.u = w->u0;
    q.v[3].uv.v = w->v1;
    for (; i < w->count; i++) {
        math_mtx_euler(m, (Vec*) ((u8*) w->rots + off)); /* x64-safe: off steps over pointer-free Vec records */
        for (k = 0; k < 4; k++) {
            PSMTXMultVec(m, &w->corners[k], &pts[k]);
        }
        if (math_prim_to_view(pts, view, (GfxPrim*) &q, depth)) {
            gfx_submit((GfxPrim*) &q, ot, (u32) (4.0f * depth[0]));
        }
        off += sizeof(Vec);
    }
}

/* Sets up a rectangular frame drawn as a scrolling gold trail around the given screen rectangle. */
void hud_frame_init(HudFrame* f, int x, int y, int w, int h)
{
    f->flags = 0;
    f->draw_count = 0;
    f->x = -320.0f + (f32) x;
    f->y = -240.0f + (f32) y;
    f->w = (f32) w;
    f->h = (f32) h;
    f->ix = f->jx = x;
    f->iy = f->jy = y;
    f->iw = f->jw = w;
    f->ih = f->jh = h;
    f->trail.flags = HUD_TRAIL_SCROLL;
    f->trail.draw_count = 0;
    f->trail.blend = 0;
    f->trail.width = 0x30;
    f->trail.count = 5;
    f->trail.group = 0;
    f->trail.index = 1;
    f->trail.sub = 4;
    f->trail.tex = (GameTexBuf*) asset_get_image(f->trail.group, f->trail.index, f->trail.sub);
    f->trail.length = 8.0f;
    f->trail.phase = 0.1f;
    f->trail.u0 = 0.0f;
    f->trail.v0 = 0.0f;
    f->trail.u1 = 0.0f;
    f->trail.v1 = 1.0f;
    f->trail.color.r = 0x80;
    f->trail.color.g = 0x60;
    f->trail.color.b = 0x10;
    f->trail.color.a = 0x80;
    f->trail.pts = f->pts;
    f->pts[0].x = f->x;
    f->pts[1].x = f->x + f->w;
    f->pts[2].x = f->x + f->w;
    f->pts[3].x = f->x;
    f->pts[4].x = f->x;
    f->pts[0].y = f->y;
    f->pts[1].y = f->y;
    f->pts[2].y = f->y + f->h;
    f->pts[3].y = f->y + f->h;
    f->pts[4].y = f->y;
}

/* Draws the frame's trail around its current rectangle. */
void hud_frame_draw(HudFrame* f)
{
    f->pts[0].x = f->x;
    f->pts[1].x = f->x + f->w;
    f->pts[2].x = f->x + f->w;
    f->pts[3].x = f->x;
    f->pts[4].x = f->x;
    f->pts[0].y = f->y;
    f->pts[1].y = f->y;
    f->pts[2].y = f->y + f->h;
    f->pts[3].y = f->y + f->h;
    f->pts[4].y = f->y;
    hud_draw_trail(&f->trail);
}

/* Draws the unit status window: the marshal portrait, separator lines, the page of monster `mon` (3: the marshal), the
   three monster pictures and their HP bars and levels. Page 3 leaves out the pictures. Always returns 0. */
int hud_draw_unit_panel(ArmySlot* a, int x, int y, int mon, int page, u8 alpha)
{
    HubBar bar;
    HudRotSprite spr;
    HudTrail tr;
    Vec pts[2];
    f32 ys[6];
    Formation* fm;
    int idx;
    int cx1;
    int ty;
    HudMonView* slot;
    int i;
    int cx0;
    f32 fx0;
    f32 fx1;
    f32 fy0;
    f32 fy1;
    f32 ratio;
    f32 end;
    f32 by0;
    f32 by1;

    /* Templates of the sprite, the separator trail and the HP bar. */
    spr.s.flags = HUD_SCREEN | HUD_LINEAR;
    spr.s.draw_count = 0;
    spr.s.blend = 0;
    spr.s.u0 = 0.0f;
    spr.s.v0 = 0.0f;
    spr.s.u1 = 1.0f;
    spr.s.v1 = 1.0f;
    spr.s.color[0] = 0x80;
    spr.s.color[1] = 0x80;
    spr.s.color[2] = 0x80;
    spr.s.color[3] = alpha;
    tr.flags = HUD_TRAIL_SCROLL | HUD_FROZEN;
    tr.draw_count = 0;
    tr.blend = 1;
    tr.width = 0xC;
    tr.count = 2;
    tr.group = 0;
    tr.index = 1;
    tr.sub = 5;
    tr.tex = (GameTexBuf*) asset_get_image(tr.group, tr.index, tr.sub);
    tr.length = 8.0f;
    tr.phase = 0.0f;
    tr.u0 = 0.0f;
    tr.v0 = 0.0f;
    tr.u1 = 0.0f;
    tr.v1 = 1.0f;
    tr.color.r = 0x80;
    tr.color.g = 0x80;
    tr.color.b = 0x80;
    tr.color.a = alpha;
    tr.pts = pts;
    fx0 = 10.0f + (-320.0f + (f32) x);
    fx1 = 260.0f + fx0;
    fy0 = 36.0f + (8.0f + (-240.0f + (f32) y));
    pts[0].x = fx0;
    pts[0].y = fy0;
    pts[0].z = 0.0f;
    pts[1].x = fx1;
    pts[1].y = fy0;
    pts[1].z = 0.0f;
    bar.flags = HUD_SCREEN | HUD_BAR_MIRROR;
    bar.draw_count = 0;
    bar.blend = 0;
    bar.c[1][1] = 0x20;
    bar.c[0][1] = 0x20;
    bar.c[3][1] = 0x80;
    bar.c[2][1] = 0x80;
    bar.c[0][0] = 0;
    bar.c[0][2] = 0;
    bar.c[0][3] = alpha;
    bar.v[0].x = 0.0f;
    bar.v[0].y = 0.0f;
    bar.c[1][0] = 0;
    bar.c[1][2] = 0;
    bar.c[1][3] = alpha;
    bar.v[1].x = 0.0f;
    bar.v[1].y = 0.0f;
    bar.c[2][0] = 0;
    bar.c[2][2] = 0;
    bar.c[2][3] = alpha;
    bar.v[2].x = 0.0f;
    bar.v[2].y = 0.0f;
    bar.c[3][0] = 0;
    bar.c[3][2] = 0;
    bar.c[3][3] = alpha;
    bar.v[3].x = 0.0f;
    bar.v[3].y = 0.0f;
    /* The window and the faded marshal portrait behind it. */
    ui_draw_frame_alpha(1, (f32) x, (f32) y, 280.0f, 448.0f, alpha);
    fm = formation_get(a->id >> 4, a->id & 0xF);
    if (fm == NULL) {
        return 0;
    }
    spr.s.image = asset_get_image(5, fm->marshal, 0);
    spr.s.color[3] = alpha >> 3;
    spr.s.u0 = 0.2688356f;
    spr.s.v0 = 0.0f;
    spr.s.u1 = 0.7311644f;
    spr.s.v1 = 1.0f;
    spr.s.x = -320.0f + (f32) (x + 5);
    spr.s.y = -240.0f + (f32) (y + 5);
    spr.s.w = 270.0f;
    spr.s.h = 438.0f;
    hud_draw_sprite(&spr.s);
    spr.s.color[3] = alpha;
    spr.s.u0 = 0.0f;
    spr.s.u1 = 1.0f;
    /* Five separator lines, the lower three coloured by page. */
    ys[0] = -240.0f + (f32) (y + 0x2C);
    ys[1] = -240.0f + (f32) (y + 0x50);
    ys[2] = -240.0f + (f32) (y + 0xE2);
    ys[3] = -240.0f + (f32) (y + 0xE5);
    ys[4] = -240.0f + (f32) (y + 0xE8);
    for (cx0 = 0; cx0 < 5; cx0++) {
        pts[0].y = pts[1].y = ys[cx0];
        if (cx0 > 1 && mon != 3) {
            if (page == 0) {
                tr.color.r = 0x10;
                tr.color.g = 0x80;
                tr.color.b = 0x10;
            } else if (page == 1) {
                tr.color.r = 0x80;
                tr.color.g = 0x10;
                tr.color.b = 0x10;
            } else {
                tr.color.r = 0x80;
                tr.color.g = 0x60;
                tr.color.b = 0x10;
            }
        } else {
            tr.color.r = 0x80;
            tr.color.g = 0x80;
            tr.color.b = 0x80;
        }
        hud_draw_trail(&tr);
        tr.blend = 1;
        tr.color.r = 0x80;
        tr.color.g = 0x80;
        tr.color.b = 0x80;
    }
    /* The monster's or the marshal's details. */
    if (mon < 3) {
        hud_draw_unit_monster(a, x, y, mon, page, alpha, &spr.s);
    } else if (mon == 3) {
        hud_draw_unit_marshal(a, x, y, alpha, &spr.s);
    } else {
        return 0;
    }
    /* Pictures of the three monsters. */
    if (page != 3) {
        spr.s.color[0] = 0x80;
        spr.s.color[1] = 0x80;
        spr.s.color[2] = 0x80;
        spr.s.color[3] = alpha;
        spr.s.w = 72.0f;
        spr.s.h = 72.0f;
        spr.s.y = -240.0f + (f32) (y + 0x14E);
        spr.s.image = asset_get_image(1, a->monster[1].id, 0);
        spr.s.x = -320.0f + (f32) (x + 0x11);
        if (a->monster[1].id != MONSTER_NONE) {
            hud_draw_sprite(&spr.s);
        }
        spr.s.image = asset_get_image(1, a->monster[0].id, 0);
        spr.s.x = -320.0f + (f32) (x + 0x68);
        if (a->monster[0].id != MONSTER_NONE) {
            hud_draw_sprite(&spr.s);
        }
        spr.s.image = asset_get_image(1, a->monster[2].id, 0);
        spr.s.x = -320.0f + (f32) (x + 0xBF);
        if (a->monster[2].id != MONSTER_NONE) {
            hud_draw_sprite(&spr.s);
        }
    }
    /* HP bars and levels of the three monsters, in display order. */
    ty = y + 0x1A2;
    cx0 = x + 0xD;
    cx1 = x + 0x3F;
    by0 = 4.0f + (-240.0f + (f32) ty);
    by1 = 4.0f + by0;
    bar.v[0].y = bar.v[1].y = by0;
    bar.v[2].y = bar.v[3].y = by1;
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            idx = 1;
        } else if (i == 1) {
            idx = 0;
        } else {
            idx = i;
        }
        if (page != 3) {
            ui_draw_frame_alpha(2, (f32) cx0, (f32) (y + 0x14A), 80.0f, 80.0f, alpha);
        }
        slot = (HudMonView*) ((u8*) a + idx * sizeof(ArmySlotMonster));
        if (slot->m.id != MONSTER_NONE) {
            ratio = 72.0f * ((f32) slot->m.stats.hp / (f32) slot->m.stats.hp_max);
            fx0 = 4.0f + (-320.0f + (f32) cx0);
            end = fx0 + ratio;
            bar.v[0].x = bar.v[3].x = fx0;
            bar.v[1].x = bar.v[2].x = end;
            if (ratio > 0.0) {
                hud_draw_bar(&bar, NULL);
            }
        }
        ui_draw_frame_alpha(2, (f32) cx0, (f32) ty, 80.0f, 16.0f, alpha);
        if (page != 3 && slot->m.id != MONSTER_NONE) {
            HUD_TEXT(0, (f32) cx1, (f32) (y + 0x186), 16.0f, 16.0f, 6.0f, alpha, "%2d", slot->m.stats.level);
        }
        cx0 += 0x57;
        cx1 += 0x57;
    }
    return 0;
}

/*
 * Placeholder: four UV rectangles (0x80 bytes of float templates) that no surviving function loads. They sit in the
 * original .rodata between the white template of hud_panel_draw and the templates of hud_draw_unit_marshal.
 * Matching shape: docs/hard-functions.md, hud_dead_uv.
 */
void hud_dead_uv(f32* out)
{
    f32 uv0[8] = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f };
    f32 uv1[8] = { 0.3f, 0.3f, 0.7f, 0.3f, 0.7f, 0.7f, 0.3f, 0.7f };
    f32 uv2[8] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f };
    f32 uv3[8] = { 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

    memcpy(out, uv0, sizeof(uv0));
    memcpy(out + 8, uv1, sizeof(uv1));
    memcpy(out + 16, uv2, sizeof(uv2));
    memcpy(out + 24, uv3, sizeof(uv3));
}

/* Matching shape: docs/hard-functions.md, hud_dead_wws. */
int hud_dead_wws(int len, u16* buf, f32 x, f32 y, f32 size, f32 spacing, u8 alpha)
{
    GXColor icon = { 0x80, 0x80, 0x80, 0 };
    GXColor white = { 0x80, 0x80, 0x80, 0 };
    GXColor shadow = { 0, 0, 0x30, 0 };

    icon.a = alpha;
    white.a = alpha;
    shadow.a = alpha;
    TEXT_CODES(&shadow, x, y, size, size, spacing, len, buf);
    TEXT_CODES(&icon, x, y, size, size, spacing, len, buf);
    return TEXT_CODES(&white, x, y, size, size, spacing, len, buf);
}

/* Draws the marshal part of the status window: name, level, experience, the three ratings out of ten, the blinking
   affinity mark and the ability once the marshal's level reaches it. */
int hud_draw_unit_marshal(ArmySlot* a, int x, int y, u8 alpha, Sprite2D* spr)
{
    GXColor cell = { 0x80, 0x80, 0x80, 0 };
    GXColor text = { 0x80, 0x80, 0x80, 0 };
    Formation* fm;
    int i;
    int row;
    int col;
    u32 req;

    text.a = alpha;
    cell.a = alpha;
    fm = formation_get(a->id >> 4, a->id & 0xF);
    if (fm == NULL) {
        return 0;
    }
    hud_draw_msg_fit(x + 0x2C, y + 0xC, 6, 24, &text, fm->marshal + 0x172);
    ui_draw_icon_alpha(a->monster[0].stats.move_kind + 0x44, (f32) (x + 0x18), (f32) (y + 0x18), 32.0f, 32.0f, alpha);
    ui_draw_icon_alpha(0x3F, (f32) (x + 0xDC), (f32) (y + 0x18), 40.0f, 24.0f, alpha);
    HUD_TEXT(0, (f32) (x + 0xF0), (f32) (y + 0x10), 20.0f, 20.0f, 6.0f, alpha, "%d", a->marshal.level);
    ui_draw_icon_alpha(0x40, (f32) (x + 0x34), (f32) (y + 0x3C), 48.0f, 24.0f, alpha);
    HUD_TEXT(0, (f32) (x + 0x50), (f32) (y + 0x34), 20.0f, 20.0f, 6.0f, alpha, "%d", a->marshal.exp);
    HUD_TEXT(0, (f32) (x + 0x14), (f32) (y + 0x58), 18.0f, 18.0f, 4.0f, alpha, "\x82\x61\x82\x60\x82\x73\x82\x73\x82\x6B\x82\x64\x81\x7C\x82\x6F");
    for (i = 0; i < 10; i++) {
        if (i < (a->marshal_rec->stat_a & 0xF)) {
            cell.r = cell.g = cell.b = 0x80;
        } else {
            cell.r = cell.g = cell.b = 0x40;
        }
        row = i / 5;
        col = i % 5;
        ui_draw_icon(0x39, &cell, (f32) (x + 0x20 + (col * 0x14 + row * 0xA)), (f32) (y + 0x74 + row * 0x14), 20.0f, 20.0f);
    }
    HUD_TEXT(0, (f32) (x + 0x96), (f32) (y + 0x58), 18.0f, 18.0f, 4.0f, alpha, "\x82\x6B\x82\x68\x82\x65\x82\x64\x81\x7C\x82\x6F");
    for (i = 0; i < 10; i++) {
        if (i < a->marshal_rec->stat_b) {
            cell.r = cell.g = cell.b = 0x80;
        } else {
            cell.r = cell.g = cell.b = 0x40;
        }
        row = i / 5;
        col = i % 5;
        ui_draw_icon(0x34, &cell, (f32) (x + 0xA2 + (col * 0x14 + row * 0xA)), (f32) (y + 0x74 + row * 0x14), 20.0f, 20.0f);
    }
    HUD_TEXT(0, (f32) (x + 0x3C), (f32) (y + 0x9C), 18.0f, 18.0f, 4.0f, alpha, "\x82\x60\x82\x62\x82\x73\x82\x68\x82\x6E\x82\x6D\x81\x7C\x82\x6F");
    for (i = 0; i < 10; i++) {
        if (i < a->marshal_rec->stat_c) {
            cell.r = cell.g = cell.b = 0x80;
        } else {
            cell.r = cell.g = cell.b = 0x40;
        }
        row = i / 5;
        col = i % 5;
        ui_draw_icon(0x38, &cell, (f32) (x + 0x48 + (col * 0x14 + row * 0xA)), (f32) (y + 0xB8 + row * 0x14), 20.0f, 20.0f);
    }
    spr->image = asset_get_image(0, 0, 9);
    spr->color[0] = a->marshal.aff[0];
    spr->color[1] = a->marshal.aff[1];
    spr->color[2] = a->marshal.aff[2];
    spr->x = -320.0f + (f32) (x + 0xCC);
    spr->y = -240.0f + (f32) (y + 0xA8);
    spr->w = 48.0f;
    spr->h = 48.0f;
    spr->color[3] = (u8) ((f32) hud_marshal_blink * ((f32) alpha / 128.0f));
    hud_draw_sprite(spr);
    if (hud_marshal_blink_timer % 30 < 15) {
        if ((int) hud_marshal_blink >= 0x62) {
            hud_marshal_blink -= 2;
        } else {
            hud_marshal_blink = 0x60;
        }
    } else if ((int) hud_marshal_blink <= 0x7E) {
        hud_marshal_blink += 2;
    } else {
        hud_marshal_blink = 0x80;
    }
    HUD_TEXT(0, (f32) (x + 0x59), (f32) (y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "\x82\x60\x82\x61\x82\x68\x82\x6B\x82\x68\x82\x73\x82\x78");
    for (i = 0; i < 1; i++) {
        req = a->marshal_def->ability_level;
        if (req != 0 && a->marshal.level >= req) {
            hud_draw_msg_fit(x + 8, y + 0xF2 + i * 0x1C, 11, 24, &text, a->marshal_def->ability + 0x29);
        }
    }
    hud_marshal_blink_timer += 1;
    return 1;
}

/*
 * Placeholder: the shadow and white colour templates ({0, 0, 0x30, 0}, {0x80, 0x80, 0x80, 0}) of a stripped
 * status-window sibling. They sit in the original .rodata between the templates of hud_draw_unit_marshal and
 * hud_draw_unit_monster. Matching shape: docs/hard-functions.md, hud_dead_sw.
 */
int hud_dead_sw(int len, u16* buf, f32 x, f32 y, f32 size, f32 spacing, u8 alpha)
{
    GXColor shadow = { 0, 0, 0x30, 0 };
    GXColor white = { 0x80, 0x80, 0x80, 0 };

    shadow.a = alpha;
    white.a = alpha;
    TEXT_CODES(&shadow, x, y, size, size, spacing, len, buf);
    return TEXT_CODES(&white, x, y, size, size, spacing, len, buf);
}

/* Draws a monster's part of the status window: name, stats, class and the blinking affinity mark, then page 0 its
   traits, page 1 its battle abilities, page 2 its skills. */
int hud_draw_unit_monster(ArmySlot* a, int x, int y, int mon, int page, u8 alpha, Sprite2D* spr)
{
    GXColor white = { 0x80, 0x80, 0x80, 0 };
    int i;
    int ty;
    int tx;
    u32 req;

    white.a = alpha;
    ui_draw_icon_alpha(0x40, (f32) (x + 0x34), (f32) (y + 0x3C), 48.0f, 24.0f, alpha);
    ui_draw_icon_alpha(0x3F, (f32) (x + 0xC8), (f32) (y + 0x3C), 40.0f, 24.0f, alpha);
    ui_draw_icon_alpha(0x34, (f32) (x + 0x34), (f32) (y + 0x64), 24.0f, 24.0f, alpha);
    ui_draw_icon_alpha(0x36, (f32) (x + 0x20), (f32) (y + 0x88), 24.0f, 24.0f, alpha);
    ui_draw_icon_alpha(0x37, (f32) (x + 0x20), (f32) (y + 0xA8), 24.0f, 24.0f, alpha);
    ui_draw_icon_alpha(0x38, (f32) (x + 0x20), (f32) (y + 0xC8), 24.0f, 24.0f, alpha);
    ui_draw_icon_alpha(0x49, (f32) (x + 0xA4), (f32) (y + 0x90), 32.0f, 32.0f, alpha);
    if (page == 0) {
        HUD_TEXT(0, (f32) (x + 0x59), (f32) (y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "\x82\x60\x82\x61\x82\x68\x82\x6B\x82\x68\x82\x73\x82\x78");
    } else if (page == 1) {
        HUD_TEXT(0, (f32) (x + 0x3E), (f32) (y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "\x82\x61\x82\x60\x82\x73\x82\x73\x82\x6B\x82\x64\x82\x60\x82\x71\x82\x73\x82\x72");
    } else {
        HUD_TEXT(0, (f32) (x + 0x74), (f32) (y + 0xDD), 18.0f, 18.0f, 4.0f, alpha, "\x82\x68\x82\x73\x82\x64\x82\x6C");
    }
    if (a->monster[mon].id != MONSTER_NONE) {
        hud_draw_msg_fit(x + 0x2C, y + 0xC, 9, 24, &white, MON_MSG(a->monster[mon].id, a->monster[mon].id + 0xB7));
        ui_draw_icon_alpha(a->monster[mon].stats.move_kind + 0x44, (f32) (x + 0x18), (f32) (y + 0x18), 32.0f, 32.0f, alpha);
        HUD_TEXT(0, (f32) (x + 0x50), (f32) (y + 0x34), 20.0f, 20.0f, 6.0f, alpha, "%d", a->monster[mon].stats.exp);
        HUD_TEXT(0, (f32) (x + 0xDC), (f32) (y + 0x34), 20.0f, 20.0f, 6.0f, alpha, "%d", a->monster[mon].stats.level);
        HUD_TEXT(0, (f32) (x + 0x44), (f32) (y + 0x58), 24.0f, 24.0f, 6.0f, alpha, "%4d\x81\x5E%4d", a->monster[mon].stats.hp, a->monster[mon].stats.hp_max);
        HUD_TEXT(0, (f32) (x + 0x30), (f32) (y + 0x7C), 24.0f, 24.0f, 6.0f, alpha, "%4d", a->monster[mon].stats.atk);
        HUD_TEXT(0, (f32) (x + 0x30), (f32) (y + 0x9C), 24.0f, 24.0f, 6.0f, alpha, "%4d", a->monster[mon].stats.def);
        HUD_TEXT(0, (f32) (x + 0x30), (f32) (y + 0xBC), 24.0f, 24.0f, 6.0f, alpha, "%2d", a->monster[mon].stats.energy_max);
        HUD_TEXT(0, (f32) (x + 0xB8), (f32) (y + 0x84), 24.0f, 24.0f, 6.0f, alpha, "%4d", a->monster[mon].stats.rating);
        ui_draw_icon_alpha(a->monster[mon].def->class_id + 0xB, (f32) (x + 0xAC), (f32) (y + 0xC0), 32.0f, 32.0f, alpha);
        spr->image = asset_get_image(0, 0, 9);
        spr->color[0] = a->monster[mon].stats.aff[0];
        spr->color[1] = a->monster[mon].stats.aff[1];
        spr->color[2] = a->monster[mon].stats.aff[2];
        spr->x = -320.0f + (f32) (x + 0xCC);
        spr->y = -240.0f + (f32) (y + 0xA8);
        spr->w = 48.0f;
        spr->h = 48.0f;
        spr->color[3] = (u8) ((f32) hud_monster_blink * ((f32) alpha / 128.0f));
        hud_draw_sprite(spr);
        if (hud_monster_blink_timer % 30 < 15) {
            if ((int) hud_monster_blink >= 0x62) {
                hud_monster_blink -= 2;
            } else {
                hud_monster_blink = 0x60;
            }
        } else if ((int) hud_monster_blink <= 0x7E) {
            hud_monster_blink += 2;
        } else {
            hud_monster_blink = 0x80;
        }
        spr->color[3] = alpha;
        if (page == 0) {
            for (i = 0; i < 3; i++) {
                req = a->monster[mon].def->trait[i].req_level;
                if (req != 0 && a->monster[mon].stats.level >= req) {
                    hud_draw_msg_fit(x + 8, y + 0xF2 + i * 0x1C, 11, 24, &white, MON_MSG(a->monster[mon].id, 0x321 + a->monster[mon].id * 3 + i));
                }
            }
        } else if (page == 1) {
            ui_draw_icon_alpha(0x36, (f32) (x + 0x14), (f32) (y + 0xFE), 24.0f, 24.0f, alpha);
            req = a->monster[mon].def->fx.req_level;
            if (req != 0 && a->monster[mon].stats.level >= req) {
                ui_draw_icon_alpha(0x35, (f32) (x + 0x14), (f32) (y + 0x11A), 24.0f, 24.0f, alpha);
            }
            for (i = 0; i < 2; i++) {
                if (i == 0) {
                    req = a->monster[mon].def->pas.req_level;
                    if (req != 0 && a->monster[mon].stats.level >= req) {
                        white.r = 0x80;
                        white.g = 0x80;
                        white.b = 0x10;
                    } else {
                        white.r = 0x80;
                        white.g = 0x80;
                        white.b = 0x80;
                    }
                    hud_draw_msg_fit(x + 0x20, y + 0xF2 + i * 0x1C, 10, 24, &white, MON_MSG(a->monster[mon].id, a->monster[mon].id + 0x1AB));
                } else {
                    white.r = 0x80;
                    white.g = 0x80;
                    white.b = 0x10;
                    req = a->monster[mon].def->fx.req_level;
                    if (req != 0 && a->monster[mon].stats.level >= req) {
                        hud_draw_msg_fit(x + 0x20, y + 0xF2 + i * 0x1C, 10, 24, &white, MON_MSG(a->monster[mon].id, a->monster[mon].id + 0x266));
                        white.r = 0x80;
                        white.g = 0x80;
                        white.b = 0x80;
                    }
                }
            }
        } else if (page == 2) {
            for (i = 0; i < 3; i++) {
                if (a->monster[mon].stats.skill[i].id != SKILL_NONE) {
                    ui_draw_icon_alpha(skill_icon(a->monster[mon].stats.skill[i].id), (f32) (x + 0x14), (f32) ((y + 0xF2 + i * 0x1C) + 0xC), 24.0f, 24.0f, alpha);
                    if (skill_icon(a->monster[mon].stats.skill[i].id) == 0x41 || skill_icon(a->monster[mon].stats.skill[i].id) == 0x43) {
                        HUD_TEXT(0, (f32) (x + 0x20), (f32) (y + 0xF2 + i * 0x1C + 6), 18.0f, 18.0f, 4.0f, alpha, "%d", a->monster[mon].stats.skill[i].uses);
                    } else {
                        HUD_TEXT(0, (f32) (x + 0x20), (f32) (y + 0xF2 + i * 0x1C + 6), 18.0f, 18.0f, 4.0f, alpha, "\x81\x7C");
                    }
                    hud_draw_msg_fit(x + 0x34, y + 0xF2 + i * 0x1C, 9, 24, &white, a->monster[mon].stats.skill[i].id + 0x552);
                }
            }
        }
    }
    hud_monster_blink_timer += 1;
    return 1;
}

/*
 * Placeholder: the shadow template ({0, 0, 0x30, 0}) of one more stripped status-window sibling, right after the white
 * template of hud_draw_unit_monster in the original .rodata.
 * Matching shape: docs/hard-functions.md, hud_dead_shadow_c.
 */
int hud_dead_shadow_c(GXColor* color, int len, u16* buf, f32 x, f32 y, f32 size, f32 spacing)
{
    GXColor shadow = { 0, 0, 0x30, 0 };

    shadow.a = color->a;
    return TEXT_CODES(&shadow, x, y, size, size, spacing, len, buf);
}

/* Draws a pulsing pair of arrows from the system texture: above and below the rectangle (mode 0) or left and right of
   it (mode 1). */
void hud_draw_tile_cursor(int mode, int x, int y, int w, int h, u8 alpha)
{
    HudQuad4 q;
    int size;
    int half;
    TplDescriptor* img;
    f32 ua;
    f32 va;
    f32 ub;
    f32 vb;
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;
    int i;
    f32 tw;
    f32 th;

    gfx_get_ot();
    if (sys_frame_count_get() % 20 > 12) {
        size = 0x12;
    } else {
        size = 0x10;
    }
    half = size / 2;
    img = asset_get_image(0, 0, 7);
    tw = (f32) img->image->width;
    th = (f32) img->image->height;
    ua = 144.0f / tw;
    va = 48.0f / th;
    ub = 160.0f / tw;
    vb = 64.0f / th;
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.tag = 0x70;
    q.layers = 3;
    q.extra = 0;
    q.vtx_prog_lo = 0xD9D9D9DB;
    q.vtx_prog_hi = 9;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_tex((GfxPrim*) &q, (GameTexBuf*) img, 0, 0, 0, 1, 1);
    prim_set_blend_mode((GfxPrim*) &q, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    left = -320.0f + (f32) (x + w / 2 - half);
    right = -320.0f + (f32) (size + (x + w / 2 - half));
    bottom = -240.0f + (f32) (size + (y + h / 2 - half));
    top = -240.0f + (f32) (y + h / 2 - half);
    q.color.r = 0x80;
    q.color.g = 0x80;
    q.color.b = 0x80;
    q.color.a = alpha;
    for (i = 0; i < 2; i++) {
        if (mode == 0) {
            if (i == 0) {
                q.v[0].uv.u = ua;
                q.v[0].uv.v = va;
                q.v[1].uv.u = ub;
                q.v[1].uv.v = va;
                q.v[2].uv.u = ub;
                q.v[2].uv.v = vb;
                q.v[3].uv.u = ua;
                q.v[3].uv.v = vb;
            } else {
                q.v[0].uv.u = ua;
                q.v[0].uv.v = vb;
                q.v[1].uv.u = ub;
                q.v[1].uv.v = vb;
                q.v[2].uv.u = ub;
                q.v[2].uv.v = va;
                q.v[3].uv.u = ua;
                q.v[3].uv.v = va;
            }
            q.v[0].pos.x = left;
            q.v[0].pos.y = -240.0f + (f32) (y - size + i * h + i * size);
            q.v[0].pos.z = 633.0f;
            q.v[1].pos.x = right;
            q.v[1].pos.y = -240.0f + (f32) (y - size + i * h + i * size);
            q.v[1].pos.z = 633.0f;
            q.v[2].pos.x = right;
            q.v[2].pos.y = -240.0f + (f32) (y + i * h + i * size);
            q.v[2].pos.z = 633.0f;
            q.v[3].pos.x = left;
            q.v[3].pos.y = -240.0f + (f32) (y + i * h + i * size);
            q.v[3].pos.z = 633.0f;
        } else if (mode == 1) {
            if (i == 0) {
                q.v[0].uv.u = ub;
                q.v[0].uv.v = va;
                q.v[1].uv.u = ub;
                q.v[1].uv.v = vb;
                q.v[2].uv.u = ua;
                q.v[2].uv.v = vb;
                q.v[3].uv.u = ua;
                q.v[3].uv.v = va;
            } else {
                q.v[0].uv.u = ub;
                q.v[0].uv.v = vb;
                q.v[1].uv.u = ub;
                q.v[1].uv.v = va;
                q.v[2].uv.u = ua;
                q.v[2].uv.v = va;
                q.v[3].uv.u = ua;
                q.v[3].uv.v = vb;
            }
            q.v[0].pos.x = -320.0f + (f32) (x - size + i * w + i * size);
            q.v[0].pos.y = bottom;
            q.v[0].pos.z = 633.0f;
            q.v[1].pos.x = -320.0f + (f32) (x + i * w + i * size);
            q.v[1].pos.y = bottom;
            q.v[1].pos.z = 633.0f;
            q.v[2].pos.x = -320.0f + (f32) (x + i * w + i * size);
            q.v[2].pos.y = top;
            q.v[2].pos.z = 633.0f;
            q.v[3].pos.x = -320.0f + (f32) (x - size + i * w + i * size);
            q.v[3].pos.y = top;
            q.v[3].pos.z = 633.0f;
        }
        gfx_draw_prim((GfxPrim*) &q);
    }
}

/* Draws a monster (group 1) or marshal (group 5) picture inside a frame of style `frame`. Empty ids draw only the
   frame. */
void hud_draw_picture_framed(int frame, u8 group, AssetSub index, int x, int y, int w, int h, GXColor* color)
{
    Sprite2D s;

    s.flags = HUD_SCREEN | HUD_LINEAR;
    s.draw_count = 0;
    s.blend = 0;
    s.image = asset_get_image(group, index, 0);
    s.u0 = 0.0f;
    s.v0 = 0.0f;
    s.u1 = 1.0f;
    s.v1 = 1.0f;
    s.color[0] = color->r;
    s.color[1] = color->g;
    s.color[2] = color->b;
    s.color[3] = color->a;
    s.x = -320.0f + (f32) (x + 4);
    s.y = -240.0f + (f32) (y + 4);
    s.w = (f32) (w - 8);
    s.h = (f32) (h - 8);
    ui_draw_frame(frame, color, (f32) x, (f32) y, (f32) w, (f32) h);
    if ((group == 5 && index != 0x39) || (group == 1 && index != MONSTER_NONE)) {
        hud_draw_sprite(&s);
    }
}

/* Draws a 48 by 32 icon cut from the system texture. */
void hud_draw_system_icon(int x, int y, u8 alpha)
{
    Sprite2D s;
    TplDescriptor* img;
    f32 w;
    f32 h;

    s.flags = HUD_SCREEN;
    s.draw_count = 0;
    s.blend = 0;
    img = asset_get_image(0, 0, 7);
    s.image = img;
    w = (f32) img->image->width;
    h = (f32) img->image->height;
    s.u0 = 144.0f / w;
    s.v0 = 224.0f / h;
    s.u1 = 96.0f / w;
    s.v1 = 256.0f / h;
    s.color[0] = 0x80;
    s.color[1] = 0x80;
    s.color[2] = 0x80;
    s.color[3] = alpha;
    s.x = -320.0f + (f32) x;
    s.y = -240.0f + (f32) y;
    s.w = 48.0f;
    s.h = 32.0f;
    hud_draw_sprite(&s);
}

/* Draws the three-line caption box of a message. */
void hud_draw_msg_window(HudMsgRef* w)
{
    GXColor color = { 0x80, 0x80, 0x80, 0x80 };

    ui_draw_frame_alpha(1, 75.0f, 197.0f, 490.0f, 85.0f, color.a);
    hud_draw_msg_wrapped(0x50, 0xCA, 3, 0x14, 0x18, &color, w->msg);
}

/* One step of the button code (Up Up Down Down Left Right Left Right B A) on controller 1, kept in *state. Returns 1
   once it is complete. */
int hud_konami_step(u8* state)
{
    u32 held;

    held = game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_UP);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_DOWN);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_LEFT);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_RIGHT);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_A);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_B);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_X);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_Y);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_TRIGGER_Z);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_TRIGGER_L);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_TRIGGER_R);
    held |= game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_START);
    if (held != 0) {
        switch (*state) {
        case 0:
            if (held == 8) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 1:
            if (held == 8) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 2:
            if (held == 4) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 3:
            if (held == 4) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 4:
            if (held == 1) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 5:
            if (held == 2) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 6:
            if (held == 1) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 7:
            if (held == 2) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 8:
            if (held == 0x200) {
                *state = *state + 1;
            } else {
                *state = 0;
            }
            break;
        case 9:
            if (held == 0x100) {
                *state = 0xFF;
            } else {
                *state = 0;
            }
            break;
        case 0xFF:
            if (held != 0) {
                *state = 0;
            }
            break;
        }
    }
    if (*state == 0xFF) {
        return 1;
    }
    return 0;
}

