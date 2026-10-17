/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Prototypes of src/game/effect.c, the battle scene unit (0x800ACDB8-0x800C204C;
 * despite its name it is the battle code, the effect modules are separate, see
 * effect_module.h). The battle state is BattleState in battle.h.
 *
 * Monster handle masks: many functions take (or build) a bit mask of monsters,
 * bit side * 8 + monster (side 0..1, monster 0..2). fn_800AE47C pops the lowest
 * set bit of a mask and says which monster it was; the "model" wrappers at the
 * start of the unit apply a model.c function to every monster of a mask (the
 * mask is consumed: the wrappers only act on the first monster, except
 * fn_800ACFE0 which averages over all of them).
 */
#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <game/battle.h>
#include <game/marshal.h>
#include <game/unit_800A9AB8.h>

/* Monster handle mask bit of monster `mon` of side `side` (BattleState.acting uses the same encoding). */
#define BATTLE_HANDLE(side, mon) (1 << ((side) * 8 + (mon)))

/*
 * Model wrappers. The first argument is a handle mask; the wrappers pop its first monster with fn_800AE47C, resolve
 * its ModelSlot with fn_800AE52C and call the model.c function on it. They return 0 when the mask is empty. The
 * effect modules (effect/*_MODULE.MRG) import most of these.
 */
s32 fn_800ACDB8(s32 mask, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* part_mask, s32 flag); /* model_spawn_afterimage: start an afterimage */
s32 fn_800ACE40(s32 mask, s32 index, Vec* out);  /* fn_8009575C: world position of attachment point `index` */
s32 fn_800ACEB0(s32 mask, s32 index, s32 value); /* fn_80095844: set the joint of attachment point `index` */
s32 fn_800ACF20(s32 mask, Vec* rot);             /* model_set_rot: set the model rotation (radians) */
s32 fn_800ACF80(s32 mask, Vec* out);             /* model_get_rot: get the model rotation */
s32 fn_800ACFE0(s32 mask, Vec* out);             /* mean of model_get_center (bounds centre) over all monsters of mask; 0 if none had one */
s32 fn_800AD120(s32 mask, Vec* out);             /* model_get_center: bounds centre of the model */
s32 fn_800AD180(s32 mask, Vec* out);             /* fn_800AD20C(monster, facing the way the battle camera looks, out) */

/*
 * Positions of the monsters on the arena. A side's three monsters stand side by side (monster 1 to the right of
 * monster 0, monster 2 to the left, monster 0 in front), spaced by their model sizes (MonsterDef.size_x / size_z are
 * tenths of a unit, hence / 20 for half an extent); side 1 is the mirror image.
 */
s32 fn_800AD20C(s32 side, s32 mon, Vec* rot, Vec* out); /* arena position of the monster plus half its model size rotated by rot (NULL = the model's own rotation); 0 on bad input */
s32 fn_800AD378(s32 side, s32 mon, Vec* out);           /* the monster's place in the formation, 1 = ok */
s32 fn_800AD684(s32 side, s32 mon);                     /* put the monster's model on its place in the formation (model_set_pos) */

/* Floating number popups (BattlePopup). */
void fn_800AD6E4(BattlePopup* popup, Vec* pos); /* draw one popup (number or text) at the screen position of the world position pos */
void fn_800ADE38(void);                         /* draw all popups, farthest from the camera first */
s32 fn_800AE080(void);                          /* advance every popup one frame, 1 if any is alive */
s32 fn_800AE140(s32 slot);                      /* number of popup rows already in use by model slot `slot` (kind 5 counts double) */
s32 fn_800AE1F0(s32 kind, s32 slot, s32 target, s32 duration, s32 delay, s32 age_max, s32 hold); /* spawn a popup (target value, frames to count up, delay, frames of age, frames to hold), 1 = ok, 0 = none free or bad arguments */

/*
 * Monster filters. flags: bit 0 alive, bit 1 defeated, bits 3..9 monster class == flag index - 3
 * (fn_800B791C), bit 10 has an active trait (fn_800B786C).
 */
