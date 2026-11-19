/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Prototypes of src/game/battle.c, the battle scene unit (0x800ACDB8-0x800C204C;
 * despite its name it is the battle code, the effect modules are separate, see
 * effect_module.h). The battle state is BattleState in battle_types.h.
 *
 * Monster handle masks: many functions take (or build) a bit mask of monsters.
 * The bit is side * 8 + monster (side 0..1, monster 0..2). battle_mask_pop pops the
 * lowest set bit of a mask and says which monster it was. The "model" wrappers at
 * the start of the unit apply a model.c function to every monster of a mask. The
 * mask is consumed: the wrappers only act on the first monster, except
 * battle_mask_center which averages over all of them.
 */
#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <game/battle_types.h>
#include <game/marshal.h>
#include <game/ui.h>

/* Monster handle mask bit of monster `mon` of side `side` (BattleState.acting uses the same encoding). */
#define BATTLE_HANDLE(side, mon) (1 << ((side) * 8 + (mon)))

/*
 * Model wrappers. The first argument is a handle mask; the wrappers pop its first monster with battle_mask_pop, resolve
 * its ModelSlot with battle_mon_model_slot and call the model.c function on it. They return 0 when the mask is empty.
 * The effect modules (effect/*_MODULE.MRG) import most of these.
 */
/* model_spawn_afterimage: start an afterimage */
s32 battle_model_afterimage(s32 mask, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* part_mask, s32 flag);
/* model_get_attach_pos: world position of attachment point `index` */
s32 battle_model_attach_pos(s32 mask, s32 index, Vec* out);
/* model_set_attach_joint: set the joint of attachment point `index` */
s32 battle_model_set_attach_joint(s32 mask, s32 index, s32 value);
s32 battle_model_set_rot(s32 mask, Vec* rot);             /* model_set_rot: set the model rotation (radians) */
s32 battle_model_get_rot(s32 mask, Vec* out);             /* model_get_rot: get the model rotation */
/* mean of model_get_center (bounds centre) over all monsters of mask; 0 if none had one */
s32 battle_mask_center(s32 mask, Vec* out);
s32 battle_model_center(s32 mask, Vec* out);             /* model_get_center: bounds centre of the model */
/* battle_mon_edge_point(monster, facing the way the battle camera looks, out) */
s32 battle_model_front_point(s32 mask, Vec* out);

/*
 * Positions of the monsters on the arena. A side's three monsters stand side by side: monster 0 in front, monster 1
 * to its right, monster 2 to its left. They are spaced by their model sizes (MonsterDef.size_x / size_z are tenths of
 * a unit, hence / 20 for half an extent); side 1 is the mirror image.
 */
/* arena position of the monster plus half its model size rotated by rot (NULL = the model's own rotation); 0 on bad
   input */
s32 battle_mon_edge_point(s32 side, s32 mon, Vec* rot, Vec* out);
s32 battle_mon_place(s32 side, s32 mon, Vec* out);           /* the monster's place in the formation, 1 = ok */
/* put the monster's model on its place in the formation (model_set_pos) */
s32 battle_mon_put_in_place(s32 side, s32 mon);

/* Floating number popups (BattlePopup). */
/* draw one popup (number or text) at the screen position of the world position pos */
void battle_popup_draw(BattlePopup* popup, Vec* pos);
void battle_popups_draw(void);                         /* draw all popups, farthest from the camera first */
s32 battle_popups_update(void);                          /* advance every popup one frame, 1 if any is alive */
/* number of popup rows already in use by model slot `slot` (kind 5 counts double) */
s32 battle_popup_rows(s32 slot);
/* spawn a popup (target value, frames to count up, delay, frames of age, frames to hold), 1 = ok, 0 = none free or bad
   arguments */
s32 battle_popup_spawn(s32 kind, s32 slot, s32 target, s32 duration, s32 delay, s32 age_max, s32 hold);

/*
 * Monster filters. flags: bit 0 alive, bit 1 defeated, bits 3..9 monster class == flag index - 3
 * (battle_mon_is_class), bit 10 has an active ability (battle_mon_has_night_adept).
 */
