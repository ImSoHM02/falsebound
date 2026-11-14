/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The real-time arena battle (scenes SCENE_BATTLE = 3 and SCENE_BATTLE_DEBUG = 0,
 * code in region D, 0x800ACDB8..0x800C1D08). Two sides of up to three monsters
 * fight in a 3D arena (Model/BATTLE%02d.MRG). State lives in one object at
 * 0x801BF7E0 (BattleState, 0x420 bytes). It is set up by battle_enter from the
 * ArmySlots of GameData (army_slot_refresh returns the slot of a side), and the
 * monsters are referenced, not copied: BattleMonster.slot points into
 * GameData, so damage and healing persist after the battle.
 *
 * Confidence: layouts of BattleMonster and the head of BattleSide high,
 * BattleState control fields medium, everything marked unk is unidentified.
 */
#ifndef GAME_BATTLE_TYPES_H
#define GAME_BATTLE_TYPES_H

#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <game/card.h>
#include <game/marshal.h>

#define BATTLE_SIDES 2        /* 0 = attacker/player side as passed to army_slot_refresh, 1 = defender */
#define BATTLE_MONSTERS 3
#define BATTLE_SIDE_SIZE 0x114
#define BATTLE_STATE_SIZE 0x420
#define BATTLE_ENERGY_MAX 12  /* BattleMonster.energy cap (skill effect 6, battle_fx_buff) */
#define BATTLE_STATUS_COUNT 8 /* status effects handled by battle_statuses_tick */

/*
 * One monster in a battle, 0x30 bytes, BattleSide.monster[3]. Initialised by
 * battle_mon_init / battle_mon_reset from an ArmySlotMonster.
 */
typedef struct BattleMonster {
    /* 0x00 */ ArmySlotMonster* slot; /* NULL if the side has fewer monsters; hp is slot->stats.hp (0 = defeated, battle_mon_is_alive) */
    /* 0x04 */ union {
        u8 unk4[0x20];
        u32 status_word[8];        /* one word per status; battle_apply_status clears word `which` whenever it sets status `which` */
    };
    /* 0x24 */ u16 power;             /* added to the skill value of attack skills (categories 5..9) in battle_fx_damage */
    /* 0x26 */ u16 hp_shown;          /* copy of slot->stats.hp taken at battle start */
    /* 0x28 */ u8 energy;             /* 0..12, starts at stats.energy_max; skills spend or restore it */
    /* 0x29 */ union {
        u8 flags29;                /* bits 7,6,4,5 set at init; bit 3 = damage is halved (battle_fx_damage) */
        struct {
#ifndef TARGET_PC
            u8 link_a : 2;         /* bits 7,6: index of an allied monster whose attack is added to this one's special attack (3 = none, battle_fx_special_attack) */
            u8 link_b : 2;         /* bits 5,4: second ally */
            u8 guard : 1;          /* bit 3: guarding, damage halved; cleared after a hit (battle_fx_attack_basic) */
            u8 unused : 3;
#else
            /* PC: the same bits in the same places of the byte. The code reads these bytes both through the bit-fields and as
               numbers ((flags29 >> 3) & 1 = guard, status_b & 1 = active, ...); MWCC gives the first bit-field the top bit, clang
               the bottom one, so the members are declared in reverse (checked by port_selftest_battle_bits.c). */
            u8 unused : 3;
            u8 guard : 1;
            u8 link_b : 2;
            u8 link_a : 2;
#endif
        } f29;
    };
    /* 0x2A */ union {
        u8 status_a;               /* high nibble: status 0 timer; bits 3,2,1: statuses 1..3 (battle_statuses_tick) */
        struct {
#ifndef TARGET_PC
            u8 timer0 : 4;         /* status 0 timer (battle_apply_status sets it, 0..15) */
            u8 s1 : 1;
            u8 s2 : 1;
            u8 s3 : 1;
            u8 unused : 1;
#else
            /* PC: reversed, as f29 (the status tint of battle_mon_fade reads status_a as a number) */
            u8 unused : 1;
            u8 s3 : 1;
            u8 s2 : 1;
            u8 s1 : 1;
            u8 timer0 : 4;
#endif
        } sa;
    };
    /* 0x2B */ union {
        u8 status_b;               /* high nibble: status 4 timer; bits 3,2,1: statuses 5..7; bit 1 also boosts hit chance; bit 0 = may act (battle_special_ready) */
        struct {
#ifndef TARGET_PC
            u8 timer4 : 4;         /* status 4 timer */
            u8 s5 : 1;
            u8 s6 : 1;
            u8 s7 : 1;
            u8 active : 1;
#else
            /* PC: reversed, as f29 (battle_special_ready tests status_b & 1 for `active` and (status_b >> 2) & 1 for s6, the hit chance of
               battle_special_lands (status_b >> 1) & 1 for s7, the status tint of battle_mon_fade the whole byte) */
            u8 active : 1;
            u8 s7 : 1;
            u8 s6 : 1;
            u8 s5 : 1;
            u8 timer4 : 4;
#endif
        } sb;
    };
    /* 0x2C */ union {
        u8 flags2C;                /* bits 7 and 6 cleared at init */
        struct {
#ifndef TARGET_PC
            u8 immune : 1;         /* bit 7: statuses 4..7 cannot be applied (battle_apply_status) */
            u8 reduced : 1;        /* bit 6: damage taken is scaled to 80% (battle_fx_special_attack_weaken) */
            u8 unused : 6;
#else
            /* PC: reversed, as f29 (read only through the bit-fields today; kept in the console's places like the others) */
            u8 unused : 6;
            u8 reduced : 1;
            u8 immune : 1;
#endif
        } f2C;
    };
    /* 0x2D */ u8 unk2D[3];
} BattleMonster;                      /* size 0x30 */
GAME_STATIC_ASSERT(assert_sizeof_BattleMonster, sizeof(BattleMonster) == 0x30);
GAME_STATIC_ASSERT(assert_BattleMonster_power, GAME_OFFSETOF(BattleMonster, power) == 0x24);
GAME_STATIC_ASSERT(assert_BattleMonster_energy, GAME_OFFSETOF(BattleMonster, energy) == 0x28);

