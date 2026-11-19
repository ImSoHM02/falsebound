/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Monster ("card"), marshal and skill static tables plus the per-player
 * roster entry. The tables themselves are read-only data, accessed through
 * range-checked getters (monster_def_get, marshal_def_get, skill_def_get, ...).
 *
 * Bitfields follow CodeWarrior rules: the first declared member takes the most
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
/* The per-player roster only covers ids 0..0xB0. Ids 0xB4..0xB6 are aliases of 0xA1..0xA3. ROSTER_COUNT is also the
 * asset registry's sub of the blank card picture (card_menu.c, asset_path.c). */
#define ROSTER_COUNT 0xB1

/*
 * Monster ids as the game code tests and uses them (docs/new-monsters.md). On the GameCube build every macro below is
 * the original constant or expression, so the objects are byte-identical:
 *
 *   MONSTER_NONE        the empty slot (formations, army slots)
 *   MONSTER_CAP         entries of the tables indexed by monster id (definitions; the card numbers have one more)
 *   ROSTER_CAP          entries of the per-player roster and of the card menu's arrays indexed by id
 *   MON_IS_ROSTER(id)   "id < ROSTER_COUNT": the id is a monster a player can own and field
 *   MON_NOT_ROSTER(id)  "id >= ROSTER_COUNT" (false for a negative id, as the original comparison)
 *   MON_NOT_DEF(id)     "id >= MONSTER_COUNT": the id has no definition (callers test id < 0 first)
 *   MON_MSG(id, msg)    a text message of monster `id` computed by the game's formula `msg` (name id + 0xB7, ...)
 *   MON_ART(id)         the id whose sound bank and cue slot the monster uses
 *   MON_FX_B(id)        the basic-attack effect module (B_MODULE.MRG slot) of monster `id`: the id itself on the
 *                       console
 *   MON_FOR_ROSTER(i)   the loop over every roster id
 *
 * PC: 16-bit ids (MonId below), MONSTER_NONE 0xFFFF, and the tests ask the port's table of defined ids.
 */
#ifndef TARGET_PC
#define MONSTER_NONE 0xBB
#define MONSTER_CAP MONSTER_COUNT
#define ROSTER_CAP ROSTER_COUNT
#define MON_IS_ROSTER(id) ((id) < ROSTER_COUNT)
#define MON_NOT_ROSTER(id) ((id) >= ROSTER_COUNT)
#define MON_NOT_DEF(id) ((id) >= MONSTER_COUNT)
#define MON_MSG(id, msg) (msg)
#define MON_ART(id) (id)
#define MON_FX_B(id) (id)
/* `MON_FOR_ROSTER(i) { ... }`: the original loop over every roster id */
#define MON_FOR_ROSTER(i) for ((i) = 0; (i) < ROSTER_COUNT; (i)++)
#else
#define MONSTER_NONE 0xFFFF /* larger than every id: the game tests "id < MONSTER_NONE" for a filled slot */
/* ids below it; raising it is this constant plus the save size (a new file size is converted at start) */
#define MONSTER_CAP 10000
#define ROSTER_CAP MONSTER_CAP
#define MON_FLAG_ROSTER 1 /* a roster monster: 0..0xB0, or a defined new id */
#define MON_FLAG_DEF 2    /* has a definition: 0..0xBA, or a defined new id */
/* PC build: filled at start-up before the game reads a table; retail ids are set from the start. */
extern u8 port_mon_flags[0x10000]; /* every 16-bit value, MONSTER_NONE included: no bound to forget */
/* The message of monster `id` that the formula value `msg` stands for (retail ids: `msg` itself). */
int port_mon_msg(int id, int msg);
/* The id whose sound bank and cue slot a monster uses (retail ids: the id itself; new monsters: their donor). */
int port_mon_art(int id);
/* The basic-attack effect module of monster `id` (retail ids: the id itself unless a mod chose another; new monsters:
   their donor's). */
int port_mon_fx_b(int id);
/* The record of Texture/PICTURE.MRG for picture `sub` (the monster id the asset is registered under). `index` is the
 * table index of monster_from_card_number that its card number gave. Retail ids give the index, MONSTER_NONE the
 * blank picture 0xBB, and a new monster with a picture of its own its record after the blank one; -1 for none. */