s32 battle_mask_filter(s32 flags, s32 mask); /* the monsters of mask that pass the filter, as a mask */
s32 battle_mon_filter(s32 flags, s32 side, s32 mon); /* 1 if the monster passes the filter */
s32 battle_mon_has_night_adept(s32 side, s32 mon);
s32 battle_mon_is_class(s32 side, s32 mon, s32 cls);
s32 battle_mon_is_down(s32 side, s32 mon);
s32 battle_mon_is_alive(s32 side, s32 mon);

/* Drawing helpers of the battle HUD. */
/* team plate: marshal frame and name of the side's formation, the three monster icons */
void battle_draw_team_plate(s32 side, s32 x, s32 y, u8 alpha, f32 scale);
/* intro transition frame t (0..50): fades a black screen, slides and zooms the two team plates, spins the emblem */
void battle_draw_intro(u8 t);
/* result window for one monster: name, level and experience before the battle, stat rows that changed (before ->
   after), a level-up marker */
void battle_draw_mon_result(s32 x, s32 y, s32 side, s32 mon, u8 alpha);
/* two-sided summary panel: both formations' portraits and their scores */
void battle_draw_summary(s32 x, s32 y, u8 alpha);
/* portrait of the monster in a window (x, y, w, h) with the window colour; 0 if there is none */
s32 battle_draw_mon_portrait(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, GXColor* color);
/* the same with a neutral window of the given alpha */
s32 battle_draw_mon_portrait_alpha(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, u8 alpha);
/* portrait of the side's marshal in a window; 0 if the formation has none */
s32 battle_draw_marshal_portrait(int side, s32 x, s32 y, s32 w, s32 h, u8 alpha);
/* filled rectangle (x, y, w, h) with an RGBA colour, the RGB scaled by BattleState.hud_dim when dim != 0; mode =
   prim_set_blend_mode mode */
void battle_fill_rect(s32 mode, s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim);
/* highlight bar: two gradient quads (dark edges, bright middle row), width w * scale */
void battle_draw_highlight_bar(s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim, f32 scale);
/* line (x0, y0)-(x1, y1) of the given width (gfx_set_line_width) with an RGBA colour */
void battle_draw_line(s32 width, s32 x0, s32 y0, s32 x1, s32 y1, u32 color);
/* action HUD: the acting side's formation window, the selection marker and the sliding selection frame */
void battle_draw_action_hud(u8 alpha, u8 fade_alpha);
/* (card_menu.c) message ids of the selected monster's marker window, -1 = none; must match include/game/card_menu.h */
void cmenu_monster_msgs(ArmySlotMonster* m, int kind, int idx, s32* name, s32* desc);
/* (card_menu.c) draw the marker window; must match include/game/card_menu.h */
void cmenu_draw_info_window(int kind, int flag, int msg_a, int msg_b, u8 alpha);
/* command banner: window and text for the selected monster (name, class, skill name or a fixed message) */
void battle_draw_command_banner(u8 alpha);
s32 battle_intro_draw(void);          /* draw the intro transition if it is running (1) */
/* advance the intro transition, 1 while it (or a pending load of category 3) is running */
s32 battle_intro_update(void);
/* load the formation's marshal and monster assets (when load != 0), reset the intro; returns 1 */
s32 battle_intro_reset(s32 load);
/* image (kind, sub, index) at the screen rectangle (x, y, w, h). Source rectangle (ox, oy)-(ex, ey) in texels (< 0:
   the whole image). The edges fade out (feathered border); 1 = drawn */
s32 battle_draw_image_ex(u8 kind, AssetSub sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey);
s32 battle_draw_image_ex_u8(u8 kind, AssetSub sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey);
/* battle_draw_image_ex_u8 with the whole image */
s32 battle_draw_image_u8(u8 kind, AssetSub sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h);
/* battle_draw_image_ex with no offset and natural scale */
s32 battle_draw_image(u8 kind, AssetSub id, s32 flag, u8 alpha, f32 x, f32 y, f32 w, f32 h);

