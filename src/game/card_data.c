/*
 * Card, monster, item and spell data. The unit has the range-checked accessors
 * of the static tables (monsters, marshals, skill/item cards, experience,
 * growth, missions) and of the GameData progress state (ranking, skill cards,
 * rosters, marshal records, formations, army slots). It also has the routines
 * that set up the player's and the opponents' armies. Types are in game/card_data.h.
 */
#include <game/card_data.h>
#include <stdlib.h>
#include <game/align.h>
#include <game/asset_path.h>
#include <game/battle.h>
#include <game/sound_if.h>
#include <game/scene.h>
#include <sound/driver.h>

/* HSD_Rand (sysdolphin/baselib/random.c): random.h is not included because it brings Runtime/platform.h, whose MIN, MAX
   and ABS clash with this file's (its ABS tests x < 0 first). */
s32 HSD_Rand(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ABS(x) ((x) >= 0 ? (x) : -(x))

/* Ids 0xB4..0xB6 are aliases of 0xA1..0xA3. */
#define ROSTER_ALIAS(id) \
    if ((id) >= 0xB4 && (id) <= 0xB6) { \
        (id) -= 0x13; \
    }

GameData g_game;

/* Mission and unit tables, at the start of the unit's read-only data. */
#include "game/card_data_missions.inc"

/* ---------------------------------------------------------------------- */

RankEntry* rank_get(int rank)
{
    GameData* g = &g_game;

    if (rank < 0 || rank >= RANK_ENTRIES) {
        return NULL;
    }
    return &g->ranking[rank];
}

int rank_insert(RankEntry* entry)
{
    GameData* g = &g_game;
    int idx = -1;
    int i;

    if (entry == NULL) {
        return -1;
    }
    for (i = 0; i < RANK_ENTRIES; i++) {
        if (g->ranking[i].marshal_id >= MARSHAL_COUNT || entry->score >= g->ranking[i].score) {
            idx = i;
            break;
        }
    }
    if (idx >= 0) {
        for (i = RANK_ENTRIES - 2; i >= idx; i--) {
            g->ranking[i + 1] = g->ranking[i];
        }
        g->ranking[idx] = *entry;
    }
    return idx;
}

void rank_clear(void)
{
    GameData* g = &g_game;
    int i;

    for (i = 0; i < RANK_ENTRIES; i++) {
        g->ranking[i].monster[0].id = 0xFF;
        g->ranking[i].monster[1].id = 0xFF;
        g->ranking[i].monster[2].id = 0xFF;
        g->ranking[i].marshal_id = 0xFF;
    }
}

u8* game_get_backup_block(u32* size)
{
    GameData* g = &g_game;

    if (size != NULL) {
        *size = ALIGN32((u8*) g->player.slot - (u8*) g->skill_cards);
    }
    return g->skill_cards;
}

GameData* game_get_save_payload(u32* size)
{
    GameData* g = &g_game;

    if (size != NULL) {
        *size = ALIGN32((u8*) g->player.slot - (u8*) g);
    }
    return g;
}

int mission_get_stage(void)
{
    int story = game_get_story();
    int mission = game_get_mission();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission >= mission_counts[story]) {
        return 0;
    }
    return mission_defs[story][mission].stage;
}

u16 mission_get_deploy_max(void)
{
    int story = game_get_story();
    int mission = game_get_mission();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission >= mission_counts[story]) {
        return 0;
    }
    return mission_defs[story][mission].deploy_max;
}

u16 mission_get_required_mask(void)
{
    int story = game_get_story();
    int mission = game_get_mission();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission >= mission_counts[story]) {
        return 0;
    }
    return mission_defs[story][mission].required;
}

u16 mission_get_allowed_mask(void)
{
    int story = game_get_story();
    int mission = game_get_mission();

    if (story < 0 || story >= STORY_COUNT) {
        return 0xFFFF;
    }
    if (mission < 0 || mission >= mission_counts[story]) {
        return 0xFFFF;
    }
    return mission_defs[story][mission].allowed;
}

u16 level_to_exp(int level)
{
    return exp_table[MIN(MAX(level, 1), MAX_LEVEL) - 1];
}

int exp_to_level(u16 exp)
{
    int level;

    for (level = MAX_LEVEL; level > 0; level--) {
        if (exp >= exp_table[level - 1]) {
            break;
        }
    }
    return level;
}

int monster_card_number(int id)
{
    int num;

    if (id < 0 || id >= MONSTER_CAP) {
        return 9999;
    }
    num = monster_card_numbers[id];
    if (num < 0 || num >= 9999) {
        return 9999;
    }
    return num;
}

int monster_from_card_number(int card)
{
    const u16* p = monster_card_numbers;
    int i;

    if (card < 0 || card >= 9999) {
        return MONSTER_NONE;
    }
    for (i = 0; i < MONSTER_CAP + 1; i++, p++) {
        if (*p == card) {
            return i;
        }
    }
    return MONSTER_NONE;
}

const SkillDef* skill_def_get(int id)
{
    if (id < 0 || id >= SKILL_COUNT) {
        return NULL;
    }
    return &skill_defs[id];
}

const MarshalDef* marshal_def_get(int id)
{
    if (id < 0 || id >= MARSHAL_COUNT) {
        return NULL;
    }
    return &marshal_defs[id];
}

int monster_slot_mask_bit(int id, int bit)
{
    if (id < 0 || MON_NOT_DEF(id)) {
        return -1;
    }
    if (bit < 0 || bit >= 3) {
        return -1;
    }
    return ((1 << bit) & monster_defs[id].slot_mask) != 0;
}

