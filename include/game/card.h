/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Monster ("card"), marshal and skill static tables plus the per-player
 * roster entry. The tables themselves live in .rodata and are accessed through
 * range-checked getters (fn_800A58D4, fn_800A568C, fn_800A5660, ...).
 *
 * Bitfields follow MWCC rules: the first declared member takes the most
 * significant bits.
 */
#ifndef GAME_CARD_H
#define GAME_CARD_H

#include <dolphin/types.h>
#include <stddef.h> /* uintptr_t */

#ifndef GAME_STATIC_ASSERT
#define GAME_STATIC_ASSERT(name, cond) typedef char name[(cond) ? 1 : -1]
#endif
#define GAME_OFFSETOF(type, member) ((uintptr_t) & ((type*) 0)->member)

/* Number of monsters in the static table (ids 0..0xBA); MONSTER_NONE marks an empty slot. */
#define MONSTER_COUNT 0xBB
#define MONSTER_NONE 0xBB
/* The per-player roster only covers ids 0..0xB0. Ids 0xB4..0xB6 are aliases of 0xA1..0xA3. */
#define ROSTER_COUNT 0xB1
#define MARSHAL_COUNT 0x39 /* marshal ("leader") types 0..0x38 */
#define MARSHAL_NONE 0xFF
#define SKILL_COUNT 0x3D   /* skill/magic card types 0..0x3C */
#define SKILL_NONE 0xFF
#define MAX_LEVEL 99
#define ROSTER_UNASSIGNED 0xA /* MonsterRoster.formation of a monster that belongs to no unit */

/*
 * One entry of the static monster table, 0xBB entries at 0x80175540
 * (.rodata, 0x2A5E bytes). Read with fn_800A58D4(id) (returns NULL when id is
 * out of range). Confidence: sizes and the offsets listed are high, meanings
 * are medium; everything not listed is unknown (the first entries show the
 * rest is mostly zero, with sparse values at +0x20..+0x39).
 */