/* Monster handles and per-side accessors. */
/* pops the lowest monster of *mask: 1 and its side and monster, 0 when the mask is empty */
s32 battle_mask_pop(s32* mask, s32* side, s32* mon);
/* ModelSlot of the monster (BattleSide.model_slot), -1 when out of range */
s32 battle_mon_model_slot(s32 side, s32 mon);
/* assign the model slots of the six monsters (flags & 0x10: slots 0..5, else the arena layout) */
void battle_assign_model_slots(s32 flags);
s32 battle_side_is_cpu(s32 side);                       /* BattleSide.cpu, -1 for a bad side */
s32 battle_side_set_cpu(s32 side, s32 value);            /* cpu = (value == 1) */
s32 battle_get_winner(void);                          /* BattleState.winner */
s32 battle_side_score(s32 side);                       /* BattleSide.score */
s32 battle_side_army_slot(s32 side);                       /* BattleSide.army_slot, -1 for a bad side */
s32 battle_side_set_army_slot(s32 side, s32 slot);             /* BattleSide.army_slot = slot (0..7) */

/*
 * The battle command menu: 4 rows (0 = main commands, 1 = skills, 2 and 3 = other lists) of 7 entries, filled in by
 * battle_menu_row_build. Statically initialised (.data at 0x8018C3E8), the code only changes `enabled` and, in row 1,
 * `text`.
 */
typedef struct BattleMenuEntry {
    /* 0x00 */ u16 button;   /* pad button bit that picks the entry (battle_turn_step: pressed & button, then a switch
                                on it) */
    /* 0x02 */ u8 enabled : 1; /* set by battle_menu_row_build from the availability mask */
    /* 0x02 */ u8 kind : 7;    /* the style passed to the text routines; 0, 1 and 3 have meanings in
                                  battle_menu_row_build */
    /* 0x03 */ u8 pad3;
    /* 0x04 */ void* name;     /* label (u16 glyph codes or a format string), NULL = unused entry */
    /* 0x08 */ u16 text;       /* bit 14 set: glyph count + 0x4000 (name points to the codes); else bits 12..0 = message
                                  index (0 = name is a printf string) */
    /* 0x0A */ u16 pad;
} BattleMenuEntry; /* size 0xC */

typedef struct BattleMenuRow {
    BattleMenuEntry e[7];
} BattleMenuRow; /* size 0x54 */

/* Batch 2 (battle_draw_marshal_result onwards). */
/* result window for a side's marshal: name, level and experience, the stat rows that changed, a level-up marker */
void battle_draw_marshal_result(s32 x, s32 y, int side, u8 alpha);
/* monster status plate: hp, status icons, energy pips */
void battle_draw_status_plate(s32 x, s32 y, s32 side, s32 mon, u8 alpha);
/* portrait cell `frame` (0..2) of the 64 x 64 sheet (asset kind 0, index 8) at (x, y) centre; 0 on bad input */
s32 battle_draw_portrait_cell(s32 frame, s32 x, s32 y, u8 alpha);
/* fill and show one row (group 0..3) of the command menu for the monster: availability mask, labels, text slots */
void battle_menu_row_build(TextBlock* block, s32 side, s32 mon, s32 group, int page, u8 color);
s32 battle_mon_can_act(s32 side, s32 mon);
s32 battle_special_ready(s32 side, s32 mon, s32* out);
s32 battle_usable_skills(s32 side, s32 mon, s32* out);
s32 battle_mon_present(s32 side, s32 row);
/* battle HUD draw: target markers, command menu rows, action HUD, banner, monster plates, result window, summary
   panel */
