/*
 * Monster / card menu (scenes 1 and 2): the roster list, formation editor, skill card list and
 * ranking pages. See include/game/card_menu.h for the state and docs/game-structs.md.
 *
 * Build notes (docs/matching-notes.md, "game/card_menu.c"): this unit is in progress (first
 * batch: 0x800C204C-0x800C4BF4). The functions are written in reverse address order.
 */
#include <stdio.h>
#include <stdlib.h>
#include <game/asset_path.h>
#include <game/card.h>
#include <game/card_data.h>
#include <game/marshal.h>
#include <game/pad.h>
#ifndef TARGET_PC
/* Console-only int views of the text-code getters (the definitions return a zero-extended u16, so the value is the
 * same); cmenu_draw_msg_wrapped masks the returns itself, as with event.c's views. The PC build uses text.h. */
#define text_space_code text_space_code_hdr
#define text_newline_code text_newline_code_hdr
#endif
#include <game/text.h>
#ifndef TARGET_PC
#undef text_space_code
#undef text_newline_code
int text_space_code(void); /* TextState.space_code */
int text_newline_code(void); /* TextState.newline_code */
#endif
#include <game/hud.h>
#include <game/ui.h>
#include <game/card_menu.h>
#include <game/battle.h>
#include <game/model.h>
#include <game/dvd_file.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/camera.h>
#include <game/game.h>
#include <game/sys_init.h>
#include <game/sound_if.h>
#include <game/scene.h>

CardMenu g_cmenu;

/* The first two objects of the unit's .rodata. 0x8017A9E8 is a table of seven {monster, skill, result} fusion rules,
   0x2A bytes; it is also the anchor the float pool is addressed from. 0x8017AA14 is 0x24 bytes. */
const u16 cmenu_fusion_rules[7][3] = {
    { 0x18, 0x1A, 0x1D }, { 0x35, 0x1A, 0x2F }, { 0x06, 0x19, 0x7D }, { 0x5D, 0x19, 0x79 }, { 0x69, 0x3C, 0x6A }, { 0x38, 0x1F, 0x29 }, { 0x0A, 0x1F, 0x2A },
};
const Vec cmenu_preview_offsets[3] = { { 0.0f, 0.0f, 0.0f }, { -20.0f, 0.0f, -20.0f }, { 20.0f, 0.0f, -20.0f } };

/* Index of the monster slot of the formation (cmenu_slot_order, .rodata): the order the monsters are listed in. */
static const u8 cmenu_slot_order[4] = { 1, 0, 2, 0 };

/* The menu pages (.data, 0x8018C950): four rows each, the label strings are Shift-JIS. */
CardMenuRow cmenu_rows[CARD_MENU_PAGES][CARD_MENU_ROWS] = {
    {
        { PAD_BUTTON_A, 1, 0, 0, "\x82\xD6\x82\xF1\x82\xB9\x82\xA2", 0x4D, 0 },
        { PAD_BUTTON_X, 1, 2, 0, "\x82\xB5\x82\xE3\x82\xC2\x82\xB0\x82\xAB", 0x4E, 0 },
        { PAD_BUTTON_Y, 1, 3, 0, "\x82\xB6\x82\xE5\x82\xA4\x82\xD9\x82\xA4", 0x4F, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x50, 0 },
    },
    {
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { PAD_BUTTON_A, 1, 0, 0, "\x82\xDD\x82\xE9", 0x52, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x53, 0 },
    },
    {
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x54, 0 },
    },
    {
        { PAD_BUTTON_A, 1, 0, 0, "\x82\xA2\x82\xEA\x82\xA9\x82\xA6", 0x55, 0 },
        { PAD_BUTTON_X, 1, 2, 0, "\x82\xCD\x82\xB8\x82\xB7", 0x56, 0 },
        { PAD_TRIGGER_Z, 1, 4, 0, "\x83\x41\x83\x43\x83\x65\x83\x80", 0x57, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x58, 0 },
    },
    {
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { PAD_BUTTON_A, 1, 0, 0, "\x82\xAF\x82\xC1\x82\xC4\x82\xA2", 0x59, 0 },
        { PAD_BUTTON_Y, 1, 3, 0, "\x82\xB6\x82\xE5\x82\xA4\x82\xD9\x82\xA4", 0x5A, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x5B, 0 },
    },
    {
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x5C, 0 },
    },
    {
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { PAD_BUTTON_A, 1, 0, 0, "\x82\xA2\x82\xEA\x82\xA9\x82\xA6", 0x5D, 0 },
        { PAD_BUTTON_X, 1, 2, 0, "\x82\xCD\x82\xB8\x82\xB7", 0x5E, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x5F, 0 },
    },
    {
        { 0x0000, 1, 0, 0, NULL, 0x8000, 0 },
        { PAD_BUTTON_A, 1, 0, 0, "\x82\xBB\x82\xA4\x82\xD1", 0x60, 0 },
        { PAD_BUTTON_X, 1, 2, 0, "\x82\xC2\x82\xA9\x82\xA4", 0x61, 0 },
        { PAD_BUTTON_B, 1, 1, 0, "\x82\xE0\x82\xC7\x82\xE9", 0x62, 0 },
    },
};

/* Bonus skill card per debug level (dbg_var_get(2)), handed to challenge_roster_init by the enter and ranking
   handlers. */
static const u8 cmenu_challenge_levels[5] = { 0x63, 0x50, 0x3C, 0x1E, 0x01 };

/* Sort order comparators of the monster list (.data, 0x8018CAD0): the key shown in each of the three detail slots
   (CardMenu.sort_key) picks one. */
int (*cmenu_comparators[9])(const void*, const void*) = {
    cmenu_cmp_book, cmenu_cmp_alpha, cmenu_cmp_class, cmenu_cmp_level, cmenu_cmp_hp, cmenu_cmp_atk, cmenu_cmp_def, cmenu_cmp_energy, cmenu_cmp_affinity,
};

#define CARD_ABS(x) ((x) >= 0 ? (x) : -(x))
#define CARD_MAX0(e) ((e) > 0 ? (e) : 0)
#define CARD_MIN(a, b) ((a) < (b) ? (a) : (b))


/* Opens the menu. arg bit 7 selects ranking (challenge) mode and arg & 0xF the side. A negative arg comes back from a
   challenge battle and only marks the set-up as pending. */
void cmenu_enter(int arg)
{
    CardMenu* m = &g_cmenu;
    int rank_mode;
    int fail;
    int i;

    if (arg >= 0) {
        rank_mode = (arg >> 7) & 1;
        fail = 0;
        if (rank_mode != 0) {
            int dv = dbg_var_get(DBG_VAR_CHALLENGE_LEVEL);

            if (dv >= 0 && dv < 5) {
                challenge_roster_init(cmenu_challenge_levels[dv]);
            } else {
                challenge_roster_init(-1);
                fail = 1;
            }
        }
        m->side = (arg & 0xF) != 0;
        m->mode[0] = 0;
        m->mode[1] = 8;
        for (i = 0; i < 11; i++) {
            m->round_points[i] = 0;
        }
#ifdef TARGET_PC
        /* PC: the roster ids that exist, retail and new monsters of mods (card.h), then empty cells */
        m->list_count = 0;
        MON_FOR_ROSTER(i) {
            m->list[m->list_count++] = i;
        }
        for (i = m->list_count; i < CARD_LIST_ROOM; i++) {
            m->list[i] = MONSTER_NONE;
        }
#else
        for (i = 0; i < ROSTER_COUNT; i++) {
            m->list[i] = i;
        }
#endif
        m->detail_page = 2;
        m->sel = 1;
        m->cur = 0;
        m->sort_key[0] = 0;
        m->sort_key[1] = 4;
        m->sort_key[2] = 0;
        m->grid_top = 0;
        m->grid_col = 0;
        m->grid_row = 0;
        m->skill_slot = 0;
        m->info_fade = 0;
        m->skill_top = 0;
        m->skill_row = 0;
        m->page_fade = 0x80;
        m->summary_fade = 0;
        m->glow = 0;
        m->glow_step = 8;
        m->unk1455 = 0;
        m->deploy_max = 0;
        m->rounds_played = 0;
        m->rank_place = 0;
        m->unit_view = 0;
        m->rank_mode = rank_mode;
        m->setup_pending = 0;
        m->hint_view = 0;
        m->hint_b3 = fail;
        m->rect[0].x = 0x130;
        m->rect[0].y = 0xB8;
        m->rect[0].w = 0x48;
        m->rect[0].h = 0x38;
        m->rect[1].x = 0x1D;
        m->rect[1].y = 0x78;
        m->rect[1].w = 0x50;
        m->rect[1].h = 0x50;
        m->rect[4].x = 0x13D;
        m->rect[4].y = 0x8D;
        m->rect[4].w = 0xFE;
        m->rect[4].h = 0x1B;
        m->cam_pitch = 0x1000;
        m->cam_yaw = 0;
        if (rank_mode != 0) {
            CardMenuRow row = { PAD_BUTTON_START, 1, 0xA, 0, "\x83\x60\x83\x83\x83\x8C\x83\x93\x83\x57", 0x51, 0 };

            cmenu_rows[0][1] = row;
        } else {
            CardMenuRow row = { PAD_BUTTON_X, 1, 2, 0, "\x82\xB5\x82\xE3\x82\xC2\x82\xB0\x82\xAB", 0x4E, 0 };

            cmenu_rows[0][1] = row;
        }
        battle_assign_model_slots(0);
        for (i = 0; i < 3; i++) {
            model_empty(battle_mon_model_slot(0, i), MODEL_ID_NONE);
        }
        cmenu_preselect_units();
        cmenu_load_assets();
    } else {
        m->setup_pending = 1;
    }
    battle_intro_reset(0);
}

/* Works out which formations may be fielded and preselects up to the mission's deploy limit; outside ranking mode it
   also clears every army slot. */
void cmenu_preselect_units(void)
{
    CardMenu* m = &g_cmenu;
    int i;
    int n;

    n = mission_get_deploy_max();
    if (!m->rank_mode && m->side == 0) {
        m->formations_present = mission_get_allowed_mask();
        m->formations_fielded = mission_get_required_mask();
        for (i = 0; i < 10; i++) {
            if (marshal_is_unlocked(m->side, i) == 0) {
                m->formations_present &= ~(1 << i);
            }
        }
        m->formations_fielded = m->formations_fielded & m->formations_present;
    } else {
        n = 0;
        m->formations_present = 0;
        for (i = 0; i < 10; i++) {
            if (marshal_is_unlocked(m->side, i) != 0) {
                n++;
                m->formations_present |= 1 << i;
            }
        }
        if (m->rank_mode) {
            n = 1;
            m->formations_fielded = 0;
        } else {
            m->formations_fielded = m->formations_present;
        }
    }
    m->deploy_max = n;
    m->formations_picked = m->formations_fielded;
    if (!m->rank_mode) {
        for (i = 0; i < 10; i++) {
            if (m->formations_picked & (1 << i)) {
                n--;
            }
        }
        for (i = 0; n > 0 && i < 10; i++) {
            if (marshal_get_army_slot(m->side, i) < 8) {
                int bit = 1 << i;

                if ((m->formations_present & bit) && !(m->formations_picked & bit)) {
                    n--;
                    m->formations_picked |= bit;
                }
            }
        }
        for (i = 0; i < 10; i++) {
            marshal_set_army_slot(m->side, i, 8);
        }
        for (i = 0; i < 8; i++) {
            army_slot_refresh(m->side, i, 10, 1);
        }
    }
}

/* Puts the picked formations into the army slots in formation order and empties the rest. */
void cmenu_deploy_selected(void)
{
    CardMenu* m = &g_cmenu;
    int n = 0;
    int k;

    for (k = 0; k < 10; k++) {
        if (m->formations_picked & (1 << k)) {
            marshal_set_army_slot(m->side, k, n);
            army_slot_refresh(m->side, n, k, 1);
            n++;
        }
    }
    while (n < 8) {
        army_slot_refresh(m->side, n, 10, 1);
        n++;
    }
}

/* Sets the menu's terrain and lights and loads the marshal portraits, the monster pictures and the menu's system
   images. */
void cmenu_load_assets(void)
{
    CardMenu* m = &g_cmenu;
    int i;

    game_set_terrain(7);
    game_set_terrain_bonus(7);
    game_set_time_of_day(0);
    for (i = 0; i < 3; i++) {
        model_set_visible(battle_mon_model_slot(0, i), 1);
    }
    asset_release(1, 0xFF);
    asset_release(5, 0xFF);
    asset_load(0, 2, 0);
    asset_load(0, 3, 0);
    for (i = 0; i < 10; i++) {
        Formation* f = formation_get(m->side, i);

        if (f != NULL && f->marshal < MARSHAL_COUNT) {
            asset_load(5, f->marshal, f->marshal);
        }
    }
    if (m->rank_mode) {
        for (i = 0; i < 5; i++) {
            RankEntry* e = rank_get(i);

            if (e != NULL) {
                asset_load(5, e->marshal_id, e->marshal_id);
            }
        }
    }
    if (asset_load_mode.mode != 0) {
        asset_load_picture_archive(0, game_arena_base + 0xB68000);
    } else {
        for (i = 0; i < ROSTER_COUNT; i++) {
            asset_load(1, i, monster_card_number(i));
        }
        asset_load(1, i, 0x378);
    }
    cmenu_setup_lights();
    cmenu_update_camera();
    ui_frame_set_palette(0, -1, -1, -1, -1);
    ui_frame_set_palette(1, -1, -1, -1, -1);
    ui_frame_set_palette(2, -1, -1, -1, -1);
    ui_font_set_palette(0, -1, -1, -1);
    ui_boxes_reset();
}

/* Releases the menu's images and, outside ranking mode, deploys the picked formations. */
void cmenu_exit(void)
{
    asset_release(0, 2);
    asset_release(0, 3);
    asset_release(1, 0xFF);
    asset_release(5, 0xFF);
    if (!g_cmenu.rank_mode) {
        cmenu_deploy_selected();
    }
}

/* Per-frame update: the selection glow, the C-stick camera of the 3D preview and the input of the page shown
   (CardMenu.mode[0]). */
