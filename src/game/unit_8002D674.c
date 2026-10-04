/*
 * Mission hub scene (SCENE_HUB = 5). See include/game/unit_8002D674.h and
 * docs/game-structs.md.
 */
#include <stdio.h>
#include <game/card.h>
#include <game/dvd_file.h>
#include <game/map.h>
#include <game/marshal.h>
#include <game/pad.h>
#include <game/text.h>
#include <game/unit_8002D674.h>

#define g_hub lbl_80195DC8
#define g_script lbl_80195F7C

/* Functions of other units (not matched yet). */
int TestBit(u32 flags, int bit);
int fn_8002CC58(u8* p, u8 limit, u8 step);
int fn_8002CBC8(u8* p, u8 limit, u8 step);
f32 fn_8002C6C4(int x, int y, int a, int b, GXColor* color, int msg);
void fn_8002C2B0(int x, int y, int a, int b, int c, GXColor* color, int msg);
void fn_8002B1D4(HubSprite* s);
void fn_8002B388(HubBar* bar, void* arg);
void fn_8002ACF0(HubFade* fade);
void fn_8002B8A0(HudPanel* panel);
void fn_8002BBE4(HudPanel* panel, int row, int icon, int msg);
void fn_8002BC50(HudPanel* panel, int x, int y, int alpha);
int fn_8002B758(HubScript* s);
int fn_8002B7C8(u16 offset);
HubCmd* fn_8002B818(int index);
MissionScript* fn_8002B848(void);
void* fn_8002B86C(void);
void* fn_8002B888(void);
void fn_8002D298(int a, int b, u32 flags);
void fn_80026D88(int layer, int x, int y, int w, int h, int alpha);
void fn_800ACB0C(int style, int alpha, f32 x, f32 y, f32 w, f32 h);
void fn_800ABB84(int id, int alpha, f32 x, f32 y, f32 sx, f32 sy);
void fn_800ACC30(int a, int b, int c, int d, int e);
void fn_800AC5FC(int a, int b, int c, int d);
GameTexImage** fn_8008FC84(u8 group, u8 index, int sub);
void fn_8008FD14(int a, int b);
void fn_8009005C(int a, int b, int c);
void fn_800CA714(int id);
int fn_800CA4B4(void);
void fn_800CA4F4(int v);
int fn_800CA574(void);
void fn_800CA5B4(int v);
int fn_800CA634(void);
void fn_800CA674(int v);
u8 fn_800A6D40(void);
void fn_800A6D2C(u8 v);
u32 fn_800A6D1C(void);
void fn_800A6D08(u8 v);
u32 fn_800A6DAC(void);
int fn_800A6D98(u32 v);
int fn_800A7218(void);
int fn_800A71DC(void);
int fn_800A523C(void);
ArmySlot* fn_800A67E8(int side, int slot);
Formation* fn_800A6A88(int side, int formation);
void fn_8009E1F8(int scene, int value);
void fn_8009D764(int scene, int arg);
void fn_8009D6D4(int scene, int arg);
void fn_8009E440(int mode);
int fn_8009E2AC(void);
void fn_8009E26C(void);
void fn_800D378C(u32 id);
int fn_800D02FC(void);
void fn_800D00D8(int a, int b, int c, int d, int e);
int fn_800CFFE8(int a);
int fn_800CFFBC(void);
void fn_800D34AC(int a);
void fn_800D3480(void);
void fn_800A66F4(int level, const MonsterDef* def, MonsterRoster* roster);
const MonsterDef* fn_800A58D4(int id);
MonsterRoster* fn_800A6C94(int side, int id);
void fn_800A7770(int side, int id, int flag);
void fn_800A6EBC(int id);
void fn_800A7DD8(int id);
void fn_800A7228(int side, int id, int v);
void fn_800A75D8(int side, int id, int v);
void fn_800A73AC(int side, int id, int v);
int fn_800A5580(int id);
void fn_800A7EB8(void);
void fn_800A7B1C(void);
u32 fn_8009D960(void);

HubScene g_hub;
HubScript g_script;
static HudPanel hub_panel[2];
static int hub_panel_cur;