/* One side of the battle, 0x114 bytes, BattleState.side[2]. */
typedef struct BattleSide {
    /* 0x000 */ BattleMonster monster[BATTLE_MONSTERS];
    /* 0x090 */ MonsterRoster roster_before[BATTLE_MONSTERS]; /* snapshot of each monster's roster record taken at battle start (the result window compares it with the live record, battle_draw_mon_result); cleared by battle_update */
    /* 0x0CC */ u16 exp_step[BATTLE_MONSTERS]; /* frames-per-step of the experience counter of each monster in the result window (battle_exp_display_step) */
    /* 0x0D2 */ u8 model_slot[BATTLE_MONSTERS]; /* ModelSlot index of each monster (battle_mon_model_slot returns it as an int without sign extension, so u8); set by battle_assign_model_slots */
    /* 0x0D5 */ u8 merged_mask;       /* monsters of this side merged into a summon/transform (bit per monster; 0xFF from battle_fx_summon); battle_exp_catch_up evens their experience */
    /* 0x0D6 */ u8 merged_into;       /* index of the monster slot that holds the summon (battle_fx_summon); if it is defeated every merged monster drops to 0 hp */
    /* 0x0D7 */ u8 unkD7;
    /* 0x0D8 */ ArmySlotMonster summon;  /* the monster battle_fx_summon builds for a summon/transform: definition, roster record and stats (stats_compute output at +0xE0), id at +0xFA */
    /* 0x0FC */ MarshalRec marshal;     /* copy of the leading marshal's record, drawn by battle_draw_marshal_result */
    /* 0x104 */ u32 score; /* the side's score, saturating counter (battle_add_score) */
    /* 0x108 */ u32 score_shown; /* the score as shown, counts up to score by at most 10 per frame (battle_score_display_update) */
    /* 0x10C */ u16 unk10C;
    /* 0x10E */ u16 exp_step_marshal; /* the same for the marshal (battle_marshal_exp_display_step) */
    /* 0x110 */ u8 army_slot : 5;      /* bits 7..3: GameData army slot index (battle_side_army_slot, battle_side_set_army_slot) */
    /* 0x110 */ u8 fled : 1;         /* bit 2: the side fled (set when battle_flee_roll succeeds; battle_result counts it as given up) */
    /* 0x110 */ u8 marshal_active : 1; /* bit 1: marshal ability active (battle_marshal_ability) */
    /* 0x110 */ u8 cpu : 1;        /* bit 0: battle_side_is_cpu reads it, battle_side_set_cpu sets it (arg == 1) */
    /* 0x111 */ u8 unk111[3];
} BattleSide;                          /* size 0x114 */
GAME_STATIC_ASSERT(assert_sizeof_BattleSide, sizeof(BattleSide) == 0x114);
GAME_STATIC_ASSERT(assert_BattleSide_marshal, GAME_OFFSETOF(BattleSide, marshal) == 0xFC);
GAME_STATIC_ASSERT(assert_BattleSide_summon, GAME_OFFSETOF(BattleSide, summon) == 0xD8);
GAME_STATIC_ASSERT(assert_BattleSide_model_slot, GAME_OFFSETOF(BattleSide, model_slot) == 0xD2);
GAME_STATIC_ASSERT(assert_BattleSide_unk111, GAME_OFFSETOF(BattleSide, unk111) == 0x111);

