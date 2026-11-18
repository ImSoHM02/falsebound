/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The monster / card menu (scenes 1 and 2, src/game/card_menu.c,
 * 0x800C204C-0x800CA3C4). It has the page that lists the monsters of the roster,
 * the formation editor, the skill card list, the ranking and the card detail
 * windows. Update handler cmenu_update, HUD pass cmenu_draw_hud, 3D pass cmenu_draw_3d,
 * enter cmenu_enter, exit cmenu_exit. All state lives in one .bss object
 * (CardMenu, 0x801BFC00, 0x1460 bytes).
 */
#ifndef GAME_CARD_MENU_H
#define GAME_CARD_MENU_H

#include <dolphin/types.h>
#include <game/card.h>
#include <game/marshal.h>
#include <game/save.h>
#include <game/ui.h>

/*
 * One row of the menu pages (cmenu_rows, 8 pages of 4 rows, 12 bytes each, .data): the four
 * entries of a page, one per pad direction. cmenu_build_text_page sets `enabled`, then clears it again
 * for the rows that do not apply to the current selection. Then it hands the row to the text block.
 */
typedef struct CardMenuRow {
    /* 0x00 */ u16 mask;         /* pad button (PAD_BUTTON_*) that selects the row: 0x100 A, 0x200 B, 0x400 X, 0x800 Y,
                                    0x1000 Start, 0x10 Z */
    /* 0x02 */ u8 enabled : 1;   /* lit (selectable) */
    /* 0x02 */ u8 code : 7;      /* condition code tested by cmenu_build_text_page per page */
    /* 0x03 */ u8 pad3;
    /* 0x04 */ const char* name; /* Shift-JIS label, NULL = unused row */
    /* 0x08 */ u16 msg;          /* message index of the label, 0x8000 for an unused row */
    /* 0x0A */ u16 unkA;
} CardMenuRow;                   /* size 0xC */
GAME_STATIC_ASSERT(assert_sizeof_CardMenuRow, sizeof(CardMenuRow) == 0xC);

/* A selection rectangle in screen pixels (the HUD selection-rectangle animator takes it as its "from" box). */
typedef struct CardMenuRect {
    s32 x, y, w, h;
} CardMenuRect;

#define CARD_MENU_PAGES 8
#define CARD_MENU_ROWS 4

/*
 * The state of the card menu, one object at 0x801BFC00 (.bss, 0x1460 bytes). Only the fields
 * recovered so far are named; the rest is padding.
 */
#ifdef TARGET_PC
/* PC: room of the grid's list: every roster id up to ROSTER_CAP, and empty cells to the end of the last row and of the
   first four rows */