f32 monster_get_radius(int id)
{
    f32 size[3];
    f32 radius = -1.0f;

    if (monster_get_size(id, size)) {
        size[0] *= 0.5f;
        size[1] *= 0.5f;
        size[2] *= 0.5f;
        size[0] = size[0] >= 0.0f ? size[0] : -size[0];
        size[1] = size[1] >= 0.0f ? size[1] : -size[1];
        size[2] = size[2] >= 0.0f ? size[2] : -size[2];
        radius = 1.0f;
        if (radius < size[0]) {
            radius = size[0];
        }
        if (radius < size[1]) {
            radius = size[1];
        }
        if (radius < size[2]) {
            radius = size[2];
        }
    }
    return radius;
}

int monster_get_size(int id, f32* out)
{
    const MonsterDef* def;

    if (id < 0 || MON_NOT_DEF(id)) {
        return 0;
    }
    if (out != NULL) {
        def = &monster_defs[id];
        out[0] = def->size_x / 10.0f;
        out[1] = def->size_y / 10.0f;
        out[2] = def->size_z / 10.0f;
    }
    return 1;
}

const MonsterDef* monster_def_get(int id)
{
    if (id < 0 || MON_NOT_DEF(id)) {
        return NULL;
    }
    return &monster_defs[id];
}

const StageDef* stage_def_get(int id)
{
    if (id < 0 || id >= 30) {
        return NULL;
    }
    return (const StageDef*) ((const u8*) &stage_table + id * 0x7A0);
}

const ArenaDef* arena_def_get(int id)
{
    if (id < 0 || id >= 20) {
        return NULL;
    }
    return (const ArenaDef*) ((const u8*) arena_defs + id * 0x990);
}

int marshal_stats_build(int with_exp, const MarshalDef* def, const MarshalRec* rec, MarshalStats* out)
{
    if (def == NULL || rec == NULL || out == NULL) {
        if (out != NULL) {
            game_memset(out, 0, sizeof(MarshalStats));
        }
        return 0;
    }
    out->level = exp_to_level(rec->exp);
    out->aff[0] = rec->aff[0];
    out->aff[1] = rec->aff[1];
    out->aff[2] = rec->aff[2];
    if (with_exp) {
        out->exp = rec->exp;
    }
    return 1;
}

int marshal_grow(u16 exp, const MarshalDef* def, MarshalRec* rec)
{
    int ret = 0;
    int level;
    int top;
    const u8* grow;
    int stat;

    if (def == NULL || rec == NULL) {
        return 0;
    }
    level = exp_to_level(rec->exp);
    top = exp_to_level(exp);
    rec->exp = exp;
    while (level < top) {
        grow = marshal_growth[def->growth_class];
        if (grow[0] != 0 && (level + 1) % grow[0] == 0) {
            stat = MIN(rec->battle_power + 1, 10);
            rec->battle_power = stat;
        }
        if (grow[1] != 0 && (level + 1) % grow[1] == 0) {
            stat = MIN(rec->life_power + 1, 10);
            rec->life_power = stat;
        }
        if (grow[2] != 0 && (level + 1) % grow[2] == 0) {
            stat = MIN(rec->action_power + 1, 10);
            rec->action_power = stat;
        }
        ret = 1;
        level++;
    }
    return ret;
}

int marshal_set_level(int level, const MarshalDef* def, MarshalRec* rec)
{
    if (def == NULL || rec == NULL) {
        return 0;
    }
    rec->battle_power = def->battle_power;
    rec->life_power = def->life_power;
    rec->action_power = def->action_power;
    rec->aff[0] = def->aff[0];
    rec->aff[1] = def->aff[1];
    rec->aff[2] = def->aff[2];
    rec->exp = 0;
    marshal_grow(level_to_exp(level), def, rec);
    return 1;
}

int marshal_init_level(int level, const MarshalDef* def, MarshalRec* rec)
{
    if (def == NULL || rec == NULL) {
        return 0;
    }
    rec->unlocked = 0;
    rec->seen = 0;
    rec->army_slot = MARSHAL_UNDEPLOYED;
    rec->battle_power = def->battle_power;
    rec->life_power = def->life_power;
    rec->action_power = def->action_power;
    rec->aff[0] = def->aff[0];
    rec->aff[1] = def->aff[1];
    rec->aff[2] = def->aff[2];
    rec->exp = 0;
    marshal_grow(level_to_exp(level), def, rec);
    return 1;
}

