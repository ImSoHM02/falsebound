/*
 * Title menu (scene 8): logo, title models, menus and the attract mode. See
 * title.h.
 *
 * Built with -inline off,deferred and the functions in descending address
 * order (like the neighbouring event.c). The rodata templates of the
 * locals are created at parse time, i.e. in reverse function order. The
 * float pool follows in code order.
 */
#include <game/title.h>

#include <game/asset_path.h>
#include <game/camera.h>
#include <game/card_data.h>
#include <game/battle.h>
#include <game/effect_module.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/sound_if.h>
#include <game/game.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/thp.h>
#include <game/scene.h>
#include <game/sin.h>
#include <sysdolphin/baselib/random.h>

#ifdef TARGET_PC
TitleState title_state; /* not static in the PC build: the mouse selects the menu item under the pointer */
#else
static TitleState title_state;
#endif
static s32 title_demo_running;
static s32 title_movie_ready;
static u8* title_game_backup;

/* Enter handler of the title scene. arg < 0 comes back from a sub menu and restores the saved skill cards; an odd arg
   skips the jingle. */
void title_enter(int arg)
{
    static const u16 title_models[3] = { 0x37B, 0x37A, 0x37C };
    TitleState* s = &title_state;
    int i;

    if (arg >= 0) {
        game_memset(s, 0, sizeof(TitleState));
        s->pad14 = 0;
        if (arg % 2 != 0) {
            s->state = TITLE_START;
        } else {
            s->state = TITLE_FADE_IN;
            snd_play(BGM_TITLE);
        }
        s->scroll_a = -1.0f;
        s->scroll_b = -1.0f;
    } else {
        if (title_game_backup != NULL) {
            u32 size;
            u8* src = game_get_backup_block(&size);
            mem_copy_words(src, title_game_backup, size >> 2);
        }
        s->alpha[TITLE_ALPHA_BLACK] = 0x80;
        s->models_on = 0;
        s->alpha[TITLE_ALPHA_WHITE] = 0;
        s->camera_on = 0;
        snd_play(BGM_TITLE);
    }
    if (arg < 2) {
        int movie = 0;

        title_setup_lights();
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
        title_movie_ready = 0;
        s->movie_playing = 0;
        if (movie_init(movie) != 0) {
            title_movie_ready = 1;
        }
    }
    for (i = 0; i < 3; i++) {
        s32 slot = i + 0x11;

        model_set_visible(slot, 0);
        model_set_cull(slot, 0);
        model_set_default_set(slot, 0);
        model_play_anim(slot, 0);
        model_set_dir(slot, 0);
        model_set_color_b(slot, 4, NULL);
        model_set_pos(slot, NULL);
    }
    battle_side_set_cpu(0, 0);
    battle_side_set_cpu(1, 1);
    battle_side_set_army_slot(0, 0);
    battle_side_set_army_slot(1, 0);
}

/* Sets the two title lights, a spot and a point light, and turns the other slots off. */
void title_setup_lights(void)
{
    int i = 0;

    {
        GXColor c1 = { 0xFF, 0xFF, 0xFF, 0xFF };
        Vec3 p1 = { 0.0f, 0.0f, 800.0f };
        Vec3 i1 = { 0.0f, 370.0f, 50.0f };
        HSD_LightSpotDesc spot = { 29.1f, 1, 0.64f, 90.0f, 3 };

        light_set_spot(i++, 0xC, &c1, &p1, &i1, &spot);
    }
    {
        GXColor c2 = { 0xFF, 0xFF, 0xFF, 0xFF };
        Vec3 p2 = { 0.0f, -62.6f, 403.8f };
        HSD_LightPointDesc point = { 0.99f, 30.0f, 3 };

        light_set_point(i++, 0xC, &c2, &p2, &point);
    }
    for (; i < 8; i++) {
        light_remove(i);
    }
}

/* Exit handler: frees the skill card backup unless the challenge menu (scene 2) comes next, stops the movie and empties
   the three title models. */
void title_exit(void)
{
    int scene;
    int i;

    scene = sys_scene_get(1);
    dbg_overlay_set(0);
    if (scene != SCENE_CARD_MENU_B && title_game_backup != NULL) {
        game_free(title_game_backup);
        title_game_backup = NULL;
    }
    if (title_movie_ready != 0) {
        movie_shutdown();
        title_movie_ready = 0;
    }
    asset_release(0, 5);
    for (i = 0; i < 3; i++) {
        model_empty(i + 0x11, 0x270F);
    }
    cam_stop_model_cam();
}

/* Update pass of the title scene: the attract movie, START skipping the logo, and the menu state machine
   (TitleStep). */