s32 fn_800AE304(s32 flags, s32 mask); /* the monsters of mask that pass the filter, as a mask */
s32 fn_800AE398(s32 flags, s32 side, s32 mon); /* 1 if the monster passes the filter */
s32 fn_800B786C(s32 side, s32 mon);
s32 fn_800B791C(s32 side, s32 mon, s32 cls);
s32 fn_800B7960(s32 side, s32 mon);
s32 fn_800B799C(s32 side, s32 mon);

/* Drawing helpers of the battle HUD. */
void fn_800AE768(s32 side, s32 x, s32 y, s32 alpha, f32 scale); /* team plate: marshal frame and name of the side's formation, the three monster icons */
void fn_800AEA74(u8 t); /* intro transition frame t (0..50): fades a black screen, slides and zooms the two team plates, spins the emblem */
void fn_800B1200(s32 x, s32 y, s32 side, s32 mon, s32 alpha); /* result window for one monster: name, level and experience before the battle, stat rows that changed (before -> after), a level-up marker */
void fn_800B0F58(s32 x, s32 y, u8 alpha); /* two-sided summary panel: both formations' portraits and their scores */
s32 fn_800B0B18(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, GXColor* color); /* portrait of the monster in a window (x, y, w, h) with the window colour; 0 if there is none */
s32 fn_800B0C74(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, u8 alpha);       /* the same with a neutral window of the given alpha */
s32 fn_800B0DC4(s32 side, s32 x, s32 y, s32 w, s32 h, u8 alpha);                /* portrait of the side's marshal in a window; 0 if the formation has none */
void fn_800B05FC(s32 mode, s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim); /* filled rectangle (x, y, w, h) with an RGBA colour, the RGB scaled by BattleState.hud_dim when dim != 0; mode = prim_set_blend_mode mode */
void fn_800B07F0(s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim, f32 scale);  /* highlight bar: two gradient quads (dark edges, bright middle row), width w * scale */
void fn_800B0420(s32 width, s32 x0, s32 y0, s32 x1, s32 y1, u32 color);       /* line (x0, y0)-(x1, y1) of the given width (fn_800A00FC) with an RGBA colour */
void fn_800AF4E0(u8 alpha, u8 fade_alpha); /* action HUD: the acting side's formation window, the selection marker and the sliding selection frame */
void fn_800C21E0(ArmySlotMonster* m, int kind, int idx, s32* name, s32* desc); /* (unit_800C204C.c) message ids of the selected monster's marker window, -1 = none; must match include/game/unit_800C204C.h */
void fn_800C204C(int kind, int flag, int msg_a, int msg_b, u8 alpha);      /* (unit_800C204C.c) draw the marker window; must match include/game/unit_800C204C.h */
void fn_800AEEF0(u8 alpha);     /* command banner: window and text for the selected monster (name, class, skill name or a fixed message) */
s32 fn_800AED60(void);          /* draw the intro transition if it is running (1) */
s32 fn_800AEDA0(void);          /* advance the intro transition, 1 while it (or a pending load of category 3) is running */
s32 fn_800AEE20(s32 load);      /* load the formation's marshal and monster assets (when load != 0), reset the intro; returns 1 */
s32 fn_800AF7EC(s32 kind, s32 sub, s32 index, s32 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey); /* image (kind, sub, index) at the screen rectangle (x, y, w, h), source rectangle (ox, oy)-(ex, ey) in texels (< 0: the whole image), the edges fade out (feathered border); 1 = drawn */
s32 fn_800B0110(s32 kind, s32 sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey);
s32 fn_800B03E8(s32 kind, s32 sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h); /* fn_800B0110 with the whole image */
s32 fn_800B00D8(s32 kind, s32 id, s32 flag, s32 alpha, f32 x, f32 y, f32 w, f32 h); /* fn_800AF7EC with no offset and natural scale */