/*
 * Floating number popup (damage / healing counting up above a model), 0xE bytes,
 * BattleState.popup[18]. battle_popup_spawn allocates one (kind < 0xE), battle_popups_update
 * advances all of them every frame; kind 0xE marks a free entry.
 */
typedef struct BattlePopup {
    /* 0x00 */ s16 shown;           /* value displayed so far, counts up to target */
    /* 0x02 */ s16 target;          /* final value */
    /* 0x04 */ s16 step;            /* increment per frame: ceil(target / duration) */
    /* 0x06 */ u8 age;              /* frames since spawn, up to age_max */
    /* 0x07 */ u8 age_max;
    /* 0x08 */ u8 hold;             /* frames the finished number stays visible */
    /* 0x09 */ u8 hold_initial;
    /* 0x0A */ u8 delay;            /* frames before the fade starts */
    /* 0x0B */ u8 row;              /* vertical stacking index among popups of the same model */
    /* 0x0C */ u8 model_slot;       /* ModelSlot the number follows (loaded with a plain lbz, so u8) */
    /* 0x0D */ u8 kind;             /* 0..0xD, 0xE = unused entry */
} BattlePopup;                      /* size 0xE */
GAME_STATIC_ASSERT(assert_sizeof_BattlePopup, sizeof(BattlePopup) == 0xE);
#define BATTLE_POPUPS 18
#define BATTLE_POPUP_FREE 0xE

/* Values of BattleState.phase (+0x403), the state machine of battle_update. */
#define BATTLE_PHASE_INIT 0x00
#define BATTLE_PHASE_ENTER 0x01
#define BATTLE_PHASE_ACTION_FIRST 0x02 /* 2..5: an action is being performed */
#define BATTLE_PHASE_ACTION_LAST 0x05
#define BATTLE_PHASE_MENU 0x7E   /* a command/skill list is open (battle_draw_action_hud draws the list layout) */
#define BATTLE_PHASE_RESULT 0x7F       /* battle over, results/score and exit */

/*
 * Battle state, one instance at 0x801BF7E0 (.bss, 0x420 bytes).
 * side[] covers 0x000..0x227; the identified control fields follow after an
 * unidentified block.
 */