int stats_compute(int init, int side, const MarshalDef* mdef, const MarshalRec* mrec, const u8* mlevel,
                const MonsterDef* def, const MonsterRoster* roster, MonsterStats* out)
{
    int level;
    int terrain;
    const MonsterDef* ability_src;
    int energy;
    int move_kind;
    int speed;
    int luck;
    int initiative;
    int hp;
    int atk;
    int df;
    int i;
    int j;
    int bonus;
    int bonus_side;
    int bonus_extra;
    int d0;
    int d1;
    int d2;
    int b0;
    int b1;
    int b2;
    int ability_terrain;

    terrain = game_get_terrain();
    if (def == NULL || roster == NULL || out == NULL) {
        if (out != NULL) {
            game_memset(out, 0, sizeof(MonsterStats));
        }
        return 0;
    }
    level = exp_to_level(roster->exp);
    ability_src = def;
    luck = def->luck;
    energy = roster->energy;
    initiative = roster->initiative;
    move_kind = def->move_kind;
    hp = roster->hp;
    speed = def->speed;
    atk = roster->atk;
    df = roster->def;
    for (i = 0; i < 3; i++, ability_src = (const MonsterDef*) ((const u8*) ability_src + 4)) {
        if (ability_src->ability[0].req_level != 0 && ability_src->ability[0].req_level <= level) {
            switch (ability_src->ability[0].kind) {
            case 0:
                speed--;
                break;
            case 4:
                move_kind = 0;
                break;
            /*
             * Kinds 5 and 6 change nothing here. Their terrain tests only show up as
             * leftover branches (case 5: a lone branch, case 6: one compare with 5
             * whose two targets are the same). Any condition gives that shape, so the
             * constants other than case 6's first 5 are not recoverable.
             */
            case 5:
                if (terrain == 5) {
                    continue;
                }
                break;
            case 6:
                if (terrain == 5 || terrain == 6) {
                    continue;
                }
                break;
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                ability_terrain = ability_src->ability[0].kind - 7;
                if (terrain != 7 && terrain == ability_terrain) {
                    initiative -= 10;
                    atk += 500;
                    df += 500;
                    energy++;
                }
                break;
            case 14:
                if (game_get_time_of_day() == 2) {
                    initiative -= 5;
                    atk += 100;
                    df += 100;
                    energy++;
                }
                break;
            case 15:
                luck += 10;
                break;
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
                break;
            }
        }
    }

    if (terrain == 6) {
        bonus = game_get_terrain_bonus();
        bonus_side = (bonus >> 4) & 1;
        bonus_extra = (bonus >> 5) & 1;
        if (bonus_side == side) {
            switch (bonus & 0xF) {
            case 0:
                initiative -= 20;
                atk += 500;
                df += 500;
                break;
            case 1:
                initiative -= 10;
                atk += 400;
                df += 400;
                break;
            case 2:
                initiative -= 5;
                atk += 200;
                df += 200;
                break;
            case 3:
                atk += 100;
                df += 100;
                break;
            case 4:
                initiative -= 5;
                atk += 200;
                df += 200;
                break;
            case 5:
            case 6:
                break;
            }
            if (bonus_extra) {
                atk += 500;
                df += 500;
            }
        }
    }
    if (mdef != NULL && mrec != NULL && mlevel != NULL) {
        d0 = ABS(mrec->aff[0] - roster->aff[0]);
        d1 = ABS(mrec->aff[1] - roster->aff[1]);
        d2 = ABS(mrec->aff[2] - roster->aff[2]);
        for (b0 = 4; b0 >= 0; b0--) {
            if (d0 >= affinity_thresholds[b0]) {
                break;
            }
        }
        for (b1 = 4; b1 >= 0; b1--) {
            if (d1 >= affinity_thresholds[b1]) {
                break;
            }
        }
        for (b2 = 4; b2 >= 0; b2--) {
            if (d2 >= affinity_thresholds[b2]) {
                break;
            }
        }
        atk += affinity_bonus[0][mrec->battle_power][b0];
        df += affinity_bonus[0][mrec->battle_power][b0];
        hp += affinity_bonus[1][mrec->life_power][b1];
        energy += affinity_bonus[2][mrec->action_power][b2];
        if (mdef->ability_level != 0 && mdef->ability_level <= *mlevel) {
            switch (mdef->ability) {
            case 0:
                if (move_kind == 2) {
                    speed -= 2;
                }
                break;
            case 1:
            case 2:
                break;
            case 3:
                break;
            default:
                break;
            }
        }
    }
    for (j = 0; j < 3; j++) {
        const SkillDef* sk = skill_def_get(roster->skill[j].id);

        if (sk != NULL && sk->category == 0) {
            atk += sk->value;
            switch (sk->sub_effect) {
            case 4:
                energy++;
                luck += 10;
                break;
            }
        }
    }
    out->level = level;
    out->energy_max = MIN(MAX(energy, 1), 12);
    out->move_kind = move_kind;
    out->speed = MIN(MAX(speed, 0), 4);
    out->luck = MIN(MAX(luck, 0), 99);
    out->initiative = MIN(MAX(initiative, 1), 255);
    out->aff[0] = roster->aff[0];
    out->aff[1] = roster->aff[1];
    out->aff[2] = roster->aff[2];
    out->hp_max = MIN(MAX(hp, 0), 9999);
    out->atk = MIN(MAX(atk, 0), 9999);
    out->def = MIN(MAX(df, 0), 9999);
    if (init) {
        out->exp = roster->exp;
        out->hp = out->hp_max;
        out->skill[0].id = roster->skill[0].id;
        out->skill[0].uses = roster->skill[0].uses;
        out->skill[1].id = roster->skill[1].id;
        out->skill[1].uses = roster->skill[1].uses;
        out->skill[2].id = roster->skill[2].id;
        out->skill[2].uses = roster->skill[2].uses;
    } else {
        if (out->hp > out->hp_max) {
            out->hp = out->hp_max;
        }
    }
    out->rating = (((roster->atk + roster->def) / 50) * (out->level * 8 + 100)) / 100;
    return 1;
}