/* Monster handles and per-side accessors. */
s32 fn_800AE47C(s32* mask, s32* side, s32* mon); /* pops the lowest monster of *mask: 1 and its side and monster, 0 when the mask is empty */
s32 fn_800AE52C(s32 side, s32 mon);              /* ModelSlot of the monster (BattleSide.model_slot), -1 when out of range */
void fn_800AE578(s32 flags);                     /* assign the model slots of the six monsters (flags & 0x10: slots 0..5, else the arena layout) */
s32 fn_800AE5FC(s32 side);                       /* BattleSide.flag_b0, -1 for a bad side */
s32 fn_800AE63C(s32 side, s32 value);            /* flag_b0 = (value == 1) */
s32 fn_800AE69C(void);                          /* BattleState.unk415 */
s32 fn_800AE6AC(s32 side);                       /* BattleSide.unk104 */
s32 fn_800AE6DC(s32 side);                       /* BattleSide.army_slot, -1 for a bad side */
s32 fn_800AE710(s32 side, s32 slot);             /* BattleSide.army_slot = slot (0..7) */

/*
 * The battle command menu: 4 rows (0 = main commands, 1 = skills, 2 and 3 = other lists) of 7 entries, filled in by
 * fn_800B2CEC. Statically initialised (.data at 0x8018C3E8), the code only changes `enabled` and, in row 1, `text`.
 */
typedef struct BattleMenuEntry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 enabled : 1; /* set by fn_800B2CEC from the availability mask */
    /* 0x02 */ u8 kind : 7;    /* the style passed to the text routines; 0, 1 and 3 have meanings in fn_800B2CEC */
    /* 0x03 */ u8 pad3;
    /* 0x04 */ void* name;     /* label (u16 glyph codes or a format string), NULL = unused entry */
    /* 0x08 */ u16 text;       /* bit 14 set: glyph count + 0x4000 (name points to the codes); else bits 12..0 = message index (0 = name is a printf string) */
    /* 0x0A */ u16 pad;
} BattleMenuEntry; /* size 0xC */

typedef struct BattleMenuRow {
    BattleMenuEntry e[7];
} BattleMenuRow; /* size 0x54 */