int port_mon_picture(int sub, int index);
/* A new monster `index` with a model of its own: writes the path of its model file into `name` and returns 1; 0 for
   every other id. */
int port_mon_model_file(int index, char* name, int size);
/* The save menu's SaveCtx, with room for the save image after it (save_get_ctx). */
void* port_save_ctx(void);
static inline int mon_flag(int id, int flag)
{
    return (unsigned)id < 0x10000u && (port_mon_flags[id] & flag) != 0;
}
#define MON_IS_ROSTER(id) mon_flag((id), MON_FLAG_ROSTER)
#define MON_NOT_ROSTER(id) ((int)(id) >= 0 && !mon_flag((id), MON_FLAG_ROSTER))
#define MON_NOT_DEF(id) (!mon_flag((id), MON_FLAG_DEF))
#define MON_MSG(id, msg) port_mon_msg((id), (msg))
#define MON_ART(id) port_mon_art(id)
#define MON_FX_B(id) port_mon_fx_b(id)
/* every id up to ROSTER_CAP, skipping the ones that are not roster monsters. Those are the model-only ids 0xB1..0xBA
 * (whose aliases 0xB4..0xB6 would reach the roster records of 0xA1..0xA3) and the new ids no mod defines */
#define MON_FOR_ROSTER(i) for ((i) = 0; (i) < ROSTER_CAP; (i)++) if (!MON_IS_ROSTER(i)) {} else
#endif

/*
 * Monster ids as they are stored and passed (docs/new-monsters.md section 12). On the GameCube build every name below
 * is the original type or expression, so the objects are byte-identical. The PC build can widen them:
 *
 *   MonId                 a stored monster id (formations, army slots, unit tables, rankings, the card menu's list,
 *                         id locals)
 *   AssetSub              the sub of an asset registry entry (a picture's monster id) and every `sub` parameter of the
 *                         asset and picture-drawing functions; 0xFF stays the wildcard of asset_release
 *   MON_SCRIPT_ID(cmd, off, byte)  the monster operand of script opcodes 36 and 41: `byte`, the operand at offset
 *                         `off` of the command `cmd`
 *   MON_SCRIPT_NONE       the "none" opcode 41 writes back into the loaded script
 *   ASSET_SUB_BAD(sub)    the asset registry's bound on a sub
 *   CARD_LIST_ELEM(p)     an element of the card menu's monster list, read through a qsort comparator's pointer
 */
#ifndef TARGET_PC
typedef u8 MonId;
typedef u8 AssetSub;
#define MON_SCRIPT_ID(cmd, off, byte) (byte)
#define MON_SCRIPT_NONE MONSTER_NONE
#else
typedef u16 MonId;
typedef u16 AssetSub;
/* The operand byte. For the escape value 0xBA (a model-only id no script uses) it is the big-endian halfword the
 * command keeps in bytes it does not read: opcode 36 bytes 4..5; opcode 41 bytes 22..23, 24..25, 26..27 for the
 * operands at 7, 12, 17. */
int port_script_mon(const void* cmd, int off, int byte);
#define MON_SCRIPT_ID(cmd, off, byte) port_script_mon((cmd), (off), (byte))
#define MON_SCRIPT_NONE 0xFF /* the script file's own "none" byte */
#endif
#ifndef TARGET_PC
#define ASSET_SUB_BAD(sub) ((sub) >= 0xFF)
#else
/* 0xFF is the wildcard of asset_release; subs of the other asset kinds are below 0xFF anyway */
#define ASSET_SUB_BAD(sub) ((sub) == 0xFF || (sub) >= MONSTER_CAP)
#endif
#define CARD_LIST_ELEM(p) (*(const MonId*) (p))

#define MARSHAL_COUNT 0x39 /* marshal ("leader") types 0..0x38 */
#define MARSHAL_NONE 0xFF
#define SKILL_COUNT 0x3D   /* skill/magic card types 0..0x3C */
#define SKILL_NONE 0xFF
#define MAX_LEVEL 99
#define ROSTER_UNASSIGNED 0xA /* MonsterRoster.formation of a monster that belongs to no unit */