typedef struct MonsterDef {
    /* 0x00 */ u8 unk0_hi : 4;    /* icon index - 0xB, drawn in the status window (unit_80026718.c) */
    /* 0x00 */ u8 growth_class : 4; /* row of the level-up table at 0x801782A0 (fn_800A63AC) */
    /* 0x01 */ u8 slot_mask : 4;  /* bit n set: usable in unit slot n (fn_800A56B8); fn_800A7F74 unlocks the monsters with bit 2 */
    /* 0x01 */ u8 energy : 4;     /* initial MonsterRoster.energy */
    /* 0x02 */ u8 move_kind : 4;  /* movement kind (MonsterStats.move_kind) */
    /* 0x02 */ u8 speed : 4;      /* map speed class 0..4 (MonsterStats.speed) */
    /* 0x03 */ u8 size_class;     /* high nibble * unit scale = map unit radius (fn_8001A27C) */
    /* 0x04 */ u8 unk4;           /* -> MonsterStats.unk3 (clamped 0..99) */
    /* 0x05 */ u8 unk5;           /* -> MonsterRoster.unk2 */
    /* 0x06 */ u8 aff[3];         /* initial MonsterRoster.aff[] (three u8 affinity values, compared with the marshal's) */
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;           /* used by the card UI */
    /* 0x0B */ u8 unkB;           /* used by the card UI */
    /* 0x0C */ union {
        struct {
            u16 fx_module : 12;   /* effect module id of the monster's special attack (fn_800A90AC kind 1), 0xFFF = none (fn_800C0B8C) */
            u16 unkC_lo : 4;      /* = b.fx_arg */
        } w;
        struct {
            u8 pad0;
            u8 unkD_hi : 4;
            u8 fx_arg : 4;        /* low nibble of byte 0x0D: the argument of the effect module (fn_800A8D74) */
        } b;
    } fxm;                        /* two views of one halfword; the table is written through w, the first member. On the console
                                     (bit-fields from the top of a big-endian halfword) b.fx_arg is the low nibble of the second
                                     byte = unkC_lo; with bit-fields allocated from the bottom (clang, gcc, MSVC) it lands on the
                                     same bits, so both views read the same values on either platform. unkD_hi is the low nibble
                                     of fx_module on the console and bits 8..11 of it on a little-endian host: nothing reads it. */
    /* 0x0E */ u16 base_hp;       /* initial MonsterRoster.hp */
    /* 0x10 */ u16 base_atk;      /* initial MonsterRoster.atk */
    /* 0x12 */ u16 base_def;      /* initial MonsterRoster.def */
    /* 0x14 */ u16 size_x;        /* model size in tenths of a unit (fn_800A5828 divides by 10): width */
    /* 0x16 */ u16 size_y;        /* height */
    /* 0x18 */ u16 size_z;        /* depth */
    /* 0x1A */ u16 anim_win[2][2]; /* battle: two windows {first, last} of animation frames (fn_800B3958 turns the position of the model's current frame in a window into how far the monster has moved, the second window counts back) */
    /* 0x22 */ struct {
        u8 req_level;             /* 0x22: passive ability is active once the monster has reached this level, 0 = none (fn_800B6E00) */
        u8 kind;                  /* 0x23: 0 = status effect on hit, 1..7 = attack bonus against a monster icon class kind - 1, 8 = raises the target's MonsterStats.unk4, 9 = may drain energy */
        u16 value;                /* 0x24 */
    } pas;
    /* 0x26 */ struct {
        u8 req_level;             /* 0x26: the special attack is usable once the monster has reached this level, 0 = none (fn_800C068C) */
        u8 target_kind;           /* 0x27: 4 = the special attack uses the second filter (fn_800B7CFC), 8 reads as 0 */
        u8 target_mode;           /* 0x28: which monsters the special attack targets, the same codes as SkillDef.target_mode (fn_800B7CFC) */
        u8 eff_up;                /* 0x29: nonzero = the monster's special effect adds eff_val to the target's stat, 0 = subtracts (fn_800B53D8, fn_800B5544, fn_800B56B0) */
        u16 eff_val;              /* 0x2A */
        u16 eff_val2;             /* 0x2C (fn_800B5A04: with eff_val the two arguments of fn_800B81C0) */
    } fx;
    /* 0x2E */ struct {
        u8 req_level;             /* trait is active once the monster has reached this level, 0 = none */
        u8 kind;                  /* trait kind 0..15, see fn_800A5CFC */
        u16 value;                /* argument of the trait: fn_800C068C adds it to the attack (kind 3), or passes it to fn_800B81C0 (kind 1) */
    } trait[3];                   /* 0x2E, 0x32, 0x36 */
} MonsterDef;                     /* size 0x3A */
GAME_STATIC_ASSERT(assert_sizeof_MonsterDef, sizeof(MonsterDef) == 0x3A);
GAME_STATIC_ASSERT(assert_MonsterDef_trait, GAME_OFFSETOF(MonsterDef, trait) == 0x2E);

/*
 * One entry of the monster level-up table (12 growth classes x 20 level groups of 5 levels, 0x801782A0, 0x4B0
 * bytes): per level reached in the group, atk and def grow by a random value in [min, max], hp by hp + a random
 * value in [min, max], and every 5th level energy by energy (fn_800A63AC). Confidence: high.
 */
typedef struct GrowthRec {
    /* 0x00 */ u8 min;
    /* 0x01 */ u8 max;
    /* 0x02 */ u8 hp;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 energy;
} GrowthRec; /* size 5 */

/*
 * Marshal ("leader") static table, 0x39 entries at 0x80177F9E (0x23A bytes).
 * Read with fn_800A568C(id). Confidence: medium.
 */
typedef struct MarshalDef {
    /* 0x00 */ u8 growth_class : 4; /* high nibble: row of the level-up table at 0x80178750 (3 bytes per row) */
    /* 0x00 */ u8 stat_a : 4;       /* low nibble: initial stat a (MarshalRec.stat_a) */
    /* 0x01 */ u8 stat_b : 4;       /* high nibble: initial stat b */
    /* 0x01 */ u8 stat_c : 4;       /* low nibble: initial stat c */
    /* 0x02 */ u8 aff[3];           /* three u8 affinity values compared with the monsters' */
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 ability_level;    /* level at which the marshal ability becomes active (0 = none), fn_800A5CFC/fn_800C096C */
    /* 0x07 */ u8 ability;          /* ability kind (4 = special case in fn_800C096C) */
    /* 0x08 */ u8 unk8[2];
} MarshalDef;                       /* size 0xA */
GAME_STATIC_ASSERT(assert_sizeof_MarshalDef, sizeof(MarshalDef) == 0xA);

