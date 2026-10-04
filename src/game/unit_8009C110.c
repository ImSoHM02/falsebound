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

GameSysState lbl_801BBC70;

/*
 * Colour of the full-screen overlay that the debug options draw over the HUD
 * (alpha = level * 8 + 0x30). main() builds the same colour with the same
 * helper (game/main.c); this unit is built with -inline deferred, so the
 * helper is expanded in place.
 */
static inline GXColor overlay_color_for(int level)
{
    GXColor color = { 0x80, 0x80, 0x80, 0 };
    color.a = level * 8 + 0x30;
    return color;
}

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
int fn_8009E1C4(int level);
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
s32 fn_8009A29C(s32 slot);
void fn_8009B414(s32 slot, s32 id);
void fn_8009B7FC(s32 a, s32 stage, s32 c);
void fn_800979D0(s32 slot);
void fn_80099D64(s32 slot, s32 on);
void fn_80099DB4(s32 slot);
void fn_800A8D9C(s32 a, s32 b);
void fn_800A89F4(s32 a, s32 b);
void fn_800A93E0(s32 a, s32 b);
void fn_800A95EC(s32 a, s32 b);
void fn_800A28F4(Mtx m, Vec* rot);
StageDef* fn_800A5900(s32 stage);
s32 fn_800A5580(s32 monster);
void* fn_800A67E8(s32 side, s32 index);
void* fn_800A6A88(s32 side, s32 index);
void fn_800AB618(s32 a, s32 b, s32 c, s32 d);
void fn_800ACB4C(s32 a, u16* b, u16* c, u16* d, u16* e);
void fn_800AC534(s32 a, u16* b, u16* c, u16* d);
void fn_800ACC30(s32 a, s32 b, s32 c, s32 d, s32 e);
void fn_800AC5FC(s32 a, s32 b, s32 c, s32 d);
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
void fn_800C1D08(s32 a, s32 b, s32 c);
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
                Vec eye = { 0.0f, 0.0f, 632.0f };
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
                    fn_8009FCE8(0, overlay_color_for(level));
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
                    fn_8009FCE8(0, overlay_color_for(level));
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
/* @@END */