#define CARD_LIST_ROOM (ROSTER_CAP + 16)
#endif
typedef struct CardMenu {
#ifdef TARGET_PC
    MonsterStats stats[0x10000];               /* PC: every 16-bit id (an empty grid cell is MONSTER_NONE, read by raw
                                                  offset) */
#else
    /* 0x0000 */ MonsterStats stats[ROSTER_COUNT]; /* computed stats of every roster monster, by monster id
                                                      (cmenu_draw_monster_card) */
#endif
    /* 0x11FA */ u8 pad_11FA[2];
    /* 0x11FC */ TextBlock text;         /* four pages of message slots (cmenu_draw_text) */
    /* 0x12FC */ CardMenuRect rect[5];   /* selection rectangles: where the animated cursor (ui_box_queue_now) is now */
    /* 0x134C */ s32 round_points[11];              /* ranking: points of each round [0..9], the running total in [10]
                                                       (0x1374) */
#ifdef TARGET_PC
    MonId list[CARD_LIST_ROOM];          /* PC: the roster ids that exist (list_count of them), then MONSTER_NONE */
#else
    /* 0x1378 */ MonId list[ROSTER_COUNT];  /* roster ids shown in the monster grid, 3 per row */
#endif
    /* 0x1429 */ u8 skill_seen[8];       /* bit set of skill card ids (id / 8, id % 8) */
    /* 0x1431 */ u8 pad1431;
    /* 0x1432 */ u16 formations_present;            /* formation bit sets (bit n = formation n): the formations that
                                                       exist (cmenu_preselect_units) */
    /* 0x1434 */ u16 formations_fielded;            /* ... the ones the mission has already fielded */
    /* 0x1436 */ u16 formations_picked;            /* ... the ones picked for the battle (cmenu_deploy_selected deploys
                                                      them) */
    /* 0x1438 */ s32 cam_pitch;         /* preview camera pitch (16-bit angle, 0x8000 = pi; 0..0x3900, rot.x = -pitch),
                                           cmenu_update_camera */
    /* 0x143C */ s32 cam_yaw;           /* preview camera yaw (16-bit angle, wraps at 0x10000; rot.y) */
    /* 0x1440 */ u8 mode[2];             /* menu page (row table index) shown on text block page 0 / 1 */
    /* 0x1442 */ u8 side;                /* SIDE_PLAYER */
    /* 0x1443 */ u8 detail_page;            /* detail window page 0..2 (shoulder buttons) */
    /* 0x1444 */ u8 sel;                 /* index into cmenu_slot_order */
    /* 0x1445 */ u8 cur;                 /* selected formation */
    /* 0x1446 */ u8 sort_key[3];            /* stat shown in each of the three detail slots (cmenu_draw_monster_card
                                               switch) */
#ifdef TARGET_PC
    u16 grid_top;                        /* PC: up to CARD_GRID_LAST, thousands of rows with many new monsters */
#else
    /* 0x1449 */ u8 grid_top;            /* first visible row of the monster grid (0..0x37) */
#endif
    /* 0x144A */ u8 grid_col;            /* grid cursor column 0..2 */
    /* 0x144B */ u8 grid_row;            /* grid cursor row 0..3 */
    /* 0x144C */ u8 skill_slot;            /* selected skill card slot 0..2 of the monster */
    /* 0x144D */ u8 info_fade;            /* fade 0..0x80 of the marker window (cmenu_draw_info_window) */
    /* 0x144E */ u16 skill_top;           /* first visible entry of the skill card list */
    /* 0x1450 */ u8 skill_row;            /* skill list cursor row 0..14 */
    /* 0x1451 */ u8 page_fade;             /* page transition 0..0x80 (cmenu_draw_text) */
    /* 0x1452 */ u8 summary_fade;            /* fade 0..0x80 of the formation summary (cmenu_draw_hud) */
    /* 0x1453 */ u8 glow;            /* 0..0x80 glow phase of the selected monster ... */
    /* 0x1454 */ u8 glow_step;            /* ... and its step (signed, flips at the ends), cmenu_update */
    /* 0x1455 */ u8 unk1455;
    /* 0x1456 */ u8 deploy_max;            /* number of formations the mission fields (cmenu_preselect_units) */
    /* 0x1457 */ u8 rounds_played;            /* ranking mode: battles played so far */
    /* 0x1458 */ u8 rank_place;            /* ranking mode: the place won, 0xFF = none */
    /* 0x1459 */ u8 unit_view : 1;      /* bit 7: show the unit (ArmySlot) detail view */
    u8 rank_mode : 1;      /* bit 6: ranking (challenge) mode (cmenu_init's rank_mode argument) */
    u8 setup_pending : 1;  /* bit 5: entered with a negative argument (no state set up yet); cleared once the units are
                              preselected and the assets loaded */
    u8 hint_view : 1;      /* bit 4: draw the hint line of the formation page */
    u8 hint_b3 : 1;        /* bit 3: draw the ranking page (cmenu_draw_ranking) */
    u8 unk1459_lo : 3;
    /* 0x145A */ u8 unk145A[6];
#ifdef TARGET_PC
    u16 list_count; /* PC: entries of list[] that hold a monster (ROSTER_COUNT plus the new monsters that mods
                       define) */
#endif
} CardMenu;                              /* size 0x1460 */
GAME_STATIC_ASSERT(assert_sizeof_CardMenu, sizeof(CardMenu) == 0x1460);
GAME_STATIC_ASSERT(assert_CardMenu_pad_11FA, GAME_OFFSETOF(CardMenu, pad_11FA) == 0x11FA);
GAME_STATIC_ASSERT(assert_CardMenu_text, GAME_OFFSETOF(CardMenu, text) == 0x11FC);
GAME_STATIC_ASSERT(assert_CardMenu_rect, GAME_OFFSETOF(CardMenu, rect) == 0x12FC);
GAME_STATIC_ASSERT(assert_CardMenu_round_points, GAME_OFFSETOF(CardMenu, round_points) == 0x134C);
GAME_STATIC_ASSERT(assert_CardMenu_list, GAME_OFFSETOF(CardMenu, list) == 0x1378);
GAME_STATIC_ASSERT(assert_CardMenu_skill_seen, GAME_OFFSETOF(CardMenu, skill_seen) == 0x1429);
GAME_STATIC_ASSERT(assert_CardMenu_formations_present, GAME_OFFSETOF(CardMenu, formations_present) == 0x1432);
GAME_STATIC_ASSERT(assert_CardMenu_cam_yaw, GAME_OFFSETOF(CardMenu, cam_yaw) == 0x143C);
GAME_STATIC_ASSERT(assert_CardMenu_mode, GAME_OFFSETOF(CardMenu, mode) == 0x1440);
GAME_STATIC_ASSERT(assert_CardMenu_deploy_max, GAME_OFFSETOF(CardMenu, deploy_max) == 0x1456);