/*
 * Skill / magic card static table, 0x3D entries at 0x801788BE (0x3D * 0xE =
 * 0x356 bytes; dtk's symbol is larger because other tables follow). Read with
 * fn_800A5660(id).
 * Players carry up to 0x200 skill cards (GameData.skill_cards) and equip up
 * to three per monster (MonsterRoster.skill[]). Confidence: field offsets
 * high, meanings medium (derived from fn_80008F64 healing items and the stat
 * code in fn_800A5CFC).
 */
typedef struct SkillDef {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 category : 4;    /* high nibble: 0 = permanent stat card (adds to the monster), non-zero = usable item/spell */
    /* 0x01 */ u8 target_mode : 4; /* low nibble: 0 = one monster, 1 = all three, 2 = (revive) */
    /* 0x02 */ u8 effect;          /* 0 heal %, 1 revive, 8..10 other; see fn_80008F64 */
    /* 0x03 */ u8 sub_effect;      /* 4 = grants +1 speed and +10 to unk3 in fn_800A5CFC */
    /* 0x04 */ u16 value;          /* percentage / stat amount */
    /* 0x06 */ u16 value2;
    /* 0x08 */ u16 start_stock : 1; /* bit 15: set for the cards of the new-game stock (fn_800A7F74 adds three of each to the skill_cards array) */
    /* 0x08 */ u16 price : 15;     /* shop price (base nodes copy it, fn_8001AAF0) */
    /* 0x0A */ u16 refill_price : 13; /* high 13 bits of the halfword at +0x0A: price per use to recharge (fn_80008E58) */
    /* 0x0A */ u16 max_uses : 3;   /* low 3 bits: charges, also the count stored in MonsterRoster.skill[].uses */
    /* 0x0C */ union {            /* same two views as MonsterDef.fxm; the table is written through w */
        struct {
            u16 fx_module : 12;   /* effect module id of the skill (fn_800A90AC kind 1) */
            u16 unkC_lo : 4;      /* = b.fx_arg */
        } w;
        struct {
            u8 pad0;
            u8 unkD_hi : 4;
            u8 fx_arg : 4;        /* low nibble of byte 0x0D: the argument of the effect module (fn_800A8D74) */
        } b;
    } fxm;
} SkillDef;                        /* size 0xE */
GAME_STATIC_ASSERT(assert_sizeof_SkillDef, sizeof(SkillDef) == 0xE);

/*
 * One monster of one player, GameData.army[side].roster[id]. 0x14 bytes.
 * Created from the static MonsterDef by fn_800A66F4 and levelled by
 * fn_800A63AC (random growth per level, HSD_Rand). Confidence: high for
 * offsets/widths, medium for meanings.
 */
typedef struct MonsterRoster {
    /* 0x00 */ u8 flag7 : 1;
    /* 0x00 */ u8 flag6 : 1;       /* "seen/owned" flag read by fn_800A7550, set by fn_800A7770 */
    /* 0x00 */ u8 formation : 6;   /* formation (0..9) the monster is assigned to, ROSTER_UNASSIGNED = none; set by fn_800A73AC */
    /* 0x01 */ u8 unk1_hi : 4;     /* never written */
    /* 0x01 */ u8 energy : 4;      /* 0..12, +table value every 5th level; MonsterStats.energy_max */
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 aff[3];          /* three affinity values (0x03..0x05) */
    /* 0x06 */ u16 hp;             /* grows with level, clamp 9999 */
    /* 0x08 */ u16 atk;
    /* 0x0A */ u16 def;
    /* 0x0C */ u16 exp;            /* level = fn_800A54A8(exp), table of u16 thresholds at 0x801781D8 */
    /* 0x0E */ struct {
        u8 id;                     /* SkillDef index, SKILL_NONE (0xFF) = empty */
        u8 uses;
    } skill[3];                    /* equipped skill cards */
} MonsterRoster;                   /* size 0x14 */
GAME_STATIC_ASSERT(assert_sizeof_MonsterRoster, sizeof(MonsterRoster) == 0x14);
GAME_STATIC_ASSERT(assert_MonsterRoster_skill, GAME_OFFSETOF(MonsterRoster, skill) == 0x0E);

#endif /* GAME_CARD_H */
