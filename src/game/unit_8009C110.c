/*
 * Scene and frame unit (0x8009C110-0x8009F10C): the scene switcher and its
 * per-scene dispatchers (update, 3D pass, HUD pass, enter, exit), the system
 * state accessors, the debug menu, the disc error and pause screens and the
 * frame present/wait functions that main() calls once per frame.
 * See docs/game-structs.md, section 2 and 3.
 */
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <game/camera.h>
#include <game/dvd_file.h>
#include <game/game.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/marshal.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/save.h>
#include <game/sound_if.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/unit_8009C110.h>
#include <sysdolphin/baselib/initialize.h>
#include <sysdolphin/baselib/random.h>
#include <sysdolphin/baselib/state.h>
#include <sysdolphin/baselib/video.h>

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

int rand(void);
int snprintf(char* s, u32 n, const char* fmt, ...);

/* One row of the debug menu: the value slot it edits (also the scene id for rows 0..10) and its Shift-JIS name. */
typedef struct DebugMenuEntry {
    s32 id;
    const char* name;
} DebugMenuEntry;

static const DebugMenuEntry debug_menu[16] = {
    { 0, "\x83\x76\x83\x8C\x83\x72\x83\x85\x81\x5B" },
    { 1, "\x83\x60\x81\x5B\x83\x80\x95\xD2\x90\xAC" },
    { 2, "\x83\x60\x83\x83\x83\x8C\x83\x93\x83\x57" },
    { 3, "\x83\x6F\x83\x67\x83\x8B" },
    { 4, "\x83\x8B\x81\x5B\x83\x67" },
    { 5, "\x83\x8F\x81\x5B\x83\x8B\x83\x68\x81\x45\x83\x7D\x83\x62\x83\x76" },
    { 6, "\x83\x8D\x81\x5B\x83\x4A\x83\x8B\x81\x45\x83\x7D\x83\x62\x83\x76" },
    { 7, "\x8E\x9E\x8A\xD4" },
    { 8, "\x83\x5E\x83\x43\x83\x67\x83\x8B" },
    { 9, "\x83\x43\x83\x78\x83\x93\x83\x67" },
    { 10, "\x83\x80\x81\x5B\x83\x72\x81\x5B" },
    { 11, "\x83\x49\x81\x5B\x83\x67\x81\x45\x83\x75\x83\x89\x81\x5B" },
    { 12, "\x83\x5C\x83\x74\x83\x67\x81\x45\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58" },
    { 13, "\x83\x54\x83\x45\x83\x93\x83\x68" },
    { 14, "\x83\x8D\x81\x5B\x83\x68" },
    { 15, "\x83\x5A\x81\x5B\x83\x75" },
};

GameSysState lbl_801BBC70;

/* Position and velocity of the bouncing fade-screen logo (fn_8009D9A8). */
static s32 dbg_y;
static s32 dbg_x;
static s32 dbg_vx = 16;
static s32 dbg_vy = 16;

/*
 * Colour of the full-screen overlay that the debug options draw over the HUD
 * (alpha = level * 8 + 0x30). main() builds the same colour with the same
 * helper (game/main.c); this unit is built with -inline deferred, so the
 * helper is expanded in place.
 */
static inline GXColor overlay_color_for(const GXColor* base, int level)
{
    GXColor color = *base;
    color.a = level * 8 + 0x30;
    return color;
}

/* A prim with four textured corners: header, one colour, then (uv, position) per corner. */
typedef struct GfxQuad4Prim {
    GfxPrim hdr;
    GXColor color;
    struct {
        GfxUV uv;
        Vec pos;
    } v[4];
    GfxPrimTex tex; /* blend and texture of the layer (fn_8009FA6C, fn_8009F43C) */
    u32 pad;
} GfxQuad4Prim; /* size 0x70, the tag of the prim */

/* Colour and texture coordinates of the four corners of a full texture (0x24 bytes). */
typedef struct QuadTexTemplate {
    GXColor color;
    GfxUV uv[4];
} QuadTexTemplate;

static inline Vec rotation_y(f32 angle);

/* Functions of this unit (see also game/unit_8009C110.h). */
void fn_8009C148(int scene);
void fn_8009C208(int scene, int unused);
void fn_8009CB8C(int arg);
void fn_8009CFD0(int scene);
void fn_8009D048(int scene);
void fn_8009D180(int scene);
void fn_8009D3B0(void);
void fn_8009D51C(int scene, int op);
void fn_8009D660(void);
void fn_8009D6D4(int scene, int arg);
void fn_8009D764(int scene, int arg);
s32 fn_8009D914(void);
u32 fn_8009D960(void);
void fn_8009D970(u32 retrace);
int fn_8009E2AC(void);
void fn_8009E440(int mode);
void fn_8009EC5C(int index, int size, char* buf);
void fn_8009ED44(void);
int fn_8009E1F8(int index, int value);
void fn_8009E1C4(int level);
int fn_8009E22C(int index);
int fn_8009E26C(void);
void fn_8009E4CC(void);
void fn_8009EEB4(void);