typedef struct BattleState {
    /* 0x000 */ BattleSide side[BATTLE_SIDES];
    /* 0x228 */ BattlePopup popup[BATTLE_POPUPS];
    /* 0x324 */ s32 hud_rect[4];      /* x, y, w, h of the selection frame the HUD last drew (battle_draw_action_hud slides it to the new one) */
    /* 0x334 */ f32 cam[10][3];       /* camera distance per grid viewpoint [column cam_pos_idx[0]][row cam_pos_idx[1]]: battle_cam_setup sets it from ArenaDef.cam_pos_a to cam_center, battle_cam_push_out clamps it, battle_cam_place mode 0 uses it */
    /* 0x3AC */ u8 order[6];          /* turn queue: side * 3 + monster, bit 7 = already acted (battle_queue_next) */
    /* 0x3B2 */ u8 unk3B2[2];
    /* 0x3B4 */ f32 cam_min;          /* lower limit of the camera offsets (battle_cam_push_out) */
    /* 0x3B8 */ Vec cam_center;       /* centre of the region the camera has to stay in (battle_cam_frame; the radius is ArenaDef.cam_max) */
    /* 0x3C4 */ Vec look_dir;         /* direction the camera/target vector points along (battle_model_front_point turns it into the facing of the effect: math_dir_to_euler, yaw + pi) */
    /* 0x3D0 */ s32 acting;           /* bit mask side*8 + monster of the monster(s) acting now */
    /* 0x3D4 */ s32 acting_latch;
    /* 0x3D8 */ s32 targets;          /* side*8 + monster mask of the targets of the current action (battle_ai_skill_card, effect_start_simple, battle_run_*) */
    /* 0x3DC */ s32 menu_actor;       /* the player's acting monster whose command menu rows are drawn (set in battle_update) */
    /* 0x3E0 */ s32 banner_actor;     /* the monster the command banner names (battle_draw_command_banner) */
    /* 0x3E4 */ s32 skill_slot;       /* which of the acting monster's three skills is used (index * 2 into its skill pairs) */
    /* 0x3E8 */ s32 excluded;         /* monsters the target filter allowed but not picked (ORed with acting_latch and targets for the camera framing) */
    /* 0x3EC */ s32 roll_mask;        /* targets whose per-target roll came out true: battle_target_dodges (basic attack), battle_special_attack_lands / battle_special_lands (specials) */
    /* 0x3F0 */ s32 fx_slot;          /* effect slot of the running action effect (effect_start_simple result; effect_slot_status / _result poll it); -1 at init */
    /* 0x3F4 */ s32 unk3F4;           /* per-phase scratch: a monster bit mask (8 bits per side) in the target and action phases, the side whose
                                       command window is open (battle_draw_action_hud), the flee chance in percent (battle_flee_roll) */
    /* 0x3F8 */ s32 unk3F8;           /* its monster index 0..2 */
    /* 0x3FC */ u8 unk3FC;
    /* 0x3FD */ u8 info_row;          /* row 0..2 of the battle info window (phase 0x7E, up and down; cmenu_monster_msgs idx) */
    /* 0x3FE */ u8 arena;             /* Model/BATTLE%02d.MRG index, argument 1 of battle_enter */
    /* 0x3FF */ u8 story;             /* 0..2, argument 2 of battle_enter */
    /* 0x400 */ u8 order_head;
    /* 0x401 */ u8 order_pos;
    /* 0x402 */ u8 timer;
    /* 0x403 */ u8 phase;             /* BATTLE_PHASE_* */
    /* 0x404 */ u8 next_phase;        /* the phase to enter next (set before the HUD fade; battle_turn_step) */
    /* 0x405 */ u8 after_phase;       /* the phase after that (4 or 0xD) */
    /* 0x406 */ u8 hud_hold;          /* hold timer of the HUD fade */
    /* 0x407 */ u8 hud_407;           /* HUD fade level 0..0x80 (scales the command banner position, battle_draw_command_banner) */
    /* 0x408 */ u8 hud_408;           /* 0x80 - this is the factor for side 1 */
    /* 0x409 */ s8 hud_408_step;      /* +-0x10 added to hud_408 every frame (the shoulder buttons pick the direction; -0x10 at init) */
    /* 0x40A */ u8 hud_40A;           /* fade level 0..0x80 of the result window (marshal and three monster panels, battle_draw_hud) */
    /* 0x40B */ u8 hud_40B;           /* fade level of the two-sided summary panel (battle_draw_summary) */
    /* 0x40C */ u8 hud_40C;           /* fade level of command menu row 0 (battle_menu_row_build group 0) */
    /* 0x40D */ u8 hud_40D;           /* fade level of command menu row 1 (skills) */
    /* 0x40E */ u8 hud_40E;           /* fade level of the action HUD (battle_draw_action_hud alpha) and of command menu row 2 when 0x40F is 0 */
    /* 0x40F */ u8 hud_40F;           /* second fade level of the action HUD; while non-zero row 3 is shown and row 2 fades out */
    /* 0x410 */ u8 marker_fade;            /* marker fade level 0..0x80 (battle_draw_action_hud) */
    /* 0x411 */ u8 banner;            /* bit 7: hidden; bits 6..0: banner text kind 0..3 (battle_draw_command_banner) */
    /* 0x412 */ u8 banner_fade;       /* fade level 0..0x80 of the command banner (its alpha in battle_draw_command_banner) */
    /* 0x413 */ u8 hud_dim;           /* 0..0x80: brightness the battle HUD draws with (battle_fill_rect / battle_draw_highlight_bar scale their colours by it when asked) */
    /* 0x414 */ s8 icon_style;        /* bit 7 set: the popup status icons use the 0x30.. set instead of 0x28.. (battle_popup_draw) */
    /* 0x415 */ u8 winner;            /* returned by battle_get_winner (region A scene code compares it with 0 and 1) */
    /* 0x416 */ u8 cam_pos_idx[4];    /* camera viewpoint: [0] column 0..9 and [1] row 0..2 of arena cam_pos_a, [2] cam_pos_b index, [3] cam_pos_c index (battle_cam_cursor_step) */
    /* 0x41A */ u8 intro_frame;      /* 0 = idle; 1..0x32 = frame of the battle intro transition (battle_intro_update advances it, battle_draw_intro draws it) */
    /* 0x41B */ u8 dbg_overlay_saved; /* dbg_overlay_get() at battle init, given back to dbg_overlay_set later */
    /* 0x41C */ union {
        u8 flags;                      /* bit 7 slow-motion request, bit 6/4 HUD, bit 1 waiting for loads (battle_update) */
        struct {
            u8 slow : 1;               /* bit 7 */
            u8 hud6 : 1;
            u8 go_done : 1;            /* bit 5: the start sequence was kicked off (battle_draw_3d) */
            u8 hud4 : 1;
            u8 init_done : 1;          /* bit 3: set by the first battle_draw_3d */
            u8 go_pending : 1;         /* bit 2: cleared with init_done, set elsewhere to start the sequence */
            u8 wait_load : 1;          /* bit 1: waiting for loads */
            u8 b0 : 1;
        } fl;
    };
    /* 0x41D */ u8 unk41D[3];
} BattleState;                        /* size 0x420 */
GAME_STATIC_ASSERT(assert_BattleState_order, GAME_OFFSETOF(BattleState, order) == 0x3AC);
GAME_STATIC_ASSERT(assert_BattleState_acting, GAME_OFFSETOF(BattleState, acting) == 0x3D0);
GAME_STATIC_ASSERT(assert_BattleState_arena, GAME_OFFSETOF(BattleState, arena) == 0x3FE);
GAME_STATIC_ASSERT(assert_BattleState_next_phase, GAME_OFFSETOF(BattleState, next_phase) == 0x404);
GAME_STATIC_ASSERT(assert_BattleState_phase, GAME_OFFSETOF(BattleState, phase) == 0x403);
GAME_STATIC_ASSERT(assert_BattleState_flags, GAME_OFFSETOF(BattleState, flags) == 0x41C);
GAME_STATIC_ASSERT(assert_sizeof_BattleState, sizeof(BattleState) == BATTLE_STATE_SIZE);

#endif /* GAME_BATTLE_TYPES_H */