int roster_grow(u16 exp, const MonsterDef* def, MonsterRoster* roster)
{
    int ret = 0;
    int top;
    int diff;
    int level;
    const GrowthRec* g;
    int roll_a;
    int roll_b;

    if (def == NULL || roster == NULL) {
        return 0;
    }
    level = exp_to_level(roster->exp);
    top = exp_to_level(exp);
    roster->exp = exp;
    while (level < top) {
        g = &monster_growth[(level - 1) / 5 + def->growth_class * 20];
        diff = g->max - g->min;
        if (diff > 0) {
            roll_a = g->min + (int) (diff * ((f32) HSD_Rand() / 65536.0f));
            roll_b = g->min + (int) (diff * ((f32) HSD_Rand() / 65536.0f));
            roster->atk = MIN(roster->atk + roll_a, 9999);
            roster->def = MIN(roster->def + roll_b, 9999);
        }
        if (diff > 0) {
            roll_a = g->hp + (int) (diff * ((f32) HSD_Rand() / 65536.0f));
            roster->hp = MIN(roster->hp + roll_a, 9999);
        }
        if ((level + 1) % 5 == 0) {
            roster->energy = MIN(roster->energy + g->energy, 12);
        }
        ret = 1;
        level++;
    }
    return ret;
}

int roster_set_level(int level, const MonsterDef* def, MonsterRoster* roster)
{
    if (def == NULL || roster == NULL) {
        return 0;
    }
    roster->energy = def->energy;
    roster->initiative = def->initiative;
    roster->aff[0] = def->aff[0];
    roster->aff[1] = def->aff[1];
    roster->aff[2] = def->aff[2];
    roster->hp = def->base_hp;
    roster->atk = def->base_atk;
    roster->def = def->base_def;
    roster->exp = 0;
    roster_grow(level_to_exp(level), def, roster);
    return 1;
}

int roster_init_from_def(int level, const MonsterDef* def, MonsterRoster* roster)
{
    if (def == NULL || roster == NULL) {
        return 0;
    }
    roster->owned = 0;
    roster->seen = 0;
    roster->formation = ROSTER_UNASSIGNED;
    roster->energy = def->energy;
    roster->initiative = def->initiative;
    roster->aff[0] = def->aff[0];
    roster->aff[1] = def->aff[1];
    roster->aff[2] = def->aff[2];
    roster->hp = def->base_hp;
    roster->atk = def->base_atk;
    roster->def = def->base_def;
    roster->exp = 0;
    roster_grow(level_to_exp(level), def, roster);
    roster->skill[0].id = 0xFF;
    roster->skill[0].uses = 0;
    roster->skill[1].id = 0xFF;
    roster->skill[1].uses = 0;
    roster->skill[2].id = 0xFF;
    roster->skill[2].uses = 0;
    return 1;
}

ArmySlot* army_slot_get(s32 side, int slot)
{
    GameData* g = &g_game;

    if (side < 0 || side >= SIDE_COUNT) {
        return NULL;
    }
    if (slot < 0 || slot >= ARMY_SLOTS) {
        return NULL;
    }
    if (side == SIDE_PLAYER) {
        return &g->player.slot[slot];
    }
    return &g->opponent.slot[slot];
}

int army_slot_build(ArmySlot* slot, int side, int formation, int init)
{
    Formation* f;
    ArmySlotMonster* m;
    int i;
    MonId id;

    if (slot == NULL) {
        return 0;
    }
    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    if (formation < 0 || formation >= MARSHAL_SLOTS) {
        slot->id = (side << 4) | 10;
        slot->marshal_def = NULL;
        slot->marshal_rec = NULL;
        game_memset(&slot->marshal, 0, sizeof(MarshalStats));
        m = slot->monster;
        for (i = 0; i < ARMY_MONSTERS; i++, m++) {
            m->def = NULL;
            m->roster = NULL;
            game_memset(&m->stats, 0, sizeof(MonsterStats));
            m->id = MONSTER_NONE;
        }
    } else {
        slot->id = (side << 4) | formation;
        f = formation_get(side, formation);
        slot->marshal_def = marshal_def_get(f->marshal);
        slot->marshal_rec = marshal_rec_get(side, formation);
        marshal_stats_build(init, slot->marshal_def, slot->marshal_rec, &slot->marshal);
        m = slot->monster;
        for (i = 0; i < ARMY_MONSTERS; i++, m++) {
            id = f->monster[i];
            m->id = id;
            if (MON_NOT_ROSTER(id)) {
                m->def = NULL;
                m->roster = NULL;
                game_memset(&m->stats, 0, sizeof(MonsterStats));
            } else {
                m->def = monster_def_get(m->id);
                m->roster = roster_get(side, m->id);
                stats_compute(init, side, slot->marshal_def, slot->marshal_rec, &slot->marshal.level, m->def, m->roster,
                            &m->stats);
            }
        }
    }
    return 1;
}

ArmySlot* army_slot_refresh(int side, int slot, int formation, int init)
{
    ArmySlot* s = army_slot_get(side, slot);

    if (s == NULL) {
        return NULL;
    }
    if (formation < 0) {
        formation = s->id & 0xF;
    }
    if (army_slot_build(s, side, formation, init)) {
        return s;
    }
    return NULL;
}

Formation* formation_get(int side, int formation)
{
    GameData* g = &g_game;

    if (side < 0 || side >= SIDE_COUNT) {
        return NULL;
    }
    if (formation < 0 || formation >= MARSHAL_SLOTS) {
        return NULL;
    }
    if (side == SIDE_PLAYER) {
        return &g->player.formation[formation];
    }
    return &g->opponent.formation[formation];
}