/* Batch 2 (fn_800B1C28 onwards). */
void fn_800B1C28(s32 x, s32 y, s32 side, s32 alpha); /* result window for a side's marshal: name, level and experience, the stat rows that changed, a level-up marker */
void fn_800B2520(s32 x, s32 y, s32 side, s32 mon, s32 alpha); /* monster status plate: hp, status icons, energy pips */
s32 fn_800B2ACC(s32 frame, s32 x, s32 y, s32 alpha); /* portrait cell `frame` (0..2) of the 64 x 64 sheet (asset kind 0, index 8) at (x, y) centre; 0 on bad input */
void fn_800B2CEC(TextBlock* block, s32 side, s32 mon, s32 group, s32 page, u8 color); /* fill and show one row (group 0..3) of the command menu for the monster: availability mask, labels, text slots */
s32 fn_800B804C(s32 side, s32 mon);
s32 fn_800B7ED4(s32 side, s32 mon, s32* out);
s32 fn_800B7BFC(s32 side, s32 mon, s32* out);
s32 fn_800B79D8(s32 side, s32 row);
void fn_800B3080(void); /* battle HUD draw: target markers, command menu rows, action HUD, banner, monster plates, result window, summary panel */
int fn_800C2330(void); /* (unit_800C204C.c); must match include/game/unit_800C204C.h */
s32 fn_800B3494(s32 side, s32 mon, s32 fade); /* model fade and status tint of one monster; 1 while its alpha is still changing */
void fn_800B36EC(void);                       /* fn_800B3494 for all six monsters, fading in turn */
void fn_800B3760(void);                       /* per-frame battle start-up and monster fade */
void fn_800B3808(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b, f32 t); /* move monster a towards monster b by t */
void fn_800C13C4(s32 a);
void fn_800C10B4(void);
void fn_800B9698(s32 mode, s32 target_mask, s32 slow); /* place the battle camera for cursor mode 0..2 (arena positions, framed on the monsters of target_mask) and set the slow-motion flag */
void fn_800B3958(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b); /* move monster a along the line to monster b following its attack animation */
void fn_800B3AB0(s32 side, s32 mon, f32 t); /* turn the monster's model between the side's facing and the battle camera direction */
void fn_800B3C00(s32 side, s32 mon, s32 mode); /* drives the monster's model animation for the battle action mode (1..3 idle/attack loops, 4 reset) */
void fn_800C0B00(BattleMonster* m, ArmySlotMonster* from); /* (re)initialise a battle monster from an army slot monster, NULL clears it */
void fn_800C0CF4(s32 a, s32 mask);
void fn_800C1BC0(s32 a);
void fn_800B3DB8(s32 side, s32 mon); /* skill effect: replace the monster with a newly built one (summon/transform) */
s32 fn_800B3FF8(s32 side, s32 arg, s32 mon); /* run the skill's effect module step, then the summon of fn_800B3DB8 once it reports done (1 = finished) */
void fn_800B40A8(s32 side, s32 mon); /* summon variant of fn_800B3DB8 for the targets in BattleState.unk3F4 */
s32 fn_800B99B0(s32 side, s32 mon, s32 skill); /* play the sound cues of the skill card's item slot that match the current animation */
s32 fn_800B4264(s32 side, s32 arg, s32 mon); /* fn_800B3FF8 for the summon variant fn_800B40A8 */
void fn_800B4308(s32 side, s32 mon, s32 tside, s32 tmon); /* debuff: lower the target's attack and energy by the skill's values */
s32 fn_800B43F0(s32 side, s32 mon, s32 mask); /* debuff skill over a target mask; 0 while its effect module runs, 1 when done */
void fn_800B44E4(s32 side, s32 mon, s32 tside, s32 tmon); /* buff/heal skill: raise the target's attack, or restore energy (sub effect 6), or drain the other two monsters' hp into the attack (5) */
s32 fn_800B81C0(BattleMonster* m, s32 a, s32 b);
void fn_800BA328(s32 side, s32 v);
s32 fn_800B4760(s32 side, s32 mon, s32 mask); /* buff/heal skill over a target mask (fn_800B44E4 for each); 0 while its effect module runs, 1 when done */
void fn_800B4854(s32 side, s32 mon, s32 tside, s32 tmon);
s32 fn_800B494C(s32 side, s32 mon, s32 mask);
void fn_800B4A40(s32 side, s32 mon, s32 tside, s32 tmon); /* damage skill: hp loss with a random spread, experience and score when the target falls */
s32 fn_800B4E44(s32 side, s32 mon, s32 mask); /* damage skill wrapper (fn_800B4A40); while the effect module runs it plays animation mode r (fn_800B3C00) */
void fn_800B4F7C(s32 side, s32 mon, s32 tside, s32 tmon); /* revive skill: bring a defeated monster back with half its max hp */
s32 fn_800B50CC(s32 side, s32 mon, s32 mask);
void fn_800B51C0(s32 side, s32 mon, s32 tside, s32 tmon); /* heal skill: hp + max hp * value / 100 */
s32 fn_800B52E4(s32 side, s32 mon, s32 mask);
void fn_800BA474(s32 side, s32 mon, s32 v);
void fn_800BA728(s32 side, s32 mon, s32 a, s32 b);
void fn_800C0F48(s32 side, s32 mon, s32 v);
void fn_800B53D8(s32 side, s32 mon, s32 tside, s32 tmon); /* monster special effect: add to or remove from the target's energy */
s32 fn_800B5458(s32 side, s32 mon, s32 mask);
void fn_800B5544(s32 side, s32 mon, s32 tside, s32 tmon); /* monster special effect on the target's MonsterStats.unk4 */
s32 fn_800B55C4(s32 side, s32 mon, s32 mask);
void fn_800B56B0(s32 side, s32 mon, s32 tside, s32 tmon); /* monster special effect on the target's attack */
s32 fn_800B5730(s32 side, s32 mon, s32 mask);
s32 fn_800B9A90(s32 trigger, s32 side, s32 mon); /* play the sound cues of the monster whose trigger and animation match; 0 if the monster or the sound group is not available */
void fn_800B581C(s32 side, s32 mon, s32 tside, s32 tmon); /* revive effect without the skill power */
s32 fn_800B5918(s32 side, s32 mon, s32 mask);
void fn_800B5A04(s32 side, s32 mon, s32 tside, s32 tmon);
s32 fn_800B5AE4(s32 side, s32 mon, s32 mask, s32 mask_b);
s32 fn_800B5C1C(s32 side, s32 mon, s32 tside, s32 tmon); /* 1 if the monster's special effect lands on the target (random check on MonsterStats.unk3, always for the own side) */
void fn_800B5D38(s32 side, s32 mon, s32 tside, s32 tmon); /* monster special effect: heal the target by a percentage of its max hp that grows with the user's level */
s32 fn_800B5E0C(s32 side, s32 mon, s32 mask);
void fn_800B5EF8(s32 side, s32 mon, s32 tside, s32 tmon); /* special attack: damage from the monster's attack plus its effect value, critical hit chance from MonsterStats.unk3, defeat rewards */
s32 fn_800B62F8(s32 side, s32 mon, s32 mask); /* fn_800B5EF8 for each target of mask; 0 while its effect module or the model plays, 1 when done */
void fn_800B6414(s32 side, s32 mon, s32 tside, s32 tmon); /* special attack variant that also lowers the target's attack, with status reductions */
s32 fn_800B68A0(s32 side, s32 mon, s32 mask_extra, s32 mask); /* fn_800B6414 over mask, popups for the extra targets */
s32 fn_800B6A4C(s32 side, s32 mon, s32 tside, s32 tmon); /* 1 if the special attack lands (random check) */
void fn_800B6B3C(s32 side, s32 mon, s32 tside, s32 tmon); /* counter damage from half the attacker's attack */
void fn_800B6E00(s32 side, s32 mon, s32 tside, s32 tmon); /* special attack with the passive ability and skill cards of the monster (MonsterDef::pas) */
s32 fn_800B76F0(s32 side, s32 mon, s32 tside, s32 tmon);
s32 fn_800B7578(s32 side, s32 mon, s32 mask_a, s32 mask_b); /* move towards the first monster of mask_a, then fn_800B6E00 on the first of mask_b (or a popup when there is none); 0 while the effect module or model plays, 1 when done */
s32 fn_800B7A00(s32 side, s32 mon, s32 skill, s32* out); /* target mask of a skill card used by the monster; *out = the targets that are in range but excluded */
s32 fn_800B7CFC(s32 side, s32 mon, s32* out); /* like fn_800B7A00 for the monster's own special attack (MonsterDef.fx.target_*) */
s32 fn_800B83E4(s32 slot, BattleMonster* m, s32 which); /* one frame of status `which`: random recovery (1 = recovered and cleared), else the damage or heal over time of statuses 0 and 4 */
void fn_800B8758(s32 side, s32 mon); /* run fn_800B83E4 for every active status of the monster */
void fn_800B88A0(s32 side, s32 mon); /* clear the monster's guard flag */
void fn_800B88D8(s32 side, s32 mon); /* reset the turn queue: the monster is the first entry (already acted), the rest empty */
void fn_800B8918(void); /* advance the turn queue position (at most 6) */
s32 fn_800B8938(s32 side, s32 mon); /* remove the monster from the remaining turn queue, 1 if it was in it */
s32 fn_800B899C(void); /* next monster to act as a handle mask, 0 when the battle has to end or the queue is empty */
s32 fn_800B8B0C(void); /* build a new turn queue: living monsters ordered by MonsterStats.unk4 with a random spread of +-25 percent; 0 if there is none */
s32 fn_800B8D20(void); /* 1 while both formations can keep fighting and some monster has energy left */
void fn_800B8DD8(s32 a, s32 c, f32 depth); /* move component c of BattleState.cam vector a by depth plus the largest distance of a monster model behind the camera view plane, clamped to the arena limits */
void fn_800B8FF4(f32 depth); /* fn_800B8DD8 for the current camera cursor */
void fn_800B9024(s32 which, s32 d0, s32 d1); /* step cursor `which` (0..2) by d0 (and d1 for cursor 0) to the next position the arena allows */
void fn_800B91B4(s32 mask_a, s32 mask_b, Vec* eye, Vec* target, f32 margin); /* frame the monsters of mask_a (the camera looks at target, eye is moved back along the view line until their bounds fit the screen plus margin, kept inside the arena radius) and lift eye above the monsters of mask_b that block the view line */
s32 fn_800B9BBC(s32 side, s32 mon, s32 force); /* assign the sound bank of the monster to its group and queue the load of its cue file; 0 if the slot is empty */
s32 fn_800B9C60(s32 side); /* combination (0x00..0xFF id) made by the side's three monsters, -1 if none or one of them is defeated */
s32 fn_800B9D88(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b); /* combination made by two monsters, -1 if none or one is defeated */
s32 fn_800B80CC(s32 side, s32 mon); /* bit mask of the status effects active on the monster */

