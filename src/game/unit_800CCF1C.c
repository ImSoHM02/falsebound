/*
 * Title menu (scene 8): logo, title models, menus and the attract mode. See
 * unit_800CCF1C.h.
 *
 * Built with -inline off,deferred and the functions in descending address
 * order (like the neighbouring unit_800CFFBC.c): the rodata templates of the
 * locals are created at parse time, i.e. in reverse function order, and the
 * float pool follows in code order.
 */
#include <game/unit_800CCF1C.h>

#include <game/asset_path.h>
#include <game/camera.h>
#include <game/card_data.h>
#include <game/effect.h>
#include <game/effect_module.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/sound_if.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/thp.h>
#include <game/unit_8009C110.h>
#include <game/unit_800A99F4.h>
#include <sysdolphin/baselib/random.h>

/* From other game units (not matched yet); move to their headers later. */
int sys_scene_get(int which);                      /* unit_8009C110.c: scene getter (1: current scene) */
u8* fn_800A1D40(u8* dst, u8* src, u32 words);   /* gxstate.c: copies words */

#ifdef TARGET_PC
TitleState lbl_801D108C; /* not static on PC: the mouse selects the menu item under the pointer (port/src/port_mouse_game.c, port/docs/mouse.md) */
#else
static TitleState lbl_801D108C;
#endif
static s32 lbl_801D1088;
static s32 lbl_801D1084;
static u8* lbl_801D1080;

void fn_800CFD84(int arg)
{
    static const u16 title_models[3] = { 0x37B, 0x37A, 0x37C };
    TitleState* s = &lbl_801D108C;
    int i;
    int j;

    if (arg >= 0) {
        game_memset(s, 0, sizeof(TitleState));
        s->unk14 = 0;
        if (arg % 2 != 0) {
            s->state = 0;
        } else {
            s->state = 2;
            snd_play(0x1001);
        }
        s->scroll_a = -1.0f;
        s->scroll_b = -1.0f;
    } else {
        if (lbl_801D1080 != NULL) {
            u32 size;
            u8* src = fn_800A51DC(&size);
            fn_800A1D40(src, lbl_801D1080, size >> 2);
        }
        s->alpha[0xF] = 0x80;
        s->models_on = 0;
        s->alpha[0x10] = 0;
        s->camera_on = 0;
        snd_play(0x1001);
    }
    if (arg < 2) {
        int movie = 0;

        fn_800CFC70();
        effect_module_unload(-1, -1);
        for (i = 0; i < 40; i++) {
            model_empty(i, 0x270F);
        }
        asset_load(0, 5, 0);
        for (i = 0; i < 3; i++) {
            model_load(i + 0x11, title_models[i]);
        }
        if (snd_is_active() != 0) {
            movie = 1;
        }
        s->movie_fullscreen = 0;
        lbl_801D1084 = 0;
        s->movie_playing = 0;
        if (fn_800CCD4C(movie) != 0) {
            lbl_801D1084 = 1;
        }
    }
    for (j = 0; j < 3; j++) {
        int slot = j + 0x11;

        fn_80096FB8(slot, 0);
        fn_80096EC0(slot, 0);
        model_set_default_set(slot, 0);
        model_play_anim(slot, 0);
        model_set_dir(slot, 0);
        model_set_color_b(slot, 4, NULL);
        model_set_pos(slot, NULL);
    }
    fn_800AE63C(0, 0);
    fn_800AE63C(1, 1);
    fn_800AE710(0, 0);
    fn_800AE710(1, 0);
}

void fn_800CFC70(void)
{
    int i;

    {
        GXColor c1 = { 0xFF, 0xFF, 0xFF, 0xFF };
        Vec3 p1 = { 0.0f, 0.0f, 800.0f };
        Vec3 i1 = { 0.0f, 370.0f, 50.0f };
        HSD_LightSpotDesc spot = { 29.1f, 1, 0.64f, 90.0f, 3 };

        fn_800A4294(0, 0xC, &c1, &p1, &i1, &spot);
    }
    {
        GXColor c2 = { 0xFF, 0xFF, 0xFF, 0xFF };
        Vec3 p2 = { 0.0f, -62.6f, 403.8f };
        HSD_LightPointDesc point = { 0.99f, 30.0f, 3 };

        fn_800A46E4(1, 0xC, &c2, &p2, &point);
    }
    for (i = 2; i < 8; i++) {
        fn_800A4B94(i);
    }
}

void fn_800CFBC0(void)
{
    int scene;
    int i;

    scene = sys_scene_get(1);
    dbg_overlay_set(0);
    if (scene != 2 && lbl_801D1080 != NULL) {
        game_free(lbl_801D1080);
        lbl_801D1080 = NULL;
    }
    if (lbl_801D1084 != 0) {
        fn_800CC794();
        lbl_801D1084 = 0;
    }
    asset_release(0, 5);
    for (i = 0; i < 3; i++) {
        model_empty(i + 0x11, 0x270F);
    }
    cam_stop_model_cam();
}