void battle_draw_hud(void);
int cmenu_draw_ranking_if_any(void); /* (card_menu.c); must match include/game/card_menu.h */
/* model fade and status tint of one monster; 1 while its alpha is still changing */
s32 battle_mon_fade(s32 side, s32 mon, s32 fade);
void battle_mons_fade(void);                       /* battle_mon_fade for all six monsters, fading in turn */
void battle_draw_3d(void);                       /* per-frame battle start-up and monster fade */
/* move monster a towards monster b by t */
void battle_mon_move_toward(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b, f32 t);
void battle_setup_models(s32 a);
void battle_cam_fit_positions(void);
/* place the battle camera for cursor mode 0..2 (arena positions, framed on the monsters of target_mask) and set the
   slow-motion flag */
void battle_cam_place(s32 mode, s32 target_mask, s32 slow);
/* move monster a along the line to monster b following its attack animation */
void battle_mon_lunge(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b);
/* turn the monster's model between the side's facing and the battle camera direction */
void battle_mon_turn(s32 side, s32 mon, f32 t);
/* drives the monster's model animation for the battle action mode (1..3 idle/attack loops, 4 reset) */
void battle_mon_anim(s32 side, s32 mon, s32 mode);
/* (re)initialise a battle monster from an army slot monster, NULL clears it */
void battle_mon_init(BattleMonster* m, ArmySlotMonster* from);
void battle_attach_mask(s32 a, s32 mask);
void battle_load_assets(s32 a);
/* skill effect: replace the monster with a newly built one (summon/transform) */
void battle_fx_summon(int side, s32 mon);
/* run the skill's effect module step, then the summon of battle_fx_summon once it reports done (1 = finished) */
s32 battle_run_summon(s32 side, s32 arg, s32 mon);
/* summon variant of battle_fx_summon for the targets in BattleState.phase_scratch */
void battle_fx_summon_targets(int side, s32 mon);
/* play the sound cues of the skill card's item slot that match the current animation */
s32 battle_skill_cues(s32 side, s32 mon, s32 skill);
/* battle_run_summon for the summon variant battle_fx_summon_targets */
s32 battle_run_summon_targets(s32 side, s32 arg, s32 mon);
/* debuff: lower the target's attack and energy by the skill's values */
void battle_fx_debuff(s32 side, s32 mon, s32 tside, s32 tmon);
/* debuff skill over a target mask; 0 while its effect module runs, 1 when done */
s32 battle_run_debuff(s32 side, s32 mon, s32 mask);
/* buff/heal skill: raise the target's attack, or restore energy (sub effect 6), or drain the other two monsters' hp
   into the attack (5) */