void cmenu_update(void)
{
    CardMenu* m = &g_cmenu;
    u32 held = game_pad_query(0, PAD_Q_HELD, -1);
    u32 trig = game_pad_query(0, PAD_Q_TRIGGER, -1);
    u32 rep = game_pad_query(0, PAD_Q_REPEAT, -1);
    u8 mode = m->mode[0];

    /* Pulse the selection glow between 0 and 0x80. */
    if (m->glow == 0 || m->glow >= 0x80) {
        m->glow_step = m->glow_step * 0xFFFFFFFF;
    }
    {
        int val = m->glow + (s8) m->glow_step;

        m->glow = CARD_MAX0(val) < 0x80 ? CARD_MAX0(val) : 0x80;
    }
    ui_dash_step();
    if (m->page_fade >= 0x80) {
        /* The C stick turns the preview camera in the formation pages. */
        if (mode >= 3 && mode < 8) {
            s8 cstick_x = game_pad_get_stick(0, 2);
            s8 cstick_y = game_pad_get_stick(0, 3);

            if (cstick_y != 0) {
                int val = m->cam_pitch + (cstick_y << 9) / 59;

                m->cam_pitch = CARD_MAX0(val) < 0x3900 ? CARD_MAX0(val) : 0x3900;
            }
            if (cstick_x != 0) {
                m->cam_yaw = (m->cam_yaw + 0x10000 + (cstick_x << 9) / 59) % 0x10000;
            }
            if (cstick_x != 0 || cstick_y != 0) {
                cmenu_update_camera();
            }
        }
        if (ui_box_moving(-1) == 0) {
            cmenu_build_text_page(NULL, 0, 0);
            switch (mode) {
            case 0: {
                /* Formation list: A edits a formation, X picks it for deployment or drops it, START begins the
                   challenge in ranking mode, Y opens the unit view, B leaves. */
                CardMenuRow* row = cmenu_rows[mode];
                int k;

                if (rep & PAD_DIR_ANY) {
                    int old = m->cur;
                    int col = old / 5;
                    int rw = old % 5;
                    int dx = 0;
                    int dy = 0;
                    Formation* f;

                    if (rep & PAD_DIR_LEFT_RIGHT) {
                        if (rep & PAD_DIR_LEFT) {
                            dx = -1;
                        } else {
                            dx = 1;
                        }
                    }
                    if (rep & PAD_DIR_UP_DOWN) {
                        if (rep & PAD_DIR_UP) {
                            dy = -1;
                        } else {
                            dy = 1;
                        }
                    }
                    do {
                        if (dx != 0 && dy != 0) {
                            col += dx;
                            rw += dy;
                        } else if (dx != 0) {
                            col += dx;
                            if (col < 0) {
                                rw -= 1;
                            } else if (col >= 2) {
                                rw += 1;
                            }
                        } else if (dy != 0) {
                            rw += dy;
                            if (rw < 0) {
                                col -= 1;
                            } else if (rw >= 5) {
                                col += 1;
                            }
                        }
                        col = (col + 2) % 2;
                        rw = (rw + 5) % 5;
                        m->cur = rw + col * 5;
                    } while (marshal_is_unlocked(m->side, m->cur) == 0 || (f = formation_get(m->side, m->cur)) == NULL || f->marshal >= MARSHAL_COUNT);
                    if (m->cur != old) {
                        snd_play(SE_CURSOR);
                    }
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_A:
                                if (cmenu_select_formation(m->cur) != 0) {
                                    m->mode[0] = 3;
                                }
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_X: {
                                int bit = 1 << m->cur;

                                if (m->formations_picked & bit) {
                                    m->formations_picked &= ~bit;
                                } else {
                                    m->formations_picked |= bit;
                                }
                                snd_play(SE_DECIDE);
                                break;
                            }
                            case PAD_BUTTON_START:
                                m->rounds_played = 0;
                                m->hint_view = 0;
                                m->rank_place = 0xFF;
                                m->formations_picked = 1 << m->cur;
                                cmenu_deploy_selected();
                                m->round_points[10] = 0;
                                m->mode[0] = 8;
                                break;
                            case PAD_BUTTON_Y:
                                m->unit_view = 1;
                                m->mode[0] = 1;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_B:
                                scene_request_pop();
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 3: {
                /* Formation editor: pick a monster slot; A opens the grid, X removes the monster, Z its skill cards, B
                   goes back. */
                CardMenuRow* row = cmenu_rows[mode];
                int k;

                if (rep & PAD_DIR_LEFT_RIGHT) {
                    int val = m->sel;
                    int dir = 1;

                    if (rep & PAD_DIR_LEFT) {
                        dir = -1;
                    }
                    m->sel = (val + 3 + dir) % 3;
                    snd_play(SE_CURSOR);
                } else if (rep & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    int val = m->detail_page;
                    int dir = 1;

                    if (rep & PAD_TRIGGER_L) {
                        dir = -1;
                    }
                    val += dir;
                    val += 3;
                    m->detail_page = val % 3;
                    snd_play(SE_SCROLL);
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_A:
                                m->mode[0] = 4;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_X: {
                                Formation* f = formation_get(m->side, m->cur);

                                if (f != NULL && f->marshal < MARSHAL_COUNT) {
                                    int slot = cmenu_slot_order[m->sel];

                                    roster_set_formation(m->side, f->monster[slot], ROSTER_UNASSIGNED);
                                    f->monster[slot] = MONSTER_NONE;
                                    cmenu_load_preview(m->cur, slot);
                                    snd_play(SE_DECIDE);
                                } else {
                                    snd_play(SE_ERROR);
                                }
                                break;
                            }
                            case PAD_TRIGGER_Z:
                                if (cmenu_list_usable_skills(m->cur, cmenu_slot_order[m->sel]) != 0) {
                                    m->mode[0] = 6;
                                    snd_play(SE_DECIDE);
                                }
                                break;
                            case PAD_BUTTON_B:
                                m->mode[0] = 0;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 4: {
                /* Monster grid: move, page and re-sort; A places the monster in the slot, Y shows its details. */
                CardMenuRow* row = cmenu_rows[mode];
                int fast = (held & PAD_BUTTON_X) != 0;
                int k;

                if (rep & (PAD_STICK_UP | PAD_STICK_DOWN)) {
                    int old = m->grid_top;

                    if (rep & PAD_STICK_UP) {
                        int val = old - 4;

                        m->grid_top = CARD_MAX0(val);
                    } else {
                        int val = old + 4;

                        m->grid_top = val < CARD_GRID_LAST ? val : CARD_GRID_LAST;
                    }
                    if (m->grid_top != old) {
                        snd_play(SE_SCROLL);
                    }
                } else if (rep & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT | PAD_BUTTON_DOWN | PAD_BUTTON_UP)) {
                    int x = m->grid_col;
                    int y = m->grid_row;
                    int dx = 0;
                    int dy = 0;

                    if (rep & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
                        if (rep & PAD_BUTTON_LEFT) {
                            dx = -1;
                        } else {
                            dx = 1;
                        }
                    }
                    if (rep & (PAD_BUTTON_DOWN | PAD_BUTTON_UP)) {
                        if (rep & PAD_BUTTON_UP) {
                            dy = -1;
                        } else {
                            dy = 1;
                        }
                    }
                    if (dx != 0 && dy != 0) {
                        x += dx;
                        y += dy;
                    } else if (dx != 0) {
                        x += dx;
                        if (x < 0) {
                            y -= 1;
                        } else if (x >= 3) {
                            y += 1;
                        }
                    } else if (dy != 0) {
                        y += dy;
                    }
                    if (y < 0) {
                        if (m->grid_top != 0) {
                            m->grid_top -= 1;
                        }
                        y = 0;
                    } else if (y >= 4) {
                        if (m->grid_top < CARD_GRID_LAST) {
                            m->grid_top += 1;
                        }
                        y = 3;
                    }
                    m->grid_col = (x + 3) % 3;
                    m->grid_row = (y + 4) % 4;
                    snd_play(SE_CURSOR);
                } else if (rep & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    int dir = (rep & PAD_TRIGGER_L) ? -1 : 1;

                    int val = m->sort_key[fast];

                    m->sort_key[fast] = (val + 9 + dir) % 9;
                    cmenu_sort_list();
                    snd_play(SE_CURSOR);
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_A: {
                                Formation* f = formation_get(m->side, m->cur);

                                if (f != NULL && f->marshal < MARSHAL_COUNT) {
                                    int idx = m->grid_col + (m->grid_top + m->grid_row) * 3;
                                    int id = m->list[idx];
                                    int slot = cmenu_slot_order[m->sel];

                                    roster_set_formation(m->side, f->monster[slot], ROSTER_UNASSIGNED);
                                    f->monster[slot] = id;
                                    roster_set_formation(m->side, f->monster[slot], m->cur);
                                    cmenu_load_preview(m->cur, slot);
                                    m->mode[0] = 3;
                                    snd_play(SE_DECIDE);
                                } else {
                                    snd_play(SE_ERROR);
                                }
                                break;
                            }
                            case PAD_BUTTON_Y:
                                m->mode[0] = 5;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_B:
                                m->mode[0] = 3;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 1: {
                /* Unit view of the formation: pick a monster; A opens its details. */
                CardMenuRow* row = cmenu_rows[mode];
                int k;

                if (rep & PAD_DIR_LEFT_RIGHT) {
                    int val = m->sel;
                    int dir = 1;

                    if (rep & PAD_DIR_LEFT) {
                        dir = -1;
                    }
                    m->sel = (val + 3 + dir) % 3;
                    snd_play(SE_CURSOR);
                } else if (rep & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    int val = m->detail_page;
                    int dir = 1;

                    if (rep & PAD_TRIGGER_L) {
                        dir = -1;
                    }
                    val += dir;
                    val += 3;
                    m->detail_page = val % 3;
                    snd_play(SE_SCROLL);
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_A:
                                m->mode[0] = 2;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_B:
                                m->unit_view = 0;
                                m->mode[0] = 0;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 2: {
                /* Unit view details: pick a trait, ability or skill to describe. */
                CardMenuRow* row = cmenu_rows[mode];
                int k;

                if (rep & PAD_DIR_UP_DOWN) {
                    int val = m->skill_slot;
                    int dir = 1;

                    if (rep & PAD_DIR_UP) {
                        dir = -1;
                    }
                    m->skill_slot = (val + 3 + dir) % 3;
                    snd_play(SE_CURSOR);
                } else if (rep & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    int val = m->detail_page;
                    int dir = 1;

                    if (rep & PAD_TRIGGER_L) {
                        dir = -1;
                    }
                    val += dir;
                    val += 3;
                    m->detail_page = val % 3;
                    snd_play(SE_SCROLL);
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_B:
                                m->mode[0] = 1;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 5: {
                /* Details of a monster from the grid. */
                CardMenuRow* row = cmenu_rows[mode];
                int k;

                if (rep & PAD_DIR_UP_DOWN) {
                    int val = m->skill_slot;
                    int dir = 1;

                    if (rep & PAD_DIR_UP) {
                        dir = -1;
                    }
                    m->skill_slot = (val + 3 + dir) % 3;
                    snd_play(SE_CURSOR);
                } else if (rep & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    int val = m->detail_page;
                    int dir = 1;

                    if (rep & PAD_TRIGGER_L) {
                        dir = -1;
                    }
                    val += dir;
                    val += 3;
                    m->detail_page = val % 3;
                    snd_play(SE_SCROLL);
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_B:
                                m->mode[0] = 4;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 6: {
                /* Equipped skill cards: A opens the card list, X takes the card off. */
                CardMenuRow* row = cmenu_rows[mode];
                int k;

                if (rep & PAD_DIR_UP_DOWN) {
                    int val = m->skill_slot;
                    int dir = 1;

                    if (rep & PAD_DIR_UP) {
                        dir = -1;
                    }
                    m->skill_slot = (val + 3 + dir) % 3;
                    snd_play(SE_CURSOR);
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_A:
                                m->mode[0] = 7;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_X:
                                cmenu_equip_skill(m->cur, cmenu_slot_order[m->sel], m->skill_slot, -1);
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_B:
                                m->mode[0] = 3;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 7: {
                /* Skill card list: scroll and equip or use a card (fusion cards transform the monster). */
                CardMenuRow* row = cmenu_rows[mode];
                int k;

                if (rep & (PAD_STICK_UP | PAD_STICK_DOWN)) {
                    int old = m->skill_top;

                    if (rep & PAD_STICK_UP) {
                        int val = old - 0xF;

                        m->skill_top = CARD_MAX0(val);
                    } else {
                        m->skill_top = CARD_MIN(m->skill_top + 0xF, CARD_MAX0(skill_card_count() - 0xF));
                    }
                    if (m->skill_top != old) {
                        snd_play(SE_SCROLL);
                    }
                } else if (rep & (PAD_BUTTON_DOWN | PAD_BUTTON_UP)) {
                    int skill_row_new = m->skill_row;

                    if (rep & PAD_BUTTON_UP) {
                        skill_row_new--;
                    } else {
                        skill_row_new++;
                    }
                    if (skill_row_new < 0) {
                        if (m->skill_top != 0) {
                            m->skill_top -= 1;
                        }
                        skill_row_new = 0;
                    } else if (skill_row_new >= 0xF) {
                        if (m->skill_top < CARD_MAX0(skill_card_count() - 0xF)) {
                            m->skill_top += 1;
                        }
                        skill_row_new = 0xE;
                    }
                    m->skill_row = skill_row_new;
                    snd_play(SE_CURSOR);
                } else {
                    for (k = 0; k < CARD_MENU_ROWS; k++, row++) {
                        if (row->name == NULL || !(trig & row->mask)) {
                            continue;
                        }
                        if (row->enabled) {
                            switch (row->mask) {
                            case PAD_BUTTON_A:
                                cmenu_equip_skill(m->cur, cmenu_slot_order[m->sel], m->skill_slot, m->skill_top + m->skill_row);
                                m->mode[0] = 6;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_X:
                                cmenu_fuse_monster(m->cur, cmenu_slot_order[m->sel], m->skill_top + m->skill_row);
                                snd_play(SE_FUSE);
                                break;
                            case PAD_BUTTON_B:
                                m->mode[0] = 6;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        break;
                    }
                }
                break;
            }
            case 8:
                /* Challenge: set up the next duel. */
                if (debug_duel_setup(m->hint_b3, m->rounds_played) != 0) {
                    battle_intro_reset(1);
                    m->mode[0] = 9;
                } else {
                    m->formations_picked = 0;
                    m->mode[0] = 0;
                    snd_play(SE_ERROR);
                }
                break;
            case 9:
                /* Challenge: play the battle intro, then push the battle scene. */
                if (battle_intro_update() == 0) {
                    m->mode[0] = 10;
                    scene_request_push(SCENE_BATTLE, 0);
                }
                break;
            case 10: {
                /* Challenge: score the battle; after the last round or a loss, enter the ranking and rebuild the
                   menu. */
                int lim = m->hint_b3 ? 10 : 7;
                int idx;

                m->round_points[m->rounds_played] = battle_side_score(0);
                idx = m->rounds_played;
                m->round_points[10] += m->round_points[idx];
                m->rounds_played = idx + 1;
                if (m->rounds_played >= lim || m->side != battle_get_winner()) {
                    if (m->hint_b3) {
                        ArmySlot* as = army_slot_get(m->side, 0);
                        Formation* f = formation_get(m->side, m->cur);
                        RankEntry e;

                        e.monster[0].id = as->monster[0].id;
                        e.monster[0].level = as->monster[0].stats.level;
                        e.monster[1].id = as->monster[1].id;
                        e.monster[1].level = as->monster[1].stats.level;
                        e.monster[2].id = as->monster[2].id;
                        e.monster[2].level = as->monster[2].stats.level;
                        e.marshal_id = f->marshal;
                        e.marshal_level = as->marshal.level;
                        e.score = m->round_points[10];
                        e.unkC = 0;
                        m->rank_place = rank_insert(&e);
                    } else {
                        challenge_roster_init(cmenu_challenge_levels[dbg_var_get(DBG_VAR_CHALLENGE_LEVEL)] | 0x80);
                    }
                    if (m->rounds_played >= lim && m->side == battle_get_winner()) {
                        snd_play(BGM_WIN_A);
                        snd_play(BGM_WIN_B);
                        m->hint_view = 1;
                    }
                    cmenu_preselect_units();
                    cmenu_load_assets();
                    m->setup_pending = 0;
                    m->mode[0] = 11;
                } else {
                    m->mode[0] = 8;
                }
                break;
            }
            case 11:
                /* Challenge results; A or B goes on to the ranking or the formation list. */
                if ((trig & PAD_BUTTON_A) || (trig & PAD_BUTTON_B)) {
                    if (m->hint_b3) {
                        m->mode[0] = 12;
                    } else {
                        m->mode[0] = 0;
                    }
                    snd_play(SE_DECIDE);
                }
                break;
            case 12:
                /* Ranking; A or B returns to the formation list. */
                if ((trig & PAD_BUTTON_A) || (trig & PAD_BUTTON_B)) {
                    m->mode[0] = 0;
                    snd_play(SE_DECIDE);
                }
                break;
            }
            if (m->mode[0] != mode) {
                m->mode[1] = mode;
                m->page_fade = 0;
            }
        }
    }
}

/* Sets the menu's lights: a white ambient light and a white point light at the camera, all other slots off. */
void cmenu_setup_lights(void)
{
    int i;

    i = 0;
    {
        GXColor ambient = { 0xFF, 0xFF, 0xFF, 0xFF };

        light_set_ambient(i++, 4, &ambient);
    }
    {
        GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
        Vec3 pos = { 0.0f, 0.0f, 0.0f };
        HSD_LightPointDesc point = { 0.99f, 1.0f, 0 };

        light_set_point(i++, 0xC, &color, &pos, &point);
    }
    for (; i < 8; i++) {
        light_remove(i);
    }
}

/* Places the camera around the three preview models from cam_pitch and cam_yaw and moves the point light with it. */
void cmenu_update_camera(void)
{
    CardMenu* m = &g_cmenu;
    Mtx rotm;
    Vec rot_copy;
    Vec eye;
    Vec center;
    Vec rot = { 0.0f, 0.0f, 0.0f };

    rot.x = -(3.1415927f * (f32) m->cam_pitch / 32768.0f);
    rot.y = 3.1415927f * (f32) m->cam_yaw / 32768.0f;
    rot_copy = rot;
    {
        Vec off = { 0.0f, 10.0f, 0.0f };

        off.z = 107.89773f;
        eye = off;
    }
    math_centroid(3, (Vec*) cmenu_preview_offsets, &center);
    center.y = 10.0f;
    math_mtx_euler(rotm, &rot_copy);
    PSVECSubtract(&eye, &center, &eye);
    PSMTXMultVec(rotm, &eye, &eye);
    PSVECAdd(&eye, &center, &eye);
    cam_set_eye_interest(0, &eye, &center);
    light_set_position(1, &eye);
}

/* Equips skill card `inv` of the inventory into skill slot `slot` of monster `mon` of a formation, putting the old card
   back. A negative inv only takes the card off. Recomputes the monster's stats; returns 0 when nothing changed. */
int cmenu_equip_skill(int formation, int mon, int slot, int inv)
{
    CardMenu* m = &g_cmenu;
    Formation* f = formation_get(m->side, formation);
    const MarshalDef* def;
    MarshalRec* rec;
    MarshalStats lv;
    const MonsterDef* md;
    MonsterRoster* roster;
    int id;

    if (f == NULL) {
        return 0;
    }
    if (mon < 0 || mon >= 3) {
        return 0;
    }
    if (slot < 0 || slot >= 3) {
        return 0;
    }
    def = marshal_def_get(f->marshal);
    rec = marshal_rec_get(m->side, formation);
    if (rec == NULL || def == NULL) {
        return 0;
    }
    id = f->monster[mon];
    md = monster_def_get(id);
    roster = roster_get(m->side, id);
    if (md == NULL || roster == NULL) {
        return 0;
    }
    if (inv < 0 || inv >= 0x200) {
        if (skill_card_add(roster->skill[slot].id) != 0) {
            roster->skill[slot].id = SKILL_NONE;
            roster->skill[slot].uses = 0;
            skill_cards_sort();
        }
    } else {
        int sid = skill_card_get(inv);
        const SkillDef* sk = skill_def_get(sid);

        if (sk == NULL) {
            return 0;
        }
        if (!(m->skill_seen[sid / 8] & (1 << (sid % 8)))) {
            return 0;
        }
        skill_card_set(inv, roster->skill[slot].id);
        skill_cards_sort();
        roster->skill[slot].id = sid;
        roster->skill[slot].uses = sk->max_uses;
        if (m->skill_top > CARD_MAX0(skill_card_count() - 0xF)) {
            m->skill_top = CARD_MAX0(skill_card_count() - 0xF);
        }
    }
    marshal_stats_build(1, def, rec, &lv);
    stats_compute(1, m->side, def, rec, &lv.level, md, roster, &m->stats[id]);
    cmenu_sort_list();
    return 1;
}

/* Whether skill slot `skill` of a formation's monster holds a card. */
int cmenu_skill_slot_used(int formation, int mon, int skill)
{
    CardMenu* m = &g_cmenu;
    Formation* f = formation_get(m->side, formation);
    MonsterRoster* roster;

    if (f == NULL) {
        return 0;
    }
    if (mon < 0 || mon >= 3) {
        return 0;
    }
    if (skill < 0 || skill >= 3) {
        return 0;
    }
    roster = roster_get(m->side, f->monster[mon]);
    if (roster == NULL) {
        return 0;
    }
    return roster->skill[skill].id < SKILL_COUNT;
}

/* Sum of the ratings of a formation's monsters, the "G" value. */
int cmenu_formation_rating(int formation)
{
    ArmySlot as;
    int sum = 0;
    int i;

    if (army_slot_build(&as, g_cmenu.side, formation, 1) != 0) {
        for (i = 0; i < ARMY_MONSTERS; i++) {
            if (MON_IS_ROSTER(as.monster[i].id)) {
                sum += as.monster[i].stats.rating;
            }
        }
    }
    return sum;
}

/* Marks in CardMenu.skill_seen every skill card that monster `slot` of a formation may use, by level, class, monster,
   fusion rule and trait tier. Returns 0 when the formation cannot be built. */
int cmenu_list_usable_skills(int formation, int slot)
{
    CardMenu* m = &g_cmenu;
    ArmySlot as;
    ArmySlotMonster* mon;
    int tier = -1;
    int i;
    int ok;

    for (i = 0; i < 8; i++) {
        m->skill_seen[i] = 0;
    }
    skill_cards_sort();
    if (army_slot_build(&as, m->side, formation, 1) == 0) {
        return 0;
    }
    mon = &as.monster[slot];
    for (i = 0; i < 3; i++) {
        if (mon->def->trait[i].req_level != 0 && mon->def->trait[i].req_level <= mon->stats.level) {
            switch (mon->def->trait[i].kind) {
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14: {
                int trait_tier = mon->def->trait[i].kind - 0x10;

                if (tier < trait_tier) {
                    tier = trait_tier;
                }
                break;
            }
            }
        }
    }
    for (i = 0; i < SKILL_COUNT; i++) {
        const SkillDef* sk = skill_def_get(i);

        if (sk != NULL && sk->req_level != 0 && sk->req_level <= mon->stats.level) {
            ok = 0;
            switch (sk->category) {
            case 0:
                switch (sk->target_mode) {
                case 0:
                    ok = 1;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    if (mon->def->class_id == sk->target_mode - 1) {
                        ok = 1;
                    }
                    break;
                case 8: {
                    int hi = mon->def->class_id;

                    if (hi == 3 || hi == 1) {
                        ok = 1;
                    }
                    break;
                }
                case 9:
                    if (mon->id == 0xA7 || mon->id == 0xA8 || mon->id == 0xA9) {
                        ok = 1;
                    }
                    break;
                case 10:
                    if (mon->id == 0x67) {
                        ok = 1;
                    }
                    break;
                case 11:
                    if (mon->id == 0x54) {
                        ok = 1;
                    }
                    break;
                }
                break;
            case 1:
                ok = 1;
                break;
            case 2:
                ok = 1;
                break;
            case 3:
                ok = 1;
                break;
            case 4: {
                int rule;

                for (rule = 0; rule < 7; rule++) {
                    if (mon->id == cmenu_fusion_rules[rule][0] && i == cmenu_fusion_rules[rule][1]) {
                        break;
                    }
                }
                if (rule < 7) {
                    if (monster_is_owned(m->side, cmenu_fusion_rules[rule][2]) == 0) {
                        ok = 1;
                    }
                }
                break;
            }
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                if (tier >= sk->category - 5) {
                    ok = 1;
                }
                break;
            }
            if (ok != 0) {
                m->skill_seen[i / 8] |= 1 << (i % 8);
            }
        }
    }
    return 1;
}

/* Whether a formation has a marshal and at least one monster. */
int cmenu_formation_has_monster(int formation)
{
    Formation* f = formation_get(g_cmenu.side, formation);
    int i;

    if (f == NULL || f->marshal >= MARSHAL_COUNT) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (MON_IS_ROSTER(f->monster[i])) {
            break;
        }
    }
    if (i >= 3) {
        return 0;
    }
    return 1;
}

/* Uses fusion card `inv` on monster `slot` of a formation: the monster becomes the rule's result, keeps its experience
   and drops its skill cards. Returns 0 when no rule fits. */
int cmenu_fuse_monster(int formation, int slot, int inv)
{
    CardMenu* m = &g_cmenu;
    Formation* f = formation_get(m->side, formation);
    int skill = skill_card_get(inv);
#ifdef TARGET_PC
    MonId* pm; /* PC: the formation's monster slot itself (16-bit ids) */
#else
    u8* pm;
#endif
    int id;
    MonsterRoster* roster;
    int i;
    int k;

    if (f == NULL) {
        return 0;
    }
    if (skill < 0 || skill >= SKILL_COUNT) {
        return 0;
    }
#ifdef TARGET_PC
    pm = &f->monster[slot];
    id = *pm;
#else
    pm = (u8*) f + slot;
    id = pm[1];
#endif
    roster = roster_get(m->side, id);
    if (roster == NULL) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if (id == cmenu_fusion_rules[i][0] && skill == cmenu_fusion_rules[i][1]) {
            break;
        }
    }
    if (i >= 7) {
        return 0;
    }
    roster_set_formation(m->side, id, ROSTER_UNASSIGNED);
    monster_set_owned(m->side, id, 0);
    for (k = 0; k < 3; k++) {
        if (skill_card_add(roster->skill[k].id) != 0) {
            roster->skill[k].id = SKILL_NONE;
            roster->skill[k].uses = 0;
        }
    }
    id = cmenu_fusion_rules[i][2];
#ifdef TARGET_PC
    *pm = id;
#else
    pm[1] = id;
#endif
    monster_set_owned(m->side, id, 1);
    roster_set_formation(m->side, id, formation);
    roster_grow(roster->exp, monster_def_get(id), roster_get(m->side, id));
    cmenu_load_preview(formation, slot);
    skill_card_set(inv, SKILL_NONE);
    return cmenu_list_usable_skills(formation, slot);
}

/* Makes a formation the current one: computes every monster's stats for its marshal, re-sorts the grid and loads the
   three previews. */
int cmenu_select_formation(int formation)
{
    CardMenu* m = &g_cmenu;
    Formation* f;
    MarshalStats lv;
    MonsterStats* p;
    const MarshalDef* def;
    MarshalRec* rec;
    int i;

    f = formation_get(m->side, formation);
    if (f == NULL) {
        return 0;
    }
    def = marshal_def_get(f->marshal);
    rec = marshal_rec_get(m->side, formation);
    if (rec == NULL || def == NULL) {
        return 0;
    }
    marshal_stats_build(1, def, rec, &lv);
    for (i = 0, p = m->stats; i < ROSTER_CAP; i++, p++) {
        const MonsterDef* md = monster_def_get(i);

        stats_compute(1, m->side, def, rec, &lv.level, md, roster_get(m->side, i), p);
    }
    cmenu_sort_list();
    for (i = 0; i < 3; i++) {
        cmenu_load_preview(formation, i);
    }
    m->rect[2].x = m->sel * 0x57 + 0x1D;
    m->rect[2].y = 0x15A;
    m->rect[2].w = 0x50;
    m->rect[2].h = 0x50;
    m->rect[3].x = 0x16;
    m->rect[3].y = m->skill_slot * 0x1C + 0xFE;
    m->rect[3].w = 0x10C;
    m->rect[3].h = 0x20;
    return 1;
}

/* Loads the 3D model of monster `slot` of a formation into its preview slot, scaled down to fit. */
void cmenu_load_preview(int formation, int slot)
{
    CardMenu* m = &g_cmenu;
    Formation* f = formation_get(m->side, formation);
    f32 scale;
    int model;
    int mslot;

    if (f == NULL || slot < 0 || slot >= 3) {
        return;
    }
    scale = monster_get_radius(f->monster[slot]);
    model = monster_card_number(f->monster[slot]);
    mslot = battle_mon_model_slot(0, slot);
    if (model != model_get_id(mslot)) {
        model_load(mslot, model);
    }
    if (scale > 0.0f) {
        f32 s = 20.0f / scale;
        Vec scale_vec;

        if (s > 1.0f) {
            s = 1.0f;
        }
        scale_vec.z = s;
        scale_vec.y = s;
        scale_vec.x = s;
        model_set_scale(mslot, &scale_vec);
    }
    model_set_pos(mslot, (Vec*) &cmenu_preview_offsets[slot]);
}

/* Sorts the monster grid by the three sort keys. */
void cmenu_sort_list(void)
{
    qsort(g_cmenu.list, CARD_LIST_COUNT, sizeof(MonId), cmenu_cmp_keys);
}

/* qsort comparator: applies each distinct sort key in turn until one tells the monsters apart. */
int cmenu_cmp_keys(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int i;
    int cmp = 0;

    for (i = 0; i < 3; i++) {
        if (i != 0) {
            int j;

            for (j = 0; j < i; j++) {
                if (m->sort_key[i] == m->sort_key[j]) {
                    break;
                }
            }
            if (j < i) {
                continue;
            }
        }
        cmp = cmenu_comparators[m->sort_key[i]](pa, pb);
        if (cmp != 0) {
            break;
        }
    }
    return cmp;
}

/* Sort comparators, one per sort key (cmenu_comparators). By card book number. */
int cmenu_cmp_book(const void* pa, const void* pb)
{
    int id_b = CARD_LIST_ELEM(pb);
    const MonsterDef* da = monster_def_get(CARD_LIST_ELEM(pa));
    const MonsterDef* db = monster_def_get(id_b);
    int ka;
    int kb;

    if (da != NULL) {
        ka = da->book_order;
    } else {
        ka = 0x7FFFFFFF;
    }
    if (db != NULL) {
        kb = db->book_order;
    } else {
        kb = 0x7FFFFFFF;
    }
    if (ka > kb) {
        return 1;
    }
    return ka < kb ? -1 : 0;
}

/* By name order; monsters not seen last. */
int cmenu_cmp_alpha(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    int id_b = CARD_LIST_ELEM(pb);
    const MonsterDef* da = monster_def_get(id_a);
    const MonsterDef* db = monster_def_get(id_b);
    int ok = 0;
    int ka;
    int kb;

    if (monster_is_seen(m->side, id_a) != 0 && da != NULL) {
        ok = 1;
    }
    if (ok != 0) {
        ka = da->alpha_order;
    } else {
        ka = 0x7FFFFFFF;
    }
    ok = 0;
    if (monster_is_seen(m->side, id_b) != 0 && db != NULL) {
        ok = 1;
    }
    if (ok != 0) {
        kb = db->alpha_order;
    } else {
        kb = 0x7FFFFFFF;
    }
    if (ka > kb) {
        return 1;
    }
    return ka < kb ? -1 : 0;
}

/* By class; monsters not seen last. */
int cmenu_cmp_class(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    int id_b = CARD_LIST_ELEM(pb);
    const MonsterDef* da = monster_def_get(id_a);
    const MonsterDef* db = monster_def_get(id_b);
    int ok = 0;
    int ka;
    int kb;

    if (monster_is_seen(m->side, id_a) != 0 && da != NULL) {
        ok = 1;
    }
    if (ok != 0) {
        ka = da->class_id;
    } else {
        ka = 0x7FFFFFFF;
    }
    ok = 0;
    if (monster_is_seen(m->side, id_b) != 0 && db != NULL) {
        ok = 1;
    }
    if (ok != 0) {
        kb = db->class_id;
    } else {
        kb = 0x7FFFFFFF;
    }
    if (ka > kb) {
        return 1;
    }
    return ka < kb ? -1 : 0;
}

/* By level, lowest first; monsters not seen last. */
int cmenu_cmp_level(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    MonsterStats* sa = &m->stats[id_a];
    int id_b = CARD_LIST_ELEM(pb);
    MonsterStats* sb = &m->stats[id_b];
    int ka;
    int kb;

    if (monster_is_seen(m->side, id_a) != 0) {
        ka = sa->level;
    } else {
        ka = 0x7FFFFFFF;
    }
    if (monster_is_seen(m->side, id_b) != 0) {
        kb = sb->level;
    } else {
        kb = 0x7FFFFFFF;
    }
    if (ka > kb) {
        return 1;
    }
    return ka < kb ? -1 : 0;
}

/* By maximum HP, highest first; monsters not seen last. */
int cmenu_cmp_hp(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    MonsterStats* sa = &m->stats[id_a];
    int id_b = CARD_LIST_ELEM(pb);
    MonsterStats* sb = &m->stats[id_b];
    int ka;
    int kb;

    if (monster_is_seen(m->side, id_a) != 0) {
        ka = sa->hp_max;
    } else {
        ka = -1;
    }
    if (monster_is_seen(m->side, id_b) != 0) {
        kb = sb->hp_max;
    } else {
        kb = -1;
    }
    if (ka < kb) {
        return 1;
    }
    return ka > kb ? -1 : 0;
}

/* By ATK, highest first; monsters not seen last. */
int cmenu_cmp_atk(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    MonsterStats* sa = &m->stats[id_a];
    int id_b = CARD_LIST_ELEM(pb);
    MonsterStats* sb = &m->stats[id_b];
    int ka;
    int kb;

    if (monster_is_seen(m->side, id_a) != 0) {
        ka = sa->atk;
    } else {
        ka = -1;
    }
    if (monster_is_seen(m->side, id_b) != 0) {
        kb = sb->atk;
    } else {
        kb = -1;
    }
    if (ka < kb) {
        return 1;
    }
    return ka > kb ? -1 : 0;
}

/* By DEF, highest first; monsters not seen last. */
int cmenu_cmp_def(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    MonsterStats* sa = &m->stats[id_a];
    int id_b = CARD_LIST_ELEM(pb);
    MonsterStats* sb = &m->stats[id_b];
    int ka;
    int kb;

    if (monster_is_seen(m->side, id_a) != 0) {
        ka = sa->def;
    } else {
        ka = -1;
    }
    if (monster_is_seen(m->side, id_b) != 0) {
        kb = sb->def;
    } else {
        kb = -1;
    }
    if (ka < kb) {
        return 1;
    }
    return ka > kb ? -1 : 0;
}

/* By energy, highest first; monsters not seen last. */
int cmenu_cmp_energy(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    MonsterStats* sa = &m->stats[id_a];
    int id_b = CARD_LIST_ELEM(pb);
    MonsterStats* sb = &m->stats[id_b];
    int ka;
    int kb;

    if (monster_is_seen(m->side, id_a) != 0) {
        ka = sa->energy_max;
    } else {
        ka = -1;
    }
    if (monster_is_seen(m->side, id_b) != 0) {
        kb = sb->energy_max;
    } else {
        kb = -1;
    }
    if (ka < kb) {
        return 1;
    }
    return ka > kb ? -1 : 0;
}

/* By how close the affinities are to the current marshal's; monsters not seen last. */
int cmenu_cmp_affinity(const void* pa, const void* pb)
{
    CardMenu* m = &g_cmenu;
    int id_a = CARD_LIST_ELEM(pa);
    MonsterStats* sa;
    int id_b = CARD_LIST_ELEM(pb);
    MonsterStats* sb;
    MarshalRec* ref = marshal_rec_get(m->side, m->cur);
    int key[2];

    sa = &m->stats[id_a];
    sb = &m->stats[id_b];
    if (monster_is_seen(m->side, id_a) != 0) {
        key[0] = CARD_ABS(sa->aff[0] - ref->aff[0]) + CARD_ABS(sa->aff[1] - ref->aff[1]) + CARD_ABS(sa->aff[2] - ref->aff[2]);
    } else {
        key[0] = 0x7FFFFFFF;
    }
    if (monster_is_seen(m->side, id_b) != 0) {
        key[1] = CARD_ABS(sb->aff[0] - ref->aff[0]) + CARD_ABS(sb->aff[1] - ref->aff[1]) + CARD_ABS(sb->aff[2] - ref->aff[2]);
    } else {
        key[1] = 0x7FFFFFFF;
    }
    if (key[0] > key[1]) {
        return 1;
    }
    return key[0] < key[1] ? -1 : 0;
}

/* Draws the preview shadows and lights up the selected monster with the glow. */
void cmenu_draw_3d(void)
{
    CardMenu* m = &g_cmenu;

    if ((!m->rank_mode || !m->setup_pending) && m->mode[0] >= 3 && m->mode[0] < 8) {
        GXColor col = { 0x80, 0x80, 0, 0x80 };
        int i;

        for (i = 0; i < 3; i++) {
            int slot = battle_mon_model_slot(0, i);

            cmenu_draw_preview_shadow(i, cmenu_slot_order[m->sel] == i ? (u32) m->glow / 2 + 0x40 : 0x80);
            model_set_color_b(slot, 4, NULL);
        }
        col.r = col.r * m->glow / 128;
        col.g = col.g * m->glow / 128;
        col.b = col.b * m->glow / 128;
        model_set_color_b(battle_mon_model_slot(0, cmenu_slot_order[m->sel]), 1, &col);
    }
}

/* Draws the ground shadow under preview model `idx`. */
int cmenu_draw_preview_shadow(int idx, u8 alpha)
{
    HudQuad4 q;
    Vec corners[4];
    Vec p;
    f32 depth;
    TplDescriptor* desc;
    TplImage* img;
    u8* list;
    u32 prio;

    desc = asset_get_image(0, 0, 8);
    if (idx < 0 || idx >= 3) {
        return 0;
    }
    if (desc == NULL) {
        return 0;
    }
    img = desc->image;
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.tag = 0x70;
    q.layers = 3;
    q.extra = 0;
    q.vtx_prog_lo = 0xD9D9D9DB;
    q.vtx_prog_hi = 9;
    q.next = 0;
    prim_set_blend_mode((GfxPrim*) &q, 0);
    prim_set_tex((GfxPrim*) &q, (GameTexBuf*) desc, 0, 0, 0, 0, 0);
    prim_set_mtx((GfxPrim*) &q, 1);
    {
        GXColor tint = { 0x80, 0x80, 0x80, 0 };

        tint.a = alpha;
        q.color = tint;
    }
    q.v[0].uv.u = (f32) (idx * 64) / (f32) img->width;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = (f32) ((idx + 1) * 64) / (f32) img->width;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = (f32) ((idx + 1) * 64) / (f32) img->width;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = (f32) (idx * 64) / (f32) img->width;
    q.v[3].uv.v = 1.0f;
    p = cmenu_preview_offsets[idx];
    corners[0] = p;
    corners[1] = p;
    corners[2] = p;
    corners[3] = p;
    corners[0].x -= 10.0f;
    corners[0].z -= 10.0f;
    corners[1].x += 10.0f;
    corners[1].z -= 10.0f;
    corners[2].x += 10.0f;
    corners[2].z += 10.0f;
    corners[3].x -= 10.0f;
    corners[3].z += 10.0f;
    if (math_prim_to_view(corners, NULL, (GfxPrim*) &q, &depth) != 0) {
        list = gfx_group_begin();
        gfx_queue_alpha_update(1, NULL, 0);
        gfx_submit((GfxPrim*) &q, NULL, 0);
        gfx_queue_alpha_update(-1, NULL, 0);
        prio = (u32) (4.0f * depth);
        gfx_group_end((GfxPrim*) list, gfx_get_ot(), prio);
    }
    return 1;
}

/* Draws the menu's 2D layer: background, the deploy total and count, the pages, the text rows and, in ranking mode, the
   battle intro. */
void cmenu_draw_hud(void)
{
    CardMenu* m = &g_cmenu;
    u8 mode;

    if (m->mode[0] != m->mode[1]) {
        int ok = 1;
        int i;

        if (m->mode[0] >= 3 && m->mode[0] < 8) {
            for (i = 0; i < 3; i++) {
                if (model_is_loading(battle_mon_model_slot(0, i)) != 0) {
                    ok = 0;
                    break;
                }
            }
        }
        if (m->mode[0] == 11 && dvd_any_pending() != 0) {
            ok = 0;
        }
        if (ok != 0) {
            int stepped = m->page_fade + 0x10;

            m->page_fade = stepped < 0x80 ? stepped : 0x80;
        }
    }
    if (m->rank_mode && m->setup_pending) {
        battle_intro_draw();
        return;
    }
    gfx_cmd_color_update(1);
    gfx_cmd_alpha_update(1);
    gfx_set_z_mode(3);
    tex_slot_capture(3, 1, 1);
    gfx_set_z_mode(-1);
    gfx_cmd_alpha_update(-1);
    gfx_cmd_color_update(-1);
    cmenu_draw_image(0, 2, 0, 0.0f, 0.0f, -1.0f, -1.0f, 0x40404080);
    mode = m->mode[0];
    if (mode >= 6 || mode == 2 || mode == 5) {
        int stepped = m->summary_fade - 0x10;

        m->summary_fade = stepped > 0 ? stepped : 0;
    } else {
        int stepped = m->summary_fade + 0x10;

        m->summary_fade = stepped < 0x80 ? stepped : 0x80;
    }
    if (!m->rank_mode) {
        u16 codes[0x100];
        GXColor col;
        f32 w;
        GXColor tint = { 0x80, 0x80, 0, 0 };
        int n1;
        int n2;
        int total = 0;
        int count = 0;
        int i;

        tint.a = m->summary_fade;
        col = tint;
        for (i = 0; i < 10; i++) {
            if (m->formations_picked & (1 << i)) {
                total += cmenu_formation_rating(i);
                count++;
            }
        }
        n1 = text_format_codes(0x100, codes, 1, " %dG", total);
        text_measure(n1, codes, &w, NULL, -1.0f, -1.0f, 0.0f);
        text_draw_codes_at(&col, n1, codes, 440.0f - w / 2.0f, 96.0f);
        n2 = text_format_codes(0x100, codes, 1, "%d/%d ", count, m->deploy_max);
        text_measure(n2, codes, &w, NULL, -1.0f, -1.0f, 0.0f);
        n2 += text_get_message(0x100 - n2, &codes[n2], 0x28);
        text_draw_codes_at(&col, n2, codes, 440.0f - w / 2.0f, 128.0f);
    }
    cmenu_draw_views();
    ui_boxes_draw(-1);
    cmenu_draw_text();
    if (m->rank_mode) {
        battle_intro_draw();
    }
}

/* Draws the page windows, cross-fading between the old and the new page. */
void cmenu_draw_views(void)
{
    CardMenu* m = &g_cmenu;
    int rev = 0;
    int two = 0;
    int page = 1;
    u8 mode;
    u8 fade;

    if ((m->mode[0] <= 2 && m->mode[1] <= 2) || (m->mode[0] >= 3 && m->mode[0] < 8 && m->mode[1] >= 3 && m->mode[1] < 8)) {
        if (m->mode[0] < m->mode[1]) {
            rev = 1;
        }
        two = 1;
        page = 0;
    }
    if (m->mode[0] >= 8 || m->mode[1] >= 8) {
        two = 1;
        page = 0;
    }
    while (page >= 0) {
        mode = m->mode[page];
        fade = m->page_fade;
        if (page != 0 || rev != 0) {
            fade = 0x80 - m->page_fade;
            if (rev != 0) {
                mode = m->mode[1];
            }
        }
        switch (mode) {
        case 0:
        case 1:
        case 2:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12: {
            u8 col = fade;
            u8 b1 = fade;
            u8 b2 = 0x80;
            u8 b3 = 0;
            u8 b4 = 0;

            if (two != 0) {
                switch (mode) {
                case 0:
                    b2 = 0x80;
                    b4 = 0x80 - fade;
                    b3 = 0;
                    break;
                case 1:
                    col = 0x80;
                    b1 = 0x80;
                    b3 = 0;
                    b2 = 0x80 - ((fade >> 1) & 0x7F);
                    b4 = 0;
                    break;
                case 2:
                    col = 0x80;
                    b1 = 0x80;
                    b2 = 0x40;
                    b3 = 0;
                    b4 = 0;
                    break;
                case 8:
                    col = 0x80;
                    b1 = 0x80;
                    b2 = 0x80;
                    b3 = 0;
                    b4 = 0;
                    break;
                case 9:
                case 10:
                    col = 0x80;
                    b1 = 0x80;
                    b2 = 0x80;
                    b3 = 0;
                    b4 = 0;
                    break;
                case 11:
                    col = 0;
                    b3 = fade;
                    b1 = 0;
                    b2 = 0x80;
                    b4 = 0;
                    break;
                case 12:
                    b4 = fade;
                    b3 = 0x80 - fade;
                    col = 0;
                    b1 = 0;
                    b2 = 0x80;
                    break;
                }
            }
            cmenu_draw_image_uv(0, 3, 0, col | 0x80808000, 352.0f, 16.0f, -1.0f, -1.0f, 0.0f, 0.0f, 224.0f, 64.0f);
            if (b1 != 0) {
                cmenu_draw_formations(b1, b2);
            }
            if (b3 != 0) {
                cmenu_draw_challenge_scores(b3);
            }
            if (m->hint_b3 && b4 != 0) {
                cmenu_draw_ranking(b4);
            }
            break;
        }
        case 3:
        case 4:
        case 5:
        case 6:
        case 7: {
            u8 col = fade;
            u8 a2 = 0;
            u32 color;
            u8 a1 = fade;
            u8 a3 = 0;
            u8 a4 = 0;

            if (two != 0) {
                switch (mode) {
                case 4:
                    col = 0x80;
                    a2 = fade;
                    a3 = 0;
                    a1 = 0x80 - fade;
                    a4 = 0;
                    break;
                case 5:
                    a3 = fade;
                    a2 = 0x80 - fade;
                    col = 0x80;
                    a1 = 0;
                    a4 = 0;
                    break;
                case 6:
                    a1 = 0x80 - fade;
                    col = 0x80;
                    a2 = 0;
                    a4 = fade;
                    a3 = 0;
                    break;
                case 7:
                    col = 0x80;
                    a2 = 0;
                    a1 = 0;
                    a3 = 0;
                    a4 = 0x80;
                    break;
                }
            }
            color = col | 0x80808000;
            cmenu_draw_image_uv(0, 3, 0, color, 352.0f, 16.0f, -1.0f, -1.0f, 0.0f, 64.0f, 224.0f, 128.0f);
            cmenu_draw_capture(0xD6, 0x40, 0x1E0, 0x168, color);
            cmenu_draw_formation_marshal(m->cur, 0x130, 0x168, 0x88, 0x68, color);
            if (a2 != 0) {
                cmenu_draw_monster_grid(a2);
            }
            if (a1 != 0) {
                cmenu_draw_unit_view(a1);
            }
            if (a3 != 0) {
                cmenu_draw_monster_detail(m->list[m->grid_col + (m->grid_top + m->grid_row) * 3], a3);
            }
            if (a4 != 0) {
                cmenu_draw_skill_help(a4);
                cmenu_draw_equipped_skills(a4);
                cmenu_draw_skill_list(a4);
                cmenu_draw_skill_cursor(a4);
            }
            break;
        }
        }
        page--;
    }
}

/* Draws the challenge results: the team, the points of every round and the total. */
void cmenu_draw_challenge_scores(u8 alpha)
{
    CardMenu* m = &g_cmenu;
    GXColor ca;
    GXColor cb;
    GXColor cc;
    f32 mw;
    f32 mh;
    u16 title[0x100];
    u16 buf[0x100];
    u8 cells[0x100];
    Formation* f;
    ArmySlot* army;
    u32 color;
    f32 sx;
    int n;
    int title_w;
    int n2;
    ArmySlotMonster* mon;
    f32 spacing;
    int i;

    f = formation_get(m->side, m->cur);
    army = army_slot_get(m->side, 0);
    color = alpha | 0x80808000;
    {
        GXColor t1 = { 0x80, 0x80, 0x80, 0 };
        GXColor t2 = { 0, 0, 0x30, 0 };
        GXColor t3 = { 0x80, 0x80, 0, 0 };

        t1.a = alpha;
        t2.a = alpha;
        t3.a = alpha;
        ca = t1;
        cb = t2;
        cc = t3;
    }
    n = text_get_message(0x100, title, 0x64);
    title_w = n * 0x18;
    if (f == NULL || army == NULL) {
        return;
    }
    {
        if (m->hint_view) {
            n2 = text_get_message(0x100, buf, 0x63);
            sx = 24.0f;
            spacing = 0.0f;
            text_measure(n2, buf, &mw, &mh, 24.0f, -1.0f, spacing);
            if (mw > 448.0f) {
                f32 s = 448.0f / mw;

                mw = 448.0f;
                sx *= s;
                spacing *= s;
            }
            text_draw_codes(&cb, n2, buf, 2.0f + (320.0f - mw / 2.0f), 34.0f, sx, -1.0f, spacing);
            text_draw_codes(&ca, n2, buf, 320.0f - mw / 2.0f, 32.0f, sx, -1.0f, spacing);
        }
        ui_draw_frame_alpha(1, 96.0f, 64.0f, 448.0f, 356.0f, alpha);
        text_draw_codes_at(&cc, n, title, (f32) (0x140 - title_w / 2), 72.0f);
        cmenu_draw_line(0xC, 0x6A, 0x64, 0x216, 0x64, color);
        cmenu_draw_formation_marshal(m->cur, 0x68, 0x68, 0x68, 0x50, color);
        n = ui_cells_format(0, 0x100, cells, "%d", army->marshal.level);
        ui_cells_draw(0, &ca, n, cells, (f32) (0xC6 - n * 10), 164.0f, 16.0f, 16.0f, 6.0f);
        for (i = 0; i < ARMY_MONSTERS; i++) {
            mon = &army->monster[cmenu_slot_order[i]];
            if (MON_IS_ROSTER(mon->id)) {
                cmenu_draw_picture_tile(mon->id, 0x78, 0xBC + i * 0x48, 0x48, 0x48, color);
                n = ui_cells_format(0, 0x100, cells, "%d", mon->stats.level);
                ui_cells_draw(0, &ca, n, cells, (f32) (0xB6 - n * 10), (f32) (0xF0 + i * 0x48), 16.0f, 16.0f, 6.0f);
            } else {
                ui_draw_frame(2, &ca, 120.0f, (f32) (0xBC + i * 0x48), 72.0f, 72.0f);
            }
        }
        for (i = 0; i < m->rounds_played; i++) {
            cmenu_draw_score_row(0x60, 0x40, i, i, alpha);
        }
        color = alpha | 0x80808000;
        cmenu_draw_line(0xC, 0xD6, 0x180, 0x216, 0x180, color);
        cmenu_draw_score_row(0x60, 0x44, 0xA, 0xA, alpha);
    }
}

/* Draws one score row of the challenge results; kind 10 is the total. */
void cmenu_draw_score_row(int x, int y, int row, int kind, u8 alpha)
{
    CardMenu* m = &g_cmenu;
    u8 cells[0x100];
    u16 buf[0x100];
    f32 sx;
    f32 spacing;
    f32 w;
    int n;
    int len;

    n = ui_cells_format(0, 0x100, cells, "%10u", m->round_points[kind]);
    sx = 24.0f;
    spacing = 0.0f;
    w = (f32) n * sx + spacing;
    if (w > 172.0f) {
        f32 s = 172.0f / w;

        sx *= s;
        spacing *= s;
    }
    if (kind == 10) {
        text_draw_msg_alpha_at(alpha, 0x65, (f32) (x + 0x80), (f32) (y + 0x26 + row * 0x1C));
    } else {
        len = text_get_message(0x100, buf, 0x66);
        len += text_format_codes(0x100 - len, &buf[len], 1, "%2d", row + 1);
        text_draw_codes_alpha_at(alpha, len, buf, (f32) (x + 0x80), (f32) (y + 0x28 + row * 0x1C));
    }
    ui_cells_draw_alpha(0, alpha, n, cells, (f32) (x + 0x104), (f32) (y + 0x28 + row * 0x1C), sx, -1.0f, spacing);
}

/* Draws the ranking table: each entry's marshal, monsters with levels and score. */
void cmenu_draw_ranking(u8 alpha)
{
    GXColor c1;
    GXColor c2;
    u8 cells[0x100];
    u16 buf[0x100];
    RankEntry* e;
    RankMonster* em;
    u32 color;
    f32 sx;
    f32 spacing;
    f32 w;
    int n;
    int i;
    int j;
    int x;
    int y;
    int x2;

    color = alpha | 0x80808000;
    {
        GXColor t1 = { 0x80, 0x80, 0x80, 0 };
        GXColor t2 = { 0x80, 0x80, 0, 0 };

        t1.a = alpha;
        t2.a = alpha;
        c1 = t1;
        c2 = t2;
    }
    n = text_get_message(0x100, buf, 0x67);
    sx = 24.0f;
    spacing = 0.0f;
    ui_draw_frame_alpha(1, 16.0f, 16.0f, 608.0f, 448.0f, alpha);
    w = (f32) n * sx + spacing;
    text_draw_codes_at(&c2, n, buf, 320.0f - w / 2.0f, 24.0f);
    cmenu_draw_line(0xC, 0x1A, 0x34, 0x266, 0x34, color);
    for (i = 0; i < RANK_ENTRIES; i++) {
        e = rank_get(i);
        if (e != NULL && e->marshal_id < MARSHAL_COUNT) {
            cmenu_draw_marshal_tile(e->marshal_id, 0x18, 0x38 + i * 0x50, 0x68, 0x50, color);
            n = ui_cells_format(0, 0x100, cells, "%d", e->marshal_level);
            ui_cells_draw(0, &c1, n, cells, (f32) (0x76 - n * 10), (f32) (0x74 + i * 0x50), 16.0f, 16.0f, 6.0f);
            for (j = 0; j < ARMY_MONSTERS; j++) {
                em = &e->monster[cmenu_slot_order[j]];
                if (MON_IS_ROSTER(em->id)) {
                    cmenu_draw_picture_tile(em->id, 0x80 + j * 0x50, 0x38 + i * 0x50, 0x50, 0x50, color);
                    n = ui_cells_format(0, 0x100, cells, "%d", em->level);
                    ui_cells_draw(0, &c1, n, cells, (f32) ((j + 1) * 0x50 + 0x76 - n * 10), (f32) ((i + 1) * 0x50 + 0x24), 16.0f,
                                16.0f, 6.0f);
                } else {
                    ui_draw_frame(2, &c1, (f32) (0x80 + j * 0x50), (f32) (0x38 + i * 0x50), 80.0f, 80.0f);
                }
            }
            n = ui_cells_format(0, 0x100, cells, "%10u", e->score);
            w = (f32) n * (sx - spacing) + spacing;
            if (w > 240.0f) {
                f32 s = 240.0f / w;

                sx *= s;
                spacing *= s;
            }
            ui_cells_draw(0, &c1, n, cells, 384.0f, (f32) (0x60 + i * 0x50) - 32.0f, sx, 64.0f, spacing);
        }
    }
}

/* Draws the formation tiles and the status window of the current formation, with the info window in the unit view. */
void cmenu_draw_formations(u8 alpha, u8 gray)
{
    CardMenu* m = &g_cmenu;
    ArmySlot slot;
    s32 name;
    s32 desc;
    GXColor col;
    u32 dim_color;
    u32 base;
    u32 sel_color;
    u32 color2;
    int i;
    int bit;
    u32 rgba;
    int x;
    int y;
    int w;
    int h;
    int sel;

    base = (gray << 24) | (gray << 16) | (gray << 8) | alpha;
    name = -1;
    desc = -1;
    sel_color = alpha | 0x80808000;
    color2 = alpha | 0x808000;
    dim_color = alpha | 0x40404000;
    for (i = 0; i < 10; i++) {
        bit = 1 << i;
        rgba = m->cur == i ? sel_color : base;
        x = (i / 5) * 0x48 + 0x130;
        y = (i % 5) * 0x38 + 0xB8;
        if (!(m->formations_present & bit)) {
            rgba = dim_color;
        }
        cmenu_draw_formation_marshal(i, x, y, 0x48, 0x38, rgba);
        if (m->formations_picked & bit) {
            GXColor tint = { 0, 0, 0, 0 };

            tint.r = rgba >> 24;
            tint.g = rgba >> 16;
            tint.b = rgba >> 8;
            tint.a = rgba;
            col = tint;
            if (m->formations_fielded & bit) {
                col.b = 0;
                col.g = 0;
            }
            ui_num_printf(0, &col, "GO", (f32) (x + 0x14), (f32) (y + 0x24), 16.0f, 16.0f, 0.0f);
        }
    }
    if (army_slot_build(&slot, m->side, m->cur, 1) != 0) {
        if (m->unit_view) {
            sel = cmenu_slot_order[m->sel];
        } else {
            sel = 3;
        }
        hud_draw_unit_panel(&slot, 0x10, 0x10, sel, m->detail_page, alpha);
        if (m->unit_view) {
            cmenu_monster_msgs(&slot.monster[sel], m->detail_page, m->skill_slot, &name, &desc);
            if (name >= 0 && desc >= 0 && m->mode[0] == 2) {
                int stepped = m->info_fade + 0x10;

                m->info_fade = stepped < 0x80 ? stepped : 0x80;
            } else {
                int stepped = m->info_fade - 0x10;

                m->info_fade = stepped > 0 ? stepped : 0;
            }
            if (m->info_fade != 0) {
                cmenu_draw_info_window(m->detail_page, m->skill_slot, name, desc, m->info_fade);
            }
            if (m->mode[0] == 2) {
                hud_draw_tile_cursor(0, 0x18, 0x102, 0x18, 0x50, alpha);
            } else {
                hud_draw_tile_cursor(1, 0x1D, 0x15A, 0xFE, 0x50, alpha);
            }
        }
    }
    if (ui_box_moving(0) == 0) {
        w = 0x48;
        h = 0x38;
        x = (m->cur / 5) * 0x48 + 0x130;
        y = (m->cur % 5) * 0x38 + 0xB8;
        if (m->mode[0] == 1) {
            y = 0x15A;
            h = 0x50;
            w = 0x50;
            x = m->sel * 0x57 + 0x1D;
        } else if (m->mode[0] == 2) {
            x = 0x16;
            w = 0x10C;
            h = 0x20;
            y = m->skill_slot * 0x1C + 0xFE;
        }
        ui_box_queue_now(0, m->rect[0].x + 2, m->rect[0].y + 2, m->rect[0].w - 4, m->rect[0].h - 4, x + 2, y + 2, w - 4, h - 4,
                    color2);
        m->rect[0].x = x;
        m->rect[0].y = y;
        m->rect[0].w = w;
        m->rect[0].h = h;
    }
}

/* Draws the monster grid window: the marshal, the sort key header, the selected monster's name, the visible rows and
   the scroll bar. */
void cmenu_draw_monster_grid(u8 alpha)
{
    CardMenu* m = &g_cmenu;
    GXColor c1;
    GXColor c2;
    GXColor c3;
    f32 mw;
    f32 mh;
    f32 mw2;
    f32 mh2;
    GXColor col;
    GXColor t1 = { 0, 0, 0x30, 0 };
    u32 color;
    GXColor t2 = { 0x20, 0x20, 0x20, 0 };
    GXColor t3 = { 0x80, 0x80, 0x80, 0 };
    static const u8 stat_icon[9] = { 0x3D, 0x3E, 0x0B, 0x3F, 0x34, 0x36, 0x37, 0x38, 0x49 };
    u16 buf1[0x100];
    u16 buf2[0x100];
    u32 color2;
    Formation* f;
    MarshalRec* rec;
    u32 alpha_bits;
    int n;
    f32 frac;
    int held;
    int id;
    int i;
    int px;
    int thumb;
    int py;
    int idx;
    u32 col_sel;
    u32 col_dim;

    t1.a = alpha;
    t2.a = alpha;
    t3.a = alpha;
    c1 = t1;
    c2 = t2;
    c3 = t3;
    ui_draw_frame_alpha(1, 16.0f, 16.0f, 280.0f, 448.0f, alpha);
    if (marshal_is_unlocked(m->side, m->cur) != 0) {
        f = formation_get(m->side, m->cur);
        if (f != NULL && f->marshal < MARSHAL_COUNT) {
            f32 sx;
            f32 spacing;

            n = text_get_message(0x100, buf1, f->marshal + 0x172);
            sx = mh = 24.0f;
            spacing = 0.0f;
            mw = (f32) (n * 0x14 + 4);
            text_measure(n, buf1, &mw, &mh, 24.0f, -1.0f, spacing);
            if (mw > 260.0f) {
                f32 s = 260.0f / mw;

                mw = 260.0f;
                sx *= s;
                spacing *= s;
            }
            text_draw_codes(&c1, n, buf1, 2.0f + (156.0f - mw / 2.0f), 26.0f, sx, -1.0f, spacing);
            text_draw_codes(&c3, n, buf1, 156.0f - mw / 2.0f, 24.0f, sx, -1.0f, spacing);
        }
    }
    alpha_bits = alpha;
    color = alpha_bits | 0x80808000;
    cmenu_draw_line(0xC, 0x1A, 0x34, 0x11E, 0x34, color);
    rec = marshal_rec_get(m->side, m->cur);
    col_sel = color;
    col_dim = alpha_bits | 0x20202000;
    held = game_pad_query(0, PAD_Q_HELD, PAD_BUTTON_X) != 0;
    if (rec != NULL) {
        col_sel = alpha_bits | ((rec->aff[0] << 24) | (rec->aff[1] << 16) | (rec->aff[2] << 8));
        col_dim = alpha_bits | (((u32) rec->aff[0] >> 2 << 24) | ((u32) rec->aff[1] >> 2 << 16) | ((u32) rec->aff[2] >> 2 << 8));
    }
    ui_draw_icon_alpha(5, 42.0f, 68.0f, 32.0f, 32.0f, alpha);
    for (i = 0; i < 9; i++) {
        if (i == 8) {
            cmenu_draw_image(0, 0, 9, (f32) (0x3E + i * 0x15), 58.0f, 21.0f, 21.0f, m->sort_key[held] == i ? col_sel : col_dim);
        } else {
            GXColor* cp = m->sort_key[held] == i ? &c3 : &c2;

            ui_draw_icon(stat_icon[i], cp, (f32) (0x48 + i * 0x15), 68.0f, 21.0f, 21.0f);
        }
    }
    ui_draw_icon_alpha(6, 270.0f, 68.0f, 32.0f, 32.0f, alpha);
    cmenu_draw_line(0xC, 0x1A, 0x54, 0x11E, 0x54, color);
    idx = m->grid_col + (m->grid_top + m->grid_row) * 3;
    id = m->list[idx];
    if (monster_is_seen(m->side, id) != 0) {
        f32 sx;
        f32 spacing;

        n = text_get_message(0x100, buf2, MON_MSG(id, id + 0xB7));
        sx = mh2 = 24.0f;
        spacing = 0.0f;
        mw2 = (f32) (n * 0x14 + 4);
        text_measure(n, buf2, &mw2, &mh2, 24.0f, -1.0f, spacing);
        if (mw2 > 260.0f) {
            f32 s = 260.0f / mw2;

            mw2 = 260.0f;
            sx *= s;
            spacing *= s;
        }
        text_draw_codes(&c1, n, buf2, 2.0f + (156.0f - mw2 / 2.0f), 90.0f, sx, -1.0f, spacing);
        text_draw_codes(&c3, n, buf2, 156.0f - mw2 / 2.0f, 88.0f, sx, -1.0f, spacing);
    }
    cmenu_draw_line(0xC, 0x1A, 0x74, 0x11E, 0x74, color);
    for (i = 0; i < 12; i++) {
        idx = i + m->grid_top * 3;
        px = (i % 3) * 0x57 + 0x1D;
        py = (i / 3) * 0x50 + 0x78;
        if (idx < CARD_LIST_COUNT) {
            cmenu_draw_roster_tile(m->list[idx], px, py, 0x50, 0x50, color);
            cmenu_draw_monster_card_known(m->list[idx], px, py, color);
        }
    }
    color2 = alpha_bits | 0x808000;
    frac = (f32) m->grid_top / CARD_GRID_LAST_F;
    thumb = (int) (222.0f * frac);
    {
        GXColor tinted = { 0, 0x80, 0x80, 0 };

        tinted.a = alpha;
        col = tinted;
    }
    cmenu_fill_rect(thumb + 0x21, 0x1BC, 0x18, 8, color2);
    ui_draw_frame(2, &col, (f32) (thumb + 0x1D), 440.0f, 32.0f, -1.0f);
    ui_draw_frame_alpha(2, 29.0f, 440.0f, 254.0f, -1.0f, alpha);
    if (ui_box_moving(0) == 0) {
        px = m->grid_col * 0x57 + 0x1D;
        py = m->grid_row * 0x50 + 0x78;
        ui_box_queue_now(0, m->rect[1].x + 2, m->rect[1].y + 2, m->rect[1].w - 4, m->rect[1].h - 4, px + 2, py + 2, 0x4C, 0x4C,
                    color2);
        m->rect[1].x = px;
        m->rect[1].y = py;
        m->rect[1].w = 0x50;
        m->rect[1].h = 0x50;
    }
}

/* Draws the equipped skill cards of the selected monster. */
void cmenu_draw_equipped_skills(u8 alpha)
{
    CardMenu* m = &g_cmenu;
    GXColor ca;
    GXColor cb;
    f32 mw;
    f32 mh;
    int k;
    Formation* f;
    MonsterRoster* roster;
    u16 buf[0x100];
    f32 sx;
    f32 spacing;
    u32 color;
    int i;
    int j;
    int n;
    int id;

    f = formation_get(m->side, m->cur);
    {
        GXColor tc1 = { 0, 0, 0x30, 0 };
        GXColor tc2 = { 0x80, 0x80, 0x80, 0 };

        tc1.a = alpha;
        tc2.a = alpha;
        ca = tc1;
        cb = tc2;
    }
    k = cmenu_slot_order[m->sel];
    if (f != NULL) {
        roster = roster_get(m->side, f->monster[k]);
        if (roster != NULL) {
            static const u8 icons[3] = { 0, 3, 2 };

            for (j = 0; j < 3; j++) {
                ui_draw_icon_alpha(icons[j], 444.0f, (f32) (0x9D + j * 0x1B), 32.0f, 32.0f, (alpha >> 1) & 0x7F);
            }
            ui_draw_frame_alpha(1, 304.0f, 96.0f, 280.0f, 136.0f, alpha);
            id = f->monster[cmenu_slot_order[m->sel]];
            if (MON_IS_ROSTER(id)) {
                n = text_get_message(0x100, buf, MON_MSG(id, id + 0xB7));
                sx = mh = 24.0f;
                spacing = 0.0f;

                mw = (f32) (n * 0x14 + 4);
                text_measure(n, buf, &mw, &mh, 24.0f, -1.0f, spacing);
                if (mw > 260.0f) {
                    f32 s = 260.0f / mw;

                    mw = 260.0f;
                    sx *= s;
                    spacing *= s;
                }
                text_draw_codes(&ca, n, buf, 2.0f + (444.0f - mw / 2.0f), 106.0f, sx, -1.0f, spacing);
                text_draw_codes(&cb, n, buf, 444.0f - mw / 2.0f, 104.0f, sx, -1.0f, spacing);
            }
            color = (u8) alpha | 0x80808000;
            cmenu_draw_line(0xC, 0x13A, 0x84, 0x23E, 0x84, color);
            for (i = 0; i < ARMY_MONSTERS; i++) {
                cmenu_draw_skill(roster->skill[i].id, 0x13D, 0x8D + i * 0x1B, 0x18, 0x18, color, 1);
            }
        }
    }
}

/* Draws the visible page of the skill card list; cards the monster cannot use are dimmed. */
void cmenu_draw_skill_list(u8 alpha)
{
    CardMenu* m = &g_cmenu;
    int i;
    int skill;
    int thumb;
    f32 frac;
    u32 color;
    GXColor col;

    ui_draw_frame_alpha(1, 16.0f, 16.0f, 280.0f, 448.0f, alpha);
    for (i = 0; i < 15; i++) {
        skill = skill_card_get(m->skill_top + i);
        color = alpha | 0x80808000;
        if (!(m->skill_seen[skill / 8] & (1 << (skill % 8)))) {
            color = alpha | 0x20202000;
        }
        cmenu_draw_skill(skill, 0x1D, 0x1D + i * 0x1B, 0x18, 0x18, color, 1);
    }
    if (MAX(skill_card_count() - 15, 0) != 0) {
        frac = (f32) m->skill_top / (f32) MAX(skill_card_count() - 15, 0);
    } else {
        frac = 0.0f;
    }
    {
        GXColor tinted = { 0, 0x80, 0x80, 0 };

        tinted.a = alpha;
        col = tinted;
    }
    thumb = (int) (222.0f * frac);
    cmenu_fill_rect(thumb + 0x21, 0x1BC, 0x18, 8, alpha | 0x808000);
    ui_draw_frame(2, &col, (f32) (thumb + 0x1D), 440.0f, 32.0f, -1.0f);
    ui_draw_frame_alpha(2, 29.0f, 440.0f, 254.0f, -1.0f, alpha);
}

/* Draws the help text of the selected skill card. */
void cmenu_draw_skill_help(u8 alpha)
{
    CardMenu* m = &g_cmenu;
    int id = 0xFF;
    Formation* f;
    MonsterRoster* roster;

    if (m->mode[0] == 6) {
        f = formation_get(m->side, m->cur);
        if (f != NULL && f->marshal < MARSHAL_COUNT) {
            roster = roster_get(m->side, f->monster[cmenu_slot_order[m->sel]]);
            if (roster != NULL) {
                id = roster->skill[m->skill_slot].id;
            }
        }
    } else {
        id = skill_card_get(m->skill_top + m->skill_row);
    }
    ui_draw_frame_alpha(1, 304.0f, 232.0f, 280.0f, 128.0f, alpha);
    if (id < 0 || id >= SKILL_COUNT) {
        return;
    }
    cmenu_draw_msg_wrapped(0x18, id + 0x819, alpha | 0x60606000, alpha | 0x3000, 312.0f, 240.0f, 22.0f, 22.0f, 0.0f, 260.0f,
                110.0f);
}

int cmenu_draw_msg_wrapped(int max_cols, int msg, u32 color, u32 shadow, f32 x, f32 y, f32 sx, f32 sy, f32 spacing, f32 max_w,
                f32 max_h)
{
    int lens[10];
    u16 kin[0x100];
    u16 text[0x100];
    u16 bufs[10][0x100];
    int n_kin;
    int n_text;
    int nk;
    u16* bp;
    int* lp;
    int newline;
    int space;
    int* lenp;
    u16* bufp;
    int cur;
    int lines;
    int idx;
    int i;
    int j;
    int brk;
    int wlen;
    int count;
    u16 code;
    f32 h;

    newline = text_newline_code() & 0xFFFF;
    space = text_space_code() & 0xFFFF;
    n_kin = text_get_message(0x100, kin, 4);
    n_text = text_get_message(0x100, text, msg);
    cur = 0;
    lines = 0;
    nk = n_kin + text_format_codes(0x100 - n_kin, &kin[n_kin], 1, "!?");
    lp = lens;
    bp = bufs[0];
    lenp = lp;
    bufp = bp;
    idx = 0;
    while (idx < n_text) {

        brk = 0;
        wlen = 0;
        if (newline == (text[idx] & 0x1FFF)) {
            brk = 1;
        } else {
            for (j = idx; j < n_text; j++, wlen++) {
                code = text[j] & 0x1FFF;
                if (newline == code || space == code) {
                    break;
                }
            }
            if (cur + wlen > max_cols) {
                for (i = 0; i < nk; i++) {
                    if (text[idx] == (kin[i] & 0x1FFF)) {
                        text[idx] = kin[i];
                        break;
                    }
                }
                if (i >= nk) {
                    brk = 1;
                }
            }
        }
        if (brk) {
            lines++;
            *lenp = cur;
            cur = 0;
            lenp++;
            bufp += 0x100;

            if (lines >= 10) {
                break;
            }
        }
        count = wlen > 1 ? wlen : 1;
        for (j = 0; j < count; j++, idx++) {
            code = text[idx];
            if (newline != (code & 0x1FFF)) {
                bufp[cur++] = code;
            }
        }
    }
    if (lines < 10) {
        lens[lines] = cur;
        lines++;
    }
    h = sy * (f32) lines;
    if (h > max_h) {
        sy *= max_h / h;
    }
    for (i = 0; i < lines; bp += 0x100, lp++, i++) {
        cmenu_draw_codes_fit(*lp, bp, color, shadow, x, sy * (f32) i + y, sx, sy, spacing, max_w, max_h);
    }
    return 1;
}

int cmenu_draw_codes_fit(int count, u16* codes, u32 color, u32 shadow, f32 x, f32 y, f32 sx, f32 sy, f32 spacing, f32 max_w,
                f32 max_h)
{
    GXColor c1;
    GXColor c2;
    f32 mw;
    f32 mh;

    {
        GXColor t1 = { 0, 0, 0, 0 };
        t1.r = color >> 24;
        t1.g = color >> 16;
        t1.b = color >> 8;
        t1.a = color;
        c1 = t1;
    }
    {
        GXColor t2 = { 0, 0, 0, 0 };
        t2.r = shadow >> 24;
        t2.g = shadow >> 16;
        t2.b = shadow >> 8;
        t2.a = shadow;
        c2 = t2;
    }
    if (count == 0 || codes == NULL) {
        return 0;
    }
    text_measure(count, codes, &mw, &mh, sx, sy, spacing);
    if (mw > max_w) {
        sx *= max_w / mw;
    }
    if (mh > max_h) {
        sy *= max_h / mh;
    }
    text_draw_codes(&c2, count, codes, 2.0f + x, 2.0f + y, sx, sy, spacing);
    text_draw_codes(&c1, count, codes, x, y, sx, sy, spacing);
    return 1;
}

/* Draws the dashed cursor on the equipped cards and moves the selection box. */
void cmenu_draw_skill_cursor(u8 alpha)
{
    CardMenu* m = &g_cmenu;
    u32 color = alpha | 0x808000;
    int x = 0x13D;
    int y;

    y = m->skill_slot * 0x1B + 0x8D;
    if (m->page_fade < 0x80 || m->mode[0] == 7) {
        ui_draw_dashed_rect(0x13B, y - 2, 0x102, 0x1F, color);
    }
    if (ui_box_moving(0) == 0) {
        if (m->mode[0] == 7) {
            x = 0x1D;
            y = m->skill_row * 0x1B + 0x1D;
        }
        ui_box_queue_now(0, m->rect[4].x - 2, m->rect[4].y - 2, m->rect[4].w + 4, m->rect[4].h + 4, x - 2, y - 2, 0x102, 0x1F,
                    color);
        m->rect[4].x = x;
        m->rect[4].y = y;
        m->rect[4].w = 0xFE;
        m->rect[4].h = 0x1B;
    }
}

/* Draws a skill card's icon and name, with its uses when with_uses is set. */
int cmenu_draw_skill(int skill, int x, int y, int w, int h, u32 color, int with_uses)
{
    static const u8 category_icon[10] = { 0x36, 0x41, 0x41, 0x41, 0x42, 0x43, 0x43, 0x43, 0x43, 0x43 };
    GXColor tint;
    GXColor c2;
    const SkillDef* def;
    u16 buf[0x100];
    f32 sx;
    f32 spacing;
    int n;
    int len;
    int x2;
    int avail;
    f32 mw;
    f32 mh;

    {
        GXColor t1 = { 0, 0, 0, 0 };
        t1.r = color >> 24;
        t1.g = color >> 16;
        t1.b = color >> 8;
        t1.a = color;
        tint = t1;
    }
    {
        GXColor t2 = { 0, 0, 0, 0 };
        t2.r = tint.r * 128 / 128;
        t2.g = tint.g * 128 / 128;
        t2.a = tint.a * 128 / 128;
        c2 = t2;
    }
    def = skill_def_get(skill);
    spacing = 0.0f;
    sx = (f32) w;
    if (def == NULL) {
        return 0;
    }
    ui_draw_icon(category_icon[def->category], &tint, (f32) (x + w / 2), (f32) (y + h / 2), (f32) w, (f32) h);
    x2 = w;
    if (with_uses != 0) {
        if (def->max_uses != 0) {
            n = text_format_codes(0x100, buf, 0, "%d", def->max_uses);
        } else {
            n = text_format_codes(0x100, buf, 0, "\x81\x7C");
        }
        text_draw_codes(&c2, n, buf, (f32) (x + w + 4), (f32) y, (f32) w, (f32) h, 0.0f);
        x2 += w * n;
    }
    len = text_get_message(0x100, buf, skill + 0x552);
    text_measure(len, buf, &mw, &mh, sx, -1.0f, 0.0f);
    avail = 0x100 - x2;
    if (mw > (f32) avail) {
        f32 scale = (f32) avail / mw;

        sx *= scale;
        spacing *= scale;
        mw = (f32) avail;
    }
    text_draw_codes(&tint, len, buf, (f32) (x + x2), (f32) y, sx, (f32) h, spacing);
    return 1;
}

/* Draws the status window of the current formation's selected monster. */
void cmenu_draw_unit_view(u8 alpha)
{
    CardMenu* m = &g_cmenu;
    ArmySlot army;
    int x2;

    if (army_slot_build(&army, m->side, m->cur, 1) != 0) {
        hud_draw_unit_panel(&army, 0x10, 0x10, cmenu_slot_order[m->sel], m->detail_page, alpha);
        hud_draw_tile_cursor(1, 0x1D, 0x15A, 0xFE, 0x50, alpha);
    }
    if (ui_box_moving(0) == 0) {
        x2 = m->sel * 0x57 + 0x1D;
        ui_box_queue_now(0, m->rect[2].x + 2, m->rect[2].y + 2, m->rect[2].w - 4, m->rect[2].h - 4, x2 + 2, 0x15C, 0x4C, 0x4C,
                    alpha | 0x808000);
        m->rect[2].x = x2;
        m->rect[2].y = 0x15A;
        m->rect[2].w = 0x50;
        m->rect[2].h = 0x50;
    }
}

/* Draws the status window of monster `id` from the grid and its info window. */
void cmenu_draw_monster_detail(int id, u8 alpha)
{
    CardMenu* m = &g_cmenu;
    ArmySlot army;
    ArmySlotMonster* mon;
    s32 name;
    Formation* f;
    ArmySlotMonster* p;
    int y2;
    s32 desc;
    int i;

    f = formation_get(m->side, m->cur);
    mon = army.monster;

    name = -1;
    desc = -1;
    if (f != NULL) {
        army.id = (m->side << 4) | m->cur;
        army.marshal_def = marshal_def_get(f->marshal);
        army.marshal_rec = marshal_rec_get(m->side, m->cur);
        marshal_stats_build(1, army.marshal_def, army.marshal_rec, &army.marshal);
        mon->def = monster_def_get(id);
        mon->roster = roster_get(m->side, id);
        stats_compute(1, m->side, army.marshal_def, army.marshal_rec, &army.marshal.level, mon->def, mon->roster, &mon->stats);
        mon->id = id;
        p = mon + 1;
        for (i = 1; i < ARMY_MONSTERS; i++, p++) {
            p->def = NULL;
            p->roster = NULL;
            game_memset(&p->stats, 0, sizeof(MonsterStats));
            p->id = MONSTER_NONE;
        }

        hud_draw_unit_panel(&army, 0x10, 0x10, 0, m->detail_page, alpha);
        cmenu_monster_msgs(mon, m->detail_page, m->skill_slot, &name, &desc);
        if (name >= 0 && desc >= 0 && m->mode[0] == 5) {
            int stepped = m->info_fade + 0x10;

            m->info_fade = stepped < 0x80 ? stepped : 0x80;
        } else {
            int stepped = m->info_fade - 0x10;

            m->info_fade = stepped > 0 ? stepped : 0;
        }
        if (m->info_fade != 0) {
            cmenu_draw_info_window(m->detail_page, m->skill_slot, name, desc, m->info_fade);
        }
        hud_draw_tile_cursor(0, 0x18, 0x102, 0x18, 0x50, alpha);
        if (ui_box_moving(0) == 0) {
            y2 = m->skill_slot * 0x1C + 0xFE;
            ui_box_queue_now(0, m->rect[3].x + 2, m->rect[3].y + 2, m->rect[3].w - 4, m->rect[3].h - 4, 0x18, y2 + 2, 0x108, 0x1C,
                        alpha | 0x808000);
            m->rect[3].x = 0x16;
            m->rect[3].y = y2;
            m->rect[3].w = 0x10C;
            m->rect[3].h = 0x20;
        }
    }
}

/* Draws a grid cell's sort value, only for monsters owned or seen. */
int cmenu_draw_monster_card_known(int id, int x, int y, u32 color)
{
    CardMenu* m = &g_cmenu;
    int held = game_pad_query(0, PAD_Q_HELD, PAD_BUTTON_X) ? 1 : 0;

    if (monster_is_owned(m->side, id) == 0 && monster_is_seen(m->side, id) == 0) {
        return 0;
    }
    return cmenu_draw_monster_card(id, held, x, y, 0x50, 0x50, color);
}

/* Draws the value of sort key `page` in a grid cell. */
int cmenu_draw_monster_card(int id, int page, int x, int y, int w, int h, u32 color)
{
    CardMenu* m = &g_cmenu;
    u8 cells[0x100];
    GXColor col;
    GXColor rgba = { 0, 0, 0, 0 };
    int n = 0;
    const MonsterDef* def;

    rgba.r = color >> 24;
    rgba.g = color >> 16;
    rgba.b = color >> 8;
    rgba.a = color;
    col = rgba;
    switch (m->sort_key[page]) {
    case 0:
        def = monster_def_get(id);
        if (def != NULL) {
            n = ui_cells_format(0, 0x100, cells, "%d", def->book_order);
        }
        break;
    case 1:
        def = monster_def_get(id);
        if (def != NULL) {
            n = ui_cells_format(0, 0x100, cells, "%d", def->alpha_order);
        }
        break;
    case 2:
        def = monster_def_get(id);
        if (def != NULL) {
            ui_draw_icon(def->class_id + 0xB, &col, (f32) (x + 0x44), (f32) (y + 0x44), 16.0f, 16.0f);
        }
        break;
    case 3:
        n = ui_cells_format(0, 0x100, cells, "%d", m->stats[id].level);
        break;
    case 4:
        n = ui_cells_format(0, 0x100, cells, "%d", *(u16*) ((u8*) m + id * 0x1A + 8));

        break;
    case 5:
        n = ui_cells_format(0, 0x100, cells, "%d", *(u16*) ((u8*) m + id * 0x1A + 0xA));

        break;
    case 6:
        n = ui_cells_format(0, 0x100, cells, "%d", *(u16*) ((u8*) m + id * 0x1A + 0xC));
        break;
    case 7:
        n = ui_cells_format(0, 0x100, cells, "%d", m->stats[id].energy_max);
        break;
    case 8: {
        MonsterStats* st = &m->stats[id];

        cmenu_draw_image(0, 0, 9, (f32) (x + 0x3C), (f32) (y + 0x3C), 16.0f, 16.0f,
                    col.a | ((st->aff[2] * col.b / 128 << 8) | ((st->aff[0] * col.r / 128 << 24) | (st->aff[1] * col.g / 128 << 16))));
        break;
    }
    }
    ui_cells_draw(0, &col, n, cells, (f32) (x + w - 10 - n * 10), (f32) (y + h - 20), 16.0f, 16.0f, 6.0f);
    return 1;
}

/* Draws a formation's marshal tile when the marshal is unlocked. */
void cmenu_draw_formation_marshal(int slot, int x, int y, int w, int h, u32 color)
{
    CardMenu* m = &g_cmenu;
    Formation* f;

    f = formation_get(m->side, slot);
    if (f == NULL || f->marshal >= MARSHAL_COUNT) {
        return;
    }
    if (marshal_is_unlocked(m->side, slot) != 0) {
        cmenu_draw_marshal_tile(f->marshal, x, y, w, h, color);
    }
}

/* Draws marshal portrait `sub` in a framed tile. */
void cmenu_draw_marshal_tile(int sub, int x, int y, int w, int h, u32 color)
{
    GXColor col;
    GXColor rgba = { 0, 0, 0, 0 };

    rgba.r = color >> 24;
    rgba.g = color >> 16;
    rgba.b = color >> 8;
    rgba.a = color;
    col = rgba;
    ui_draw_frame(1, &col, (f32) x, (f32) y, (f32) w, (f32) h);
    cmenu_draw_image(5, sub, 0, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8), color);
    col.b = 0;
    ui_draw_frame(2, &col, (f32) x, (f32) y, (f32) w, (f32) h);
}

/* Draws a grid cell's monster picture, coloured by whether it is owned and in a formation. */
void cmenu_draw_roster_tile(int id, int x, int y, int w, int h, u32 color)
{
    CardMenu* m = &g_cmenu;
    GXColor col;
    GXColor rgba = { 0, 0, 0, 0 };
    u32 alpha = color & 0xFF;


    rgba.r = color >> 24;
    rgba.g = color >> 16;
    rgba.b = color >> 8;
    rgba.a = color;
    col = rgba;
    if (monster_is_owned(m->side, id) != 0 || monster_is_seen(m->side, id) != 0) {
        if (monster_is_owned(m->side, id) != 0) {
            if (roster_get_formation(m->side, id) < 10) {
                color = ((u32) col.r >> 2 << 24) | ((u32) col.g >> 2 << 16) | ((u32) col.b >> 2 << 8) | col.a;
            }
        } else {
            color = (color & 0xFFFFFF00) | (alpha >> 2);
        }
    } else {
        id = ROSTER_COUNT;
    }
    cmenu_draw_picture_tile(id, x, y, w, h, color);
}

/* Draws monster picture `sub` in a framed tile. */
void cmenu_draw_picture_tile(int sub, int x, int y, int w, int h, u32 color)
{
    GXColor col;
    GXColor rgba = { 0, 0, 0, 0 };

    rgba.r = color >> 24;
    rgba.g = color >> 16;
    rgba.b = color >> 8;
    rgba.a = color;
    col = rgba;
    ui_draw_frame(1, &col, (f32) x, (f32) y, (f32) w, (f32) h);
    cmenu_draw_image(1, sub, 0, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8), color);
    ui_draw_frame(2, &col, (f32) x, (f32) y, (f32) w, (f32) h);
}

/* Draws a whole image of an asset group; negative sizes take the image's own. */
void cmenu_draw_image(u8 kind, AssetSub sub, int idx, f32 x, f32 y, f32 w, f32 h, u32 color)
{
    cmenu_draw_image_uv(kind, sub, idx, color, x, y, w, h, 0.0f, 0.0f, -1.0f, -1.0f);
}

/* Draws part of an image; negative UVs or sizes take defaults from the image. Returns 0 when the image is missing. */
int cmenu_draw_image_uv(u8 kind, AssetSub sub, int idx, u32 color, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1)
{
    HudQuad2Prim q;
    TplDescriptor* desc;
    TplImage* img;

    desc = asset_get_image(kind, sub, idx);
    if (desc == NULL) {
        return 0;
    }
    img = desc->image;
    if (u0 < 0.0f) {
        u0 = 0.0f;
    }
    if (v0 < 0.0f) {
        v0 = 0.0f;
    }
    if (u1 < 0.0f) {
        u1 = (f32) img->width;
    }
    if (v1 < 0.0f) {
        v1 = (f32) img->height;
    }
    if (w < 0.0f) {
        w = u1 - u0;
    }
    if (h < 0.0f) {
        h = v1 - v0;
    }
    x -= 320.0f;
    y -= 240.0f;
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9DBULL;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    q.hdr.next = NULL;
#endif
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_tex(&q.hdr, (GameTexBuf*) desc, 0, 0, 0, 0, 0);
    prim_set_mtx(&q.hdr, 2);
    q.color.r = color >> 24;
    q.color.g = color >> 16;
    q.color.b = color >> 8;
    q.color.a = color;
    q.uv0.u = u0 / (f32) img->width;
    q.uv0.v = v0 / (f32) img->height;
    q.uv1.u = u1 / (f32) img->width;
    q.uv1.v = v1 / (f32) img->height;
    q.p0.x = x;
    q.p0.y = y;
    q.p0.z = 633.0f;
    q.p1.x = x + w;
    q.p1.y = y + h;
    q.p1.z = 633.0f;
    gfx_draw_prim(&q.hdr);
    return 1;
}

/* Draws texture slot 3 as a screen rectangle tinted by color. */
int cmenu_draw_capture(int x, int y, int w, int h, u32 color)
{
    HudQuad2Prim q;

    x = (int) ((f32) x - 320.0f);
    y = (int) ((f32) y - 240.0f);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9DBULL;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    q.hdr.next = NULL;
#endif
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_slot_tex(&q.hdr, 3, 0, 0, 0, 0, 0);
    prim_set_mtx(&q.hdr, 2);
    q.color.r = color >> 24;
    q.color.g = color >> 16;
    q.color.b = color >> 8;
    q.color.a = color;
    {
        GfxUV uv0 = { 0.0f, 0.0f };
        GfxUV uv1 = { 1.0f, 1.0f };

        q.uv0 = uv0;
        q.uv1 = uv1;
    }
    q.p0.x = (f32) x;
    q.p0.y = (f32) y;
    q.p0.z = 633.0f;
    q.p1.x = (f32) (x + w);
    q.p1.y = (f32) (y + h);
    q.p1.z = 633.0f;
    gfx_draw_prim(&q.hdr);
    return 1;
}

/* Fills a screen rectangle with a colour. */
void cmenu_fill_rect(int x, int y, int w, int h, u32 color)
{
    GfxRectPrim p;

    x = (int) ((f32) x - 320.0f);
    y = (int) ((f32) y - 240.0f);
    p.hdr.flags = GFX_PRIM_RECT;
    p.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    p.hdr.count_m1 = 1;
    p.hdr.tex_layers = 0;
    p.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X2;
#ifdef TARGET_PC
    p.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    p.hdr.next = NULL;
#endif
    prim_set_blend_mode(&p.hdr, 0);
    prim_set_mtx(&p.hdr, 2);
    p.color.r = color >> 24;
    p.color.g = color >> 16;
    p.color.b = color >> 8;
    p.color.a = color;
    p.p0.x = (f32) x;
    p.p0.y = (f32) y;
    p.p0.z = 633.0f;
    p.p1.x = (f32) (x + w);
    p.p1.y = (f32) (y + h);
    p.p1.z = 633.0f;
    gfx_draw_prim(&p.hdr);
}

/* Draws a screen line of the given width. */
void cmenu_draw_line(int width, int x0, int y0, int x1, int y1, u32 color)
{
    GfxRectPrim p;
    x0 = (int) ((f32) x0 - 320.0f);
    y0 = (int) ((f32) y0 - 240.0f);
    x1 = (int) ((f32) x1 - 320.0f);
    y1 = (int) ((f32) y1 - 240.0f);
    gfx_set_line_width(width, 5);
    p.hdr.flags = GFX_PRIM_LINE_STRIP;
    p.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    p.hdr.count_m1 = 1;
    p.hdr.tex_layers = 0;
    p.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X2;
#ifdef TARGET_PC
    p.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    p.hdr.next = NULL;
#endif
    prim_set_blend_mode(&p.hdr, 0);
    prim_set_mtx(&p.hdr, 2);
    p.color.r = color >> 24;
    p.color.g = color >> 16;
    p.color.b = color >> 8;
    p.color.a = color;
    p.p0.x = (f32) x0;
    p.p0.y = (f32) y0;
    p.p0.z = 633.0f;
    p.p1.x = (f32) x1;
    p.p1.y = (f32) y1;
    p.p1.z = 633.0f;
    gfx_draw_prim(&p.hdr);
    gfx_set_line_width(-1, -1);
}

/* Draws the button rows, cross-fading the old page's rows into the new page's. */
void cmenu_draw_text(void)
{
    CardMenu* m = &g_cmenu;
    TextBlock* tb = &m->text;

    ui_text_block_clear(tb);
    if (g_cmenu.page_fade < 0x80) {
        cmenu_build_text_page(tb, 1, 0x80 - m->page_fade);
    }
    if (m->page_fade != 0) {
        cmenu_build_text_page(tb, 0, m->page_fade);
    }
    ui_text_block_draw(tb, 0x1D0, 0x150, 0, 1);
}

/* Enables or disables each button row of the page shown by the menu's state and hands the rows to the text block. */
void cmenu_build_text_page(TextBlock* block, int page, u8 alpha)
{
    CardMenu* m = &g_cmenu;
    u8 mode;
    CardMenuRow* row;
    int i;
    u32 mon_slot;

    mode = m->mode[page];
    mon_slot = cmenu_slot_order[m->sel];
    if (mode < CARD_MENU_PAGES) {
        row = cmenu_rows[mode];
        for (i = 0; i < CARD_MENU_ROWS; i++, row++) {
            if (row->name != NULL) {
                row->enabled = 1;
                switch (mode) {
                case 0:
                    if (row->code == 2) {
                        int n = 0;
                        int bit = 1 << m->cur;
                        int k;
                        for (k = 0; k < 10; k++) {
                            if (m->formations_picked & (1 << k)) {
                                n++;
                            }
                        }
                        if (n >= m->deploy_max && !(m->formations_picked & bit)) {
                            row->enabled = 0;
                        }
                        if ((m->formations_fielded & bit) || !(m->formations_present & bit)) {
                            row->enabled = 0;
                        }
                    }
                    if (row->code == 10 && cmenu_formation_has_monster(m->cur) == 0) {
                        row->enabled = 0;
                    }
                    break;
                case 1: {
                    Formation* f;
                    if (row->code == 0) {
                        f = formation_get(m->side, m->cur);
                        if (f == NULL || f->marshal >= MARSHAL_COUNT || MON_NOT_ROSTER(f->monster[mon_slot])) {
                            row->enabled = 0;
                        }
                    }
                    break;
                }
                case 3: {
                    Formation* f;
                    if (row->code == 2 || row->code == 4) {
                        f = formation_get(m->side, m->cur);
                        if (f == NULL || f->marshal >= MARSHAL_COUNT || MON_NOT_ROSTER(f->monster[mon_slot])) {
                            row->enabled = 0;
                        }
                    }
                    break;
                }
                case 4: {
                    MonId id = m->list[m->grid_col + (m->grid_top + m->grid_row) * 3];
                    if (row->code == 0 && (monster_is_owned(m->side, id) == 0 || roster_get_formation(m->side, id) < 10)) {
                        row->enabled = 0;
                    }
                    if (row->code == 3 && monster_is_seen(m->side, id) == 0) {
                        row->enabled = 0;
                    }
                    break;
                }
                case 6:
                    if ((row->code == 2 || row->code == 3) && cmenu_skill_slot_used(m->cur, mon_slot, m->skill_slot) == 0) {
                        row->enabled = 0;
                    }
                    break;
                case 7:
                    if (row->code == 0 || row->code == 2 || row->code == 3) {
                        int skill = skill_card_get(m->skill_top + m->skill_row);
                        const SkillDef* def = skill_def_get(skill);
                        if (def != NULL) {
                            if (def->category == 4) {
                                if (row->code == 0) {
                                    row->enabled = 0;
                                }
                                if (row->code == 2) {
                                    if (!(m->skill_seen[skill / 8] & (1 << (skill % 8)))) {
                                        row->enabled = 0;
                                    }
                                }
                            } else {
                                if (row->code == 0) {
                                    if (!(m->skill_seen[skill / 8] & (1 << (skill % 8)))) {
                                        row->enabled = 0;
                                    }
                                }
                                if (row->code == 2) {
                                    row->enabled = 0;
                                }
                            }
                        } else {
                            row->enabled = 0;
                        }
                    }
                    break;
                }
                ui_text_block_set_msg(block, page, i, row->msg, row->code, row->enabled, alpha);
            }
        }
    }
}

/* Loads the marshal and monster pictures of the ranking entries. */
void cmenu_load_ranking_pictures(void)
{
    int i;
    int j;
    RankEntry* e;

    for (i = 0; i < RANK_ENTRIES; i++) {
        e = rank_get(i);
        if (e != NULL && e->marshal_id < MARSHAL_COUNT) {
            asset_load(ASSET_GENERAL, e->marshal_id, e->marshal_id);
            for (j = 0; j < ARMY_MONSTERS; j++) {
                asset_load(ASSET_PICTURE, e->monster[j].id, monster_card_number(e->monster[j].id));
            }
        }
    }
}

/* Draws the ranking when it has an entry. Returns whether it did. */
int cmenu_draw_ranking_if_any(void)
{
    int found = 0;
    int i;
    RankEntry* e;

    for (i = 0; i < RANK_ENTRIES; i++) {
        e = rank_get(i);
        if (e != NULL && e->marshal_id < MARSHAL_COUNT) {
            found = 1;
        }
    }
    if (found) {
        cmenu_draw_ranking(0x80);
    }
    return found;
}

/* Gets the name and description messages of a monster's trait (kind 0), ability (kind 1) or skill card (kind 2) number
   idx; -1 when it has none. */
void cmenu_monster_msgs(ArmySlotMonster* m, int kind, int idx, s32* name, s32* desc)
{
    const MonsterDef* def;
    MonsterRoster* roster;
    int name_msg = -1;
    int desc_msg = -1;

    if (m == NULL || (def = m->def) == NULL || (roster = m->roster) == NULL) {
        if (name != NULL) {
            *name = -1;
        }
        if (desc != NULL) {
            *desc = -1;
        }
        return;
    }
    switch (kind) {
    case 0: {
        const u8* trait = (const u8*) &def->trait[idx];
        if (trait[0] != 0 && trait[0] <= m->stats.level) {
            desc_msg = trait[1] + 0x7FE;
            name_msg = MON_MSG(m->id, 0x321 + m->id * 3 + idx);
        }
        break;
    }
    case 1:
        if (idx == 0) {
            if (def->pas.req_level != 0 && def->pas.req_level <= m->stats.level) {
                name_msg = MON_MSG(m->id, m->id + 0x1AB);
                desc_msg = MON_MSG(m->id, m->id + 0x690);
            }
        } else if (idx == 1) {
            if (def->fx.req_level != 0 && def->fx.req_level <= m->stats.level) {
                name_msg = MON_MSG(m->id, m->id + 0x266);
                desc_msg = MON_MSG(m->id, m->id + 0x747);
            }
        }
        break;
    case 2: {
        int s = roster->skill[idx].id;
        if (s >= 0 && s < SKILL_COUNT) {
            name_msg = s;
            desc_msg = s + 0x819;
        }
        break;
    }
    }
    if (name != NULL) {
        *name = name_msg;
    }
    if (desc != NULL) {
        *desc = desc_msg;
    }
}

/* Draws the info window of a trait, ability or skill card. */
void cmenu_draw_info_window(int kind, int flag, int msg_a, int msg_b, u8 alpha)
{
    ui_draw_frame_alpha(1, 304.0f, 88.0f, 320.0f, 156.0f, alpha);
    if (msg_a < 0 || msg_b < 0) {
        return;
    }
    switch (kind) {
    case 0:
        cmenu_draw_msg_wrapped(0x80, msg_a, alpha | 0x80808000, alpha | 0x3000, 328.0f, 100.0f, 24.0f, 24.0f, 0.0f, 272.0f, 120.0f);
        break;
    case 1: {
        int icon = 0x35;
        if (flag == 0) {
            icon = 0x36;
        }
        ui_draw_icon_alpha(icon, 329.0f, 113.0f, 26.0f, 26.0f, alpha);
        cmenu_draw_msg_wrapped(0x80, msg_a, alpha | 0x80808000, alpha | 0x3000, 342.0f, 100.0f, 24.0f, 24.0f, 0.0f, 272.0f, 120.0f);
        break;
    }
    case 2:
        cmenu_draw_skill(msg_a, 0x13C, 0x65, 0x1A, 0x1A, alpha | 0x80808000, 0);
        break;
    }
    cmenu_draw_msg_wrapped(0x18, msg_b, alpha | 0x60606000, alpha | 0x3000, 316.0f, 132.0f, 24.0f, 24.0f, 0.0f, 296.0f, 104.0f);
}