/* The 20 location icons: position on the 640 x 480 hub picture and the image index. */
HubIcon lbl_80182330[HUB_ICON_COUNT] = {
    { 0x41, 0x26, 1 },    { 0x54, 0x67, 2 },    { 0x72, 0x34, 3 },    { 0xB4, 0x28, 4 },
    { 0xE5, 0x42, 5 },    { 0x60, 0xC8, 0xC },  { 0xD5, 0xB1, 8 },    { 0x80, 0x134, 0x11 },
    { 0x93, 0xFC, 0xD },  { 0x122, 0x6A, 6 },   { 0xB4, 0x28, 4 },    { 0x123, 0xE5, 0xB },
    { 0x3E, 0x106, 0x10 }, { 0x10B, 0x10C, 0xE }, { 0xC3, 0x150, 0x12 }, { 0x116, 0x179, 0x13 },
    { 0x149, 0xB1, 9 },   { 0x162, 0xEC, 0xF }, { 0x13B, 0x3B, 7 },   { 0x140, 0xDE, 0xA },
};

void fn_8002D674(void)
{
    HubScene* h = &g_hub;
    u16 buf[0x28];
    GXColor text = { 0x80, 0x80, 0x80, 0x00 };
    GXColor shadow = { 0x00, 0x00, 0x30, 0x00 };
    int size;
    int n;
    int x;
    int y;

    if (h->timer < 0x3C) {
        fn_8002CC58(&h->text_alpha, 0x80, 8);
    } else if (h->timer >= 0x3C) {
        fn_8002CBC8(&h->text_alpha, 0, 8);
    }
    if (!(fn_800A6DAC() & 2)) {
        if (h->timer == 0x78) {
            h->mode = 0;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
    } else if (h->timer == 0x5A) {
        h->mode = 0;
        hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
    }
    shadow.a = h->text_alpha;
    text.a = h->text_alpha;
    if (h->story == 0) {
        n = fn_800911B8(0x28, buf, h->mission + 0x658);
    } else if (h->story == 1) {
        n = fn_800911B8(0x28, buf, h->mission + 0x66F);
    } else if (h->story == 2) {
        n = fn_800911B8(0x28, buf, h->mission + 0x685);
    }
    if (n > 0x12) {
        size = 0x288 / n;
    } else {
        size = 0x24;
    }
    if (!(fn_800A6DAC() & 2)) {
        y = 0xDE;
        x = (0x280 - n * (size / 2)) / 2;
    } else {
        x = 0x18;
        y = 0x1A4;
    }
    fn_80091810(&shadow, n, buf, (f32)(x + 2), (f32)(y + 2), (f32)size, 36.0f, 0.0f);
    fn_80091810(&text, n, buf, (f32)x, (f32)y, (f32)size, 36.0f, 0.0f);
    h->timer = h->timer + 1;
}

void fn_8002D8F8(void)
{
    HubScene* h = &g_hub;
    GXColor color = { 0x80, 0x80, 0x80, 0x00 };
    int vol_b;
    int vol_a;
    f32 w0;
    f32 w1;
    f32 w2;
    f32 w3;
    f32 t;

    if (TestBit(h->opt_flags, 14) && !fn_8002CC58(&h->opt_alpha, 0x80, 0x10)) {
        h->opt_flags &= ~0x4000;
    }
    if (TestBit(h->opt_flags, 15) && !fn_8002CBC8(&h->opt_alpha, 0, 0x10)) {
        h->opt_flags &= ~0x8000;
        h->opt_flags &= ~1;
    }
    if (TestBit(h->opt_flags, 1)) {
        h->saved_se_vol = fn_800CA4B4();
        h->saved_bgm_vol = fn_800CA574();
        h->saved_stereo = fn_800CA634();
        h->opt_stereo = 1 - h->saved_stereo;
        h->opt_sub = h->saved_sub = fn_800A6D40();
        h->opt_flags &= ~2;
    }
    if (TestBit(h->opt_flags, 2)) {
        fn_800CA4F4(h->saved_se_vol);
        fn_800CA5B4(h->saved_bgm_vol);
        fn_800CA674(h->saved_stereo);
        h->opt_stereo = 1 - h->saved_stereo;
        fn_800A6D2C(h->saved_sub);
        h->opt_flags &= ~4;
    }
    vol_b = fn_800CA574();
    vol_a = fn_800CA4B4();
    fn_800ACB0C(1, h->opt_alpha, (f32)h->opt_x, (f32)h->opt_y, (f32)h->opt_w, (f32)h->opt_h);
    color.a = h->opt_alpha;
    w0 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0x14, 0xC, 0x16, &color, 0xAF);
    if (h->opt_stereo == 0) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w / 4, h->opt_y + 0x34, 5, 0x1A, &color, 0xB0);
    if (h->opt_stereo == 1) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w * 3 / 4, h->opt_y + 0x34, 5, 0x1A, &color, 0xB1);
    color.b = 0x80;
    w1 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0x5F, 0xC, 0x16, &color, 0xB2);

    t = 242.0f * ((f32)vol_b / 127.0f);
    h->bar[0].c[0][3] = h->opt_alpha;
    h->bar[0].c[1][3] = h->opt_alpha;
    h->bar[0].c[2][3] = h->opt_alpha;
    h->bar[0].c[3][3] = h->opt_alpha;
    h->bar[0].v[1].x = h->bar[0].v[2].x = h->bar[0].v[0].x + t;
    if (t > 0.0f) {
        fn_8002B388(&h->bar[0], NULL);
    }
    fn_800ACB0C(2, h->opt_alpha, (f32)(h->opt_x + 0x19), (f32)(h->opt_y + 0x7B), 250.0f, 28.0f);
    w2 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0xAA, 0xC, 0x16, &color, 0xB3);

    t = 242.0f * ((f32)vol_a / 127.0f);
    h->bar[1].c[0][3] = h->opt_alpha;
    h->bar[1].c[1][3] = h->opt_alpha;
    h->bar[1].c[2][3] = h->opt_alpha;
    h->bar[1].c[3][3] = h->opt_alpha;
    h->bar[1].v[1].x = h->bar[1].v[2].x = h->bar[1].v[0].x + t;
    if (t > 0.0f) {
        fn_8002B388(&h->bar[1], NULL);
    }
    fn_800ACB0C(2, h->opt_alpha, (f32)(h->opt_x + 0x19), (f32)(h->opt_y + 0xC6), 250.0f, 28.0f);
    w3 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0xF5, 0xC, 0x16, &color, 0xB4);
    if (h->opt_sub == 0) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w / 4, h->opt_y + 0x115, 5, 0x1A, &color, 0xB5);
    if (h->opt_sub == 1) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w * 3 / 4, h->opt_y + 0x115, 5, 0x1A, &color, 0xB6);
    color.b = 0x80;
    if (h->opt_row == 0) {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w0, h->opt_y + 0x14, (int)(2.0f * w0), 0x19, h->opt_alpha);
    } else if (h->opt_row == 1) {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w1, h->opt_y + 0x5F, (int)(2.0f * w1), 0x19, h->opt_alpha);
    } else if (h->opt_row == 2) {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w2, h->opt_y + 0xAA, (int)(2.0f * w2), 0x19, h->opt_alpha);
    } else {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w3, h->opt_y + 0xF5, (int)(2.0f * w3), 0x19, h->opt_alpha);
    }
}