void battle_fx_buff(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_apply_status(BattleMonster* m, s32 a, s32 b);
void battle_add_score(s32 side, s32 v);
/* Battle score awarded by the game (battle_add_score); the higher score wins a battle that is not a wipe-out. */
#define BATTLE_SCORE_ATTACK 100         /* basic attack */
#define BATTLE_SCORE_SPECIAL 500        /* special (combined) attack */
#define BATTLE_SCORE_ALL_TARGETS 100    /* extra for a special attack or card with target mode 4 */
#define BATTLE_SCORE_CARD 150           /* a skill card used */
#define BATTLE_SCORE_GUARD 300          /* guard command */
#define BATTLE_SCORE_WAIT_COST 50       /* taken off for the wait command */
#define BATTLE_SCORE_DODGE 500          /* to the target that dodged an attack */
#define BATTLE_SCORE_CRITICAL 500       /* critical hit */
#define BATTLE_SCORE_GUARDED_HIT 50     /* to a guarding target that is hit */
#define BATTLE_SCORE_STATUS 250         /* a status landed on an enemy */
#define BATTLE_SCORE_CHALLENGE_SCORE_WIN 500  /* challenge mode: a win by score */
#define BATTLE_SCORE_CHALLENGE_WIPEOUT 1000   /* challenge mode: a win by wiping the enemy out */
#define BATTLE_SCORE_CHALLENGE_LEVEL 50       /* challenge mode: per level of the enemy marshal's lead */
#define BATTLE_SCORE_CHALLENGE_FULL_HP 500    /* challenge mode: every own monster at full HP */
/* buff/heal skill over a target mask (battle_fx_buff for each); 0 while its effect module runs, 1 when done */
s32 battle_run_buff(s32 side, s32 mon, s32 mask);
void battle_fx_skill_status(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_run_skill_status(s32 side, s32 mon, s32 mask);
/* damage skill: hp loss with a random spread, experience and score when the target falls */
void battle_fx_damage(s32 side, s32 mon, s32 tside, s32 tmon);
/* damage skill wrapper (battle_fx_damage); while the effect module runs it plays animation mode r (battle_mon_anim) */
s32 battle_run_damage(s32 side, s32 mon, s32 mask);
/* revive skill: bring a defeated monster back with half its max hp */
void battle_fx_revive(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_run_revive(s32 side, s32 mon, s32 mask);
void battle_fx_heal(s32 side, s32 mon, s32 tside, s32 tmon); /* heal skill: hp + max hp * value / 100 */
s32 battle_run_heal(s32 side, s32 mon, s32 mask);
void battle_add_exp(s32 side, s32 mon, s32 v);
void battle_affinity_drift(s32 side, s32 mon, s32 a, s32 b);
void battle_note_event(s32 side, s32 mon, s32 v);
/* monster special effect: add to or remove from the target's energy */
void battle_fx_energy(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_run_energy(s32 side, s32 mon, s32 mask);
/* monster special effect on the target's MonsterStats.initiative */
void battle_fx_initiative(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_run_initiative(s32 side, s32 mon, s32 mask);
void battle_fx_attack(s32 side, s32 mon, s32 tside, s32 tmon); /* monster special effect on the target's attack */
s32 battle_run_attack(s32 side, s32 mon, s32 mask);
/* play the sound cues of the monster whose trigger and animation match; 0 if the monster or the sound group is not
   available */
s32 battle_mon_cues(s32 trigger, s32 side, s32 mon);
void battle_fx_revive_plain(s32 side, s32 mon, int tside, s32 tmon); /* revive effect without the skill power */
s32 battle_run_revive_plain(s32 side, s32 mon, s32 mask);
void battle_fx_special_status(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_run_special_status(s32 side, s32 mon, s32 mask, s32 mask_b);
/* 1 if the monster's special effect lands on the target (random check on MonsterStats.luck, always for the own side) */
s32 battle_special_lands(s32 side, s32 mon, s32 tside, s32 tmon);
/* monster special effect: heal the target by a percentage of its max hp that grows with the user's level */
void battle_fx_heal_percent(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_run_heal_percent(s32 side, s32 mon, s32 mask);
/* special attack: damage from the monster's attack plus its effect value, critical hit chance from MonsterStats.luck,
   defeat rewards */
void battle_fx_special_attack(s32 side, s32 mon, s32 tside, s32 tmon);
/* battle_fx_special_attack for each target of mask; 0 while its effect module or the model plays, 1 when done */
s32 battle_run_special_attack(s32 side, s32 mon, s32 mask);
/* special attack variant that also lowers the target's attack, with status reductions */
void battle_fx_special_attack_weaken(s32 side, s32 mon, s32 tside, s32 tmon);
/* battle_fx_special_attack_weaken over mask, popups for the extra targets */
s32 battle_run_special_attack_weaken(s32 side, s32 mon, s32 mask_extra, s32 mask);
/* 1 if the special attack lands (random check) */
s32 battle_special_attack_lands(s32 side, s32 mon, s32 tside, s32 tmon);
void battle_fx_counter(s32 side, s32 mon, s32 tside, s32 tmon); /* counter damage from half the attacker's attack */
/* special attack with the Battle Art and skill cards of the monster (MonsterDef::battle_art) */
void battle_fx_attack_basic(s32 side, s32 mon, s32 tside, s32 tmon);
s32 battle_target_dodges(s32 side, s32 mon, s32 tside, s32 tmon);
/* move towards the first monster of mask_a, then battle_fx_attack_basic on the first of mask_b (or a popup when there
   is none). 0 while the effect module or model plays, 1 when done */
s32 battle_run_attack_basic(s32 side, s32 mon, s32 mask_a, s32 mask_b);
/* target mask of a skill card used by the monster; *out = the targets that are in range but excluded */
s32 battle_skill_targets(s32 side, s32 mon, s32 skill, s32* out);
/* like battle_skill_targets for the monster's own special attack (MonsterDef.special.target_*) */
s32 battle_special_targets(s32 side, s32 mon, s32* out);
/* one frame of status `which`: random recovery (1 = recovered and cleared), else the damage or heal over time of
   statuses 0 and 4 */
s32 battle_status_tick(s32 slot, BattleMonster* m, s32 which);
void battle_statuses_tick(s32 side, s32 mon); /* run battle_status_tick for every active status of the monster */
void battle_mon_clear_guard(s32 side, s32 mon); /* clear the monster's guard flag */
/* reset the turn queue: the monster is the first entry (already acted), the rest empty */
void battle_queue_reset(s32 side, s32 mon);
void battle_queue_advance(void); /* advance the turn queue position (at most 6) */
s32 battle_queue_remove(s32 side, s32 mon); /* remove the monster from the remaining turn queue, 1 if it was in it */
/* next monster to act as a handle mask, 0 when the battle has to end or the queue is empty */
s32 battle_queue_next(void);
/* build a new turn queue: living monsters ordered by MonsterStats.initiative with a random spread of +-25 percent; 0 if
   there is none */
s32 battle_queue_build(void);
s32 battle_can_continue(void); /* 1 while both formations can keep fighting and some monster has energy left */
/* move component c of BattleState.cam vector a by depth plus the largest distance of a monster model behind the camera
   view plane, clamped to the arena limits */
void battle_cam_push_out(s32 a, s32 c, f32 depth);
void battle_cam_push_out_cur(f32 depth); /* battle_cam_push_out for the current camera cursor */
/* step cursor `which` (0..2) by d0 (and d1 for cursor 0) to the next position the arena allows */
void battle_cam_cursor_step(s32 which, s32 d0, s32 d1);
/* frame the monsters of mask_a: the camera looks at target, and eye is moved back along the view line until their
   bounds fit the screen plus margin, kept inside the arena radius. Then lift eye above the monsters of mask_b that
   block the view line */
void battle_cam_frame(s32 mask_a, s32 mask_b, Vec* eye, Vec* target, f32 margin);
/* assign the sound bank of the monster to its group and queue the load of its cue file; 0 if the slot is empty */
s32 battle_mon_load_sounds(s32 side, s32 mon, int force);
/* combination (0x00..0xFF id) made by the side's three monsters, -1 if none or one of them is defeated */
s32 battle_side_combo(s32 side);
/* combination made by two monsters, -1 if none or one is defeated */
s32 battle_pair_combo(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b);
s32 battle_mon_status_mask(s32 side, s32 mon); /* bit mask of the status effects active on the monster */

/* Batch 4 (battle_flee_roll onwards). */
/* 1 with a chance of (sum of the side's (255 - MonsterStats.initiative) minus the other side's), 0..100 percent */
s32 battle_flee_roll(s32 side);
/* who won: 0/1 = that side, 2 = draw; *out = 1 both sides alive, -1 none, 0 otherwise; a side with BattleSide.fled set
   has given up */
s32 battle_result(s32* out);
/* move *cur towards *target by at most step; 1 if it changed */
s32 battle_count_toward(s32 step, u16* target, u16* cur);
void battle_hp_display_update(void); /* battle_count_toward for the shown hp of every monster (step = hp_max / 32) */
void battle_score_display_update(void); /* move BattleSide.score_shown towards score by at most 10, both sides */
/* battle_count_toward on the monster's experience (result window counter) */
s32 battle_exp_display_step(s32 side, s32 mon);
/* recompute the monster's roster record at its displayed experience (roster_grow) */
s32 battle_mon_regrow(s32 side, s32 mon);
s32 battle_marshal_exp_display_step(s32 side); /* battle_count_toward on the marshal's experience */
void battle_add_marshal_exp(s32 side, s32 add); /* add to the marshal's experience in the army slot, capped at 0xFFFF */
s32 battle_marshal_regrow(s32 side); /* recompute the marshal record at its displayed experience (marshal_grow) */
/* experience catch-up: the monsters listed in BattleSide.merged_mask get experience to reach the lead monster's
   (BattleSide.merged_into), via battle_add_exp; they all drop to 0 hp if the lead is defeated */
void battle_exp_catch_up(s32 side);
/* pick one target out of mask. mode 0 = the monster itself half the time, else a random monster of the same side;
   3 = a random monster of the other side. Other modes return mask unchanged; 0 if mask is empty */
s32 battle_pick_target(s32 side, s32 mon, s32 mode, s32 mask);
s32 battle_compare(s32 op, s32 a, s32 b); /* comparison selected by op: 0 <, 1 <=, 2 ==, 3 !=, 4 >=, 5 >, 6 always */
/* AI: 1 in 10 chance to switch BattleState.phase to 0xC (1 = done); the arguments are passed by battle_ai_choose but
   unused */
s32 battle_ai_maybe_wait(s32 side, s32 mon);
/* AI: 1 in 6 chance to switch BattleState.phase to 0xB (1 = done); the arguments are unused */
s32 battle_ai_maybe_guard(s32 side, s32 mon);
/* AI: look through the monster's skill cards (not heal-only or revive types). Each usable one has a 1 in 3 chance to be
   chosen: that sets the target mask (BattleState.targets), the skill slot and phase 0x12; 1 if one was chosen */
s32 battle_ai_skill_card(s32 side, s32 mon);
/* AI: 1 in 3 chance to use the monster's special attack (special.target_kind 2 and 4 never, 3 only if it targets the enemy
   or has a value). Sets the target mask, phase 0x12; 1 if chosen */
s32 battle_ai_special(s32 side, s32 mon);
/* AI: attack the weakest enemy below 30 percent hp, else (1 in 3) the strongest, else a random one: sets the target
   mask and phase 0x12; 0 if no target */
s32 battle_ai_attack(s32 side, s32 mon);
/* AI: cure a status of the own side with the special attack or a skill card of effect 3; 1 if chosen */
s32 battle_ai_cure(s32 side, s32 mon);
/* AI: a monster in trouble (hp under 30 percent or energy <= 1) uses a combination skill (effect 6) with a partner
   (battle_side_combo / battle_pair_combo); 1 if chosen */
s32 battle_ai_combo(s32 side, s32 mon);
/* AI: heal a side's monster under 50 percent hp with the special attack (special.target_kind 2) or a skill card of effect 0;
   1 if chosen */
s32 battle_ai_heal(s32 side, s32 mon);
/* AI: revive a defeated monster of the own side with the special attack (special.target_kind 4) or a skill card of effect 1;
   1 if chosen */
s32 battle_ai_revive(s32 side, s32 mon);
/* AI: choose the monster's action in priority order (revive, heal, combination, status cure, special attack, skill
   card, ...). Else attack (battle_ai_attack), else phase 0xC. A monster with status bit 6 only attacks */
void battle_ai_choose(s32 side, s32 mon);
/* battle start: arena camera set-up (cursor positions, centre, distances of the 30 camera positions) and a random
   number of cursor steps */
void battle_cam_setup(void);
/* battle start: build the arena of the story: lights, fog, the 20 scenery models and their tint */
void battle_build_arena(s32 arena, s32 story);
/* battle scene enter: reset BattleState, set the terrain, load assets and models, set up the camera; flags 0x10 =
   intro, 8 = fix model alpha, 4 = load assets */
void battle_enter(s32 flags, s32 arena, s32 story);
/* one frame of the acting monster's turn (BattleState.phase machine: command menus, target selection, special attacks,
   skills, combinations, defend, flee and the other phases up to 0x7E) */
void battle_turn_step(s32 side, s32 mon);
/* battle scene update: input, HUD fades, turn queue and effect bookkeeping, results (phases 0x7F..0x83), then
   battle_turn_step for the acting monster */
void battle_update(void);
void battle_exit(void); /* battle scene exit: asset filter reset, restores the debug level and the step flag */
/* 1 if one of the monster's equipped skill cards is a permanent stat card of sub effect 2 */
s32 battle_has_special_card(MonsterStats* st);
/* battle start: apply the monster's abilities and its special attack's link partners (flags & 2). Abilities are
   applied with flags & 1: ability kinds 1 status, 2 immunity, 3 attack bonus, 0x15 damage reduction */
void battle_apply_mon_abilities(s32 flags, s32 side, s32 mon);
/* BattleSide.marshal_active = the marshal's ability is unlocked at its level and is kind 4 */
void battle_marshal_ability(s32 side);
/* battle start: attach the army monsters to both sides (battle_mon_init). With flags & 8, reset the model alpha of the
   monsters whose model is not the right one. Then apply the abilities (battle_apply_mon_abilities) */
void battle_attach_all(s32 flags);
/* battle start: pick and play the battle music (and the cue 0x1009) by story, scene and the enemy marshal */
void battle_start_music(void);
/* reset a battle monster's per-battle state; from != NULL also (re)attaches the army slot monster (if its id is
   valid) */
void battle_mon_reset(BattleMonster* m, ArmySlotMonster* from);
/* battle start: load the sound banks and queue the effect modules of the monsters in mask (their id and the special
   attack's module) */
void battle_load_mon_assets(s32 mask);
/* monster filter: the monsters of mask whose stat passes battle_compare(op, stat, ref). The stat is mode & 0x7F:
   0 hp percent, 1 attack, 2 defence, 3 rating, 4 status effects (the number of each active status), 5 energy. With
   mode bit 7 only the single best one (ref follows) */
s32 battle_mask_filter_stat(s32 mask, s32 mode, s32 op, s32 ref);

#ifdef TARGET_PC
/* Optional hooks for two-player battles; each is NULL by default, which keeps the original behaviour. */
extern s32 (*battle_pad_port_hook)(s32 side); /* pad port that side's commands are read from (NULL: port 0) */
/* pad ports (bit n = port n) that battle_update's shared reads (plate toggle, START summary) OR together (NULL: port 0
   only) */
extern u32 (*battle_pad_mask_hook)(void);
/* nonzero: battle_can_continue returns 0, so the battle ends and is decided by score (NULL: never) */
extern s32 (*battle_force_end_hook)(void);
/* nonzero: side's command menu rows, target markers and formation window, and the pointing hand (model slot 0x27) over
   its acting monster, are not drawn; their state still updates (NULL: shown) */
extern s32 (*battle_hide_menu_hook)(s32 side);
/* asked each frame side's command menu waits for input (turn phase 5); nonzero: the monster takes Wait as from the menu
   (NULL: no limit) */
extern s32 (*battle_turn_timeout_hook)(s32 side);
/* asked each frame a computer side (BattleSide.cpu set) is in battle_turn_step. Nonzero: that frame's buttons read as B
   (0x200, back) for it. Meant for the sub-menu phases 8, 0x13-0x16, 0x7D, 0x7E (NULL: never) */
extern s32 (*battle_cpu_menu_back_hook)(s32 side, s32 phase);
/* nonzero: no side-0 result view. Phase 0x81 goes to 0x83 once the result popups end (no win/lose jingle, no
   experience windows, no level-ups), and the pointing hand is hidden from 0x7F on. Must answer the same on both
   machines (NULL: shown) */
extern s32 (*battle_skip_results_hook)(void);
/* the side (0 or 1) drawn as the player's: its HP plates, status icons and command banners at the bottom, and its
   score on the left of the START summary. NULL: side 0 */
extern s32 (*battle_view_side_hook)(void);
/* draw only: the view matrix the battle projects its 2D popups and target markers with; returns view or a replacement
   (NULL: view) */
extern MtxPtr (*battle_screen_view_hook)(MtxPtr view);
#endif

#endif /* GAME_BATTLE_H */