void title_update(void)
{
    TitleState* s = &title_state;
    u32 trig;
    u32 rep;

    game_pad_query(0, PAD_Q_HELD, -1);
    trig = game_pad_query(0, PAD_Q_TRIGGER, -1);
    rep = game_pad_query(0, PAD_Q_REPEAT, -1);
    /* The attract movie: fade it out when it is being stopped; START after frame 0xF0 stops it. */
    if (title_movie_ready != 0 && (s->movie_fullscreen || s->movie_playing)) {
        movie_update();
        if (s->movie_stopping) {
            u8 fade_level = s->alpha[TITLE_ALPHA_BLACK];
            int done = 1;

            if (fade_level < 0x80) {
                int stepped = fade_level + 0x10;
                int level = stepped < 0x80 ? stepped : 0x80;

                s->alpha[TITLE_ALPHA_BLACK] = level;
                movie_set_volume(0, 127.0f * (1.0f - (f32) (u8) level / 128.0f));
                done = 0;
            }
            if (done) {
                movie_stop();
                dbg_overlay_set(0);
                s->movie_stopping = 0;
                s->movie_fullscreen = 0;
                s->movie_playing = 0;
            }
            return;
        } else if (s->movie_fullscreen) {
            if (movie_get_cur_frame() >= 0xF0 && (trig & PAD_BUTTON_START)) {
                snd_play(BGM_TITLE);
                s->timer = TITLE_LOGO_SKIP_TIME;
                if (s->state < TITLE_LOGO) {
                    s->state = TITLE_LOGO;
                }
                s->movie_stopping = 1;
            }
            return;
        }
    }
    /* START during the logo jumps to the end of the logo animation. */
    if (s->state >= TITLE_FADE_IN && s->state <= TITLE_LOGO && (trig & PAD_BUTTON_START) && s->timer < TITLE_LOGO_SKIP_TIME) {
        snd_play(BGM_TITLE);
        s->timer = TITLE_LOGO_SKIP_TIME;
        s->state = TITLE_LOGO;
    }
    if (s->state >= TITLE_FADE_IN) {
        title_show_models(1);
    }
    switch (s->state) {
    case TITLE_START:
        /* Start the jingle and wait for it. */
        snd_play(BGM_TITLE_INTRO);
        s->state = TITLE_WAIT_JINGLE;
        /* fallthrough */
    case TITLE_WAIT_JINGLE:
        if (snd_is_done(BGM_TITLE_INTRO) != 0) {
            if (title_movie_ready != 0 && movie_open(0, 0) != 0) {
                title_demo_running = 0;
                s->movie_fullscreen = 1;
                s->movie_playing = 1;
            }
            s->state = TITLE_FADE_IN;
            return;
        }
        break;
    case TITLE_FADE_IN: {
        /* Fade the models in. */
        u8 level = s->alpha[TITLE_ALPHA_BLACK];
        int done = 1;

        if (level != 0) {
            int stepped = level - 0x10;

            s->alpha[TITLE_ALPHA_BLACK] = stepped > 0 ? stepped : 0;
            done = 0;
        }
        if (!done) {
            break;
        }
        s->state = TITLE_LOGO;
    }
        /* fallthrough */
    case TITLE_LOGO: {
        /* The logo animation. */
        static const TitleKey keys[15] = {
            { 0x00, 0x1E, 0x00, 0x80, 2 }, { 0x1E, 0x64, 0x80, 0x00, 2 }, { 0x14, 0x3C, 0x00, 0x80, TITLE_ALPHA_FADE_IN }, { 0x64, 0x82, 0x00, 0x80, 3 },
            { 0x78, 0x96, 0x00, 0x80, 4 }, { 0x82, 0x92, 0x00, 0x80, TITLE_ALPHA_ZOOM }, { 0x93, 0x94, 0x78, 0x80, TITLE_ALPHA_ZOOM }, { 0x92, 0xA6, 0x00, 0x80, 6 },
            { 0x8C, 0x9E, 0x00, 0x80, 7 }, { 0xB2, 0xC8, 0x80, 0x00, 7 }, { 0xC8, 0xE6, 0x00, 0x80, 8 }, { 0xE6, 0x104, 0x00, 0x80, 9 },
            { 0xE6, 0x104, 0x00, 0x80, TITLE_ALPHA_PRESS_START }, { 0x122, 0x140, 0x80, 0x20, TITLE_ALPHA_PRESS_START }, { 0x140, 0x15E, 0x20, 0x80, TITLE_ALPHA_PRESS_START },
        };
        int i;
        u8 level;

        for (i = 0; i < 15; i++) {
            if (s->timer >= keys[i].start && s->timer <= keys[i].end) {
                s->alpha[keys[i].index] = ((f32) (s->timer - keys[i].start) / (f32) (keys[i].end - keys[i].start) * (f32) (keys[i].to - keys[i].from) + (f32) keys[i].from);
            } else if (s->timer >= keys[i].end) {
                s->alpha[keys[i].index] = keys[i].to;
            }
        }
        level = s->alpha[TITLE_ALPHA_BLACK];
        if (level != 0) {
            int stepped = level - 0x10;

            s->alpha[TITLE_ALPHA_BLACK] = stepped > 0 ? stepped : 0;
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
        if (s->timer >= TITLE_LOGO_END_TIME) {
            s->loops = s->loops + 1;
            if (s->loops >= TITLE_ATTRACT_LOOPS) {
                snd_play(BGM_FADE_TRACK_ATTRACT);
                s->state = TITLE_DEMO;
                break;
            }
            s->timer = TITLE_LOGO_LOOP_TIME;
        }
        if (s->timer >= TITLE_MENU_TIME && (trig & PAD_BUTTON_START)) {
            s->state = TITLE_MENU;
            snd_play(SE_SET);
        }
        break;
    }
    case TITLE_MENU: {
        /* Main menu: NEW GAME or CONTINUE. */
        int i;
        int done;

        done = 1;
        for (i = 3; i < 11; i++) {
            if (s->alpha[i] != 0) {
                int stepped = s->alpha[i] - 0x10;

                done = 0;
                s->alpha[i] = stepped > 0 ? stepped : 0;
            }
        }
        if (s->alpha[TITLE_ALPHA_FADE_IN] < 0x80) {
            int stepped = s->alpha[TITLE_ALPHA_FADE_IN] + 8;

            s->alpha[TITLE_ALPHA_FADE_IN] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (s->alpha[TITLE_ALPHA_MENU] < 0x80) {
            int stepped = s->alpha[TITLE_ALPHA_MENU] + 8;

            s->alpha[TITLE_ALPHA_MENU] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (s->alpha[TITLE_ALPHA_SUBMENU] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_SUBMENU] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_SUBMENU] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_PICK] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_PICK] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_PICK] = stepped > 0 ? stepped : 0;
        }
        if (done) {
            if (trig & PAD_BUTTON_A) {
                switch (s->sel[0]) {
                case 0:
                    game_data_init();
                    if (s->sel[2] >= 2) {
                        s->sel[2] = 0;
                    }
                    s->state = TITLE_MENU_NEW;
                    break;
                case 1:
                    s->state = TITLE_CARD_LOAD;
                    break;
                }
                snd_play(SE_DECIDE);
            } else if (rep & PAD_DIR_UP_DOWN) {
                int dir = 1;
                int cur = s->sel[0];

                if (rep & PAD_DIR_UP) {
                    dir = -1;
                }
                cur += dir;
                s->sel[0] = (cur + 2) % 2;
                snd_play(SE_CURSOR);
            }
        }
        break;
    }
    case TITLE_MENU_NEW: {
        /* Second level of NEW GAME. */
        int done = 1;

        if (s->alpha[TITLE_ALPHA_MENU] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_MENU] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_MENU] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_SUBMENU] < 0x80) {
            int stepped = s->alpha[TITLE_ALPHA_SUBMENU] + 8;

            s->alpha[TITLE_ALPHA_SUBMENU] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (s->alpha[TITLE_ALPHA_PICK] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_PICK] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_PICK] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_LIST] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_LIST] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_LIST] = stepped > 0 ? stepped : 0;
        }
        if (done) {
            if (trig & PAD_BUTTON_B) {
                s->state = TITLE_MENU;
                snd_play(SE_CANCEL);
            } else if (trig & PAD_BUTTON_A) {
                if (s->sel[1] == 0) {
                    s->state = TITLE_CARD_A;
                } else {
                    s->state = TITLE_STORY_PICK;
                }
                snd_play(SE_DECIDE);
            } else if (rep & PAD_DIR_UP_DOWN) {
                int dir = 1;
                int cur = s->sel[1];

                if (rep & PAD_DIR_UP) {
                    dir = -1;
                }
                cur += dir;
                s->sel[1] = (cur + 2) % 2;
                snd_play(SE_CURSOR);
            }
        }
        break;
    }
    case TITLE_CARD_LOAD:
        /* Open the memory card load screen and wait for its result. */
        card_screen_start(2);
        s->state = TITLE_CARD_LOAD_WAIT;
        /* fallthrough */
    case TITLE_CARD_LOAD_WAIT:
        switch (card_screen_step()) {
        case 2:
            if (game_get_story_clear() & 4) {
                s->state = TITLE_MENU_CONT;
            } else {
                s->state = TITLE_NO_SAVE;
            }
            break;
        case 4:
            game_data_init();
            if (s->sel[2] >= 2) {
                s->sel[2] = 0;
            }
            s->state = TITLE_MENU_NEW;
            break;
        case 3:
            s->state = TITLE_MENU;
            break;
        }
        break;
    case TITLE_MENU_CONT: {
        /* Second level of CONTINUE. */
        int done = 1;

        if (s->alpha[TITLE_ALPHA_MENU] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_MENU] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_MENU] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_SUBMENU] < 0x80) {
            int stepped = s->alpha[TITLE_ALPHA_SUBMENU] + 8;

            s->alpha[TITLE_ALPHA_SUBMENU] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (s->alpha[TITLE_ALPHA_PICK] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_PICK] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_PICK] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_LIST] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_LIST] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_LIST] = stepped > 0 ? stepped : 0;
        }
        if (done) {
            if (trig & PAD_BUTTON_B) {
                s->state = TITLE_MENU;
                snd_play(SE_CANCEL);
            } else if (trig & PAD_BUTTON_A) {
                if (s->sel[1] == 0) {
                    s->state = TITLE_NO_SAVE;
                } else {
                    s->state = TITLE_PICK;
                }
                snd_play(SE_DECIDE);
            } else if (rep & PAD_DIR_UP_DOWN) {
                int dir = 1;
                int cur = s->sel[1];

                if (rep & PAD_DIR_UP) {
                    dir = -1;
                }
                cur += dir;
                s->sel[1] = (cur + 2) % 2;
                snd_play(SE_CURSOR);
            }
        }
        break;
    }
    case TITLE_CARD_A:
        /* Card check (the NEW GAME check), then wait for its result. */
        card_screen_start(1);
        s->state = TITLE_CARD_A_WAIT;
        /* fallthrough */
    case TITLE_CARD_A_WAIT:
        switch (card_screen_step()) {
        case 2:
            s->state = TITLE_PICK;
            break;
        case 3:
            s->state = TITLE_MENU_NEW;
            break;
        }
        break;
    case TITLE_CARD_B:
        /* Save screen in mode 5, then wait for its result. */
        card_screen_start(5);
        s->state = TITLE_CARD_B_WAIT;
        /* fallthrough */
    case TITLE_CARD_B_WAIT:
        switch (card_screen_step()) {
        case 2:
            s->state = TITLE_MENU_CONT;
            break;
        case 3:
            s->state = TITLE_PICK;
            break;
        }
        break;
    case TITLE_STORY_PICK: {
        /* Story and difficulty list. */
        int done = 1;

        if (s->alpha[TITLE_ALPHA_SUBMENU] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_SUBMENU] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_SUBMENU] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_PICK] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_PICK] - 8;

            done = 0;
            s->alpha[TITLE_ALPHA_PICK] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_LIST] < 0x80) {
            int stepped = s->alpha[TITLE_ALPHA_LIST] + 8;

            s->alpha[TITLE_ALPHA_LIST] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (done) {
            if (trig & PAD_BUTTON_B) {
                s->state = TITLE_MENU_NEW;
                snd_play(SE_CANCEL);
            } else if (trig & PAD_BUTTON_A) {
                s->state = TITLE_PICK;
                snd_play(SE_DECIDE);
            } else if (rep & PAD_DIR_UP_DOWN) {
                int dir = 1;
                int cur = s->sel[3];

                if (rep & PAD_DIR_UP) {
                    dir = -1;
                }
                s->sel[3] = (cur + 5 + dir) % 5;
                snd_play(SE_CURSOR);
            }
        }
        break;
    }
    case TITLE_PICK: {
        /* Selection screen of the three title models. */
        int stepped;
        int done = 1;

        if (s->alpha[TITLE_ALPHA_BLACK] != 0) {
            stepped = s->alpha[TITLE_ALPHA_BLACK] - 0x10;
            done = 0;
            s->alpha[TITLE_ALPHA_BLACK] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_MENU] != 0) {
            stepped = s->alpha[TITLE_ALPHA_MENU] - 8;
            done = 0;
            s->alpha[TITLE_ALPHA_MENU] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_SUBMENU] != 0) {
            stepped = s->alpha[TITLE_ALPHA_SUBMENU] - 8;
            done = 0;
            s->alpha[TITLE_ALPHA_SUBMENU] = stepped > 0 ? stepped : 0;
        }
        if (s->alpha[TITLE_ALPHA_PICK] < 0x80) {
            stepped = s->alpha[TITLE_ALPHA_PICK] + 8;
            s->alpha[TITLE_ALPHA_PICK] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (s->alpha[TITLE_ALPHA_LIST] != 0) {
            stepped = s->alpha[TITLE_ALPHA_LIST] - 8;
            done = 0;
            s->alpha[TITLE_ALPHA_LIST] = stepped > 0 ? stepped : 0;
        }
        if (done) {
            if (trig & PAD_BUTTON_B) {
                if (s->sel[0] == 0) {
                    if (s->sel[1] == 0) {
                        s->state = TITLE_MENU_NEW;
                    } else {
                        s->state = TITLE_STORY_PICK;
                    }
                } else if (s->sel[1] == 0) {
                    if (game_get_story_clear() & 4) {
                        s->state = TITLE_MENU_CONT;
                    } else {
                        s->state = TITLE_MENU;
                    }
                } else {
                    if (title_game_backup != NULL) {
                        game_free(title_game_backup);
                        title_game_backup = NULL;
                    }
                    if (game_get_story_clear() & 4) {
                        if (title_has_ranking() != 0) {
                            s->state = TITLE_CARD_B;
                        } else {
                            s->state = TITLE_MENU_CONT;
                        }
                    } else {
                        s->state = TITLE_MENU;
                    }
                }
                snd_play(SE_CANCEL);
            } else if (trig & PAD_BUTTON_A) {
                s->camera_on = 0;
                s->state = TITLE_GO;
                snd_play(SE_DECIDE);
            } else if (rep & PAD_DIR_LEFT_RIGHT) {
                int dir = 1;
                int n;

                if (rep & PAD_DIR_LEFT) {
                    dir = -1;
                }
                n = 3;
                if ((game_get_story_clear() & 3) != 3) {
                    n = 2;
                }
                s->sel[2] = (s->sel[2] + n + dir) % n;
                snd_play(SE_CURSOR);
            }
        }
        break;
    }
    case TITLE_GO: {
        /* Picked: fade out the screen and the models not picked. */
        int done = 1;

        if (s->alpha[TITLE_ALPHA_BACKDROP] < 0x80) {
            int stepped = s->alpha[TITLE_ALPHA_BACKDROP] + 8;

            s->alpha[TITLE_ALPHA_BACKDROP] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (s->alpha[TITLE_ALPHA_PICK] != 0) {
            int stepped = s->alpha[TITLE_ALPHA_PICK] - 8;
            u8 level;
            GXColor color;
            f32 off;
            int j;

            color.a = 0x80;
            s->alpha[TITLE_ALPHA_PICK] = level = stepped > 0 ? stepped : 0;
            color.b = level;
            color.g = level;
            color.r = level;
            off = (f32) ((0x80 - level) * 600 / 128);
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
                    model_set_color_b(slot, 0, &color);
                    model_set_pos(slot, &pos);
                    if (color.r == 0) {
                        model_set_visible(slot, 0);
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
            snd_play(SE_UI_0E);
            break;
        case 1:
            snd_play(SE_UI_0D);
            break;
        case 2:
            snd_play(SE_UI_0F);
            break;
        }
        s->state = TITLE_GO_ANIM;
    }
        /* fallthrough */
    case TITLE_GO_ANIM: {
        /* Wait for the picked model's animation, then fade out. */
        int slot = s->sel[2] + 0x11;
        int cur = (int) model_get_frame0(slot);
        int total = model_get_anim_length(slot, -1) - 0x1D;

        if (total > 0 && cur < total) {
            break;
        }
        s->state = TITLE_GO_FADE;
    }
        /* fallthrough */
    case TITLE_GO_FADE: {
        int done = 1;

        if (s->alpha[TITLE_ALPHA_WHITE] < 0xFF) {
            int stepped = s->alpha[TITLE_ALPHA_WHITE] + 0x10;

            s->alpha[TITLE_ALPHA_WHITE] = stepped < 0xFF ? stepped : 0xFF;
            done = 0;
        }
        if (done) {
            if (s->sel[1] == 0) {
                s->state = TITLE_START_GAME;
            } else {
                s->state = TITLE_START_CARD;
            }
        }
        break;
    }
    case TITLE_START_GAME:
        /* New game or next hero: set up the story and go to the hub. */
        dbg_overlay_set(0);
        if (s->sel[0] == 0) {
            game_data_init();
            game_set_story(s->sel[2]);
        } else {
            game_set_story(s->sel[2]);
            game_next_hero_setup();
        }
        start_unit_give(0);
        scene_request_replace(SCENE_HUB, 0);
        snd_play(BGM_FADE_TRACK);
        break;
    case TITLE_NO_SAVE:
        /* Continue a loaded game at the hub, or go back to the pick when it cannot be set up. */
        if (mission_setup_player() != 0) {
            scene_request_replace(SCENE_HUB, 0);
            snd_play(BGM_FADE_TRACK);
        } else {
            s->sel[1] = 0;
            s->sel[2] = game_get_story();
            s->state = TITLE_PICK;
        }
        break;
    case TITLE_START_CARD:
        /* Open the challenge menu (scene 2) at the picked level. */
        dbg_overlay_set(0);
        if (s->sel[0] == 1) {
            u32 size;
            u8* src = game_get_backup_block(&size);

            if (title_game_backup != NULL) {
                game_free(title_game_backup);
            }
            title_game_backup = game_alloc(size);
            mem_copy_words(title_game_backup, src, size >> 2);
        }
        game_set_story(s->sel[2]);
        if (s->sel[0] == 0) {
            dbg_var_set(DBG_VAR_CHALLENGE_LEVEL, s->sel[3]);
        } else {
            dbg_var_set(DBG_VAR_CHALLENGE_LEVEL, 5);
        }
        scene_request_push(SCENE_CARD_MENU_B, 0);
        s->state = TITLE_PICK;
        break;
    case TITLE_DEMO: {
        /* Attract mode: fade out, then start a random CPU against CPU demo battle, or come back from it. */
        int done = 1;

        if (s->alpha[TITLE_ALPHA_BLACK] < 0x80) {
            int stepped = s->alpha[TITLE_ALPHA_BLACK] + 8;

            s->alpha[TITLE_ALPHA_BLACK] = stepped < 0x80 ? stepped : 0x80;
            done = 0;
        }
        if (done) {
            if (title_demo_running != 0) {
                title_enter(3);
                title_demo_running = 0;
            } else {
                int i;

                game_data_init();
                game_set_mission((int) (5.0f * ((f32) HSD_Rand() / 65536.0f)));
                for (i = 0; i < 10; i++) {
                    start_unit_give(i);
                    marshal_set_army_slot(0, i, i);
                    army_slot_refresh(0, i, i, 1);
                }
                mission_setup_enemy();
                battle_side_set_cpu(0, 1);
                battle_side_set_cpu(1, 1);
                battle_side_set_army_slot(0, (int) (5.0f * ((f32) HSD_Rand() / 65536.0f)));
                battle_side_set_army_slot(1, 0);
                dbg_var_set(DBG_VAR_ARENA, (int) (10.0f * ((f32) HSD_Rand() / 65536.0f)));
                game_set_time_of_day((int) (3.0f * ((f32) HSD_Rand() / 65536.0f)));
                scene_request_push(SCENE_BATTLE, 0);
                title_demo_running = 1;
            }
        }
        break;
    }
    }
    if (s->state >= TITLE_FADE_IN) {
        title_start_model_cam();
    }
}