Formation* formation_set(int side, int formation, int marshal, int m0, int m1, int m2)
{
    Formation* f = formation_get(side, formation);

    if (f == NULL) {
        return NULL;
    }
    ROSTER_ALIAS(m0);
    ROSTER_ALIAS(m1);
    ROSTER_ALIAS(m2);
    if (MON_NOT_ROSTER(m0)) {
        m0 = MONSTER_NONE;
    }
    if (MON_NOT_ROSTER(m1)) {
        m1 = MONSTER_NONE;
    }
    if (MON_NOT_ROSTER(m2)) {
        m2 = MONSTER_NONE;
    }
    if (marshal > MARSHAL_COUNT) {
        marshal = MARSHAL_COUNT;
        m0 = MONSTER_NONE;
        m1 = MONSTER_NONE;
        m2 = MONSTER_NONE;
    }
    if (marshal >= 0) {
        f->marshal = marshal;
    }
    if (m0 >= 0) {
        f->monster[0] = m0;
    }
    if (m1 >= 0) {
        f->monster[1] = m1;
    }
    if (m2 >= 0) {
        f->monster[2] = m2;
    }
    return f;
}

MarshalRec* marshal_rec_get(int side, int formation)
{
    GameData* g = &g_game;
    int story = game_get_story();

    if (side < 0 || side >= SIDE_COUNT) {
        return NULL;
    }
    if (formation < 0 || formation >= MARSHAL_SLOTS) {
        return NULL;
    }
    if (side == SIDE_PLAYER) {
        return &g->player.marshals[story][formation];
    }
    return &g->opponent.marshals[formation];
}

MonsterRoster* roster_get(int side, int id)
{
    GameData* g = &g_game;

    if (side < 0 || side >= SIDE_COUNT) {
        return NULL;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || MON_NOT_ROSTER(id)) {
        return NULL;
    }
    if (side == SIDE_PLAYER) {
        return &g->player.roster[id];
    }
    return &g->opponent.roster[id];
}

int game_set_story_clear(u8 v)
{
    g_game.story_clear = v;
    return 1;
}

/* Declared int in the header (the callers in other units do not re-extend the byte). The (u8) casts at the two uses in
   this file narrow it as the original does. */
int game_get_story_clear(void)
{
    return g_game.story_clear;
}

int game_set_swap_off(u8 v)
{
    g_game.swap_off = v;
    return 1;
}

u8 game_get_swap_off(void)
{
    return g_game.swap_off;
}

int game_set_sound_a(u8 v)
{
    g_game.sound_a = v;
    return 1;
}

u8 game_get_sound_a(void)
{
    return g_game.sound_a;
}

int game_set_sound_b(u8 v)
{
    g_game.sound_b = v;
    return 1;
}

u8 game_get_sound_b(void)
{
    return g_game.sound_b;
}

int game_set_flags(int v)
{
    g_game.flags = v;
    return 1;
}

int game_get_flags(void)
{
    return g_game.flags;
}

int skill_card_compare(const u8* a, const u8* b)
{
    int ia = *a;
    int ib = *b;
    const SkillDef* da = skill_def_get(ia);
    const SkillDef* db = skill_def_get(ib);
    int ca;
    int cb;

    if (da != NULL) {
        ca = da->category;
    } else {
        ca = 0x7FFFFFFF;
    }
    if (db != NULL) {
        cb = db->category;
    } else {
        cb = 0x7FFFFFFF;
    }
    if (ca > cb) {
        return 1;
    }
    if (ca < cb) {
        return -1;
    }
    if (ia > ib) {
        return 1;
    }
    return ia < ib ? -1 : 0;
}

void skill_cards_sort(void)
{
    GameData* g = &g_game;

    qsort(g->skill_cards, SKILL_CARD_SLOTS, 1, (int (*)(const void*, const void*)) skill_card_compare);
}

int skill_card_add(int id)
{
    u8* p = g_game.skill_cards;
    int i;

    if (id < 0 || id >= SKILL_COUNT) {
        return 0;
    }
    for (i = 0; i < SKILL_CARD_SLOTS; i++, p++) {
        if (*p >= 0xFF) {
            *p = id;
            return 1;
        }
    }
    return 0;
}

int skill_card_set(int slot, int id)
{
    GameData* g = &g_game;

    if (slot < 0 || slot >= SKILL_CARD_SLOTS) {
        return 0;
    }
    if (id < 0 || id > SKILL_COUNT) {
        id = SKILL_NONE;
    }
    g->skill_cards[slot] = id;
    return 1;
}

int skill_card_count(void)
{
    u8* p = g_game.skill_cards;
    int n = 0;
    int i;

    for (i = 0; i < SKILL_CARD_SLOTS; i++, p++) {
        if (*p < SKILL_COUNT) {
            n++;
        }
    }
    return n;
}

int skill_card_get(int slot)
{
    GameData* g = &g_game;

    if (slot < 0 || slot >= SKILL_CARD_SLOTS) {
        return -1;
    }
    return g->skill_cards[slot];
}

int game_set_gold(int v)
{
    g_game.gold = v;
    return 1;
}

int game_get_gold(void)
{
    return g_game.gold;
}

int game_set_time_of_day(int v)
{
    if (v < 0 || v >= 3) {
        return 0;
    }
    dbg_var_set(DBG_VAR_TIME, v);
    return 1;
}

int game_get_time_of_day(void)
{
    return dbg_var_get(DBG_VAR_TIME);
}

int game_set_terrain_bonus(int v)
{
    GameData* g = &g_game;
    int extra;
    int side;
    int tier;

    if (v < 0) {
        return 0;
    }
    side = (v >> 4) & 1;
    extra = (v >> 5) & 1;
    tier = v & 0xF;
    if (side >= 2) {
        return 0;
    }
    if (tier > 7) {
        tier = 7;
    }
    g->terrain_bonus = (extra << 5) | (side << 4) | tier;
    return 1;
}