void fn_8002E050(void)
{
    HubScene* h = &g_hub;
    int i;

    h->opt_flags = 0;
    h->unkE4 = 0;
    h->opt_row = 0;
    h->opt_stereo = 0;
    h->opt_alpha = 0;
    h->opt_x = 0x6E;
    h->opt_w = 0x12C;
    h->opt_y = 0x4E;
    h->opt_h = 0x145;
    h->opt_sub = 0;
    for (i = 0; i < 2; i++) {
        h->bar[i].flags = 0x180000;
        h->bar[i].draw_count = 0;
        h->bar[i].blend = 0;
        h->bar[i].c[0][1] = h->bar[i].c[1][1] = 0x20;
        h->bar[i].c[2][1] = h->bar[i].c[3][1] = 0x80;
        h->bar[i].c[0][0] = 0;
        h->bar[i].c[0][2] = 0;
        h->bar[i].c[0][3] = 0x80;
        h->bar[i].v[0].x = 0.0f;
        h->bar[i].v[0].y = 0.0f;
        h->bar[i].c[1][0] = 0;
        h->bar[i].c[1][2] = 0;
        h->bar[i].c[1][3] = 0x80;
        h->bar[i].v[1].x = 0.0f;
        h->bar[i].v[1].y = 0.0f;
        h->bar[i].c[2][0] = 0;
        h->bar[i].c[2][2] = 0;
        h->bar[i].c[2][3] = 0x80;
        h->bar[i].v[2].x = 0.0f;
        h->bar[i].v[2].y = 0.0f;
        h->bar[i].c[3][0] = 0;
        h->bar[i].c[3][2] = 0;
        h->bar[i].c[3][3] = 0x80;
        h->bar[i].v[3].x = 0.0f;
        h->bar[i].v[3].y = 0.0f;
        h->bar[i].v[0].x = h->bar[i].v[3].x = 4.0f + (-320.0f + (f32)(h->opt_x + 0x19));
        h->bar[i].v[0].y = h->bar[i].v[1].y = 4.0f + (-240.0f + (f32)(h->opt_y + 0x7B + i * 0x4B));
        h->bar[i].v[2].y = h->bar[i].v[3].y = 10.0f + h->bar[i].v[0].y;
    }
}