/* Whether the ranking has an entry, which means a game was cleared. */
int title_has_ranking(void)
{
    int found = 0;
    int i;

    for (i = 0; i < 5; i++) {
        RankEntry* e = rank_get(i);

        if (e != NULL && e->marshal_id < 0x39) {
            found = 1;
        }
    }
    return found;
}

/* Shows or hides the three title models; does nothing when they already are. */
void title_show_models(s32 on)
{
    TitleState* s = &title_state;
    int i;

    if ((on != 0 && s->models_on) || (on == 0 && !s->models_on)) {
        return;
    }
    for (i = 0; i < 3; i++) {
        model_set_visible(i + 0x11, on);
    }
    s->models_on = on != 0;
}

/* Starts the model camera of the selected model once. */
void title_start_model_cam(void)
{
    TitleState* s = &title_state;

    if (!s->camera_on) {
        if (cam_start_model_cam(s->sel[2] + 0x11, -1, 0.0f, 0.0f) != 0) {
            s->camera_on = 1;
        }
    }
}

/* The 3D pass of the title scene; empty. */
void title_draw_3d(void)
{
}

/* HUD pass of the title scene: the movie, the logo layers, the menus and the fades, each drawn while its alpha level is
   non-zero. */
void title_draw_hud(void)
{
    TitleState* s;
    int i;
    u32 c2;

    s = &title_state;
    /* Fade from black. */
    if (s->alpha[TITLE_ALPHA_FADE_IN] < 0x80) {
        u8 alpha = 0x80 - s->alpha[TITLE_ALPHA_FADE_IN];
        title_fill_rect(game_blend_get(0), alpha, 0.0f, 0.0f, 640.0f, 480.0f);
    }
    /* The attract movie. */
    if (title_movie_ready != 0 && (s->movie_fullscreen || s->movie_playing)) {
        int val = movie_get_cur_frame();
        int total = movie_get_frame_count() - 1;
        u8 alpha;

        if (val >= 0 && total >= 0) {
            title_show_models(0);
            if (s->movie_fullscreen) {
                movie_draw_frame(-320.0f, -240.0f, 633.0f, 640.0f, 480.0f);
            }
            if (val > 0) {
                movie_set_audio_on(1);
            }
            if (s->movie_playing) {
                int lvl = dbg_overlay_get();

                if (val < 0x168) {
                    dbg_overlay_set(0);
                } else if (val < 0x257) {
                    dbg_overlay_set(1);
                } else if (val < 0x294) {
                    if (lvl < 6) {
                        dbg_overlay_set(lvl + 1);
                    }
                } else if (lvl > 0) {
                    dbg_overlay_set(lvl - 1);
                }
                if (val >= 0x2E5) {
                    snd_play(BGM_TITLE);
                }
                if (val >= 0x2FD) {
                    s->movie_fullscreen = 0;
                }
                if (val >= 0x370) {
                    movie_stop();
                    s->movie_playing = 0;
                }
            }
            if (val >= total) {
                snd_play(BGM_TITLE);
                movie_stop();
                s->movie_fullscreen = 0;
                s->movie_playing = 0;
            }
        }
        alpha = s->alpha[TITLE_ALPHA_BLACK];
        if (alpha != 0) {
            title_fill_rect(game_blend_get(0), alpha, 0.0f, 0.0f, 640.0f, 480.0f);
        }
        if (s->movie_fullscreen) {
            return;
        }
    }
    /* Background and logo layers. */
    {
        if (s->alpha[TITLE_ALPHA_BACKDROP] < 0x80) {
            u8 shade = 0x80 - s->alpha[TITLE_ALPHA_BACKDROP];
            GameBlend blend = { 1, 2, 5, 0 };

            title_draw_image(0, blend, (shade << 24) | (shade << 16) | (shade << 8) | shade, 0.0f, 0.0f, 640.0f, 480.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 alpha = s->alpha[2];

        if (alpha != 0) {
            title_draw_image(1, game_blend_get(1), alpha | 0x80808000, 94.0f, 45.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 alpha = s->alpha[3];

        if (alpha != 0) {
            title_draw_image(2, game_blend_get(0), alpha | 0x80808000, 45.0f, 13.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            title_draw_blend_image(3, 4, game_blend_get(1), game_tev_get_stage(0, 1, 1), alpha | 0x80808000, 88.0f, 171.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, s->scroll_b);
        }
    }
    {
        u8 alpha = s->alpha[4];

        if (alpha != 0) {
            title_draw_image(5, game_blend_get(0), alpha | 0x80808000, 204.0f, 97.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 alpha = s->alpha[6];

        if (alpha != 0) {
            title_draw_image(9, game_blend_get(0), alpha | 0x80808000, 381.0f, 193.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 alpha = s->alpha[TITLE_ALPHA_ZOOM];

        if (alpha != 0) {
            f32 val = (f32) alpha;
            f32 k = 1.0f - val / 128.0f;
            f32 e = 2.0f * k + 1.0f;
            f32 w = 352.0f * e;
            f32 h = 110.0f * e;
            GameTevIn tev = { 0, 8, 15, 15, 0, 0, 7, 7, 7, 0 };
            f32 dx = 320.0f * k;

            title_draw_blend_image(7, 0x10, game_blend_get(0), tev, alpha | 0x80808000, 373.0f + dx, 186.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, s->scroll_a, 0.0f);
            title_draw_blend_image(6, 0x10, game_blend_get(0), tev, alpha | 0x80808000, 221.0f - w / 2.0f, 241.0f - h / 2.0f, w, h, -1.0f, -1.0f, -1.0f, -1.0f, s->scroll_a, 0.0f);
        }
    }
    {
        u8 alpha = s->alpha[6];

        if (alpha != 0) {
            title_draw_image(8, game_blend_get(0), alpha | 0x80808000, 86.0f, 255.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 alpha = s->alpha[7];

        if (alpha != 0) {
            title_draw_image(10, game_blend_get(1), alpha | 0x80808000, 0.0f, 176.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 alpha = s->alpha[8];

        if (alpha != 0) {
            title_draw_image(12, game_blend_get(0), alpha | 0x80808000, 136.0f, 425.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            title_draw_image(0x11, game_blend_get(0), alpha | 0x80808000, 540.0f, 285.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    {
        u8 alpha = s->alpha[9];

        if (alpha != 0) {
            title_draw_image(11, game_blend_get(0), alpha | 0x80808000, 220.0f, 360.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
        }
    }
    /* The press-start message. */
    if (s->alpha[TITLE_ALPHA_PRESS_START] != 0) {
        title_draw_msg_shadow(0x15, s->alpha[TITLE_ALPHA_PRESS_START] | 0x80606000, 320.0f, 380.0f);
    }
    /* Main menu. */
    {
        u8 alpha = s->alpha[TITLE_ALPHA_MENU];

        if (alpha != 0) {
            f32 sn = 1.0f - math_sin((alpha << 14) / 128);
            int k;
            u32 col = alpha | 0x80808000;

            for (k = 1, i = 0; i < 2; i++, k++) {
                f32 x = sn * (i % 2 != 0 ? 320.0f : -320.0f) + 320.0f;
                f32 y = 480.0f * (f32) k / 3.0f;
                c2 = 0x40202000;

                if (s->sel[0] == i) {
                    c2 = 0x80606000;
                }
                title_draw_image(0xB, game_blend_get(0), col, x - 100.0f, y - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                title_draw_msg_shadow(i + 0x16, c2 | alpha, x, y);
            }
        }
    }
    /* Model selection screen. */
    {
        u8 alpha = s->alpha[TITLE_ALPHA_PICK];

        if (alpha != 0) {
            int msg = (s->sel[1] == 0) + 0x1A;
            f32 sn = 1.0f - math_sin((alpha << 14) / 128);
            int n = 3;
            f32 pts[3][4] = {
                { 371.0f, 82.0f, 495.0f, 401.0f }, { 13.0f, 83.0f, 145.0f, 401.0f },
                { 170.0f, 91.0f, 320.0f, 324.0f },
            };
            f32* p;
            f32 shift;
            u32 col;
            int j;

            if ((game_get_story_clear() & 3) != 3) {
                n = 2;
            }
            j = n - 1;
            shift = 320.0f * sn;
            col = alpha | 0x80808000;
            pts[0][0] += shift;
            pts[0][2] += shift;
            pts[1][0] -= shift;
            pts[1][2] -= shift;
            for (p = pts[j]; j >= 0; p -= 4, j--) {
                f32 px = p[0];
                f32 py = p[1];

                title_draw_image(j + 0xD, game_blend_get(0), col, px, py, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            }
            for (j = 0; j < n; j++) {
                f32 px = pts[j][2];
                f32 py = pts[j][3];
                c2 = 0x40202000;

                if (s->sel[2] == j) {
                    c2 = 0x80606000;
                }
                title_draw_image(0xB, game_blend_get(0), col, px - 100.0f, py - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                title_draw_msg_shadow(j + 0x22, c2 | alpha, px, py);
            }
            title_draw_image(0xB, game_blend_get(0), col, 220.0f, 28.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            title_draw_msg_shadow(msg, alpha | 0x60602000, 320.0f, 48.0f);
        }
    }
    /* Second-level menu. */
    {
        u8 alpha = s->alpha[TITLE_ALPHA_SUBMENU];

        if (alpha != 0) {
            f32 sn = 1.0f - math_sin((alpha << 14) / 128);
            int k;

            for (k = 2, i = 0; i < 2; i++, k += 2) {
                f32 x = sn * (i % 2 != 0 ? -320.0f : 320.0f) + 320.0f;
                f32 y = 480.0f * (f32) k / 6.0f;
                c2 = 0x40202000;

                if (s->sel[1] == i) {
                    c2 = 0x80606000;
                }
                title_draw_image(0xB, game_blend_get(0), alpha | 0x80808000, x - 100.0f, y - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                title_draw_msg_shadow(i + 0x19, c2 | alpha, x, y);
            }
        }
    }
    /* Story and difficulty list. */
    {
        u8 alpha = s->alpha[TITLE_ALPHA_LIST];

        if (alpha != 0) {
            f32 sn = 1.0f - math_sin((alpha << 14) / 128);
            int k;
            u32 col = alpha | 0x80808000;

            for (k = 2, i = 0; i < 5; i++, k++) {
                f32 x = sn * (i % 2 != 0 ? -320.0f : 320.0f) + 320.0f;
                f32 y = 480.0f * (f32) k / 7.0f;
                c2 = 0x40202000;

                if (s->sel[3] == i) {
                    c2 = 0x80606000;
                }
                title_draw_image(0xB, game_blend_get(0), col, x - 100.0f, y - 19.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
                title_draw_msg_shadow(i + 0x1D, c2 | alpha, x, y);
            }
            title_draw_image(0xB, game_blend_get(0), col, 220.0f, 28.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f);
            title_draw_msg_shadow(0x1C, alpha | 0x60602000, 320.0f, 48.0f);
        }
    }
    /* Black and white full-screen fades. */
    {
        u8 alpha = s->alpha[TITLE_ALPHA_BLACK];

        if (alpha != 0) {
            title_fill_rect(game_blend_get(0), alpha, 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
    {
        u8 alpha = s->alpha[TITLE_ALPHA_WHITE];

        if (alpha != 0) {
            title_fill_rect(game_blend_get(1), alpha | 0x80808000, 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
    /* The memory card screen while one runs. */
    if (s->state == TITLE_CARD_LOAD_WAIT || s->state == TITLE_CARD_A_WAIT || s->state == TITLE_CARD_B_WAIT) {
        card_screen_draw();
    }
}

/* Draws message msg centred at (x, y) with a shadow; see title_draw_codes_shadow. */
void title_draw_msg_shadow(int msg, u32 color, f32 x, f32 y)
{
    u16 buf[0x80];
    int count = text_get_message(0x80, buf, msg);

    title_draw_codes_shadow(count, buf, color, x, y);
}

/* Draws count glyphs centred at (x, y) with a dark shadow, squeezed to fit 180 pixels. */
void title_draw_codes_shadow(int count, u16* codes, u32 color, f32 x, f32 y)
{
    GXColor sh2;
    f32 size = 24.0f;
    f32 spacing = 0.0f;
    GXColor c2;
    f32 w;
    f32 h;
    GXColor sh = { 0, 0, 0x40, 0 };
    GXColor rgba = { 0, 0, 0, 0 };

    sh.a = color & 0xFF;
    sh2 = sh;
    rgba.r = (color >> 24) & 0xFF;
    rgba.g = (color >> 16) & 0xFF;
    rgba.b = (color >> 8) & 0xFF;
    rgba.a = color & 0xFF;
    c2 = rgba;
    text_measure(count, codes, &w, &h, size, -1.0f, spacing);
    if (w > 180.0f) {
        f32 scale = 180.0f / w;

        w = 180.0f;
        size *= scale;
        spacing *= scale;
    }
    text_draw_codes_layer(0, &sh2, count, codes, 2.0f + (x - w / 2.0f), 2.0f + (y - h / 2.0f), size, -1.0f, spacing);
    text_draw_codes_layer(0, &c2, count, codes, x - w / 2.0f, y - h / 2.0f, size, -1.0f, spacing);
}

/* Fills a screen rectangle with an RGBA colour. Returns 1. */
int title_fill_rect(GameBlend blend, u32 color, f32 x, f32 y, f32 w, f32 h)
{
    DrawRect rect;
    GameBlend blend_copy;

    x -= 320.0f;
    y -= 240.0f;
    rect.flags = GFX_PRIM_RECT;
    rect.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    rect.layers = 1;
    rect.extra = 0;
    rect.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    rect.vtx_prog_hi = 0;
    rect.next = 0;
    rect.flags |= GFX_PRIM_Z_ALWAYS;
    blend_copy = blend;
    prim_set_blend((GfxPrim*) &rect, &blend_copy);
    prim_set_mtx((GfxPrim*) &rect, 2);
    rect.color.r = (color >> 24) & 0xFF;
    rect.color.g = (color >> 16) & 0xFF;
    rect.color.b = (color >> 8) & 0xFF;
    rect.color.a = color & 0xFF;
    rect.x0 = x;
    rect.y0 = y;
    rect.z0 = 633.0f;
    rect.x1 = x + w;
    rect.y1 = y + h;
    rect.z1 = 633.0f;
    gfx_draw_prim((GfxPrim*) &rect);
    return 1;
}

/* Draws part of title image `index`; negative sizes take the image's own. Returns 0 when the image is missing. */
int title_draw_image(int index, GameBlend blend, u32 color, f32 x, f32 y, f32 w, f32 h, f32 sx0, f32 sy0, f32 sx1, f32 sy1)
{
    TplDescriptor* tex = asset_get_image(0, 5, index);
    TplImage* img;
    DrawQuad q;
    GameBlend blend_copy;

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
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
    blend_copy = blend;
    prim_set_blend((GfxPrim*) &q, &blend_copy);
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

void title_draw_blend_image(int base, int top, GameBlend blend, GameTevIn tev, u32 color, f32 x, f32 y, f32 w, f32 h, f32 sx0, f32 sy0, f32 sx1,
                 f32 sy1, f32 ox, f32 oy)
{
    TplDescriptor* tex = asset_get_image(0, 5, base);
    TplDescriptor* tex2 = asset_get_image(0, 5, top);
    TplImage* img;
    DrawQuadLayered q;
    GameBlend blend_copy;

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
    q.flags = GFX_PRIM_TEX_LAYERS | GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = 0x90;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
    blend_copy = blend;
    prim_set_blend((GfxPrim*) &q, &blend_copy);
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
    q.layer.tex = gfx_tex_ref(tex2); /* PC build: 32-bit handle */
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