/* Batch 4 (fn_800B9EBC onwards). */
s32 fn_800B9EBC(s32 side); /* 1 with a chance of (sum of the side's (255 - MonsterStats.unk4) minus the other side's), 0..100 percent */
s32 fn_800BA01C(s32* out); /* who won: 0/1 = that side, 2 = draw; *out = 1 both sides alive, -1 none, 0 otherwise; a side with BattleSide.unk_b2 set has given up */
s32 fn_800BA11C(s32 step, u16* target, u16* cur); /* move *cur towards *target by at most step; 1 if it changed */
void fn_800BA1D8(void); /* fn_800BA11C for the shown hp of every monster (step = hp_max / 32) */
void fn_800BA268(void); /* move BattleSide.unk108 towards unk104 by at most 10, both sides */
s32 fn_800BA40C(s32 side, s32 mon); /* fn_800BA11C on the monster's experience (result window counter) */
s32 fn_800BA594(s32 side, s32 mon); /* recompute the monster's roster record at its displayed experience (fn_800A63AC) */
s32 fn_800BA5F4(s32 side); /* fn_800BA11C on the marshal's experience */
void fn_800BA658(s32 side, s32 add); /* add to the marshal's experience in the army slot, capped at 0xFFFF */
s32 fn_800BA6C4(s32 side); /* recompute the marshal record at its displayed experience (fn_800A5A08) */
void fn_800BAA78(s32 side); /* experience catch-up: the monsters listed in BattleSide.unkD5 get experience to reach the lead monster's (BattleSide.unkD6), via fn_800BA474; they all drop to 0 hp if the lead is defeated */
s32 fn_800BABB8(s32 side, s32 mon, s32 mode, s32 mask); /* pick one target out of mask: mode 0 = the monster itself half the time, else a random monster of the same side; 3 = a random monster of the other side; other modes return mask unchanged; 0 if mask is empty */
s32 fn_800BAD14(s32 op, s32 a, s32 b); /* comparison selected by op: 0 <, 1 <=, 2 ==, 3 !=, 4 >=, 5 >, 6 always */
s32 fn_800BB224(s32 side, s32 mon); /* AI: 1 in 10 chance to switch BattleState.phase to 0xC (1 = done); the arguments are passed by fn_800BBF48 but unused */
s32 fn_800BB2BC(s32 side, s32 mon); /* AI: 1 in 6 chance to switch BattleState.phase to 0xB (1 = done); the arguments are unused */
s32 fn_800BB354(s32 side, s32 mon); /* AI: look through the monster's skill cards (not heal-only or revive types), 1 in 3 chance for each usable one to be chosen: sets the target mask (BattleState.unk3D8), the skill slot and phase 0x12; 1 if one was chosen */
s32 fn_800BB4EC(s32 side, s32 mon); /* AI: 1 in 3 chance to use the monster's special attack (fx.target_kind 2 and 4 never, 3 only if it targets the enemy or has a value): sets the target mask, phase 0x12; 1 if chosen */
s32 fn_800BB64C(s32 side, s32 mon); /* AI: attack the weakest enemy below 30 percent hp, else (1 in 3) the strongest, else a random one: sets the target mask and phase 0x12; 0 if no target */
s32 fn_800BB780(s32 side, s32 mon); /* AI: cure a status of the own side with the special attack or a skill card of effect 3; 1 if chosen */
s32 fn_800BB934(s32 side, s32 mon); /* AI: a monster in trouble (hp under 30 percent or energy <= 1) uses a combination skill (effect 6) with a partner (fn_800B9C60 / fn_800B9D88); 1 if chosen */
s32 fn_800BBBB4(s32 side, s32 mon); /* AI: heal a side's monster under 50 percent hp with the special attack (fx.target_kind 2) or a skill card of effect 0; 1 if chosen */
s32 fn_800BBDB4(s32 side, s32 mon); /* AI: revive a defeated monster of the own side with the special attack (fx.target_kind 4) or a skill card of effect 1; 1 if chosen */
void fn_800BBF48(s32 side, s32 mon); /* AI: choose the monster's action in priority order (revive, heal, combination, status cure, special attack, skill card, ...), else attack (fn_800BB64C), else phase 0xC; a monster with status bit 6 only attacks */
void fn_800C1178(void); /* battle start: arena camera set-up (cursor positions, centre, distances of the 30 camera positions) and a random number of cursor steps */
void fn_800C159C(s32 arena, s32 story); /* battle start: build the arena of the story: lights, fog, the 20 scenery models and their tint */
void fn_800C1D08(s32 flags, s32 arena, s32 story); /* battle scene enter: reset BattleState, set the terrain, load assets and models, set up the camera; flags 0x10 = intro, 8 = fix model alpha, 4 = load assets */
void fn_800BC070(s32 side, s32 mon); /* one frame of the acting monster's turn (BattleState.phase machine: command menus, target selection, special attacks, skills, combinations, defend, flee and the other phases up to 0x7E) */
void fn_800BF650(void); /* battle scene update: input, HUD fades, turn queue and effect bookkeeping, results (phases 0x7F..0x83), then fn_800BC070 for the acting monster */
void fn_800C0590(void); /* battle scene exit: asset filter reset, restores the debug level and the step flag */
s32 fn_800C0604(MonsterStats* st); /* 1 if one of the monster's equipped skill cards is a permanent stat card of sub effect 2 */
void fn_800C068C(s32 flags, s32 side, s32 mon); /* battle start: apply the monster's passive traits (flags & 1: trait kinds 1 status, 2 immunity, 3 attack bonus, 0x15 damage reduction) and its special attack's link partners (flags & 2) */
void fn_800C096C(s32 side); /* BattleSide.marshal_active = the marshal's ability is unlocked at its level and is kind 4 */
void fn_800C0DE8(s32 flags); /* battle start: attach the army monsters to both sides (fn_800C0B00), with flags & 8 reset the model alpha of the monsters whose model is not the right one, apply the passives (fn_800C068C) */
void fn_800C0F4C(void); /* battle start: pick and play the battle music (and the cue 0x1009) by story, scene and the enemy marshal */
void fn_800C0A0C(BattleMonster* m, ArmySlotMonster* from); /* reset a battle monster's per-battle state; from != NULL also (re)attaches the army slot monster (if its id is valid) */
void fn_800C0B8C(s32 mask); /* battle start: load the sound banks and queue the effect modules of the monsters in mask (their id and the special attack's module) */
s32 fn_800BADC0(s32 mask, s32 mode, s32 op, s32 ref); /* monster filter: the monsters of mask whose stat (mode & 0x7F: 0 hp percent, 1 attack, 2 defence, 3 rating, 4 status effects (the number of each active status), 5 energy) passes fn_800BAD14(op, stat, ref); with mode bit 7 only the single best one (ref follows) */

#endif /* GAME_EFFECT_H */