/*
 * One entry of the static monster table, 0xBB entries at 0x80175540
 * (read-only, 0x2A5E bytes). Read with monster_def_get(id) (returns NULL when id is
 * out of range). Everything not listed is unknown (the first entries show the
 * rest is mostly zero, with sparse values at +0x20..+0x39).
 * The member names follow the game's own labels: `ability[3]` are the rows of the
 * status window's ABILITY page, `battle_art` and `special` the two rows of its
 * BATTLE ARTS page (the Battle Art, then the special attack the battle's SPECIAL
 * command uses).
 */
typedef struct MonsterDef {
#ifdef TARGET_PC
    u8 class_id;                         /* PC: whole bytes, so a table whose growth classes use more than 4 bits can be
                                            read (and the two leave no unused bits) */
    u8 growth_class;
#else
    /* 0x00 */ u8 class_id : 4;    /* icon index - 0xB, drawn in the status window (hud.c) */
    /* 0x00 */ u8 growth_class : 4; /* row of the level-up table at 0x801782A0 (roster_grow) */
#endif
    /* 0x01 */ u8 slot_mask : 4;  /* bit 0: model has a walk animation (set 4), bit 1: a special-attack animation (set
                                     3), else model_resolve_set falls back to 0 / 1. Bit 2: owned at the start of
                                     challenge mode (challenge_roster_init) */
    /* 0x01 */ u8 energy : 4;     /* initial MonsterRoster.energy */
    /* 0x02 */ u8 move_kind : 4;  /* movement kind (MonsterStats.move_kind) */
    /* 0x02 */ u8 speed : 4;      /* map speed class 0..4 (MonsterStats.speed) */
    /* 0x03 */ u8 size_class;     /* high nibble * unit scale = map unit radius (map_spawn_units) */
    /* 0x04 */ u8 luck;           /* -> MonsterStats.luck (clamped 0..99) */
    /* 0x05 */ u8 initiative;           /* -> MonsterRoster.initiative */
    /* 0x06 */ u8 aff[3];         /* initial MonsterRoster.aff[] (three u8 affinity values, compared with the
                                     marshal's) */
    /* 0x09 */ u8 unk9;
#ifdef TARGET_PC
    u16 book_order;                      /* PC: 0..9999, so a grid of thousands of monsters can number them (4-digit
                                            cells) */
    u16 alpha_order;
#else
    /* 0x0A */ u8 book_order;           /* used by the card UI: the number in the monster's grid cell, the default sort
                                           key */
    /* 0x0B */ u8 alpha_order;           /* used by the card UI */
#endif
    /* 0x0C */ union {
        struct {
            u16 fx_module : 12;   /* effect module id of the monster's special attack (effect_module_load kind 1), 0xFFF
                                     = none (battle_load_mon_assets) */
            u16 unkC_lo : 4;      /* = b.fx_arg */
        } w;
        struct {
            u8 pad0;
            u8 unkD_hi : 4;
            u8 fx_arg : 4;        /* low nibble of byte 0x0D: the argument of the effect module (effect_start_simple) */
        } b;
    } fxm;                        /* two views of one halfword; the table is written through w, the first member. On the
                                     console (bit-fields from the top of a big-endian halfword) b.fx_arg is the low
                                     nibble of the second byte = unkC_lo. With bit-fields allocated from the bottom
                                     (clang, gcc, MSVC) it lands on the same bits. So both views read the same values
                                     on either platform. unkD_hi is the low nibble of fx_module on the console and
                                     bits 8..11 of it on a little-endian host: nothing reads it. */
    /* 0x0E */ u16 base_hp;       /* initial MonsterRoster.hp */
    /* 0x10 */ u16 base_atk;      /* initial MonsterRoster.atk */
    /* 0x12 */ u16 base_def;      /* initial MonsterRoster.def */
    /* 0x14 */ u16 size_x;        /* model size in tenths of a unit (monster_get_size divides by 10): width */
    /* 0x16 */ u16 size_y;        /* height */
    /* 0x18 */ u16 size_z;        /* depth */
    /* 0x1A */ u16 anim_win[2][2]; /* battle: two windows {first, last} of animation frames. battle_mon_lunge turns
                                      the position of the model's current frame in a window into how far the monster
                                      has moved; the second window counts back */
    /* 0x22 */ struct MonsterDefBattleArt { /* tagged: battle.c reads it through a `const struct MonsterDefBattleArt*` */
        u8 req_level;             /* 0x22: the Battle Art is active once the monster has reached this level, 0 = none
                                     (battle_fx_attack_basic) */
        u8 kind;                  /* 0x23: 0 = status effect on hit, 1..7 = attack bonus against a monster icon class
                                     kind - 1, 8 = raises the target's MonsterStats.initiative, 9 = may drain energy */
        u16 value;                /* 0x24 */
    } battle_art;
    /* 0x26 */ struct MonsterDefSpecial { /* tagged: battle.c reads it through a `const struct MonsterDefSpecial*` */
        u8 req_level;             /* 0x26: the special attack is usable once the monster has reached this level, 0 =
                                     none (battle_apply_mon_abilities) */
        u8 target_kind;           /* 0x27: 4 = the special attack uses the second filter (battle_special_targets), 8
                                     reads as 0 */
        u8 target_mode;           /* 0x28: which monsters the special attack targets, the same codes as
                                     SkillDef.target_mode (battle_special_targets) */
        u8 eff_up;                /* 0x29: nonzero = the monster's special effect adds eff_val to the target's stat, 0 =
                                     subtracts (battle_fx_energy, battle_fx_initiative, battle_fx_attack) */
        u16 eff_val;              /* 0x2A */
        u16 eff_val2;             /* 0x2C (battle_fx_special_status: with eff_val the two arguments of
                                     battle_apply_status) */
    } special;
    /* 0x2E */ struct {
        u8 req_level;             /* the ability is active once the monster has reached this level, 0 = none */
        u8 kind;                  /* ability kind 0..21 (the table uses 0-4 and 7-21), see stats_compute */
        u16 value;                /* argument of the ability: battle_apply_mon_abilities adds it to the attack (kind 3), or
                                     passes it to battle_apply_status (kind 1) */
    } ability[3];                   /* 0x2E, 0x32, 0x36 */
} MonsterDef;                     /* size 0x3A */
#ifndef TARGET_PC /* the PC layout widens monster ids and grid numbers to 16 bits */
GAME_STATIC_ASSERT(assert_sizeof_MonsterDef, sizeof(MonsterDef) == 0x3A);
GAME_STATIC_ASSERT(assert_MonsterDef_ability, GAME_OFFSETOF(MonsterDef, ability) == 0x2E);
#endif