void fn_800CE854(void)
{
    TitleState* s = &lbl_801D108C;
    u32 trig;
    u32 rep;

    game_pad_query(0, 0, -1);
    trig = game_pad_query(0, 1, -1);
    rep = game_pad_query(0, 2, -1);
    if (lbl_801D1084 != 0 && (s->movie_fullscreen || s->movie_playing)) {
        fn_800CB8A4();
        if (s->movie_stopping) {
            u8 a = s->alpha[0xF];
            int done = 1;

            if (a < 0x80) {
                int t = a + 0x10;
                int v = t < 0x80 ? t : 0x80;

                s->alpha[0xF] = v;
                fn_800CBA78(0, 127.0f * (1.0f - (f32) (u8) v * 0.0078125f));
                done = 0;
            }
            if (done) {
                fn_800CBD9C();
                dbg_overlay_set(0);
                s->movie_stopping = 0;
                s->movie_fullscreen = 0;
                s->movie_playing = 0;
            }
            return;
        } else if (s->movie_fullscreen) {
            if (fn_800CB738() >= 0xF0 && (trig & 0x1000)) {
                snd_play(0x1001);
                s->timer = 0xE6;
                if (s->state < 3) {
                    s->state = 3;
                }
                s->movie_stopping = 1;
            }
            return;
        }
    }
    if (s->state >= 2 && s->state <= 3 && (trig & 0x1000) && s->timer < 0xE6) {
        snd_play(0x1001);
        s->timer = 0xE6;
        s->state = 3;
    }
    if (s->state >= 2) {
        fn_800CE758(1);
    }
    switch (s->state) {
    case 0:
        snd_play(0x103D);
        s->state = 1;
        /* fallthrough */
    case 1:
        if (snd_is_done(0x103D) != 0) {
            if (lbl_801D1084 != 0 && fn_800CC74C(0, 0) != 0) {
                s->movie_fullscreen = 1;
                lbl_801D1088 = 0;
                s->movie_playing = 1;
            }
            s->state = 2;
            return;
        }
        break;
    case 2: {
        u8 v = s->alpha[0xF];
        int done = 1;

        if (v != 0) {
            int t = v - 0x10;

            s->alpha[0xF] = t > 0 ? t : 0;
            done = 0;
        }
        if (!done) {
            break;
        }
        s->state = 3;
    }
        /* fallthrough */
    case 3: {
        static const TitleKey keys[15] = {
            { 0x00, 0x1E, 0x00, 0x80, 2 }, { 0x1E, 0x64, 0x80, 0x00, 2 }, { 0x14, 0x3C, 0x00, 0x80, 0 }, { 0x64, 0x82, 0x00, 0x80, 3 },
            { 0x78, 0x96, 0x00, 0x80, 4 }, { 0x82, 0x92, 0x00, 0x80, 5 }, { 0x93, 0x94, 0x78, 0x80, 5 }, { 0x92, 0xA6, 0x00, 0x80, 6 },
            { 0x8C, 0x9E, 0x00, 0x80, 7 }, { 0xB2, 0xC8, 0x80, 0x00, 7 }, { 0xC8, 0xE6, 0x00, 0x80, 8 }, { 0xE6, 0x104, 0x00, 0x80, 9 },
            { 0xE6, 0x104, 0x00, 0x80, 10 }, { 0x122, 0x140, 0x80, 0x20, 10 }, { 0x140, 0x15E, 0x20, 0x80, 10 },
        };
        const TitleKey* k = keys;
        int i;
        u8 v;

        for (i = 0; i < 15; i++, k++) {
            if (s->timer >= k->start && s->timer <= k->end) {
                s->alpha[k->index] = (int) ((f32) (s->timer - k->start) / (f32) (k->end - k->start) * (f32) (k->to - k->from) + (f32) k->from);
            } else if (s->timer >= k->end) {
                s->alpha[k->index] = k->to;
            }
        }
        v = s->alpha[0xF];
        if (v != 0) {
            int t = v - 0x10;

            s->alpha[0xF] = t > 0 ? t : 0;
            break;
        }
        if (s->alpha[8] >= 0x80) {
            s->scroll_a += 0.1f;
            if (s->scroll_a >= 1.0f) {
                s->scroll_a = -30.0f;
            }
        }
        if (s->alpha[3] != 0) {
            s->scroll_b += 0.05f;
            if (s->scroll_b >= 1.0f) {
                s->scroll_b = -1.0f;
            }
        }
        s->timer = s->timer + 1;
        if (s->timer >= 0x15E) {
            s->loops = s->loops + 1;
            if (s->loops >= 0xF) {
                snd_play(0x103E);
                s->state = 0x15;
                break;
            }
            s->timer = 0x122;
        }
        if (s->timer >= 0x104 && (trig & 0x1000)) {
            s->state = 4;
            snd_play(0x9000);
        }
        break;
    }
    case 4: {
        int i;
        int done;

        done = 1;
        for (i = 3; i < 11; i++) {
            int t = s->alpha[i];

            if (t != 0) {
                t = t - 0x10;
                done = 0;
                s->alpha[i] = t > 0 ? t : 0;
            }
        }
        if (s->alpha[0] < 0x80) {
            int t = s->alpha[0] + 8;

            s->alpha[0] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (s->alpha[0xB] < 0x80) {
            int t = s->alpha[0xB] + 8;

            s->alpha[0xB] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (s->alpha[0xC] != 0) {
            int t = s->alpha[0xC] - 8;

            done = 0;
            s->alpha[0xC] = t > 0 ? t : 0;
        }
        if (s->alpha[0xD] != 0) {
            int t = s->alpha[0xD] - 8;

            done = 0;
            s->alpha[0xD] = t > 0 ? t : 0;
        }
        if (done) {
            if (trig & 0x100) {
                switch (s->sel[0]) {
                case 0:
                    fn_800A8428();
                    if (s->sel[2] >= 2) {
                        s->sel[2] = 0;
                    }
                    s->state = 5;
                    break;
                case 1:
                    s->state = 6;
                    break;
                }
                snd_play(0x9002);
            } else if (rep & 0x3000C) {
                int d = 1;
                int cur = s->sel[0];

                if (rep & 0x10008) {
                    d = -1;
                }
                s->sel[0] = (cur + d + 2) % 2;
                snd_play(0x9006);
            }
        }
        break;
    }
    case 5: {
        int done = 1;

        if (s->alpha[0xB] != 0) {
            int t = s->alpha[0xB] - 8;

            done = 0;
            s->alpha[0xB] = t > 0 ? t : 0;
        }
        if (s->alpha[0xC] < 0x80) {
            int t = s->alpha[0xC] + 8;

            s->alpha[0xC] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (s->alpha[0xD] != 0) {
            int t = s->alpha[0xD] - 8;

            done = 0;
            s->alpha[0xD] = t > 0 ? t : 0;
        }
        if (s->alpha[0xE] != 0) {
            int t = s->alpha[0xE] - 8;

            done = 0;
            s->alpha[0xE] = t > 0 ? t : 0;
        }
        if (done) {
            if (trig & 0x200) {
                s->state = 4;
                snd_play(0x9001);
            } else if (trig & 0x100) {
                if (s->sel[1] == 0) {
                    s->state = 9;
                } else {
                    s->state = 0xD;
                }
                snd_play(0x9002);
            } else if (rep & 0x3000C) {
                int d = 1;
                int cur = s->sel[1];

                if (rep & 0x10008) {
                    d = -1;
                }
                s->sel[1] = (cur + d + 2) % 2;
                snd_play(0x9006);
            }
        }
        break;
    }
    case 6:
        card_screen_start(2);
        s->state = 7;
        /* fallthrough */
    case 7:
        switch (card_screen_step()) {
        case 2:
            if (fn_800A6D1C() & 4) {
                s->state = 8;
            } else {
                s->state = 0x13;
            }
            break;
        case 4:
            fn_800A8428();
            if (s->sel[2] >= 2) {
                s->sel[2] = 0;
            }
            s->state = 5;
            break;
        case 3:
            s->state = 4;
            break;
        }
        break;
    case 8: {
        int done = 1;

        if (s->alpha[0xB] != 0) {
            int t = s->alpha[0xB] - 8;

            done = 0;
            s->alpha[0xB] = t > 0 ? t : 0;
        }
        if (s->alpha[0xC] < 0x80) {
            int t = s->alpha[0xC] + 8;

            s->alpha[0xC] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (s->alpha[0xD] != 0) {
            int t = s->alpha[0xD] - 8;

            done = 0;
            s->alpha[0xD] = t > 0 ? t : 0;
        }
        if (s->alpha[0xE] != 0) {
            int t = s->alpha[0xE] - 8;

            done = 0;
            s->alpha[0xE] = t > 0 ? t : 0;
        }
        if (done) {
            if (trig & 0x200) {
                s->state = 4;
                snd_play(0x9001);
            } else if (trig & 0x100) {
                if (s->sel[1] == 0) {
                    s->state = 0x13;
                } else {
                    s->state = 0xE;
                }
                snd_play(0x9002);
            } else if (rep & 0x3000C) {
                int d = 1;
                int cur = s->sel[1];

                if (rep & 0x10008) {
                    d = -1;
                }
                s->sel[1] = (cur + d + 2) % 2;
                snd_play(0x9006);
            }
        }
        break;
    }
    case 9:
        card_screen_start(1);
        s->state = 0xA;
        /* fallthrough */
    case 10:
        switch (card_screen_step()) {
        case 2:
            s->state = 0xE;
            break;
        case 3:
            s->state = 5;
            break;
        }
        break;
    case 11:
        card_screen_start(5);
        s->state = 0xC;
        /* fallthrough */
    case 12:
        switch (card_screen_step()) {
        case 2:
            s->state = 8;
            break;
        case 3:
            s->state = 0xE;
            break;
        }
        break;
    case 13: {
        int done = 1;

        if (s->alpha[0xC] != 0) {
            int t = s->alpha[0xC] - 8;

            done = 0;
            s->alpha[0xC] = t > 0 ? t : 0;
        }
        if (s->alpha[0xD] != 0) {
            int t = s->alpha[0xD] - 8;

            done = 0;
            s->alpha[0xD] = t > 0 ? t : 0;
        }
        if (s->alpha[0xE] < 0x80) {
            int t = s->alpha[0xE] + 8;

            s->alpha[0xE] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (done) {
            if (trig & 0x200) {
                s->state = 5;
                snd_play(0x9001);
            } else if (trig & 0x100) {
                s->state = 0xE;
                snd_play(0x9002);
            } else if (rep & 0x3000C) {
                int d = 1;
                int cur = s->sel[3];

                if (rep & 0x10008) {
                    d = -1;
                }
                s->sel[3] = (cur + d + 5) % 5;
                snd_play(0x9006);
            }
        }
        break;
    }
    case 14: {
        int done = 1;

        if (s->alpha[0xF] != 0) {
            int t = s->alpha[0xF] - 0x10;

            done = 0;
            s->alpha[0xF] = t > 0 ? t : 0;
        }
        if (s->alpha[0xB] != 0) {
            int t = s->alpha[0xB] - 8;

            done = 0;
            s->alpha[0xB] = t > 0 ? t : 0;
        }
        if (s->alpha[0xC] != 0) {
            int t = s->alpha[0xC] - 8;

            done = 0;
            s->alpha[0xC] = t > 0 ? t : 0;
        }
        if (s->alpha[0xD] < 0x80) {
            int t = s->alpha[0xD] + 8;

            s->alpha[0xD] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (s->alpha[0xE] != 0) {
            int t = s->alpha[0xE] - 8;

            done = 0;
            s->alpha[0xE] = t > 0 ? t : 0;
        }
        if (done) {
            if (trig & 0x200) {
                if (s->sel[0] == 0) {
                    if (s->sel[1] == 0) {
                        s->state = 5;
                    } else {
                        s->state = 0xD;
                    }
                } else if (s->sel[1] == 0) {
                    if (fn_800A6D1C() & 4) {
                        s->state = 8;
                    } else {
                        s->state = 4;
                    }
                } else {
                    if (lbl_801D1080 != NULL) {
                        game_free(lbl_801D1080);
                        lbl_801D1080 = NULL;
                    }
                    if (fn_800A6D1C() & 4) {
                        if (fn_800CE7F0() != 0) {
                            s->state = 0xB;
                        } else {
                            s->state = 8;
                        }
                    } else {
                        s->state = 4;
                    }
                }
                snd_play(0x9001);
            } else if (trig & 0x100) {
                s->camera_on = 0;
                s->state = 0xF;
                snd_play(0x9002);
            } else if (rep & 0xC0003) {
                int d = 1;
                int n;

                if (rep & 0x40001) {
                    d = -1;
                }
                n = 3;
                if ((fn_800A6D1C() & 3) != 3) {
                    n = 2;
                }
                s->sel[2] = (s->sel[2] + (n + d)) % n;
                snd_play(0x9006);
            }
        }
        break;
    }
    case 15: {
        int done = 1;

        if (s->alpha[1] < 0x80) {
            int t = s->alpha[1] + 8;

            s->alpha[1] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (s->alpha[0xD] != 0) {
            int t = s->alpha[0xD] - 8;
            u8 v = t > 0 ? t : 0;
            GXColor c;
            f32 off;
            int j;

            c.a = 0x80;
            s->alpha[0xD] = v;
            c.b = v;
            c.g = v;
            c.r = v;
            off = (f32) ((0x80 - v) * 600 / 128);
            for (j = 0; j < 3; j++) {
                if (s->sel[2] != j) {
                    Vec3 pos = { 0.0f, 0.0f, 0.0f };
                    int slot = j + 0x11;

                    switch (j) {
                    case 0:
                        pos.x = off;
                        break;
                    case 1:
                        pos.z = -off;
                        break;
                    case 2:
                        pos.x = -off;
                        break;
                    }
                    model_set_color_b(slot, 0, &c);
                    model_set_pos(slot, (Vec*) &pos);
                    if (c.r == 0) {
                        fn_80096FB8(slot, 0);
                    }
                }
            }
            done = 0;
        }
        if (!done) {
            break;
        }
        dbg_overlay_set(3);
        model_set_dir(s->sel[2] + 0x11, 1);
        switch (s->sel[2]) {
        case 0:
            snd_play(0x900E);
            break;
        case 1:
            snd_play(0x900D);
            break;
        case 2:
            snd_play(0x900F);
            break;
        }
        s->state = 0x10;
    }
        /* fallthrough */
    case 16: {
        int slot = s->sel[2] + 0x11;
        int cur = (int) fn_800964C4(slot);
        int total = model_get_anim_length(slot, -1) - 0x1D;

        if (total > 0 && cur < total) {
            break;
        }
        s->state = 0x11;
    }
        /* fallthrough */
    case 17: {
        int done = 1;

        if (s->alpha[0x10] < 0xFF) {
            int t = s->alpha[0x10] + 0x10;

            s->alpha[0x10] = t < 0xFF ? t : 0xFF;
            done = 0;
        }
        if (done) {
            if (s->sel[1] == 0) {
                s->state = 0x12;
            } else {
                s->state = 0x14;
            }
        }
        break;
    }
    case 18:
        dbg_overlay_set(0);
        if (s->sel[0] == 0) {
            fn_800A8428();
            fn_800A71EC(s->sel[2]);
        } else {
            fn_800A71EC(s->sel[2]);
            fn_800A8280();
        }
        fn_800A7DD8(0);
        scene_request_replace(5, 0);
        snd_play(0x1036);
        break;
    case 19:
        if (fn_800A7EB8() != 0) {
            scene_request_replace(5, 0);
            snd_play(0x1036);
        } else {
            s->sel[1] = 0;
            s->sel[2] = fn_800A7218();
            s->state = 0xE;
        }
        break;
    case 20:
        dbg_overlay_set(0);
        if (s->sel[0] == 1) {
            u32 size;
            u8* src = fn_800A51DC(&size);

            if (lbl_801D1080 != NULL) {
                game_free(lbl_801D1080);
            }
            lbl_801D1080 = game_alloc(size);
            fn_800A1D40(lbl_801D1080, src, size >> 2);
        }
        fn_800A71EC(s->sel[2]);
        if (s->sel[0] == 0) {
            dbg_var_set(2, s->sel[3]);
        } else {
            dbg_var_set(2, 5);
        }
        scene_request_push(2, 0);
        s->state = 0xE;
        break;
    case 21: {
        int done = 1;

        if (s->alpha[0xF] < 0x80) {
            int t = s->alpha[0xF] + 8;

            s->alpha[0xF] = t < 0x80 ? t : 0x80;
            done = 0;
        }
        if (done) {
            if (lbl_801D1088 != 0) {
                fn_800CFD84(3);
                lbl_801D1088 = 0;
            } else {
                int i;

                fn_800A8428();
                fn_800A715C((int) (5.0f * ((f32) HSD_Rand() / 65536.0f)));
                for (i = 0; i < 10; i++) {
                    fn_800A7DD8(i);
                    fn_800A7228(0, i, i);
                    fn_800A69F4(0, i, i, 1);
                }
                fn_800A7B1C();
                fn_800AE63C(0, 1);
                fn_800AE63C(1, 1);
                fn_800AE710(0, (int) (5.0f * ((f32) HSD_Rand() / 65536.0f)));
                fn_800AE710(1, 0);
                dbg_var_set(3, (int) (10.0f * ((f32) HSD_Rand() / 65536.0f)));
                fn_800A7050((int) (3.0f * ((f32) HSD_Rand() / 65536.0f)));
                scene_request_push(3, 0);
                lbl_801D1088 = 1;
            }
        }
        break;
    }
    }
    if (s->state >= 2) {
        fn_800CE6EC();
    }
}

int fn_800CE7F0(void)
{
    int found = 0;
    int i;

    for (i = 0; i < 5; i++) {
        RankEntry* e = fn_800A4F74(i);

        if (e != NULL && e->marshal_id < 0x39) {
            found = 1;
        }
    }
    return found;
}

void fn_800CE758(int on)
{
    TitleState* s = &lbl_801D108C;
    int i;

    if ((on != 0 && s->models_on) || (on == 0 && !s->models_on)) {
        return;
    }
    for (i = 0; i < 3; i++) {
        fn_80096FB8(i + 0x11, on);
    }
    s->models_on = on != 0;
}

void fn_800CE6EC(void)
{
    TitleState* s = &lbl_801D108C;

    if (!s->camera_on) {
        if (cam_start_model_cam(s->sel[2] + 0x11, -1, 0.0f, 0.0f) != 0) {
            s->camera_on = 1;
        }
    }
}

void fn_800CE6E8(void)
{
}

void fn_800CD904(void)
{
    TitleState* s = &lbl_801D108C;

    if (s->alpha[0] < 0x80) {
        u8 a = 0x80 - s->alpha[0];
        fn_800CD5C8(game_blend_get(0), a, 0.0f, 0.0f, 640.0f, 480.0f);
    }
    if (lbl_801D1084 != 0 && (s->movie_fullscreen || s->movie_playing)) {
        int t = fn_800CB738();
        int total = fn_800CB6F4() - 1;
        u8 a;

        if (t >= 0 && total >= 0) {
            fn_800CE758(0);
            if (s->movie_fullscreen) {
                fn_800CB014(-320.0f, -240.0f, 633.0f, 640.0f, 480.0f);
            }
            if (t > 0) {
                fn_800CBBD8(1);
            }
            if (s->movie_playing) {
                int lvl = dbg_overlay_get();

                if (t < 0x168) {
                    dbg_overlay_set(0);
                } else if (t < 0x257) {
                    dbg_overlay_set(1);
                } else if (t < 0x294) {
                    if (lvl < 6) {
                        dbg_overlay_set(lvl + 1);
                    }
                } else if (lvl > 0) {
                    dbg_overlay_set(lvl - 1);
                }
                if (t >= 0x2E5) {
                    snd_play(0x1001);
                }
                if (t >= 0x2FD) {
                    s->movie_fullscreen = 0;
                }
                if (t >= 0x370) {
                    fn_800CBD9C();
                    s->movie_playing = 0;
                }
            }
            if (t >= total) {
                snd_play(0x1001);
                fn_800CBD9C();
                s->movie_fullscreen = 0;
                s->movie_playing = 0;
            }
        }
        a = s->alpha[0xF];
        if (a != 0) {
            fn_800CD5C8(game_blend_get(0), a, 0.0f, 0.0f, 640.0f, 480.0f);
        }
        if (s->movie_fullscreen) {
            return;
        }
    }
    {
        if (s->alpha[1] < 0x80) {
            int v = 0x80 - s->alpha[1];
            GameBlend b = { 1, 2, 5, 0 };

            fn_800CD2D4(0, b, (v << 24) | ((v & 0xFF) << 16) | ((v & 0xFF) << 8) | (v & 0xFF), 0.0f, 0.0f, 640.0f, 480.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 a = s->alpha[2];

        if (a != 0) {
            fn_800CD2D4(1, game_blend_get(1), a | 0x80808000, 94.0f, 45.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 a = s->alpha[3];

        if (a != 0) {
            fn_800CD2D4(2, game_blend_get(0), a | 0x80808000, 45.0f, 13.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            fn_800CCF1C(3, 4, game_blend_get(1), game_tev_get_stage(0, 1, 1), a | 0x80808000, 88.0f, 171.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, s->scroll_b);
        }
    }
    {
        u8 a = s->alpha[4];

        if (a != 0) {
            fn_800CD2D4(5, game_blend_get(0), a | 0x80808000, 204.0f, 97.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 a = s->alpha[6];

        if (a != 0) {
            fn_800CD2D4(9, game_blend_get(0), a | 0x80808000, 381.0f, 193.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 a = s->alpha[5];

        if (a != 0) {
            f32 t = (f32) a;
            f32 k = 1.0f - t * 0.0078125f;
            f32 e = 2.0f * k + 1.0f;
            f32 w = 352.0f * e;
            f32 h = 110.0f * e;
            GameTevIn tev = { 0, 8, 15, 15, 0, 0, 7, 7, 7, 0 };
            f32 dx = 320.0f * k;

            fn_800CCF1C(7, 0x10, game_blend_get(0), tev, a | 0x80808000, 373.0f + dx, 186.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, s->scroll_a, 0.0f);
            fn_800CCF1C(6, 0x10, game_blend_get(0), tev, a | 0x80808000, 221.0f - w * 0.5f, 241.0f - h * 0.5f, w, h, -1.0f, -1.0f, -1.0f, -1.0f, s->scroll_a, 0.0f);
        }
    }
    {
        u8 a = s->alpha[6];

        if (a != 0) {
            fn_800CD2D4(8, game_blend_get(0), a | 0x80808000, 86.0f, 255.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 a = s->alpha[7];

        if (a != 0) {
            fn_800CD2D4(10, game_blend_get(1), a | 0x80808000, 0.0f, 176.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 a = s->alpha[8];

        if (a != 0) {
            fn_800CD2D4(12, game_blend_get(0), a | 0x80808000, 136.0f, 425.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            fn_800CD2D4(0x11, game_blend_get(0), a | 0x80808000, 540.0f, 285.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 a = s->alpha[9];

        if (a != 0) {
            fn_800CD2D4(11, game_blend_get(0), a | 0x80808000, 220.0f, 360.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    if (s->alpha[0xA] != 0) {
        fn_800CD8A0(0x15, s->alpha[0xA] | 0x80606000, 320.0f, 380.0f);
    }
    {
        u8 a = s->alpha[0xB];

        if (a != 0) {
            f32 sn = 1.0f - fn_800A99F4((a << 14) / 128);
            int i;
            int k;

            for (i = 0, k = 1; i < 2; i++, k++) {
                f32 x = sn * (i % 2 != 0 ? 320.0f : -320.0f) + 320.0f;
                f32 y = 480.0f * (f32) k / 3.0f;
                u32 c2 = 0x40202000;

                if (s->sel[0] == i) {
                    c2 = 0x80606000;
                }
                fn_800CD2D4(0xB, game_blend_get(0), a | 0x80808000, x - 100.0f, y - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                fn_800CD8A0(i + 0x16, c2 | a, x, y);
            }
        }
    }
    {
        u8 a = s->alpha[0xD];

        if (a != 0) {
            int msg = (s->sel[1] == 0) + 0x1A;
            f32 sn = 1.0f - fn_800A99F4((a << 14) / 128);
            int n = 3;
            f32 pts[3][4] = {
                { 371.0f, 82.0f, 495.0f, 401.0f }, { 13.0f, 83.0f, 145.0f, 401.0f },
                { 170.0f, 91.0f, 320.0f, 324.0f },
            };
            f32 d;
            u32 col;
            int j;

            if ((fn_800A6D1C() & 3) != 3) {
                n = 2;
            }
            j = n - 1;
            d = 320.0f * sn;
            col = a | 0x80808000;
            pts[0][0] += d;
            pts[0][2] += d;
            pts[1][0] -= d;
            pts[1][2] -= d;
            for (; j >= 0; j--) {
                f32 px = pts[j][0];
                f32 py = pts[j][1];

                fn_800CD2D4(j + 0xD, game_blend_get(0), col, px, py, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            }
            for (j = 0; j < n; j++) {
                f32 px = pts[j][2];
                f32 py = pts[j][3];
                u32 c2 = 0x40202000;

                if (s->sel[2] == j) {
                    c2 = 0x80606000;
                }
                fn_800CD2D4(0xB, game_blend_get(0), col, px - 100.0f, py - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                fn_800CD8A0(j + 0x22, c2 | a, px, py);
            }
            fn_800CD2D4(0xB, game_blend_get(0), col, 220.0f, 28.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            fn_800CD8A0(msg, a | 0x60602000, 320.0f, 48.0f);
        }
    }
    {
        u8 a = s->alpha[0xC];

        if (a != 0) {
            f32 sn = 1.0f - fn_800A99F4((a << 14) / 128);
            int i;
            int k;

            for (i = 0, k = 2; i < 2; i++, k += 2) {
                f32 x = sn * (i % 2 != 0 ? -320.0f : 320.0f) + 320.0f;
                f32 y = 480.0f * (f32) k / 6.0f;
                u32 c2 = 0x40202000;

                if (s->sel[1] == i) {
                    c2 = 0x80606000;
                }
                fn_800CD2D4(0xB, game_blend_get(0), a | 0x80808000, x - 100.0f, y - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                fn_800CD8A0(i + 0x19, c2 | a, x, y);
            }
        }
    }
    {
        u8 a = s->alpha[0xE];

        if (a != 0) {
            u32 col = a | 0x80808000;
            f32 sn = 1.0f - fn_800A99F4((a << 14) / 128);
            int i;
            int k;

            for (i = 0, k = 2; i < 5; i++, k++) {
                f32 x = sn * (i % 2 != 0 ? -320.0f : 320.0f) + 320.0f;
                f32 y = 480.0f * (f32) k / 7.0f;
                u32 c2 = 0x40202000;

                if (s->sel[3] == i) {
                    c2 = 0x80606000;
                }
                fn_800CD2D4(0xB, game_blend_get(0), col, x - 100.0f, y - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                fn_800CD8A0(i + 0x1D, c2 | a, x, y);
            }
            fn_800CD2D4(0xB, game_blend_get(0), col, 220.0f, 28.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            fn_800CD8A0(0x1C, a | 0x60602000, 320.0f, 48.0f);
        }
    }
    {
        u8 a = s->alpha[0xF];

        if (a != 0) {
            fn_800CD5C8(game_blend_get(0), a, 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
    {
        u8 a = s->alpha[0x10];

        if (a != 0) {
            fn_800CD5C8(game_blend_get(1), a | 0x80808000, 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
    if (s->state == 7 || s->state == 10 || s->state == 12) {
        card_screen_draw();
    }
}

void fn_800CD8A0(int msg, u32 color, f32 x, f32 y)
{
    u16 buf[0x80];
    int count = fn_800911B8(0x80, buf, msg);

    fn_800CD720(count, buf, color, x, y);
}

void fn_800CD720(int count, u16* codes, u32 color, f32 x, f32 y)
{
    GXColor sh2;
    f32 size = 24.0f;
    f32 spacing = 0.0f;
    GXColor c2;
    f32 w;
    f32 h;
    GXColor sh = { 0, 0, 0x40, 0 };
    GXColor c = { 0, 0, 0, 0 };

    sh.a = color & 0xFF;
    sh2 = sh;
    c.r = (color >> 24) & 0xFF;
    c.g = (color >> 16) & 0xFF;
    c.b = (color >> 8) & 0xFF;
    c.a = color & 0xFF;
    c2 = c;
    fn_80091250(count, codes, &w, &h, size, -1.0f, spacing);
    if (w > 180.0f) {
        f32 r = 180.0f / w;

        w = 180.0f;
        size *= r;
        spacing *= r;
    }
    fn_800913E0(0, &sh2, count, codes, 2.0f + (x - w / 2.0f), 2.0f + (y - h / 2.0f), size, -1.0f, spacing);
    fn_800913E0(0, &c2, count, codes, x - w / 2.0f, y - h / 2.0f, size, -1.0f, spacing);
}

int fn_800CD5C8(GameBlend blend, u32 color, f32 x, f32 y, f32 w, f32 h)
{
    DrawRect r;
    GameBlend b;

    x -= 320.0f;
    y -= 240.0f;
    r.flags = 7;
    r.tag = 0x30;
    r.layers = 1;
    r.extra = 0;
    r.unkC = 0x99B;
    r.unk8 = 0;
    r.unk4 = 0;
    r.flags |= 0x40000;
    b = blend;
    prim_set_blend((GfxPrim*) &r, &b);
    prim_set_mtx((GfxPrim*) &r, 2);
    r.color.r = (color >> 24) & 0xFF;
    r.color.g = (color >> 16) & 0xFF;
    r.color.b = (color >> 8) & 0xFF;
    r.color.a = color & 0xFF;
    r.x0 = x;
    r.y0 = y;
    r.z0 = 633.0f;
    r.x1 = x + w;
    r.y1 = y + h;
    r.z1 = 633.0f;
    gfx_draw_prim((GfxPrim*) &r);
    return 1;
}

int fn_800CD2D4(int index, GameBlend blend, u32 color, f32 x, f32 y, f32 w, f32 h, f32 sx0, f32 sy0, f32 sx1, f32 sy1)
{
    TplDescriptor* tex = asset_get_image(0, 5, index);
    TplImage* img;
    DrawQuad q;
    GameBlend b;

    if (tex == NULL) {
        return 0;
    }
    img = tex->image;
    if (sx0 < 0.0f) {
        sx0 = 0.0f;
    }
    if (sy0 < 0.0f) {
        sy0 = 0.0f;
    }
    if (sx1 < 0.0f) {
        sx1 = (f32) img->width;
    }
    if (sy1 < 0.0f) {
        sy1 = (f32) img->height;
    }
    if (w < 0.0f) {
        w = sx1 - sx0;
    }
    if (h < 0.0f) {
        h = sy1 - sy0;
    }
    x -= 320.0f;
    y -= 240.0f;
    q.flags = 0x807;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.unkC = 0x9D9DB;
    q.unk8 = 0;
    q.unk4 = 0;
    q.flags |= 0x40000;
    b = blend;
    prim_set_blend((GfxPrim*) &q, &b);
    prim_set_tex((GfxPrim*) &q, (GameTexBuf*) tex, 0, 0, 0, 0, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    q.tex0.color.r = (color >> 24) & 0xFF;
    q.tex0.color.g = (color >> 16) & 0xFF;
    q.tex0.color.b = (color >> 8) & 0xFF;
    q.tex0.color.a = color & 0xFF;
    q.tex0.u = sx0 / (f32) img->width;
    q.tex0.v = sy0 / (f32) img->height;
    q.uv1.u = sx1 / (f32) img->width;
    q.uv1.v = sy1 / (f32) img->height;
    q.x0 = x;
    q.y0 = y;
    q.z0 = 633.0f;
    q.x1 = x + w;
    q.y1 = y + h;
    q.z1 = 633.0f;
    gfx_draw_prim((GfxPrim*) &q);
    return 1;
}

void fn_800CCF1C(int base, int top, GameBlend blend, GameTevIn tev, u32 color, f32 x, f32 y, f32 w, f32 h, f32 sx0, f32 sy0, f32 sx1,
                 f32 sy1, f32 ox, f32 oy)
{
    TplDescriptor* tex = asset_get_image(0, 5, base);
    TplDescriptor* tex2 = asset_get_image(0, 5, top);
    TplImage* img;
    DrawQuadLayered q;
    GameBlend b;

    if (tex == NULL || tex2 == NULL) {
        return;
    }
    img = tex->image;
    if (sx0 < 0.0f) {
        sx0 = 0.0f;
    }
    if (sy0 < 0.0f) {
        sy0 = 0.0f;
    }
    if (sx1 < 0.0f) {
        sx1 = (f32) img->width;
    }
    if (sy1 < 0.0f) {
        sy1 = (f32) img->height;
    }
    if (w < 0.0f) {
        w = sx1 - sx0;
    }
    if (h < 0.0f) {
        h = sy1 - sy0;
    }
    x -= 320.0f;
    y -= 240.0f;
    q.flags = 0x8807;
    q.tag = 0x90;
    q.layers = 1;
    q.extra = 0;
    q.unkC = 0x9D9DB;
    q.unk8 = 0;
    q.unk4 = 0;
    q.flags |= 0x40000;
    b = blend;
    prim_set_blend((GfxPrim*) &q, &b);
    prim_set_tex((GfxPrim*) &q, (GameTexBuf*) tex, 0, 0, 0, 0, 0);
    prim_set_layers((GfxPrim*) &q, 1);
    prim_set_mtx((GfxPrim*) &q, 2);
    q.tex0.color.r = (color >> 24) & 0xFF;
    q.tex0.color.g = (color >> 16) & 0xFF;
    q.tex0.color.b = (color >> 8) & 0xFF;
    q.tex0.color.a = color & 0xFF;
    q.tex0.u = sx0 / (f32) img->width;
    q.tex0.v = sy0 / (f32) img->height;
    q.uv1.u = sx1 / (f32) img->width;
    q.uv1.v = sy1 / (f32) img->height;
    q.x0 = x;
    q.y0 = y;
    q.z0 = 633.0f;
    q.x1 = x + w;
    q.y1 = y + h;
    q.z1 = 633.0f;
    q.layer.uv0.u = (320.0f + q.x0) / 640.0f;
    q.layer.uv0.v = (240.0f + q.y0) / 480.0f;
    q.layer.uv1.u = (320.0f + q.x1) / 640.0f;
    q.layer.uv1.v = (240.0f + q.y1) / 480.0f;
#ifdef TARGET_PC
    q.layer.tex = gfx_tex_ref(tex2); /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    q.layer.tex = (GameTexBuf*) tex2;
#endif
    q.layer.in = tev;
    q.layer.uv0.u -= ox;
    q.layer.uv0.v -= oy;
    q.layer.uv1.u -= ox;
    q.layer.uv1.v -= oy;
    gfx_draw_prim((GfxPrim*) &q);
}