int game_get_terrain_bonus(void)
{
    return g_game.terrain_bonus;
}

int game_set_terrain(int v)
{
    GameData* g = &g_game;

    if (v < 0 || v > 7) {
        v = 7;
    }
    g->terrain = v;
    return 1;
}

int game_get_terrain(void)
{
    return g_game.terrain;
}

int game_set_mission(int mission)
{
    GameData* g = &g_game;
    int story = game_get_story();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission > mission_counts[story]) {
        return 0;
    }
    g->mission = mission;
    return 1;
}

int game_get_mission(void)
{
    return g_game.mission;
}

int game_set_story(int story)
{
    GameData* g = &g_game;

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    g->story = story;
    return 1;
}

int game_get_story(void)
{
    return g_game.story;
}

int marshal_set_army_slot(int side, int slot, int army_slot)
{
    GameData* g = &g_game;
    int story = game_get_story();
    MarshalRec* rec;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return 0;
    }
    if (army_slot < 0 || army_slot > MARSHAL_UNDEPLOYED) {
        army_slot = MARSHAL_UNDEPLOYED;
    }
    if (side == SIDE_PLAYER) {
        rec = &g->player.marshals[story][slot];
    } else {
        rec = &g->opponent.marshals[slot];
    }
    rec->army_slot = army_slot;
    return 1;
}

int marshal_get_army_slot(int side, int slot)
{
    GameData* g = &g_game;
    int story = game_get_story();
    MarshalRec* rec;

    if (side < 0 || side >= SIDE_COUNT) {
        return -1;
    }
    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return -1;
    }
    if (side == SIDE_PLAYER) {
        rec = &g->player.marshals[story][slot];
    } else {
        rec = &g->opponent.marshals[slot];
    }
    return rec->army_slot;
}

int roster_set_formation(int side, int id, int formation)
{
    GameData* g = &g_game;
    MonsterRoster* roster;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || MON_NOT_ROSTER(id)) {
        return 0;
    }
    if (formation < 0 || formation > ROSTER_UNASSIGNED) {
        formation = ROSTER_UNASSIGNED;
    }
    if (side == SIDE_PLAYER) {
        roster = &g->player.roster[id];
    } else {
        roster = &g->opponent.roster[id];
    }
    roster->formation = formation;
    return 1;
}

int roster_get_formation(int side, int id)
{
    GameData* g = &g_game;
    MonsterRoster* roster;

    if (side < 0 || side >= SIDE_COUNT) {
        return -1;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || MON_NOT_ROSTER(id)) {
        return -1;
    }
    if (side == SIDE_PLAYER) {
        roster = &g->player.roster[id];
    } else {
        roster = &g->opponent.roster[id];
    }
    return roster->formation;
}

int monster_set_seen(int side, int id, int on)
{
    GameData* g = &g_game;
    MonsterRoster* roster;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || MON_NOT_ROSTER(id)) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        roster = &g->player.roster[id];
    } else {
        roster = &g->opponent.roster[id];
    }
    roster->seen = on ? 1 : 0;
    return 1;
}

int monster_is_seen(int side, int id)
{
    GameData* g = &g_game;
    MonsterRoster* roster;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || MON_NOT_ROSTER(id)) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        roster = &g->player.roster[id];
    } else {
        roster = &g->opponent.roster[id];
    }
    return roster->seen != 0;
}

int marshal_set_unlocked(int side, int slot, int on)
{
    GameData* g = &g_game;
    int story = game_get_story();
    MarshalRec* rec;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        rec = &g->player.marshals[story][slot];
    } else {
        rec = &g->opponent.marshals[slot];
    }
    rec->unlocked = on != 0;
    if (on) {
        rec->seen = 1;
    }
    return 1;
}

int marshal_is_unlocked(int side, int slot)
{
    GameData* g = &g_game;
    int story = game_get_story();
    MarshalRec* rec;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        rec = &g->player.marshals[story][slot];
    } else {
        rec = &g->opponent.marshals[slot];
    }
    return rec->unlocked != 0;
}

int monster_set_owned(int side, int id, int on)
{
    GameData* g = &g_game;
    MonsterRoster* roster;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || MON_NOT_ROSTER(id)) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        roster = &g->player.roster[id];
    } else {
        roster = &g->opponent.roster[id];
    }
    roster->owned = on != 0;
    if (on) {
        roster->seen = 1;
    }
    return 1;
}

int monster_is_owned(int side, int id)
{
    GameData* g = &g_game;
    MonsterRoster* roster;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || MON_NOT_ROSTER(id)) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        roster = &g->player.roster[id];
    } else {
        roster = &g->opponent.roster[id];
    }
    return roster->owned != 0;
}