/* Functions of units that are not matched yet; move to their headers later. */
void fn_8008FD14(s32 type, s32 value);
void fn_8009005C(s32 type, u8 index, s32 value);
void fn_80090918(void* ptr, u8 value, u32 size);
void fn_80094B88(s32 a, s32 b);
s32 fn_80094AD8(s32 a);
void fn_80094E8C(s32 a);
s32 fn_80094B3C(s32 a);
void fn_80094BD4(s32 a);
void fn_80094EB4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void fn_8009BC54(s32 slot, s32 id);
s32 fn_8009A29C(int slot);
void fn_8009B414(s32 slot, s32 id);
void fn_8009B7FC(s32 a, s32 stage, s32 c);
void fn_800979D0(s32 slot);
void fn_80099D64(s32 slot, s32 on);
void fn_80099DB4(s32 slot);
void fn_800A8D9C(s32 a, s32 b);
void fn_800A89F4(s32 a, s32 b);
void fn_800A93E0(s32 a, s32 b);
void fn_800A95EC(s32 a, s32 b);
void fn_800A28F4(Mtx m, Vec rot); /* the Vec is passed by value (a pointer to a caller-made copy) */
StageDef* fn_800A5900(s32 stage);
s32 fn_800A5580(s32 monster);
ArmySlot* fn_800A67E8(s32 side, s32 index);
Formation* fn_800A6A88(s32 side, s32 index);
extern s32 lbl_8018AD90; /* asset_path.c */
void fn_800AB618(s32 a, s32 b, s32 c, s32 d);
void fn_800ACB4C(s32 a, u16* b, u16* c, u16* d, u16* e);
void fn_800AC534(s32 a, u16* b, u16* c, u16* d);
void fn_800ACC30(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_800AC5FC(s32 a, s32 b, s32 c, s32 d);
void fn_800ACB0C(int style, int alpha, f32 x, f32 y, f32 w, f32 h); /* message window frame */
s32 fn_800ACD48(s32 a, s32 b);
s32 fn_800CA814(s32 a);
void fn_800AA010(s32 a);
void fn_800AA484(void);
void fn_800AA4B0(void);
s32 fn_800CAC84(void);
s32 fn_800D02CC(void);
s32 fn_800D02FC(void);
s32 fn_800D0F5C(void);
s32 fn_800D176C(void);
void fn_800D1CEC(void);
s32 fn_800D33C8(void);
void fn_800D3480(void);
void fn_800D34AC(s32 a);
void fn_800D3834(void);
s32 fn_800D797C(void);
void fn_800CA714(u32 id);
void fn_800AE710(s32 a, s32 b);
void fn_800A71EC(s32 a);
void fn_800A715C(s32 a);
void fn_800A7124(s32 a);
void fn_800A70B8(s32 a);
void fn_800A7050(s32 a);
void fn_800A6D98(s32 a);
void fn_800A75D8(s32 a, s32 b, s32 c);
void fn_800A6AE8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
u16 fn_800A5348(void);
void fn_800A7DD8(s32 a);
void fn_800A7228(s32 a, s32 b, s32 c);
void fn_800A69F4(s32 a, s32 b, s32 c, s32 d);
void fn_800A7B1C(void);
s32 fn_800A6D64(void);
s32 fn_800A6D88(void);
void fn_800CA5B4(u8 a);
void fn_800CA4F4(u8 a);
s32 fn_800A7218(void);
s32 fn_800A71DC(void);
s32 fn_800D6FD8(s32 a);
s32 fn_800D68E8(s32 a);
s32 fn_800D5B54(s32 a);
void fn_800CAB1C(s32 a, s32 b, s32 c);

void fn_80025174(void);
void fn_800240F0(void);
void fn_800240F4(void);
void fn_8002478C(void);
void fn_8002F1D8(void);
void fn_8002F200(void);
void fn_8002F4F4(void);
void fn_8002FDA8(void);
void fn_8002FDAC(s32 arg);
void fn_80025724(s32 arg);
void fn_800ADE38(void);
void fn_800B3080(void);
void fn_800B3760(void);
void fn_800BF650(void);
void fn_800C0590(void);
/* Kind of battle that fn_800C1D08 sets up (the first argument). */
typedef enum BattleKind {
    BATTLE_FROM_MAP = 0xC,
    BATTLE_FROM_MENU = 0xD,
    BATTLE_DEBUG = 0x11
} BattleKind;
void fn_800C1D08(BattleKind kind, s32 b, s32 c);
void fn_800C6714(void);
void fn_800C6D3C(void);
void fn_800C8664(void);
void fn_800C9AA4(void);
void fn_800CA068(s32 arg);
s32 fn_800CAF74(s32 arg);
s32 fn_800CB6F4(void);
s32 fn_800CB738(void);
void fn_800CB8A4(void);
void fn_800CBBD8(s32 a);
void fn_800CBC88(s32 a);
void fn_800CBD28(void);
void fn_800CBD9C(void);
void fn_800CC794(void);
void fn_800CD904(void);
void fn_800CE6E8(void);
void fn_800CE854(void);
void fn_800CFBC0(void);
void fn_800CFD84(s32 arg);
s32 fn_800CABE8(void);
void fn_800CCD4C(s32 arg);
void fn_800CC74C(s32 a, s32 b);

void fn_8009EEB4(void)
{
    GameSysState* s = &g_sys;
    int i;

    fn_80090918(s, 0, sizeof(GameSysState));
    g_sys.min_retraces = 2;
    g_sys.frame_retraces = 2;
    for (i = 0; i < 16; i++) {
        s->debug_var[i] = 0;
        s->debug_max[i] = 0;
        s->debug_digits[i] = 0;
        s->debug_base[i] = 10;
    }
    s->flag_unk80 = 1;
    s->flag_lockstep = 0;
    s->flag_step = 1;
    s->flag_disc_error = 0;
    s->flag_paused = 0;
    s->flag_fatal_error = 0;
    s->flag_fade_enabled = 0;
    s->debug_max[0] = 0x14;
    s->debug_digits[0] = 2;
    s->debug_max[1] = 2;
    s->debug_digits[1] = 1;
    s->debug_max[2] = 6;
    s->debug_digits[2] = 1;
    s->debug_max[3] = 0x14;
    s->debug_digits[3] = 2;
    s->debug_max[4] = 3;
    s->debug_digits[4] = 1;
    s->debug_max[5] = 0x17;
    s->debug_digits[5] = 2;
    s->debug_max[6] = 0x1E;
    s->debug_digits[6] = 2;
    s->debug_max[7] = 4;
    s->debug_digits[7] = 1;
    s->debug_var[8] = 1;
    s->debug_max[8] = 2;
    s->debug_digits[8] = 1;
    s->debug_max[9] = 0x64;
    s->debug_digits[9] = 2;
    s->debug_max[10] = 3;
    s->debug_digits[10] = 1;
    s->debug_max[11] = 7;
    s->debug_digits[11] = 1;
    s->debug_max[12] = 2;
    s->debug_digits[12] = 1;
    s->debug_var[13] = 0x9000;
    s->debug_max[13] = 0x10000;
    s->debug_digits[13] = 4;
    s->debug_base[13] = 16;
    s->debug_max[14] = 0x64;
    s->debug_digits[14] = 2;
    s->debug_max[15] = 0x64;
    s->debug_digits[15] = 2;
    s->debug_digit_sel = 0;
    s->debug_row = 0;
    s->prev_scene = -3;
    s->cur_scene = -3;
    s->next_scene = -3;
    s->scene_stack[0] = -3;
    s->flag_fade_color = 0;
    s->started = 0;
    s->fade_level = 0;
    s->save_busy = 0;
    HSD_VISetUserPostRetraceCallback(fn_8009D970);
    VIWaitForRetrace();
}

void fn_8009ED44(void)
{
    int width;
    GameSysState* s = &g_sys;
    u16 buf[0x100];
    char str[0x100];
    int page;
    int id;
    int row;
    int n;

    page = s->debug_page * 0x14;
    for (row = 0; row < 0x14; row++) {
        if (page + row >= 0x10) {
            break;
        }
        id = debug_menu[page + row].id;
        n = fn_800911B8(0x100, buf, id + 5);
        if (n != 0) {
            int y = (row + 1) * 24;

            width = n * 24;
            if (s->debug_row == row) {
                fn_80090BC4(0, y, width, 24, NULL);
                if (s->debug_max[id] != 0) {
                    fn_80090BC4(s->debug_digit_sel * 24 + 320, y, 24, 24, NULL);
                }
            }
            fn_800918E0(0x80, n, buf, 0.0f, (f32)y);
            if (s->debug_max[id] != 0) {
                fn_8009EC5C(id, 0x100, str);
                fn_80090FE8(0x80, 1, str, 320.0f, (f32)y);
            }
        }
    }
    fn_8009E26C();
    fn_800AA010(-1);
}

void fn_8009EC5C(int index, int size, char* buf)
{
    GameSysState* s = &g_sys;

    switch (s->debug_base[index]) {
    case 8:
        snprintf(buf, size, "%0*o", s->debug_digits[index], s->debug_var[index]);
        break;
    case 10:
        snprintf(buf, size, "%0*d", s->debug_digits[index], s->debug_var[index]);
        break;
    case 16:
        snprintf(buf, size, "%0*X", s->debug_digits[index], s->debug_var[index]);
        break;
    default:
        snprintf(buf, size, "?%0*d?", s->debug_digits[index], s->debug_var[index]);
        break;
    }
}

void fn_8009E4CC(void)
{
    GameSysState* s = &g_sys;
    u32 held;
    u32 pressed;
    u32 repeat;
    int id;
    int i;
    int j;
    int found;
    int value;
    u16 mask;
    u32 max;
    int base;
    int digits;
    u32 mul;
    int n;
    int top;
    int digit;
    int nd;
    int q;
    u32 cur;
    u32 rest;
    int dir;
    int old;
    int wrap;
    int idx;

    id = debug_menu[s->debug_row + s->debug_page * 0x14].id;
    held = fn_80092C18(5, 0, -1);
    pressed = fn_80092C18(5, 1, -1);
    repeat = fn_80092C18(5, 2, -1);
    if (fn_8009E2AC() >= 1) {
        return;
    }
    if (fn_80094B3C(0) == 0) {
        if (fn_80092554() == 0) {
            fn_8009D51C(s->next_scene, s->next_op);
            fn_80094BD4(0);
            fn_80094E8C(1);
            fn_80094EB4(1, 0, 0, 0, 0x3C, 0);
            fn_80094BD4(1);
            fn_80094B88(1, 1);
        }
        return;
    }
    if (repeat & 0x3000C) {
        dir = 1;
        wrap = 16;
        old = s->debug_row;
        if (repeat & 0x10008) {
            dir = -1;
        }
        if (s->debug_page + 1 < 1) {
            wrap = 16;
        }
        s->debug_row = (old + wrap + dir) % wrap;
        if (s->debug_row != old) {
            idx = s->debug_row + s->debug_page * 0x14;
            if (idx >= 0x10) {
                s->debug_row = 0;
                idx = s->debug_page * 0x14;
            }
            id = debug_menu[idx].id;
            if (s->debug_max[id] != 0 && s->debug_digit_sel >= s->debug_digits[id]) {
                s->debug_digit_sel = s->debug_digits[id] - 1;
            }
            fn_800CA714(0x9006);
        }
    } else if (repeat & 0xC0000) {
        old = s->debug_page;
        s->debug_page = 0;
        if (s->debug_page != old) {
            fn_800CA714(0x9003);
        }
    } else if (s->debug_max[id] != 0) {
        max = s->debug_max[id];
        if (repeat & 3) {
            digits = s->debug_digits[id];
            old = s->debug_digit_sel;
            dir = 1;
            if (repeat & 1) {
                dir = -1;
            }
            s->debug_digit_sel = (old + digits + dir) % digits;
            if (s->debug_digit_sel != old) {
                fn_800CA714(0x9006);
            }
        } else if (repeat & 0xC00000) {
            cur = s->debug_var[id];
            dir = 1;
            if (repeat & 0x400000) {
                dir = -1;
            }
            s->debug_var[id] = (cur + max + dir) % max;
            if (s->debug_var[id] != cur) {
                fn_800CA714(0x9006);
            }
        } else if (repeat & 0x300000) {
            base = s->debug_base[id];
            digits = s->debug_digits[id];
            cur = s->debug_var[id];
            mul = 1;
            n = digits - s->debug_digit_sel;
            while (--n != 0) {
                mul *= base;
            }
            q = (max - 1) / mul;
            top = q % base;
            if (top == 0) {
                if (max < mul * base) {
                    goto done;
                }
                top = base - 1;
            }
            q = cur / mul;
            digit = q % base;
            rest = cur - digit * mul;
            if (repeat & 0x100000) {
                nd = (digit + base + 1) % base;
            } else {
                nd = (digit + base - 1) % base;
                if (rest + nd * mul >= max) {
                    nd = top;
                }
            }
            if (rest + nd * mul >= max) {
                nd = 0;
            }
            rest += nd * mul;
            if (cur != rest) {
                fn_800CA714(0x9006);
            }
            s->debug_var[id] = rest;
        }
    }
done:
    switch (id) {
    case 3:
        value = s->debug_var[id];
        if (pressed & 0x100) {
            fn_8009D6D4(id, 0);
            fn_800CA714(0x9002);
        }
        if (pressed & 0x800) {
            fn_800AE710(0, value);
            fn_800CA714(0x9000);
        }
        if (pressed & 0x400) {
            fn_800AE710(1, value);
            fn_800CA714(0x9000);
        }
        break;
    case 4:
        fn_800A71EC(s->debug_var[id]);
        if (pressed & 0x100) {
            found = 0;
            fn_800A7124(7);
            fn_800A70B8(7);
            fn_800A7050(0);
            fn_800A6D98(0);
            for (i = 0; i < 10; i++) {
                fn_800A75D8(0, i, 0);
                fn_800A6AE8(0, i, 0x39, 0xBB, 0xBB, 0xBB);
            }
            mask = fn_800A5348();
            if ((held & 0x20) || mask == 0) {
                mask = 0xFFFF;
            }
            for (j = 0; j < 10; j++) {
                if (mask & (1 << j)) {
                    fn_800A7DD8(j);
                    fn_800A7228(0, j, found);
                    fn_800A69F4(0, found, j, 1);
                    found++;
                }
            }
            while (found < 8) {
                fn_800A69F4(0, found, 10, 1);
                found++;
            }
            fn_800A7B1C();
            fn_800CA714(0x9000);
        }
        break;
    case 5:
        fn_800A715C(s->debug_var[id]);
        /* fall through */
    case 6:
        if (pressed & 0x100) {
            found = 0;
            fn_800A7124(7);
            fn_800A70B8(7);
            fn_800A7050(0);
            fn_800A6D98(0);
            for (i = 0; i < 10; i++) {
                fn_800A75D8(0, i, 0);
                fn_800A6AE8(0, i, 0x39, 0xBB, 0xBB, 0xBB);
            }
            mask = fn_800A5348();
            if ((held & 0x20) || mask == 0) {
                mask = 0xFFFF;
            }
            for (j = 0; j < 10; j++) {
                if (mask & (1 << j)) {
                    fn_800A7DD8(j);
                    fn_800A7228(0, j, found);
                    fn_800A69F4(0, found, j, 1);
                    found++;
                }
            }
            while (found < 8) {
                fn_800A69F4(0, found, 10, 1);
                found++;
            }
            fn_800A7B1C();
            fn_8009D6D4(id, 0);
            fn_800CA714(0x9002);
        }
        break;
    case 7:
        fn_800A7050(s->debug_var[id]);
        break;
    case 9:
        if (fn_800D02FC() == 0 && (pressed & 0x100)) {
            fn_800D34AC(s->debug_var[id]);
            fn_800CA714(0x9002);
        }
        break;
    case 11:
    case 12:
        break;
    case 13:
        if (pressed & 0x800) {
            fn_800CAB1C(0, 0xBC, 1);
        }
        if (pressed & 0x100) {
            fn_800CA714((u16)s->debug_var[id]);
        }
        if (pressed & 0x200) {
            fn_800CA714(0x1000);
        }
        break;
    case 14:
        if (pressed & 0x100) {
            fn_8009E440(2);
            fn_800CA714(0x9002);
        }
        break;
    case 15:
        if (pressed & 0x100) {
            fn_8009E440(3);
            fn_800CA714(0x9002);
        }
        break;
    default:
        if (pressed & 0x100) {
            fn_8009D6D4(id, 0);
            fn_800CA714(0x9002);
        }
        break;
    }
}

void fn_8009E440(int mode)
{
    g_sys.save_busy = mode;
    fn_800ACC30(0, -1, -1, -1, -1);
    fn_800ACC30(1, -1, -1, -1, -1);
    fn_800ACC30(2, -1, -1, -1, -1);
    fn_800AC5FC(0, -1, -1, -1);
    fn_800AA4B0();
    fn_800D797C();
}

int fn_8009E2AC(void)
{
    GameSysState* s = &g_sys;

    fn_800AA484();
    switch (g_sys.save_busy) {
    case 1:
        switch (fn_800D6FD8(0)) {
        case 0x100:
            s->save_busy = 0;
            return 2;
        case 0x200:
            s->save_busy = 0;
            return 3;
        default:
            return 1;
        }
    case 2:
        switch (fn_800D68E8(0)) {
        case 0x100:
            fn_800CA5B4(fn_800A6D88());
            fn_800CA4F4(fn_800A6D64());
            fn_8009E1F8(4, fn_800A7218());
            fn_8009E1F8(5, fn_800A71DC());
            s->save_busy = 0;
            return 2;
        case 0x300:
            s->save_busy = 0;
            return 4;
        case 0x200:
            s->save_busy = 0;
            return 3;
        default:
            return 1;
        }
    case 3:
    case 4:
    case 5:
        switch (fn_800D5B54(s->save_busy - 3)) {
        case 0x100:
            s->save_busy = 0;
            return 2;
        case 0x200:
            s->save_busy = 0;
            return 3;
        default:
            return 1;
        }
    default:
        return 0;
    }
}

int fn_8009E26C(void)
{
    if (g_sys.save_busy == 0) {
        return 0;
    }
    fn_800D3834();
    return 1;
}

int fn_8009E25C(void)
{
    return g_sys.save_busy;
}

int fn_8009E22C(int index)
{
    GameSysState* s = &g_sys;

    if (index < 0 || index >= 16) {
        return -1;
    }
    return s->debug_var[index];
}

int fn_8009E1F8(int index, int value)
{
    GameSysState* s = &g_sys;

    if (index < 0 || index >= 16) {
        return 0;
    }
    s->debug_var[index] = value;
    return 1;
}

int fn_8009E1E8(void)
{
    return g_sys.debug_var[11];
}

void fn_8009E1C4(int level)
{
    GameSysState* s = &g_sys;

    if (level >= 0 && level < s->debug_max[11]) {
        s->debug_var[11] = level;
    }
}

int fn_8009E1A8(void)
{
    return g_sys.debug_var[12] != 0;
}

void fn_8009E150(void)
{
    int run;

    run = 1;
    if (fn_800D02FC() != 0 && fn_800D02CC() != 0) {
        run = 0;
    }
    if (run != 0) {
        fn_800A2C40();
    }
    HSD_StartRender(0);
}

void fn_8009E130(void)
{
    HSD_Init_803755A8();
}

void fn_8009E100(void)
{
    HSD_StateInvalidate(-1);
    HSD_VICopyXFBAsync(0);
    HSD_VIFinishXFBCopy();
}

u32 fn_8009E094(u32 start)
{
    u32 elapsed;

    do {
        VIWaitForRetrace();
        elapsed = VIGetRetraceCount() - start;
    } while (elapsed < g_sys.min_retraces || (g_sys.flag_lockstep && elapsed % g_sys.min_retraces != 0));
    return elapsed;
}

int fn_8009E018(void)
{
    int status;
    int r;

    status = fn_800928C8();
    r = -1;
    switch (status) {
    case -1:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 4:
        r = 2;
        break;
    case 5:
        r = 3;
        break;
    case 6:
        r = 4;
        break;
    case 8:
        r = 5;
        break;
    case 11:
        r = 6;
        break;
    }
    return r;
}

void fn_8009DD88(int disc)
{
    u16 buf[0x100];
    u16 saved_a[4];
    u16 saved_b[3];
    GfxRectPrim q;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;
    f32 spacing;
    f32 w;
    f32 h;
    int n;

    if (disc < 0 || disc >= 7) {
        return;
    }
    if (disc != 1 && disc != 5) {
        n = fn_800911B8(0x100, buf, disc + 0x2E);
        h = 24.0f;
        sx = 24.0f;
        sy = -1.0f;
        x = 320.0f;
        y = 240.0f;
        spacing = 0.0f;
        w = (f32)(n * 20 + 4);
        fn_800ACB4C(1, &saved_a[0], &saved_a[1], &saved_a[2], &saved_a[3]);
        fn_800ACC30(1, -1, -1, -1, -1);
        q.hdr.flags = 7;
        q.hdr.tag = 0x30;
        q.hdr.count_m1 = 1;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x99B;
        q.hdr.next = NULL;
        q.hdr.flags |= 0x40000;
        fn_8009FA6C(&q.hdr, 0);
        fn_8009FAD4(&q.hdr, 2);
        {
            GXColor dim = { 0, 0, 0, 0x40 };

            q.color = dim;
        }
        q.p0.x = -320.0f;
        q.p0.y = -240.0f;
        q.p0.z = 633.0f;
        q.p1.x = x;
        q.p1.y = y;
        q.p1.z = 633.0f;
        fn_800A0C3C(&q.hdr);
        fn_80091250(n, buf, &w, &h, sx, sy, spacing);
        if (w > 576.0f) {
            f32 scale = 576.0f / w;

            w = 576.0f;
            sx *= scale;
            spacing *= scale;
        }
        w += 16.0f;
        h += 8.0f;
        x -= w / 2.0f;
        y -= h / 2.0f;
        fn_800ACB0C(1, 0x80, x, y, w, h);
        fn_80091848(0x80, n, buf, 8.0f + x, 4.0f + y, sx, -1.0f, spacing);
        fn_800ACC30(1, saved_a[0], saved_a[1], saved_a[2], saved_a[3]);
    }
}

void fn_8009DB5C(void)
{
    u16 buf[0x100];
    u16 saved_a[4];
    u16 saved_b[3];
    GfxRectPrim q;
    int n;
    int w;
    int x;

    n = fn_800911B8(0x100, buf, 0x68);
    w = n * 0x18 + 0x10;
    x = 320 - w / 2;
    fn_800ACB4C(1, &saved_a[0], &saved_a[1], &saved_a[2], &saved_a[3]);
    fn_800AC534(0, &saved_b[0], &saved_b[1], &saved_b[2]);
    fn_800ACC30(1, -1, -1, -1, -1);
    q.hdr.flags = 7;
    q.hdr.tag = 0x30;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x99B;
    q.hdr.next = NULL;
    q.hdr.flags |= 0x40000;
    fn_8009FA6C(&q.hdr, 0);
    fn_8009FAD4(&q.hdr, 2);
    {
        GXColor dim = { 0, 0, 0, 0x40 };

        q.color = dim;
    }
    q.p0.x = -320.0f;
    q.p0.y = -240.0f;
    q.p0.z = 633.0f;
    q.p1.x = 320.0f;
    q.p1.y = 240.0f;
    q.p1.z = 633.0f;
    fn_800A0C3C(&q.hdr);
    fn_800ACB0C(1, 0x80, (f32)x, 224.0f, (f32)w, 32.0f);
    fn_800AC5FC(0, -1, -1, 0xF800);
    fn_80091848(0x80, n, buf, (f32)(x + 8), 228.0f, -1.0f, -1.0f, 0.0f);
    fn_800ACC30(1, saved_a[0], saved_a[1], saved_a[2], saved_a[3]);
    fn_800AC5FC(0, saved_b[0], saved_b[1], saved_b[2]);
}

void fn_8009D9A8(void)
{
    GameSysState* s = &g_sys;
    int x;
    int y;

    fn_8009C110(1);
    if (s->fade_state != 0 && s->flag_fade_enabled) {
        if (s->flag_fade_color) {
            fn_800AB618(fn_8009D960() * 60, dbg_x + 320, dbg_y + 240, s->fade_level);
            dbg_x += dbg_vx;
            x = dbg_x;
            dbg_y += dbg_vy;
            if (((dbg_x >= 0) ? dbg_x : -x) > 240) {
                dbg_x = MIN(MAX(dbg_x, -240), 240);
                dbg_vx *= -1;
            }
            y = dbg_y;
            if (((dbg_y >= 0) ? dbg_y : -y) > 160) {
                dbg_y = MIN(MAX(dbg_y, -160), 160);
                dbg_vy *= -1;
            }
        } else {
            u16 buf[0x100];
            int n;

            n = fn_800911B8(0x100, buf, s->started ? 0x69 : 0x6A);
            fn_800918E0(s->fade_level, n, buf, 32.0f, 424.0f);
        }
    }
}

void fn_8009D9A4(void)
{
}

void fn_8009D9A0(void)
{
}

void fn_8009D99C(void)
{
}

void fn_8009D970(u32 retrace)
{
    g_sys.vi_stamp = retrace;
    HSD_Rand();
    rand();
}

u32 fn_8009D960(void)
{
    return g_sys.frame_count;
}

u32 fn_8009D948(void)
{
    return ++g_sys.frame_count;
}

int fn_8009D924(int elapsed)
{
    GameSysState* s = &g_sys;
    int v = MAX(elapsed, s->min_retraces);

    s->frame_retraces = v;
    return v;
}

s32 fn_8009D914(void)
{
    return g_sys.frame_retraces;
}

int fn_8009D8F4(void)
{
    return g_sys.flag_unk80 != 0;
}

void fn_8009D8D4(int on)
{
    g_sys.flag_lockstep = on != 0;
}

int fn_8009D8B4(void)
{
    return g_sys.flag_lockstep != 0;
}

void fn_8009D894(int on)
{
    g_sys.flag_step = on != 0;
}

int fn_8009D874(void)
{
    return g_sys.flag_step != 0;
}

void fn_8009D854(int on)
{
    g_sys.flag_disc_error = on != 0;
}

int fn_8009D834(void)
{
    return g_sys.flag_disc_error != 0;
}

void fn_8009D814(int on)
{
    g_sys.flag_paused = on != 0;
}

int fn_8009D7F4(void)
{
    return g_sys.flag_paused != 0;
}

void fn_8009D764(int scene, int arg)
{
    GameSysState* s = &g_sys;

    fn_80094EB4(0, 1, 0, 0, 0x3C, 0);
    g_sys.cur_scene = -2;
    g_sys.next_scene = scene;
    g_sys.next_op = 0;
    if (arg >= 0) {
        s->scene_stack_arg[s->stack_depth] = arg;
    }
}

void fn_8009D6D4(int scene, int arg)
{
    GameSysState* s = &g_sys;

    if (s->stack_depth + 1 < SCENE_STACK_MAX) {
        fn_80094EB4(0, 1, 0, 0, 0x3C, 0);
        s->cur_scene = -2;
        s->next_scene = scene;
        s->next_op = 1;
        s->scene_stack_arg[s->stack_depth + 1] = arg;
    }
}

void fn_8009D660(void)
{
    GameSysState* s = &g_sys;

    if (s->stack_depth != 0) {
        fn_80094EB4(0, 1, 0, 0, 0x3C, 0);
        s->cur_scene = -2;
        s->next_scene = s->scene_stack[s->stack_depth - 1];
        s->next_op = -1;
    }
}

void fn_8009D51C(int scene, int op)
{
    GameSysState* s = &g_sys;
    int old_arg;
    int fade;

    old_arg = s->scene_stack_arg[s->stack_depth];
    s->prev_scene = s->scene_stack[s->stack_depth];
    s->stack_depth += op;
    s->scene_stack[s->stack_depth] = scene;
    s->cur_scene = scene;
    if (s->scene_stack_arg[s->stack_depth] == 0 || op <= 0) {
        fn_8009C148(s->prev_scene);
    }
    fn_8009D3B0();
    if (old_arg == 0 || op >= 0) {
        fn_8009D180(s->cur_scene);
    }
    fade = 0;
    switch (scene) {
    case 8:
        if (fn_800CA814(0) == 0) {
            fade = 1;
        }
        break;
    case 7:
        break;
    case 6:
        fade = 1;
        break;
    }
    s->next_op = 0;
    s->fade_state = 2;
    s->flag_fade_enabled = fade;
    s->flag_fade_color = fn_800ACD48(2, 0) != 0;
    s->fade_level = 0;
    fn_8009C208(scene, 1);
}

void fn_8009D3B0(void)
{
    int i;

    fn_80094100(0, NULL, NULL);
    fn_800A3670(0.0f);
    fn_800A363C(0);
    fn_800A35EC(0.5f);
    for (i = 0; i < MODEL_SLOT_COUNT; i++) {
        fn_80096FB8(i, 0);
        fn_80096F14(i, 0);
        fn_80096EC0(i, 1);
        fn_80096E6C(i, 0);
        fn_80096E18(i, 0);
        fn_80096D74(i, 0);
        fn_80096D20(i, 0);
        fn_80096CCC(i, 0);
        fn_80095584(i, NULL);
        fn_80095C74(i, NULL);
        fn_80095B90(i, NULL);
        fn_80095B0C(i, NULL);
        fn_80095A88(i, NULL);
        fn_80095A0C(i, 0, NULL);
        fn_8009590C(i, 4, NULL);
        fn_80096B38(i, 0);
        fn_800966B8(i, 0);
        fn_80096630(i, 1);
        fn_8009660C(i, -1.0f);
    }
    fn_800935A8();
    fn_800A89F4(-1, -1);
    fn_800D3480();
}

void fn_8009D180(int scene)
{
    GameSysState* s = &g_sys;
    int prev;
    int found;
    int i;

    prev = fn_8009C110(-1);
    fn_8009D048(scene);
    switch (scene) {
    case -1:
        s->flag_fatal_error = 1;
        break;
    case 0:
        fn_800C1D08(BATTLE_DEBUG, s->debug_var[0], (u32)s->debug_var[7] % 3);
        break;
    case 1:
        fn_800CA068(s->debug_var[1]);
        break;
    case 2:
        fn_800CA068(prev == 3 ? -1 : 0x80);
        break;
    case 3:
        {
            s32 arena = s->debug_var[3];
            u32 story = (u32)s->debug_var[7] % 3;
            BattleKind kind = BATTLE_FROM_MENU;

            if (prev == 6 || prev == 2) {
                kind = BATTLE_FROM_MAP;
            }
            fn_800C1D08(kind, arena, story);
        }
        break;
    case 5:
        fn_8002FDAC(s->debug_var[5]);
        break;
    case 6:
        fn_8009CB8C(s->debug_var[6]);
        fn_80025724(prev == 3);
        break;
    case 8: {
        int v = s->debug_var[8];
        int arg = v & 1;

        if (!(v & 2)) {
            if (prev == 3) {
                arg = 0;
            } else if (prev == 2) {
                arg = -1;
            }
        }
        fn_800CFD84(arg);
        s->debug_var[8] = s->debug_var[8] & 1;
        break;
    }
    case 10: {
        Vec eye = { 0.0f, 0.0f, 633.0f };
        Vec interest = { 0.0f, 0.0f, 0.0f };

        found = 0;
        if (fn_800CABE8() != 0) {
            found = 1;
        }
        fn_800A95EC(-1, -1);
        for (i = 0; i < MODEL_SLOT_COUNT; i++) {
            fn_8009BC54(i, MODEL_ID_NONE);
        }
        fn_800CCD4C(found);
        fn_800CC74C(s->debug_var[scene], 1);
        fn_80094100(-1, &eye, &interest);
        break;
    }
    }
}

void fn_8009D048(int scene)
{
    int i;
    int j;
    int k;
    int side;

    switch (scene) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 5:
        break;
    case 6:
        for (i = 0; i < 10; i++) {
            fn_8009005C(6, i, i);
        }
        for (i = 0; i < 8; i++) {
            fn_8009005C(6, i + 10, i);
        }
        for (side = 0; side < 2; side++) {
            for (j = 0; j < ARMY_SLOTS; j++) {
                ArmySlot* a = fn_800A67E8(side, j);
                Formation* f = fn_800A6A88(side, a->id & 0xF);

                if (f != NULL && f->marshal < MARSHAL_COUNT) {
                    fn_8009005C(5, f->marshal, f->marshal);
                }
                for (k = 0; k < ARMY_MONSTERS; k++) {
                    if (a->monster[k].id < ROSTER_COUNT) {
                        fn_8009005C(1, a->monster[k].id, fn_800A5580(a->monster[k].id));
                    }
                }
            }
        }
        break;
    case 8:
        break;
    case 10:
        break;
    }
}

