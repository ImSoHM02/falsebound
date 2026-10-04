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

GameSysState lbl_801BBC70;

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
} GfxQuad4Prim; /* size 0x64 */

/* Colour and texture coordinates of the four corners of a full texture (0x24 bytes). */
typedef struct QuadTexTemplate {
    GXColor color;
    GfxUV uv[4];
} QuadTexTemplate;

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

void fn_8009C72C(void)
{
    int scene;
    int i;
    int j;
    int k;
    int slot;
    int angle;
    int a;
    int b;
    GfxOT* ot;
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
                        static const QuadTexTemplate t = { { 0x80, 0x80, 0x80, 0x80 }, { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } } };
                        GfxQuad4Prim p;

                        p.hdr.flags = 0x806;
                        p.hdr.count_m1 = 3;
                        p.hdr.tag = 0x70;
                        p.hdr.tex_layers = 0;
                        p.hdr.vtx_prog = 0x9D9D9D9DBULL;
                        p.hdr.next = NULL;
                        fn_8009FA6C(&p.hdr, 0);
                        fn_8009F43C(&p.hdr, 3, 0, 0, 0, 1, 1);
                        p.color = t.color;
                        p.v[0].uv = t.uv[0];
                        p.v[0].pos.x = -320.0f;
                        p.v[0].pos.y = 240.0f;
                        p.v[0].pos.z = 0.0f;
                        p.v[1].uv = t.uv[1];
                        p.v[1].pos.x = 320.0f;
                        p.v[1].pos.y = 240.0f;
                        p.v[1].pos.z = 0.0f;
                        p.v[2].uv = t.uv[2];
                        p.v[2].pos.x = 320.0f;
                        p.v[2].pos.y = -240.0f;
                        p.v[2].pos.z = 0.0f;
                        p.v[3].uv = t.uv[3];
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
                if (fn_8009A29C(slot) == MODEL_ID_NONE) {
                    static const Vec tab[3][4] = {
                        { { -124.294f, 114.0132f, -239.345f }, { -124.294f, 114.0132f, -363.089f }, { -124.294f, 35.9976f, -363.089f }, { -124.294f, 35.9976f, -239.345f } },
                        { { -218.75f, 114.0132f, -131.25f }, { -131.25f, 114.0132f, -218.75f }, { -131.25f, 35.9976f, -218.75f }, { -218.75f, 35.9976f, -131.25f } },
                        { { -362.862f, 114.0132f, -123.903f }, { -239.118f, 114.0132f, -123.903f }, { -239.118f, 35.9976f, -123.903f }, { -362.862f, 35.9976f, -123.903f } },
                    };
                    static const QuadTexTemplate t = { { 0x80, 0x80, 0x80, 0x80 }, { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } } };
                    GfxQuad4Prim p;

                    ot = fn_800A1998();
                    p.hdr.flags = 0x806;
                    p.hdr.count_m1 = 3;
                    p.hdr.tag = 0x70;
                    p.hdr.tex_layers = 0;
                    p.hdr.vtx_prog = 0x9D9D9D9DBULL;
                    p.hdr.next = NULL;
                    p.hdr.flags |= 0x20000;
                    fn_8009F69C(&p.hdr, 0);
                    p.color = t.color;
                    p.v[0].uv = t.uv[0];
                    p.v[1].uv = t.uv[1];
                    p.v[2].uv = t.uv[2];
                    p.v[3].uv = t.uv[3];
                    angle = 0;
                    for (j = 0; j < 4; j++) {
                        Vec rot = { 0.0f, 0.0f, 0.0f };

                        rot.y = 3.1415927f * (f32)angle / 32768.0f;
                        fn_800A28F4(mtx, rot);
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

void fn_8009CB8C(int arg)
{
    StageDef* stage_def;
    ModelPlacement* p;
    int stage;
    int skip_units;
    int reload;
    int flag_a;
    int flag_b;
    int i;
    int j;
    int k;
    int b;
    int side;
    int slot;
    int model;
    u16 model_id;
    f32 pi = 3.1415927f;
    f32 deg = 180.0f;
    Vec pos;
    Vec rot;
    u8 mask[0x20];

    stage = arg & 0x7FFF;
    skip_units = (arg >> 15) & 1;
    stage_def = fn_800A5900(stage);
    reload = 0;
    flag_a = 0;
    flag_b = 0;
    p = stage_def->place;
    for (i = 0; i < MODEL_PLACEMENTS; i++, p++) {
        slot = i + 0x14;
        model_id = p->model_id;
        if (p->flags_e & 2) {
            fn_80096FB8(slot, 1);
        }
        if (*(u16*)&p->flags_e & 0x40) {
            fn_80096D20(slot, 1);
            flag_a = 1;
        }
        if (p->flags_f & 8) {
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
                ArmySlotMonster* m;

                if ((a->id & 0xF) < 10) {
                    m = a->monster;
                    for (k = 0; k < ARMY_MONSTERS; k++, m++) {
                        if (m->id < ROSTER_COUNT) {
                            model = fn_800A5580(m->id);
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
                ArmySlotMonster* m;

                if (f != NULL && f->marshal < MARSHAL_COUNT) {
                    fn_8009005C(5, f->marshal, f->marshal);
                }
                m = a->monster;
                for (k = 0; k < ARMY_MONSTERS; k++, m++) {
                    if (m->id < ROSTER_COUNT) {
                        fn_8009005C(1, m->id, fn_800A5580(m->id));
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

void fn_8009D180(int scene)
{
    int prev;
    int found;
    int i;

    prev = fn_8009C110(-1);
    fn_8009D048(scene);
    switch (scene) {
    case -1:
        g_sys.flag_fatal_error = 1;
        break;
    case 0:
        fn_800C1D08(0x11, g_sys.debug_var[0], (u32)g_sys.debug_var[7] % 3);
        break;
    case 1:
        fn_800CA068(g_sys.debug_var[1]);
        break;
    case 2:
        fn_800CA068(prev == 3 ? -1 : 0x80);
        break;
    case 3:
        if (prev == 6 || prev == 2) {
            fn_800C1D08(0xC, g_sys.debug_var[3], (u32)g_sys.debug_var[7] % 3);
        } else {
            fn_800C1D08(0xD, g_sys.debug_var[3], (u32)g_sys.debug_var[7] % 3);
        }
        break;
    case 5:
        fn_8002FDAC(g_sys.debug_var[5]);
        break;
    case 6:
        fn_8009CB8C(g_sys.debug_var[6]);
        fn_80025724(prev == 3);
        break;
    case 8: {
        int v = g_sys.debug_var[8];
        int arg = v & 1;

        if (!(v & 2)) {
            if (prev == 3) {
                arg = 0;
            } else if (prev == 2) {
                arg = -1;
            }
        }
        fn_800CFD84(arg);
        g_sys.debug_var[8] = g_sys.debug_var[8] & 1;
        break;
    }
    case 10: {
        Vec eye = { 0.0f, 0.0f, 632.0f };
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
        fn_800CC74C(g_sys.debug_var[scene], 1);
        fn_80094100(-1, &eye, &interest);
        break;
    }
    }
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
    case 6:
        fade = 1;
        break;
    case 7:
        break;
    case 8:
        if (fn_800CA814(0) == 0) {
            fade = 1;
        }
        break;
    }
    s->flag_fade_enabled = fade;
    s->next_op = 0;
    s->fade_state = 2;
    s->flag_fade_color = fn_800ACD48(2, 0) != 0;
    s->fade_level = 0;
    fn_8009C208(scene, 1);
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

int fn_8009D7F4(void)
{
    return g_sys.flag_paused != 0;
}

void fn_8009D814(int on)
{
    g_sys.flag_paused = on != 0;
}

int fn_8009D834(void)
{
    return g_sys.flag_disc_error != 0;
}

void fn_8009D854(int on)
{
    g_sys.flag_disc_error = on != 0;
}

int fn_8009D874(void)
{
    return g_sys.flag_step != 0;
}

void fn_8009D894(int on)
{
    g_sys.flag_step = on != 0;
}

int fn_8009D8B4(void)
{
    return g_sys.flag_lockstep != 0;
}

void fn_8009D8D4(int on)
{
    g_sys.flag_lockstep = on != 0;
}

int fn_8009D8F4(void)
{
    return g_sys.flag_unk80 != 0;
}

s32 fn_8009D914(void)
{
    return g_sys.frame_retraces;
}

void fn_8009D924(int elapsed)
{
    g_sys.frame_retraces = MAX(elapsed, g_sys.min_retraces);
}

void fn_8009D948(void)
{
    g_sys.frame_count++;
}

u32 fn_8009D960(void)
{
    return g_sys.frame_count;
}

void fn_8009D970(u32 retrace)
{
    g_sys.vi_stamp = retrace;
    HSD_Rand();
    rand();
}

void fn_8009D99C(void)
{
}

void fn_8009D9A0(void)
{
}

void fn_8009D9A4(void)
{
}
/* @@END */