/*
 * One entry of the monster level-up table (12 growth classes x 20 level groups of 5 levels, 0x801782A0, 0x4B0
 * bytes). Per level reached in the group, atk and def grow by a random value in [min, max]. hp grows by hp + a
 * random value in [min, max], and every 5th level energy grows by energy (roster_grow).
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
 * Read with marshal_def_get(id).
 */
typedef struct MarshalDef {
    /* 0x00 */ u8 growth_class : 4; /* high nibble: row of the level-up table at 0x80178750 (3 bytes per row) */
    /* 0x00 */ u8 battle_power : 4; /* low nibble: initial BATTLE-P (MarshalRec.battle_power) */
    /* 0x01 */ u8 life_power : 4;   /* high nibble: initial LIFE-P */
    /* 0x01 */ u8 action_power : 4; /* low nibble: initial ACTION-P */
    /* 0x02 */ u8 aff[3];           /* three u8 affinity values compared with the monsters' */
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 ability_level;    /* level at which the marshal ability becomes active (0 = none),
                                       stats_compute/battle_marshal_ability */
    /* 0x07 */ u8 ability;          /* ability kind (4 = special case in battle_marshal_ability) */
    /* 0x08 */ u8 unk8[2];
} MarshalDef;                       /* size 0xA */
GAME_STATIC_ASSERT(assert_sizeof_MarshalDef, sizeof(MarshalDef) == 0xA);