/* Constants the code reads out of .rodata: the fusion rule table (0x8017A9E8) and the three point markers of
   cmenu_draw_preview_shadow (0x8017AA14). */
extern int (*cmenu_comparators[9])(const void*, const void*);
extern const u16 cmenu_fusion_rules[7][3]; /* fusion rules: {monster id, skill id, result monster id} */
extern const Vec cmenu_preview_offsets[3];
extern CardMenu g_cmenu;

/*
 * The monster grid's list: how many entries it has, and the last first-visible row (3 columns, 4 rows visible). On the
 * console the list is every roster id (0xB1: 59 rows, the last first row is 0x37). The PC list holds the roster ids
 * that exist, so a mod's new monsters make it longer.
 */
#ifndef TARGET_PC
#define CARD_LIST_COUNT ROSTER_COUNT
#define CARD_GRID_LAST 0x37
#define CARD_GRID_LAST_F 55.0f
#else
#define CARD_LIST_COUNT ((int) g_cmenu.list_count)
static inline int card_grid_last(void)
{
    int last = ((int) g_cmenu.list_count + 2) / 3 - 4;

    return last > 0 ? last : 0;
}
#define CARD_GRID_LAST card_grid_last()
#define CARD_GRID_LAST_F ((f32) (card_grid_last() > 0 ? card_grid_last() : 1))
#endif
extern CardMenuRow cmenu_rows[CARD_MENU_PAGES][CARD_MENU_ROWS];

void cmenu_draw_info_window(int kind, int flag, int msg_a, int msg_b, u8 alpha);
void cmenu_monster_msgs(ArmySlotMonster* m, int kind, int idx, s32* name, s32* desc);
int cmenu_draw_ranking_if_any(void);
void cmenu_load_ranking_pictures(void);
void cmenu_draw_unit_view(u8 alpha);
void cmenu_draw_skill_cursor(u8 alpha);
int cmenu_draw_monster_card_known(int id, int x, int y, u32 color);
void cmenu_draw_monster_detail(int id, u8 alpha);
int cmenu_draw_monster_card(int id, int page, int x, int y, int w, int h, u32 color);
void cmenu_draw_picture_tile(int sub, int x, int y, int w, int h, u32 color);
void cmenu_draw_marshal_tile(int sub, int x, int y, int w, int h, u32 color);
/* The colour is the last parameter: callers evaluate the float arguments before a colour expression with a branch
 * (cmenu_draw_monster_grid) or many temporaries (cmenu_draw_monster_card). */