void fn_8009CFD0(int scene)
{
    switch (scene) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 5:
        break;
    case 6:
        fn_8008FD14(1, 0xFF);
        fn_8008FD14(5, 0xFF);
        fn_8008FD14(2, 0xFF);
        fn_8008FD14(6, 0xFF);
        fn_8008FD14(3, 0xFF);
        break;
    case 8:
        break;
    case 10:
        break;
    }
}

void fn_8009CB8C(int arg)
{
    int skip_units;
    int stage;
    ModelPlacement* p;
    int reload;
    int flag_a;
    int flag_b;
    int i;
    int j;
    int k;
    int b;
    int side;
    int model;
    f32 pi = 3.1415927f;
    f32 deg = 180.0f;
    Vec pos;
    Vec rot;
    u8 mask[0x20];

    stage = arg & 0x7FFF;
    skip_units = (arg >> 15) & 1;
    p = fn_800A5900(stage)->place;
    reload = 0;
    flag_a = 0;
    flag_b = 0;
    for (i = 0; i < MODEL_PLACEMENTS; i++, p++) {
        int slot;
        u16 model_id;

        slot = i + 0x14;
        model_id = p->model_id;
        if ((p->flags_e >> 1) & 1) {
            fn_80096FB8(slot, 1);
        }
        if ((*(u16*)&p->flags_e >> 6) & 1) {
            fn_80096D20(slot, 1);
            flag_a = 1;
        }
        if ((p->flags_f >> 3) & 1) {
            fn_80096D74(slot, 1);
            flag_b = 1;
        }
        if (p->joint_mask != 0) {
            fn_80090918(mask, 0, 0x20);
            for (b = 0; b < 32; b++) {
                if (p->joint_mask & (1 << b)) {
                    mask[b / 8] |= 1 << (b % 8);
                }
            }
            fn_80095584(slot, mask);
        }
        if (model_id != fn_8009A29C(slot)) {
            if (lbl_8018AD90 != 0) {
                reload = 1;
            } else {
                fn_8009B414(slot, model_id);
            }
        }
        pos.x = (f32)p->pos[0];
        pos.y = (f32)p->pos[1];
        pos.z = (f32)p->pos[2];
        fn_80095C74(slot, &pos);
        rot.x = pi * (f32)p->rot_deg[0] / deg;
        rot.y = pi * (f32)p->rot_deg[1] / deg;
        rot.z = pi * (f32)p->rot_deg[2] / deg;
        fn_80095B90(slot, &rot);
    }
    if (reload != 0) {
        fn_8009B7FC(1, stage, 0);
    }
    if (skip_units == 0) {
        for (i = 0; i < MODEL_PLACEMENTS; i++) {
            if (flag_a != 0) {
                fn_80096D20(i, 1);
            }
            if (flag_b != 0) {
                fn_80096E18(i, 1);
            }
        }
        for (side = 0; side < 2; side++) {
            for (j = 0; j < ARMY_SLOTS; j++) {
                ArmySlot* a = fn_800A67E8(side, j);

                if ((a->id & 0xF) < 10) {
                    for (k = 0; k < ARMY_MONSTERS; k++) {
                        int id = a->monster[k].id;

                        if (id < ROSTER_COUNT) {
                            model = fn_800A5580(id);
                            fn_80096FB8(side * 8 + j, 1);
                            if (model != fn_8009A29C(side * 8 + j)) {
                                fn_8009B414(side * 8 + j, model);
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
}

void fn_8009C72C(void)
{
    int i;
    GfxOT* ot;
    int angle;
    int j;
    int scene;
    int slot;
    int k;
    int a;
    int b;
    Mtx mtx;

    scene = fn_8009C110(1);
    if (g_sys.fade_state == 0) {
        if (fn_800D02CC() == 0 || fn_800D176C() == 0) {
            switch (scene) {
            case -1:
                break;
            case 1:
            case 2:
                fn_800C6D3C();
                break;
            case 3:
                fn_800B3760();
                break;
            case 5:
                fn_8002FDA8();
                break;
            case 6:
                fn_80025174();
                break;
            case 8:
                fn_800CE6E8();
                break;
            case 10:
                a = fn_800CB738();
                b = fn_800CB6F4() - 1;
                if (a >= 0 && b >= 0) {
                    if (fn_800CAF74(3) != 0) {
                        static const GXColor tc = { 0x80, 0x80, 0x80, 0x80 };
                        static const GfxUV uv0 = { 0.0f, 0.0f };
                        static const GfxUV uv1 = { 1.0f, 0.0f };
                        static const GfxUV uv2 = { 1.0f, 1.0f };
                        static const GfxUV uv3 = { 0.0f, 1.0f };
                        GfxQuad4Prim p;

                        p.hdr.flags = 0x806;
                        p.hdr.count_m1 = 3;
                        p.hdr.tag = 0x70;
                        p.hdr.tex_layers = 0;
                        p.hdr.vtx_prog = 0x9D9D9D9DBULL;
                        p.hdr.next = NULL;
                        fn_8009FA6C(&p.hdr, 0);
                        fn_8009F43C(&p.hdr, 3, 0, 0, 0, 1, 1);
                        p.color = tc;
                        p.v[0].uv = uv0;
                        p.v[1].uv = uv1;
                        p.v[2].uv = uv2;
                        p.v[3].uv = uv3;
                        p.v[0].pos.x = -320.0f;
                        p.v[0].pos.y = 240.0f;
                        p.v[0].pos.z = 0.0f;
                        p.v[1].pos.x = 320.0f;
                        p.v[1].pos.y = 240.0f;
                        p.v[1].pos.z = 0.0f;
                        p.v[2].pos.x = 320.0f;
                        p.v[2].pos.y = -240.0f;
                        p.v[2].pos.z = 0.0f;
                        p.v[3].pos.x = -320.0f;
                        p.v[3].pos.y = -240.0f;
                        p.v[3].pos.z = 0.0f;
                        fn_800A0BE4(&p.hdr, fn_800A1998(), 0);
                    }
                    if (a > 0) {
                        fn_800CBBD8(1);
                    }
                }
                break;
            }
            for (i = 0; i < 0x14; i++) {
                slot = i + 0x14;
                if (fn_8009A29C(slot) == 0x2710) {
                    static const Vec tab[3][4] = {
                        { { -124.294f, 114.0132f, -239.345f }, { -124.294f, 114.0132f, -363.089f }, { -124.294f, 35.9976f, -363.089f }, { -124.294f, 35.9976f, -239.345f } },
                        { { -218.75f, 114.0132f, -131.25f }, { -131.25f, 114.0132f, -218.75f }, { -131.25f, 35.9976f, -218.75f }, { -218.75f, 35.9976f, -131.25f } },
                        { { -362.862f, 114.0132f, -123.903f }, { -239.118f, 114.0132f, -123.903f }, { -239.118f, 35.9976f, -123.903f }, { -362.862f, 35.9976f, -123.903f } },
                    };
                    static const GXColor tc = { 0x80, 0x80, 0x80, 0x80 };
                    static const GfxUV uv0 = { 0.0f, 0.0f };
                    static const GfxUV uv1 = { 1.0f, 0.0f };
                    static const GfxUV uv2 = { 1.0f, 1.0f };
                    static const GfxUV uv3 = { 0.0f, 1.0f };
                    GfxQuad4Prim p;

                    ot = fn_800A1998();
                    angle = 0;
                    p.hdr.flags = 0x806;
                    p.hdr.tag = 0x70;
                    p.hdr.count_m1 = 3;
                    p.hdr.tex_layers = 0;
                    p.hdr.vtx_prog = 0x9D9D9D9DBULL;
                    p.hdr.next = NULL;
                    p.hdr.flags |= 0x20000;
                    fn_8009F69C(&p.hdr, 0);
                    p.color = tc;
                    p.v[0].uv = uv0;
                    p.v[1].uv = uv1;
                    p.v[2].uv = uv2;
                    p.v[3].uv = uv3;
                    for (j = 0; j < 4; j++) {
                        fn_800A28F4(mtx, rotation_y(3.1415927f * (f32)angle / 32768.0f));
                        for (k = 0; k < 3; k++) {
                            PSMTXMultVec(mtx, (Vec*)&tab[k][0], &p.v[0].pos);
                            PSMTXMultVec(mtx, (Vec*)&tab[k][1], &p.v[1].pos);
                            PSMTXMultVec(mtx, (Vec*)&tab[k][2], &p.v[2].pos);
                            PSMTXMultVec(mtx, (Vec*)&tab[k][3], &p.v[3].pos);
                            fn_800A0BE4(&p.hdr, ot, -1);
                        }
                        angle += 0x4000;
                    }
                } else {
                    fn_80099D64(slot, 0);
                }
            }
            for (i = 0; i < 0x14; i++) {
                fn_80099D64(i, 1);
                fn_800979D0(i);
            }
            fn_80097338(-1);
            fn_800A8D9C(-1, -1);
            fn_800D176C();
        }
    }
}

void fn_8009C6E0(void)
{
    fn_8009C110(1);
    if (g_sys.fade_state == 0) {
        if (fn_800D02FC() != 0) {
            if (fn_800D02CC() != 0) {
                return;
            }
        }
    }
}

/* Euler rotation vector (radians) for fn_800A28F4 that turns about the Y axis only. */
static inline Vec rotation_y(f32 angle)
{
    Vec v = { 0.0f, 0.0f, 0.0f };

    v.y = angle;
    return v;
}

void fn_8009C598(void)
{
    int scene;
    int level;

    scene = fn_8009C110(1);
    if (g_sys.fade_state == 0) {
        if (fn_800D02CC() == 0 || fn_800D0F5C() == 0) {
            switch (scene) {
            case -1:
                fn_8009ED44();
                break;
            case 0:
                level = fn_8009E1E8();
                if (level > 0) {
                    static const GXColor base = { 0x80, 0x80, 0x80, 0 };
                    fn_8009FCE8(0, overlay_color_for(&base, level));
                }
                fn_8009F6DC(0, 1);
                break;
            case 1:
            case 2:
                fn_800C6714();
                break;
            case 3:
                level = fn_8009E1E8();
                if (level > 0) {
                    static const GXColor base = { 0x80, 0x80, 0x80, 0 };
                    fn_8009FCE8(0, overlay_color_for(&base, level));
                }
                fn_8009F6DC(0, 1);
                fn_800ADE38();
                fn_800B3080();
                break;
            case 5:
                fn_8002F4F4();
                break;
            case 6:
                fn_8002478C();
                break;
            case 8:
                fn_800CD904();
                break;
            case 10:
                break;
            }
            fn_800D0F5C();
        }
    }
}

void fn_8009C268(void)
{
    GameSysState* s = &g_sys;
    int scene;
    int i;
    int ready;

    scene = fn_8009C110(0);
    switch (g_sys.fade_state) {
    case 2:
        ready = 1;
        if (s->flag_fade_enabled && s->fade_level < 0x80) {
            ready = 0;
            s->fade_level += 8;
        }
        if (!s->started && fn_8009D960() < 0x3C) {
            ready = 0;
        }
        if (fn_800CAC84() == 0) {
            ready = 0;
        }
        if (fn_80092554() != 0) {
            ready = 0;
        }
        if (ready == 0) {
            return;
        }
        s->fade_state--;
        /* fall through */
    case 1:
        ready = 1;
        if (s->flag_fade_enabled && s->fade_level != 0) {
            ready = 0;
            s->fade_level -= 8;
        }
        if (ready == 0) {
            return;
        }
        fn_80094B88(1, 0);
        s->fade_state--;
        break;
    default:
        s->started = 1;
        break;
    }
    fn_800A93E0(-1, -1);
    if (fn_800D02FC() != 0) {
        if (fn_800D33C8() != 0) {
            fn_800D1CEC();
            if (fn_800D02CC() != 0) {
                return;
            }
        } else {
            fn_800D3480();
        }
    }
    if (fn_80094AD8(1) == 0) {
        switch (scene) {
        case -3:
            break;
        case -2:
        case -1:
            fn_8009E4CC();
            break;
        case 1:
        case 2:
            fn_800C8664();
            break;
        case 3:
            fn_800BF650();
            break;
        case 5:
            fn_8002F200();
            break;
        case 6:
            if (fn_80092C84(0, PAD_Q_TRIGGER, 0x1000) != 0) {
                fn_8009D814(1);
                fn_8009D854(1);
            }
            fn_800240F4();
            break;
        case 8:
            fn_800CE854();
            break;
        case 10:
            if (fn_80092C84(0, PAD_Q_TRIGGER, 0x1000) != 0) {
                fn_8009D660();
            }
            if (fn_80092C84(0, PAD_Q_TRIGGER, 0x100) != 0) {
                fn_800CBD28();
            }
            if (fn_80092C84(0, PAD_Q_TRIGGER, 0x200) != 0) {
                fn_800CBD9C();
            }
            if (fn_80092C84(0, PAD_Q_TRIGGER, 0x800) != 0) {
                fn_800CBC88(1);
            }
            if (fn_80092C84(0, PAD_Q_TRIGGER, 0x400) != 0) {
                fn_800CBC88(0);
            }
            if (fn_80092C84(0, PAD_Q_TRIGGER, 0x10) != 0) {
                Vec eye = { 0.0f, 0.0f, 633.0f };
                Vec interest = { 0.0f, 0.0f, 0.0f };
                fn_80094100(-1, &eye, &interest);
            }
            fn_800CB8A4();
            break;
        }
    }
    for (i = 0; i < MODEL_SLOT_COUNT; i++) {
        if (fn_8009700C(i) != 0) {
            fn_80099DB4(i);
        }
    }
}

void fn_8009C208(int scene, int unused)
{
    switch (scene) {
    case -2:
    case -1:
        fn_800CA714(0x1000);
        break;
    case 2:
        fn_800CA714(0x1003);
        break;
    case 6:
        fn_800CA714(0x1036);
        break;
    case 10:
        break;
    }
}

void fn_8009C148(int scene)
{
    int i;

    if (scene >= 0) {
        for (i = 0; i < 0x14; i++) {
            fn_8009BC54(i + 0x14, MODEL_ID_NONE);
        }
        fn_8009CFD0(scene);
        switch (scene) {
        case -1:
            break;
        case 0:
            fn_800C0590();
            break;
        case 1:
            fn_800C9AA4();
            break;
        case 2:
            fn_800C9AA4();
            break;
        case 3:
            fn_800C0590();
            break;
        case 5:
            fn_8002F1D8();
            break;
        case 6:
            fn_800240F0();
            fn_800CA714(0x44);
            break;
        case 8:
            fn_800CFBC0();
            break;
        case 10:
            fn_800CC794();
            break;
        }
    }
}

int fn_8009C110(int which)
{
    GameSysState* s = &g_sys;
    u8 scene;

    if (which > 0) {
        scene = s->scene_stack[s->stack_depth];
    } else if (which < 0) {
        scene = s->prev_scene;
    } else {
        scene = s->cur_scene;
    }
    return (s8)scene;
}