int debug_duel_setup(int set, int index)
{
    int k;
    int j;
    const BattleSetup* setup;
    const SkillDef* sk;
    const UnitSetup* u;
    MonsterRoster* roster;
    int i;
    int s;
    const MonsterDef* def;
    const UnitSetupMonster* mon;
    int id;
    int sid;

    if (set < 0 || set >= 2) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if ((set == 0 && index >= 7) || (set == 1 && index >= 10)) {
        return 0;
    }
    MON_FOR_ROSTER(i) {
        roster_init_from_def(1, monster_def_get(i), roster_get(1, i));
    }
    for (j = 0; j < MARSHAL_SLOTS; j++) {
        marshal_set_unlocked(1, j, 0);
        formation_set(1, j, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    setup = &debug_duels[set][index];
    u = &setup->foe;
    marshal_init_level(u->marshal_exp, marshal_def_get(u->marshal), marshal_rec_get(1, 0));
    if (u->marshal >= MARSHAL_COUNT) {
        return 0;
    }
    for (k = 0; k < ARMY_MONSTERS; k++) {
        mon = &u->monster[k];
        id = mon->id;
        def = monster_def_get(id);
        roster = roster_get(1, id);
        roster_init_from_def(mon->exp, def, roster);
        if (roster != NULL) {
            for (s = 0; s < 3; s++) {
                sid = mon->skill[s];
                sk = skill_def_get(sid);
                if (sk != NULL) {
                    roster->skill[s].id = sid;
                    roster->skill[s].uses = sk->max_uses;
                }
            }
        }
    }
    formation_set(1, 0, u->marshal, u->monster[0].id, u->monster[1].id, u->monster[2].id);
    marshal_set_unlocked(1, 0, 1);
    for (k = 0; k < ARMY_MONSTERS; k++) {
        monster_set_owned(1, u->monster[k].id, 1);
        roster_set_formation(1, u->monster[k].id, 0);
    }
    dbg_var_set(DBG_VAR_ARENA, setup->scene_arg);
    game_set_time_of_day(setup->variant);
    army_slot_refresh(1, 0, 0, 1);
    battle_side_set_army_slot(0, 0);
    battle_side_set_army_slot(1, 0);
    return 1;
}

int mission_setup_enemy(void)
{
    int story = game_get_story();
    int mission = game_get_mission();
    int clear = (u8) game_get_story_clear();
    int cleared = 0;
    const UnitSetup* u;
    MonsterRoster* roster;
    int bonus;
    int k;
    const MonsterDef* def;
    int s;
    int id;
    const UnitSetupMonster* mon;
    int sid;
    int i;
    const SkillDef* sk;

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission >= mission_counts[story]) {
        return 0;
    }
    for (i = 0; i < STORY_COUNT; i++) {
        if (clear & (1 << i)) {
            cleared++;
        }
    }
    bonus = cleared * 30;
    MON_FOR_ROSTER(i) {
        roster_init_from_def(1, monster_def_get(i), roster_get(1, i));
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        marshal_set_unlocked(1, i, 0);
        formation_set(1, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    u = mission_defs[story][mission].enemy;
    for (i = 0; i < ARMY_SLOTS; i++, u++) {
        marshal_init_level(u->marshal_exp + bonus, marshal_def_get(u->marshal), marshal_rec_get(1, i));
        if (u->marshal < MARSHAL_COUNT) {
            for (k = 0; k < ARMY_MONSTERS; k++) {
                mon = &u->monster[k];
                id = mon->id;
                def = monster_def_get(id);
                roster = roster_get(1, id);
                roster_init_from_def(mon->exp + bonus, def, roster);
                if (roster != NULL) {
                    for (s = 0; s < 3; s++) {
                        sid = mon->skill[s];
                        sk = skill_def_get(sid);
                        if (sk != NULL) {
                            roster->skill[s].id = sid;
                            roster->skill[s].uses = sk->max_uses;
                        }
                    }
                }
            }
            formation_set(1, i, u->marshal, u->monster[0].id, u->monster[1].id, u->monster[2].id);
            marshal_set_unlocked(1, i, 1);
            for (k = 0; k < ARMY_MONSTERS; k++) {
                monster_set_owned(1, u->monster[k].id, 1);
                roster_set_formation(1, u->monster[k].id, i);
            }
        }
    }
    for (i = 0; i < ARMY_SLOTS; i++) {
        army_slot_refresh(1, i, i, 1);
    }
    return 1;
}

int start_unit_give(int slot)
{
    int story = game_get_story();
    const UnitSetup* u;
    int k;

    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return 0;
    }
    u = &start_units[story][slot];
    if (u->marshal >= MARSHAL_COUNT) {
        return 0;
    }
    formation_set(0, slot, u->marshal, u->monster[0].id, u->monster[1].id, u->monster[2].id);
    marshal_set_unlocked(0, slot, 1);
    for (k = 0; k < ARMY_MONSTERS; k++) {
        monster_set_owned(0, u->monster[k].id, 1);
        roster_set_formation(0, u->monster[k].id, slot);
    }
    return 1;
}

int mission_setup_player(void)
{
    int story = game_get_story();
    int mission = game_get_mission();
    int n = 0;
    int i;

    if (mission >= mission_counts[story]) {
        return 0;
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        if (marshal_get_army_slot(0, i) < MARSHAL_UNDEPLOYED) {
            army_slot_refresh(0, n, i, 1);
            n++;
        }
    }
    while (n < ARMY_SLOTS) {
        army_slot_refresh(0, n, 10, 1);
        n++;
    }
    return 1;
}

void challenge_roster_init(int flags)
{
    GameData* g = &g_game;
    int story = game_get_story();
    MarshalRec* m;
    MonsterRoster* roster;
    const SkillDef* sk;
    int i;
    int k;

    if (flags >= 0) {
        if (flags & 0x80) {
            flags = flags & 0x7F;
            MON_FOR_ROSTER(i) {
                roster_set_level(flags, monster_def_get(i), roster_get(0, i));
            }
            for (i = 0; i < MARSHAL_SLOTS; i++) {
                marshal_set_level(flags, marshal_def_get(start_units[story][i].marshal), &g->player.marshals[story][i]);
            }
            return;
        }
        for (i = 0; i < MARSHAL_SLOTS; i++) {
            formation_set(0, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
        }
        flags = flags & 0x7F;
        MON_FOR_ROSTER(i) {
            roster_init_from_def(flags, monster_def_get(i), roster_get(0, i));
        }
        MON_FOR_ROSTER(i) {
            if (monster_slot_mask_bit(i, 2)) {
                monster_set_owned(0, i, 1);
            }
        }
        for (i = 0; i < MARSHAL_SLOTS; i++) {
            m = &g->player.marshals[story][i];
            marshal_init_level(flags, marshal_def_get(start_units[story][i].marshal), m);
            if (start_units[story][i].marshal < MARSHAL_COUNT) {
                m->unlocked = 1;
                m->seen = 1;
                formation_set(0, i, start_units[story][i].marshal, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
            }
        }
        for (i = 0; i < SKILL_CARD_SLOTS; i++) {
            skill_card_set(i, SKILL_NONE);
        }
        for (i = 0; i < SKILL_COUNT; i++) {
            sk = skill_def_get(i);
            if (sk != NULL && sk->start_stock) {
                for (k = 0; k < 3; k++) {
                    skill_card_add(i);
                }
            }
        }
        skill_cards_sort();
        return;
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        formation_set(0, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    MON_FOR_ROSTER(i) {
        roster_set_formation(0, i, ROSTER_UNASSIGNED);
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        if (start_units[story][i].marshal < MARSHAL_COUNT && marshal_is_unlocked(0, i)) {
            formation_set(0, i, start_units[story][i].marshal, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
        }
    }
}

void game_next_hero_setup(void)
{
    int story;
    u8 clear;
    int cleared;
    const UnitSetup* u;
    int bonus;
    int k;
    int i;
    const UnitSetupMonster* mon;
    int id;

    story = game_get_story();
    clear = (u8) game_get_story_clear();
    cleared = 0;

    for (i = 0; i < STORY_COUNT; i++) {
        if (clear & (1 << i)) {
            cleared++;
        }
    }
    bonus = cleared * 30;
    game_set_mission(0);
    game_set_flags(0);
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        formation_set(0, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        u = &start_units[story][i];
        if (u->marshal < MARSHAL_COUNT) {
            for (k = 0; k < ARMY_MONSTERS; k++) {
                mon = &u->monster[k];
                id = mon->id;
                if (!monster_is_owned(0, id)) {
                    roster_set_level(mon->exp + bonus, monster_def_get(id), roster_get(0, id));
                }
            }
        }
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        marshal_set_unlocked(0, i, 0);
        marshal_set_army_slot(0, i, MARSHAL_UNDEPLOYED);
    }
    MON_FOR_ROSTER(i) {
        roster_get(0, i);
        roster_set_formation(0, i, ROSTER_UNASSIGNED);
    }
    skill_cards_sort();
}

void game_data_init(void)
{
    int j;
    int n;
    GameData* g = &g_game;
    int i;
    int k;
    const SkillDef* sk;
    int s;
    MonsterRoster* roster;
    MarshalRec* m;
    int id;
    const UnitSetupMonster* mon;
    const MonsterDef* def;
    int sid;
    const UnitSetup* um;

    /* x64-safe: pointer-free; the range runs from skill_cards (0x50) up to player (0x260) */
    game_memset(g->skill_cards, 0, GAME_OFFSETOF(GameData, player) - GAME_OFFSETOF(GameData, skill_cards));
    game_memset(&g->player, 0, sizeof(PlayerData));
    game_memset(&g->opponent, 0, sizeof(OpponentData));
    game_set_gold(1000);
    game_set_flags(0);
    game_set_story_clear(0);
    game_set_story(0);
    game_set_mission(0);
    game_set_terrain(7);
    game_set_terrain_bonus(7);
    game_set_time_of_day(0);
    if (snd_is_active()) {
        game_set_sound_b(sd_get_volume_b());
        game_set_sound_a(sd_get_volume_a());
    }
    for (i = 0; i < SKILL_CARD_SLOTS; i++) {
        skill_card_set(i, SKILL_NONE);
    }
    for (i = 0; i < SIDE_COUNT; i++) {
        MON_FOR_ROSTER(j) {
            roster_init_from_def(1, monster_def_get(j), roster_get(i, j));
        }
    }
    for (i = 0; i < STORY_COUNT; i++) {
        for (n = 0; n < MARSHAL_SLOTS; n++) {
            m = &g->player.marshals[i][n];
            um = &start_units[i][n];
            marshal_init_level(um->marshal_exp, marshal_def_get(um->marshal), m);
            if (um->marshal < MARSHAL_COUNT) {
                if (n == 0) {
                    m->unlocked = 1;
                    m->seen = 1;
                }
                for (k = 0; k < ARMY_MONSTERS; k++) {
                    mon = &um->monster[k];
                    id = mon->id;
                    def = monster_def_get(id);
                    roster = roster_get(0, id);
                    roster_init_from_def(mon->exp, def, roster);
                    if (roster != NULL) {
                        for (s = 0; s < 3; s++) {
                            sid = mon->skill[s];
                            sk = skill_def_get(sid);
                            if (sk != NULL) {
                                roster->skill[s].id = sid;
                                roster->skill[s].uses = sk->max_uses;
                            }
                        }
                    }
                }
            }
        }
    }
}