/* 1 when every deployed marshal still has at least one monster: no army slot with a valid marshal and no monsters. */
static inline int hub_army_ready(void)
{
    int i;
    ArmySlot* a;
    Formation* f;

    for (i = 0; i < 8; i++) {
        a = fn_800A67E8(0, i);
        if (a != NULL) {
            f = fn_800A6A88(a->id >> 4, a->id & 0xF);
            if (f != NULL && f->marshal < MARSHAL_COUNT && a->monster[0].id == MONSTER_NONE
                && a->monster[1].id == MONSTER_NONE && a->monster[2].id == MONSTER_NONE) {
                return 0;
            }
        }
    }
    return 1;
}

void fn_8002E1C4(void)
{
    HubScene* h = &g_hub;

    if (h->mode == 0 && (fn_800A6DAC() & 2) && !(fn_800A6DAC() & 0x80)) {
        if (fn_80092C84(0, 1, 0x100)) {
            if (TestBit(h->info_flags, 0)) {
                fn_800CA714(0x9003);
                h->info_flags |= 0x8000;
            } else {
                fn_800CA714(0x9002);
                h->flags |= 0x400;
            }
        }
        if (fn_80092C84(0, 1, 0x800) && !TestBit(h->info_flags, 0)) {
            fn_800CA714(0x9002);
            h->mode = 2;
            h->opt_flags |= 1;
            h->opt_flags &= ~0x8000;
            h->opt_flags |= 0x4000;
            h->opt_flags |= 2;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
        if (fn_80092C84(0, 1, 0x10) && !TestBit(h->info_flags, 0)) {
            fn_800CA714(0x9002);
            h->mode = 1;
            h->flags |= 0x40000;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
        if (fn_80092C84(0, 1, 0x1000)) {
            if (hub_army_ready()) {
                fn_800CA714(0x9002);
                h->flags |= 1;
            } else {
                fn_800CA714(0x900A);
                h->info_flags |= 1;
                h->info_flags &= ~0x8000;
                h->info_flags |= 0x4000;
            }
        }
    }
    if (h->mode == 2) {
        if (fn_80092C84(0, 2, 8)) {
            fn_800CA714(0x9006);
            h->opt_row--;
            if (h->opt_row == 0xFF) {
                h->opt_row = 3;
            }
        }
        if (fn_80092C84(0, 2, 4)) {
            fn_800CA714(0x9006);
            h->opt_row++;
            if (h->opt_row == 4) {
                h->opt_row = 0;
            }
        }
        if (fn_80092C84(0, 2, 1)) {
            int v;
            fn_800CA714(0x9006);
            if (h->opt_row == 0) {
                h->opt_stereo--;
                if (h->opt_stereo == 0xFF) {
                    h->opt_stereo = 1;
                }
                fn_800CA674(1 - h->opt_stereo);
            } else if (h->opt_row == 3) {
                h->opt_sub--;
                if (h->opt_sub == 0xFF) {
                    h->opt_sub = 1;
                }
                fn_800A6D2C(h->opt_sub);
            } else if (h->opt_row == 1) {
                v = fn_800CA574();
                if (v != 0) {
                    fn_800CA5B4(v - 1);
                }
            } else {
                v = fn_800CA4B4();
                if (v != 0) {
                    fn_800CA4F4(v - 1);
                }
            }
        }
        if (fn_80092C84(0, 2, 2)) {
            int v;
            fn_800CA714(0x9006);
            if (h->opt_row == 0) {
                h->opt_stereo++;
                if (h->opt_stereo == 2) {
                    h->opt_stereo = 0;
                }
                fn_800CA674(1 - h->opt_stereo);
            } else if (h->opt_row == 3) {
                h->opt_sub++;
                if (h->opt_sub == 2) {
                    h->opt_sub = 0;
                }
                fn_800A6D2C(h->opt_sub);
            } else if (h->opt_row == 1) {
                v = fn_800CA574();
                if (v < 0x7F) {
                    fn_800CA5B4(v + 1);
                }
            } else {
                v = fn_800CA4B4();
                if (v < 0x7F) {
                    fn_800CA4F4(v + 1);
                }
            }
        }
        if (fn_80092C84(0, 1, 0x100)) {
            fn_800CA714(0x9002);
            h->mode = 0;
            h->opt_flags |= 0x8000;
            h->opt_flags &= ~0x4000;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
        if (fn_80092C84(0, 1, 0x200)) {
            fn_800CA714(0x9001);
            h->mode = 0;
            h->opt_flags |= 0x8000;
            h->opt_flags &= ~0x4000;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
            h->opt_flags |= 4;
        }
    }
}

void fn_8002E738(void)
{
    HubScene* h = &g_hub;
    int op;
    int story;
    int mission;

    op = fn_8002B758(&g_script);
    fn_8002D298(0x19, 0xC, fn_800A6DAC());
    g_hub.flags2 &= ~1;
    switch (op) {
    case 0x4C6B:
        g_script.mode = g_script.cmd->arg.w[0];
        g_script.pc++;
        break;
    case 12: {
        HubCmd* c = g_script.cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            fn_800D378C(c->arg.w[1] + c->arg.w[0] * 0x2710);
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if (fn_800D02FC() == 0) {
            g_script.pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
        } else {
            fn_800A6D98(fn_800A6DAC() | 0x400);
        }
        break;
    }
    case 13: {
        HubCmd* c = g_script.cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0;
            h->fade.step = 0x80 / c->arg.b[1];
            if (c->arg.b[0] == 0) {
                h->fade.flags |= 1;
                h->fade.flags |= 0x8000;
            } else {
                h->fade.flags |= 0x4000;
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
        } else if ((c->arg.b[0] == 0 && h->fade.alpha == 0x80) || (c->arg.b[0] == 1 && h->fade.alpha == 0)) {
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            g_script.pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
    case 14: {
        HubCmd* c = g_script.cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0x80;
            h->fade.step = 0x80 / c->arg.b[1];
            if (c->arg.b[0] == 0) {
                h->fade.flags |= 1;
                h->fade.flags |= 0x8000;
            } else {
                h->fade.flags |= 0x4000;
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
        } else if ((c->arg.b[0] == 0 && h->fade.alpha == 0x80) || (c->arg.b[0] == 1 && h->fade.alpha == 0)) {
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            g_script.pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
    case 22: {
        HubCmd* c = g_script.cmd;
        int v;
        if (!(fn_800A6DAC() & 0x80)) {
            if (c->arg.b[3] == 0) {
                v = 5;
            } else if (c->arg.b[3] == 1) {
                v = 1;
            }
            fn_800D00D8(c->arg.b[2], c->arg.w[0], v, c->arg.w[2], 1);
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if ((c->arg.w[0] == 0xFFFF && fn_800CFFE8(-1) == 0) || (c->arg.w[0] != 0xFFFF && fn_800CFFBC() == 0)) {
            g_script.pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
        } else {
            fn_800A6D98(fn_800A6DAC() | 0x400);
        }
        break;
    }
    case 25: {
        HubCmd* c = g_script.cmd;
        if (c->arg.w[0] == 0) {
            if (fn_80092488(3, 1) == 0) {
                g_script.pc++;
            }
        } else {
            if (!(fn_800A6DAC() & 0x80)) {
                fn_800A6D98(fn_800A6DAC() | 0x80);
                g_script.wait = c->arg.w[0];
            }
            if (g_script.wait != 0) {
                g_script.wait--;
            } else {
                fn_800A6D98(fn_800A6DAC() & ~0x80);
                g_script.pc++;
            }
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
    case 27:
        g_script.pc = fn_8002B7C8(g_script.cmd->arg.w[0]);
        break;
    case 28:
        g_script.flag[g_script.cmd->arg.b[0]] = g_script.cmd->arg.b[1];
        g_script.pc++;
        break;
    case 30:
        if (g_script.sp != 0) {
            g_script.sp--;
        }
        g_script.pc = fn_8002B7C8(g_script.stack[g_script.sp]);
        break;
    case 31:
        g_script.sp = 0;
        g_script.pc = fn_8002B7C8(g_script.stack[g_script.sp]);
        break;
    case 35: {
        HubCmd* c = g_script.cmd;
        if (c->arg.b[2] == 0) {
            fn_800A66F4(c->arg.b[3], fn_800A58D4(c->arg.w[0]), fn_800A6C94(0, c->arg.w[0]));
            fn_800A7770(0, c->arg.w[0], 1);
        } else if (c->arg.b[2] == 1) {
            fn_800A6EBC(c->arg.w[0]);
        } else {
            fn_800A7DD8(c->arg.w[0]);
        }
        g_script.pc++;
        break;
    }
    case 36: {
        HubCmd* c = g_script.cmd;
        int i;
        Formation* f;
        if (c->arg.b[0] == 0) {
            fn_800A7228(0, c->arg.b[1], 8);
            fn_800A75D8(0, c->arg.b[1], 0);
        } else {
            for (i = 0; i < 10; i++) {
                f = fn_800A6A88(0, i);
                if (f->monster[0] == c->arg.b[1]) {
                    f->monster[0] = MONSTER_NONE;
                }
                if (f->monster[1] == c->arg.b[1]) {
                    f->monster[1] = MONSTER_NONE;
                }
                if (f->monster[2] == c->arg.b[1]) {
                    f->monster[2] = MONSTER_NONE;
                }
            }
            fn_800A73AC(0, c->arg.b[1], 10);
            fn_800A7770(0, c->arg.b[1], 0);
        }
        g_script.pc++;
        break;
    }
    case 37:
        h->icon_mask |= 1 << g_script.cmd->arg.b[0];
        g_script.pc++;
        break;
    case 38:
        h->icon_mask &= ~(1 << g_script.cmd->arg.b[0]);
        g_script.pc++;
        break;
    case 40:
        if (g_script.cmd->arg.b[0] != 0) {
            fn_800D34AC(-1);
        } else {
            fn_800D3480();
        }
        g_script.pc++;
        break;
    case 43: {
        HubCmd* c = g_script.cmd;
        if (c->arg.b[2] == 0) {
            fn_8009005C(5, (u8)c->arg.w[0], c->arg.w[0]);
        } else {
            fn_8009005C(1, (u8)c->arg.w[0], fn_800A5580(c->arg.w[0]));
        }
        g_script.pc++;
        break;
    }
    case 64:
        fn_800CA714(g_script.cmd->arg.w[0]);
        g_script.pc++;
        break;
    case -1:
        story = fn_800A7218();
        mission = fn_800A71DC();
        if ((story == 0 && mission == 0x16) || (story == 1 && mission == 0x15) || (story == 2 && mission == 0xA)) {
            if (g_script.mode == 2) {
                h->mode = 1;
                fn_800A6D08((1 << story) | fn_800A6D1C());
                h->flags |= 0x80000;
                h->flags |= 0x80000000;
                fn_800A6D98(fn_800A6DAC() | 0x400);
                return;
            }
            g_script.pc++;
        } else if (g_script.mode == 2) {
            if (!(fn_800A6DAC() & 8)) {
                fn_800A6D98(fn_800A6DAC() | 8);
                h->flags |= 0x400;
            }
            if (!(fn_800A6DAC() & 2)) {
                fn_800A6D98(fn_800A6DAC() | 2);
                fn_800A6D98(fn_800A6DAC() | 0x80);
                g_script.wait = 10;
            }
            if (fn_800A6DAC() & 0x80) {
                if (g_script.wait != 0) {
                    g_script.wait--;
                } else {
                    fn_800A6D98(fn_800A6DAC() & ~0x80);
                }
            }
        } else {
            g_script.pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    case 29:
    default:
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
}

/*@@END@@*/