/*
 * Skill / magic card static table, 0x3D entries at 0x801788BE (0x3D * 0xE =
 * 0x356 bytes; dtk's symbol is larger because other tables follow). Read with
 * skill_def_get(id).
 * Players carry up to 0x200 skill cards (GameData.skill_cards) and equip up
 * to three per monster (MonsterRoster.skill[]). Meanings derived from
 * the map_item_apply healing items and the stat code in stats_compute.
 */
typedef struct SkillDef {
    /* 0x00 */ u8 req_level;       /* level a monster needs to carry the card, 0 = never (cmenu_list_usable_skills) */
    /* 0x01 */ u8 category : 4;    /* high nibble: 0 = permanent stat card (adds to the monster), non-zero = usable
                                      item/spell */
    /* 0x01 */ u8 target_mode : 4; /* low nibble: 0 = one monster, 1 = all three, 2 = (revive) */
    /* 0x02 */ u8 effect;          /* 0 heal %, 1 revive, 8..10 other; see map_item_apply */
    /* 0x03 */ u8 sub_effect;      /* 4 = grants +1 energy and +10 luck (unk3) in stats_compute */
    /* 0x04 */ u16 value;          /* percentage / stat amount */
    /* 0x06 */ u16 value2;
    /* 0x08 */ u16 start_stock : 1; /* bit 15: set for the cards of the new-game stock (challenge_roster_init adds three
                                       of each to the skill_cards array) */
    /* 0x08 */ u16 price : 15;     /* shop price (base nodes copy it, map_build_bases) */
    /* 0x0A */ u16 refill_price : 13; /* high 13 bits of the halfword at +0x0A: price per use to recharge
                                         (map_refill_affordable) */
    /* 0x0A */ u16 max_uses : 3;   /* low 3 bits: charges, also the count stored in MonsterRoster.skill[].uses */
    /* 0x0C */ union {            /* same two views as MonsterDef.fxm; the table is written through w */
        struct {
            u16 fx_module : 12;   /* effect module id of the skill (effect_module_load kind 1) */
            u16 unkC_lo : 4;      /* = b.fx_arg */
        } w;
        struct {
            u8 pad0;
            u8 unkD_hi : 4;
            u8 fx_arg : 4;        /* low nibble of byte 0x0D: the argument of the effect module (effect_start_simple) */
        } b;
    } fxm;
} SkillDef;                        /* size 0xE */
GAME_STATIC_ASSERT(assert_sizeof_SkillDef, sizeof(SkillDef) == 0xE);

/*
 * One monster of one player, GameData.army[side].roster[id]. 0x14 bytes.
 * Created from the static MonsterDef by roster_init_from_def and levelled by
 * roster_grow (random growth per level, HSD_Rand).
 */
typedef struct MonsterRoster {
    /* 0x00 */ u8 owned : 1;
    /* 0x00 */ u8 seen : 1;       /* "seen/owned" flag read by monster_is_seen, set by monster_set_owned */
    /* 0x00 */ u8 formation : 6;   /* formation (0..9) the monster is assigned to, ROSTER_UNASSIGNED = none; set by
                                      roster_set_formation */
    /* 0x01 */ u8 unk1_hi : 4;     /* never written */
    /* 0x01 */ u8 energy : 4;      /* 0..12, +table value every 5th level; MonsterStats.energy_max */
    /* 0x02 */ u8 initiative;
    /* 0x03 */ u8 aff[3];          /* three affinity values (0x03..0x05) */
    /* 0x06 */ u16 hp;             /* grows with level, clamp 9999 */
    /* 0x08 */ u16 atk;
    /* 0x0A */ u16 def;
    /* 0x0C */ u16 exp;            /* level = exp_to_level(exp), table of u16 thresholds at 0x801781D8 */
    /* 0x0E */ struct {
        u8 id;                     /* SkillDef index, SKILL_NONE (0xFF) = empty */
        u8 uses;
    } skill[3];                    /* equipped skill cards */
} MonsterRoster;                   /* size 0x14 */
GAME_STATIC_ASSERT(assert_sizeof_MonsterRoster, sizeof(MonsterRoster) == 0x14);
GAME_STATIC_ASSERT(assert_MonsterRoster_skill, GAME_OFFSETOF(MonsterRoster, skill) == 0x0E);

#endif /* GAME_CARD_H */