void cmenu_draw_image(u8 kind, AssetSub sub, int idx, f32 x, f32 y, f32 w, f32 h, u32 color);
int cmenu_draw_image_uv(u8 kind, AssetSub sub, int idx, u32 color, f32 x, f32 y, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1);
int cmenu_draw_capture(int x, int y, int w, int h, u32 color);
void cmenu_fill_rect(int x, int y, int w, int h, u32 color);
void cmenu_draw_line(int width, int x0, int y0, int x1, int y1, u32 color);
void cmenu_build_text_page(TextBlock* block, int page, u8 alpha);
void cmenu_draw_text(void);
int cmenu_formation_has_monster(int formation);
int cmenu_formation_rating(int formation);
int cmenu_equip_skill(int formation, int mon, int slot, int inv);
void cmenu_setup_lights(void);
void cmenu_update_camera(void);
void cmenu_update(void);
void cmenu_exit(void);
void cmenu_enter(int arg);
void cmenu_deploy_selected(void);
void cmenu_preselect_units(void);
void cmenu_load_assets(void);
int cmenu_skill_slot_used(int formation, int mon, int skill);
int cmenu_draw_skill(int skill, int x, int y, int w, int h, u32 color, int with_uses);
int cmenu_draw_codes_fit(int count, u16* codes, u32 color, u32 shadow, f32 x, f32 y, f32 sx, f32 sy, f32 spacing, f32 max_w, f32 max_h);
int cmenu_draw_msg_wrapped(int max_cols, int msg, u32 color, u32 shadow, f32 x, f32 y, f32 sx, f32 sy, f32 spacing, f32 max_w, f32 max_h);
void cmenu_draw_skill_help(u8 alpha);
void cmenu_draw_skill_list(u8 alpha);
void cmenu_draw_equipped_skills(u8 alpha);
void cmenu_draw_monster_grid(u8 alpha);
void cmenu_draw_roster_tile(int id, int x, int y, int w, int h, u32 color);
void cmenu_draw_formation_marshal(int slot, int x, int y, int w, int h, u32 color);
void cmenu_draw_formations(u8 alpha, u8 gray);
void cmenu_draw_ranking(u8 alpha);
void cmenu_draw_score_row(int x, int y, int row, int kind, u8 alpha);
void cmenu_draw_challenge_scores(u8 alpha);
void cmenu_draw_views(void);
void cmenu_draw_hud(void);
int cmenu_draw_preview_shadow(int idx, u8 alpha);
void cmenu_draw_3d(void);
int cmenu_cmp_keys(const void* pa, const void* pb);
void cmenu_sort_list(void);
void cmenu_load_preview(int formation, int slot);
int cmenu_select_formation(int formation);
int cmenu_fuse_monster(int formation, int slot, int inv);
int cmenu_list_usable_skills(int formation, int slot);
int cmenu_formation_rating(int formation);
int cmenu_equip_skill(int formation, int mon, int slot, int inv);
void cmenu_setup_lights(void);
void cmenu_update_camera(void);
void cmenu_update(void);
void cmenu_exit(void);
void cmenu_enter(int arg);
void cmenu_deploy_selected(void);
void cmenu_preselect_units(void);
void cmenu_load_assets(void);
int cmenu_cmp_book(const void* pa, const void* pb);
int cmenu_cmp_affinity(const void* pa, const void* pb);
int cmenu_cmp_energy(const void* pa, const void* pb);
int cmenu_cmp_def(const void* pa, const void* pb);
int cmenu_cmp_atk(const void* pa, const void* pb);
int cmenu_cmp_hp(const void* pa, const void* pb);
int cmenu_cmp_level(const void* pa, const void* pb);
int cmenu_cmp_class(const void* pa, const void* pb);
int cmenu_cmp_alpha(const void* pa, const void* pb);
int cmenu_formation_rating(int formation);
int cmenu_equip_skill(int formation, int mon, int slot, int inv);

#endif /* GAME_CARD_MENU_H */
