/*
 * Card, monster, item and spell data: the range-checked accessors of the static
 * tables (monsters, marshals, skill/item cards, experience, growth, missions)
 * and of the GameData progress state (ranking, skill cards, rosters, marshal
 * records, formations, army slots) plus the routines that set up the player's
 * and the opponents' armies. Types are in game/card_data.h.
 */
#include <game/card_data.h>
#include <stdlib.h>

/* From game/asset_path.c and the scene state (unit_8009C110); move to their headers when those units are matched. */
void fn_80090918(void* ptr, u8 value, u32 size); /* memset */
int fn_8009E1F8(int var, int value);             /* GameSysState.debug_var[var] = value */
int fn_8009E22C(int var);                        /* GameSysState.debug_var[var] */
/* From game/unit_800A9AB8.c / effect.c, sound_if.c and the sound driver. */
s32 fn_800AE710(s32 a, s32 b);
int fn_800CABE8(void);
int fn_800DB028(void);
int fn_800DB040(void);
int HSD_Rand(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ABS(x) ((x) >= 0 ? (x) : -(x))

/* Ids 0xB4..0xB6 are aliases of 0xA1..0xA3. */
#define ROSTER_ALIAS(id) \
    if ((id) >= 0xB4 && (id) <= 0xB6) { \
        (id) -= 0x13; \
    }

GameData lbl_801BCA80;

/* Mission and unit tables: they come first in .rodata, before the first float literal. */
#include "game/card_data_missions.inc"

/* ---------------------------------------------------------------------- */

RankEntry* fn_800A4F74(int rank)
{
    GameData* g = &lbl_801BCA80;

    if (rank < 0 || rank >= RANK_ENTRIES) {
        return NULL;
    }
    return &g->ranking[rank];
}

int fn_800A4FA0(RankEntry* entry)
{
    GameData* g = &lbl_801BCA80;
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

void fn_800A517C(void)
{
    GameData* g = &lbl_801BCA80;
    int i;

    for (i = 0; i < RANK_ENTRIES; i++) {
        g->ranking[i].monster[0].id = 0xFF;
        g->ranking[i].monster[1].id = 0xFF;
        g->ranking[i].monster[2].id = 0xFF;
        g->ranking[i].marshal_id = 0xFF;
    }
}

u8* fn_800A51DC(u32* size)
{
    GameData* g = &lbl_801BCA80;

    if (size != NULL) {
        *size = ((u8*) g->player.slot - (u8*) g->skill_cards + 0x1F) & ~0x1F;
    }
    return g->skill_cards;
}

GameData* fn_800A520C(u32* size)
{
    GameData* g = &lbl_801BCA80;

    if (size != NULL) {
        *size = ((u8*) g->player.slot - (u8*) g + 0x1F) & ~0x1F;
    }
    return g;
}

int fn_800A523C(void)
{
    int story = fn_800A7218();
    int mission = fn_800A71DC();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission >= lbl_8015AFFC[story]) {
        return 0;
    }
    return lbl_8018C380[story][mission].stage;
}

u16 fn_800A52C0(void)
{
    int story = fn_800A7218();
    int mission = fn_800A71DC();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission >= lbl_8015AFFC[story]) {
        return 0;
    }
    return lbl_8018C380[story][mission].unk1;
}

u16 fn_800A5348(void)
{
    int story = fn_800A7218();
    int mission = fn_800A71DC();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission >= lbl_8015AFFC[story]) {
        return 0;
    }
    return lbl_8018C380[story][mission].unk4;
}

u16 fn_800A53D0(void)
{
    int story = fn_800A7218();
    int mission = fn_800A71DC();

    if (story < 0 || story >= STORY_COUNT) {
        return 0xFFFF;
    }
    if (mission < 0 || mission >= lbl_8015AFFC[story]) {
        return 0xFFFF;
    }
    return lbl_8018C380[story][mission].unk2;
}

u16 fn_800A5460(int level)
{
    return lbl_801781D8[MIN(MAX(level, 1), MAX_LEVEL) - 1];
}

int fn_800A54A8(u16 exp)
{
    int level;

    for (level = MAX_LEVEL; level > 0; level--) {
        if (exp >= lbl_801781D8[level - 1]) {
            break;
        }
    }
    return level;
}

int fn_800A5580(int id)
{
    int num;

    if (id < 0 || id >= MONSTER_COUNT) {
        return 9999;
    }
    num = lbl_80179092[id];
    if (num < 0 || num >= 9999) {
        return 9999;
    }
    return num;
}

int fn_800A55C0(int card)
{
    const u16* p = lbl_80179092;
    int i;

    if (card < 0 || card >= 9999) {
        return MONSTER_NONE;
    }
    for (i = 0; i < MONSTER_COUNT + 1; i++, p++) {
        if (*p == card) {
            return i;
        }
    }
    return MONSTER_NONE;
}

const SkillDef* fn_800A5660(int id)
{
    if (id < 0 || id >= SKILL_COUNT) {
        return NULL;
    }
    return &lbl_801788BE[id];
}

const MarshalDef* fn_800A568C(int id)
{
    if (id < 0 || id >= MARSHAL_COUNT) {
        return NULL;
    }
    return &lbl_80177F9E[id];
}

int fn_800A56B8(int id, int bit)
{
    if (id < 0 || id >= MONSTER_COUNT) {
        return -1;
    }
    if (bit < 0 || bit >= 3) {
        return -1;
    }
    return ((1 << bit) & lbl_80175540[id].slot_mask) != 0;
}

f32 fn_800A571C(int id)
{
    f32 size[3];
    f32 radius = -1.0f;

    if (fn_800A5828(id, size)) {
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

int fn_800A5828(int id, f32* out)
{
    const MonsterDef* def;

    if (id < 0 || id >= MONSTER_COUNT) {
        return 0;
    }
    if (out != NULL) {
        def = &lbl_80175540[id];
        out[0] = def->size_x / 10.0f;
        out[1] = def->size_y / 10.0f;
        out[2] = def->size_z / 10.0f;
    }
    return 1;
}

const MonsterDef* fn_800A58D4(int id)
{
    if (id < 0 || id >= MONSTER_COUNT) {
        return NULL;
    }
    return &lbl_80175540[id];
}

const StageDef* fn_800A5900(int id)
{
    if (id < 0 || id >= 30) {
        return NULL;
    }
    return (const StageDef*) ((const u8*) &lbl_80167170 + id * 0x7A0);
}

const ArenaDef* fn_800A592C(int id)
{
    if (id < 0 || id >= 20) {
        return NULL;
    }
    return (const ArenaDef*) ((const u8*) lbl_8015B230 + id * 0x990);
}

int fn_800A5958(int with_exp, const MarshalDef* def, const MarshalRec* rec, MarshalStats* out)
{
    if (def == NULL || rec == NULL || out == NULL) {
        if (out != NULL) {
            fn_80090918(out, 0, sizeof(MarshalStats));
        }
        return 0;
    }
    out->level = fn_800A54A8(rec->exp);
    out->aff[0] = rec->aff[0];
    out->aff[1] = rec->aff[1];
    out->aff[2] = rec->aff[2];
    if (with_exp) {
        out->exp = rec->exp;
    }
    return 1;
}

int fn_800A5A08(u16 exp, const MarshalDef* def, MarshalRec* rec)
{
    int ret = 0;
    int level;
    int top;
    const u8* grow;
    int v;

    if (def == NULL || rec == NULL) {
        return 0;
    }
    level = fn_800A54A8(rec->exp);
    top = fn_800A54A8(exp);
    rec->exp = exp;
    while (level < top) {
        grow = lbl_80178750[def->growth_class];
        if (grow[0] != 0 && (level + 1) % grow[0] == 0) {
            v = MIN(rec->stat_a + 1, 10);
            rec->stat_a = v;
        }
        if (grow[1] != 0 && (level + 1) % grow[1] == 0) {
            v = MIN(rec->stat_b + 1, 10);
            rec->stat_b = v;
        }
        if (grow[2] != 0 && (level + 1) % grow[2] == 0) {
            v = MIN(rec->stat_c + 1, 10);
            rec->stat_c = v;
        }
        ret = 1;
        level++;
    }
    return ret;
}

int fn_800A5B7C(int level, const MarshalDef* def, MarshalRec* rec)
{
    if (def == NULL || rec == NULL) {
        return 0;
    }
    rec->stat_a = def->stat_a;
    rec->stat_b = def->stat_b;
    rec->stat_c = def->stat_c;
    rec->aff[0] = def->aff[0];
    rec->aff[1] = def->aff[1];
    rec->aff[2] = def->aff[2];
    rec->exp = 0;
    fn_800A5A08(fn_800A5460(level), def, rec);
    return 1;
}

int fn_800A5C28(int level, const MarshalDef* def, MarshalRec* rec)
{
    if (def == NULL || rec == NULL) {
        return 0;
    }
    rec->unlocked = 0;
    rec->seen = 0;
    rec->army_slot = MARSHAL_UNDEPLOYED;
    rec->stat_a = def->stat_a;
    rec->stat_b = def->stat_b;
    rec->stat_c = def->stat_c;
    rec->aff[0] = def->aff[0];
    rec->aff[1] = def->aff[1];
    rec->aff[2] = def->aff[2];
    rec->exp = 0;
    fn_800A5A08(fn_800A5460(level), def, rec);
    return 1;
}

int fn_800A5CFC(int init, int side, const MarshalDef* mdef, const MarshalRec* mrec, const u8* mlevel,
                const MonsterDef* def, const MonsterRoster* roster, MonsterStats* out)
{
    int level;
    int terrain;
    const MonsterDef* t;
    int energy;
    int move_kind;
    int speed;
    int unk4;
    int unk2;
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
    int trait_terrain;

    terrain = fn_800A714C();
    if (def == NULL || roster == NULL || out == NULL) {
        if (out != NULL) {
            fn_80090918(out, 0, sizeof(MonsterStats));
        }
        return 0;
    }
    level = fn_800A54A8(roster->exp);
    t = def;
    unk4 = def->unk4;
    energy = roster->energy;
    unk2 = roster->unk2;
    move_kind = def->move_kind;
    hp = roster->hp;
    speed = def->speed;
    atk = roster->atk;
    df = roster->def;
    for (i = 0; i < 3; i++, t = (const MonsterDef*) ((const u8*) t + 4)) {
        if (t->trait[0].req_level != 0 && t->trait[0].req_level <= level) {
            switch (t->trait[0].kind) {
            case 0:
                speed--;
                break;
            case 4:
                move_kind = 0;
                break;
            /*
             * Kinds 5 and 6 change nothing here; their terrain tests only show up as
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
                trait_terrain = t->trait[0].kind - 7;
                if (terrain != 7 && terrain == trait_terrain) {
                    unk2 -= 10;
                    atk += 500;
                    df += 500;
                    energy++;
                }
                break;
            case 14:
                if (fn_800A7094() == 2) {
                    unk2 -= 5;
                    atk += 100;
                    df += 100;
                    energy++;
                }
                break;
            case 15:
                unk4 += 10;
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
        bonus = fn_800A7114();
        bonus_side = (bonus >> 4) & 1;
        bonus_extra = (bonus >> 5) & 1;
        if (bonus_side == side) {
            switch (bonus & 0xF) {
            case 0:
                unk2 -= 20;
                atk += 500;
                df += 500;
                break;
            case 1:
                unk2 -= 10;
                atk += 400;
                df += 400;
                break;
            case 2:
                unk2 -= 5;
                atk += 200;
                df += 200;
                break;
            case 3:
                atk += 100;
                df += 100;
                break;
            case 4:
                unk2 -= 5;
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
            if (d0 >= lbl_801788B8[b0]) {
                break;
            }
        }
        for (b1 = 4; b1 >= 0; b1--) {
            if (d1 >= lbl_801788B8[b1]) {
                break;
            }
        }
        for (b2 = 4; b2 >= 0; b2--) {
            if (d2 >= lbl_801788B8[b2]) {
                break;
            }
        }
        atk += lbl_8017876E[0][mrec->stat_a][b0];
        df += lbl_8017876E[0][mrec->stat_a][b0];
        hp += lbl_8017876E[1][mrec->stat_b][b1];
        energy += lbl_8017876E[2][mrec->stat_c][b2];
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
        const SkillDef* sk = fn_800A5660(roster->skill[j].id);

        if (sk != NULL && sk->category == 0) {
            atk += sk->value;
            switch (sk->sub_effect) {
            case 4:
                energy++;
                unk4 += 10;
                break;
            }
        }
    }
    out->level = level;
    out->energy_max = MIN(MAX(energy, 1), 12);
    out->move_kind = move_kind;
    out->speed = MIN(MAX(speed, 0), 4);
    out->unk3 = MIN(MAX(unk4, 0), 99);
    out->unk4 = MIN(MAX(unk2, 1), 255);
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

int fn_800A63AC(u16 exp, const MonsterDef* def, MonsterRoster* roster)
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
    level = fn_800A54A8(roster->exp);
    top = fn_800A54A8(exp);
    roster->exp = exp;
    while (level < top) {
        g = &lbl_801782A0[(level - 1) / 5 + def->growth_class * 20];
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

int fn_800A6648(int level, const MonsterDef* def, MonsterRoster* roster)
{
    if (def == NULL || roster == NULL) {
        return 0;
    }
    roster->energy = def->energy;
    roster->unk2 = def->unk5;
    roster->aff[0] = def->aff[0];
    roster->aff[1] = def->aff[1];
    roster->aff[2] = def->aff[2];
    roster->hp = def->base_hp;
    roster->atk = def->base_atk;
    roster->def = def->base_def;
    roster->exp = 0;
    fn_800A63AC(fn_800A5460(level), def, roster);
    return 1;
}

int fn_800A66F4(int level, const MonsterDef* def, MonsterRoster* roster)
{
    if (def == NULL || roster == NULL) {
        return 0;
    }
    roster->flag7 = 0;
    roster->flag6 = 0;
    roster->formation = ROSTER_UNASSIGNED;
    roster->energy = def->energy;
    roster->unk2 = def->unk5;
    roster->aff[0] = def->aff[0];
    roster->aff[1] = def->aff[1];
    roster->aff[2] = def->aff[2];
    roster->hp = def->base_hp;
    roster->atk = def->base_atk;
    roster->def = def->base_def;
    roster->exp = 0;
    fn_800A63AC(fn_800A5460(level), def, roster);
    roster->skill[0].id = 0xFF;
    roster->skill[0].uses = 0;
    roster->skill[1].id = 0xFF;
    roster->skill[1].uses = 0;
    roster->skill[2].id = 0xFF;
    roster->skill[2].uses = 0;
    return 1;
}

ArmySlot* fn_800A67E8(int side, int slot)
{
    GameData* g = &lbl_801BCA80;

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

int fn_800A6848(ArmySlot* slot, int side, int formation, int init)
{
    Formation* f;
    ArmySlotMonster* m;
    int i;
    u8 id;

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
        fn_80090918(&slot->marshal, 0, sizeof(MarshalStats));
        m = slot->monster;
        for (i = 0; i < ARMY_MONSTERS; i++, m++) {
            m->def = NULL;
            m->roster = NULL;
            fn_80090918(&m->stats, 0, sizeof(MonsterStats));
            m->id = MONSTER_NONE;
        }
    } else {
        slot->id = (side << 4) | formation;
        f = fn_800A6A88(side, formation);
        slot->marshal_def = fn_800A568C(f->marshal);
        slot->marshal_rec = fn_800A6BF0(side, formation);
        fn_800A5958(init, slot->marshal_def, slot->marshal_rec, &slot->marshal);
        m = slot->monster;
        for (i = 0; i < ARMY_MONSTERS; i++, m++) {
            id = f->monster[i];
            m->id = id;
            if (id >= ROSTER_COUNT) {
                m->def = NULL;
                m->roster = NULL;
                fn_80090918(&m->stats, 0, sizeof(MonsterStats));
            } else {
                m->def = fn_800A58D4(m->id);
                m->roster = fn_800A6C94(side, m->id);
                fn_800A5CFC(init, side, slot->marshal_def, slot->marshal_rec, &slot->marshal.level, m->def, m->roster,
                            &m->stats);
            }
        }
    }
    return 1;
}

ArmySlot* fn_800A69F4(int side, int slot, int formation, int init)
{
    ArmySlot* s = fn_800A67E8(side, slot);

    if (s == NULL) {
        return NULL;
    }
    if (formation < 0) {
        formation = s->id & 0xF;
    }
    if (fn_800A6848(s, side, formation, init)) {
        return s;
    }
    return NULL;
}

Formation* fn_800A6A88(int side, int formation)
{
    GameData* g = &lbl_801BCA80;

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

Formation* fn_800A6AE8(int side, int formation, int marshal, int m0, int m1, int m2)
{
    Formation* f = fn_800A6A88(side, formation);

    if (f == NULL) {
        return NULL;
    }
    ROSTER_ALIAS(m0);
    ROSTER_ALIAS(m1);
    ROSTER_ALIAS(m2);
    if (m0 >= ROSTER_COUNT) {
        m0 = MONSTER_NONE;
    }
    if (m1 >= ROSTER_COUNT) {
        m1 = MONSTER_NONE;
    }
    if (m2 >= ROSTER_COUNT) {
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

MarshalRec* fn_800A6BF0(int side, int formation)
{
    GameData* g = &lbl_801BCA80;
    int story = fn_800A7218();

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

MonsterRoster* fn_800A6C94(int side, int id)
{
    GameData* g = &lbl_801BCA80;

    if (side < 0 || side >= SIDE_COUNT) {
        return NULL;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || id >= ROSTER_COUNT) {
        return NULL;
    }
    if (side == SIDE_PLAYER) {
        return &g->player.roster[id];
    }
    return &g->opponent.roster[id];
}

int fn_800A6D08(u8 v)
{
    lbl_801BCA80.story_clear = v;
    return 1;
}

/* Declared int in the header (the callers in other units do not re-extend the byte); the (u8) casts at the two uses in this file reproduce the original's clrlwi. */
int fn_800A6D1C(void)
{
    return lbl_801BCA80.story_clear;
}

int fn_800A6D2C(u8 v)
{
    lbl_801BCA80.unk25B = v;
    return 1;
}

u8 fn_800A6D40(void)
{
    return lbl_801BCA80.unk25B;
}

int fn_800A6D50(u8 v)
{
    lbl_801BCA80.sound_a = v;
    return 1;
}

u8 fn_800A6D64(void)
{
    return lbl_801BCA80.sound_a;
}

int fn_800A6D74(u8 v)
{
    lbl_801BCA80.sound_b = v;
    return 1;
}

u8 fn_800A6D88(void)
{
    return lbl_801BCA80.sound_b;
}

int fn_800A6D98(int v)
{
    lbl_801BCA80.flags = v;
    return 1;
}

int fn_800A6DAC(void)
{
    return lbl_801BCA80.flags;
}

int fn_800A6DBC(const u8* a, const u8* b)
{
    int ia = *a;
    int ib = *b;
    const SkillDef* da = fn_800A5660(ia);
    const SkillDef* db = fn_800A5660(ib);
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

void fn_800A6E80(void)
{
    GameData* g = &lbl_801BCA80;

    qsort(g->skill_cards, SKILL_CARD_SLOTS, 1, (int (*)(const void*, const void*)) fn_800A6DBC);
}

int fn_800A6EBC(int id)
{
    u8* p = lbl_801BCA80.skill_cards;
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

int fn_800A6F10(int slot, int id)
{
    GameData* g = &lbl_801BCA80;

    if (slot < 0 || slot >= SKILL_CARD_SLOTS) {
        return 0;
    }
    if (id < 0 || id > SKILL_COUNT) {
        id = SKILL_NONE;
    }
    g->skill_cards[slot] = id;
    return 1;
}

int fn_800A6F54(void)
{
    u8* p = lbl_801BCA80.skill_cards;
    int n = 0;
    int i;

    for (i = 0; i < SKILL_CARD_SLOTS; i++, p++) {
        if (*p < SKILL_COUNT) {
            n++;
        }
    }
    return n;
}

int fn_800A7000(int slot)
{
    GameData* g = &lbl_801BCA80;

    if (slot < 0 || slot >= SKILL_CARD_SLOTS) {
        return -1;
    }
    return g->skill_cards[slot];
}

int fn_800A702C(int v)
{
    lbl_801BCA80.gold = v;
    return 1;
}

int fn_800A7040(void)
{
    return lbl_801BCA80.gold;
}

int fn_800A7050(int v)
{
    if (v < 0 || v >= 3) {
        return 0;
    }
    fn_8009E1F8(7, v);
    return 1;
}

int fn_800A7094(void)
{
    return fn_8009E22C(7);
}

int fn_800A70B8(int v)
{
    GameData* g = &lbl_801BCA80;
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

int fn_800A7114(void)
{
    return lbl_801BCA80.terrain_bonus;
}

int fn_800A7124(int v)
{
    GameData* g = &lbl_801BCA80;

    if (v < 0 || v > 7) {
        v = 7;
    }
    g->terrain = v;
    return 1;
}

int fn_800A714C(void)
{
    return lbl_801BCA80.terrain;
}

int fn_800A715C(int mission)
{
    GameData* g = &lbl_801BCA80;
    int story = fn_800A7218();

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    if (mission < 0 || mission > lbl_8015AFFC[story]) {
        return 0;
    }
    g->mission = mission;
    return 1;
}

int fn_800A71DC(void)
{
    return lbl_801BCA80.mission;
}

int fn_800A71EC(int story)
{
    GameData* g = &lbl_801BCA80;

    if (story < 0 || story >= STORY_COUNT) {
        return 0;
    }
    g->story = story;
    return 1;
}

int fn_800A7218(void)
{
    return lbl_801BCA80.story;
}

int fn_800A7228(int side, int slot, int army_slot)
{
    GameData* g = &lbl_801BCA80;
    int story = fn_800A7218();
    MarshalRec* r;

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
        r = &g->player.marshals[story][slot];
    } else {
        r = &g->opponent.marshals[slot];
    }
    r->army_slot = army_slot;
    return 1;
}

int fn_800A7300(int side, int slot)
{
    GameData* g = &lbl_801BCA80;
    int story = fn_800A7218();
    MarshalRec* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return -1;
    }
    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return -1;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.marshals[story][slot];
    } else {
        r = &g->opponent.marshals[slot];
    }
    return r->army_slot;
}

int fn_800A73AC(int side, int id, int formation)
{
    GameData* g = &lbl_801BCA80;
    MonsterRoster* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || id >= ROSTER_COUNT) {
        return 0;
    }
    if (formation < 0 || formation > ROSTER_UNASSIGNED) {
        formation = ROSTER_UNASSIGNED;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.roster[id];
    } else {
        r = &g->opponent.roster[id];
    }
    r->formation = formation;
    return 1;
}

int fn_800A7448(int side, int id)
{
    GameData* g = &lbl_801BCA80;
    MonsterRoster* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return -1;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || id >= ROSTER_COUNT) {
        return -1;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.roster[id];
    } else {
        r = &g->opponent.roster[id];
    }
    return r->formation;
}

int fn_800A74C4(int side, int id, int on)
{
    GameData* g = &lbl_801BCA80;
    MonsterRoster* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || id >= ROSTER_COUNT) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.roster[id];
    } else {
        r = &g->opponent.roster[id];
    }
    r->flag6 = on ? 1 : 0;
    return 1;
}

int fn_800A7550(int side, int id)
{
    GameData* g = &lbl_801BCA80;
    MonsterRoster* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || id >= ROSTER_COUNT) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.roster[id];
    } else {
        r = &g->opponent.roster[id];
    }
    return r->flag6 != 0;
}

int fn_800A75D8(int side, int slot, int on)
{
    GameData* g = &lbl_801BCA80;
    int story = fn_800A7218();
    MarshalRec* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.marshals[story][slot];
    } else {
        r = &g->opponent.marshals[slot];
    }
    r->unlocked = on != 0;
    if (on) {
        r->seen = 1;
    }
    return 1;
}

int fn_800A76B8(int side, int slot)
{
    GameData* g = &lbl_801BCA80;
    int story = fn_800A7218();
    MarshalRec* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.marshals[story][slot];
    } else {
        r = &g->opponent.marshals[slot];
    }
    return r->unlocked != 0;
}

int fn_800A7770(int side, int id, int on)
{
    GameData* g = &lbl_801BCA80;
    MonsterRoster* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || id >= ROSTER_COUNT) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.roster[id];
    } else {
        r = &g->opponent.roster[id];
    }
    r->flag7 = on != 0;
    if (on) {
        r->flag6 = 1;
    }
    return 1;
}

int fn_800A7814(int side, int id)
{
    GameData* g = &lbl_801BCA80;
    MonsterRoster* r;

    if (side < 0 || side >= SIDE_COUNT) {
        return 0;
    }
    ROSTER_ALIAS(id);
    if (id < 0 || id >= ROSTER_COUNT) {
        return 0;
    }
    if (side == SIDE_PLAYER) {
        r = &g->player.roster[id];
    } else {
        r = &g->opponent.roster[id];
    }
    return r->flag7 != 0;
}

int fn_800A789C(int set, int index)
{
    int k;
    int j;
    const BattleSetup* b;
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
    for (i = 0; i < ROSTER_COUNT; i++) {
        fn_800A66F4(1, fn_800A58D4(i), fn_800A6C94(1, i));
    }
    for (j = 0; j < MARSHAL_SLOTS; j++) {
        fn_800A75D8(1, j, 0);
        fn_800A6AE8(1, j, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    b = &lbl_8015AE80[set][index];
    u = &b->foe;
    fn_800A5C28(u->marshal_exp, fn_800A568C(u->marshal), fn_800A6BF0(1, 0));
    if (u->marshal >= MARSHAL_COUNT) {
        return 0;
    }
    for (k = 0; k < ARMY_MONSTERS; k++) {
        mon = &u->monster[k];
        id = mon->id;
        def = fn_800A58D4(id);
        roster = fn_800A6C94(1, id);
        fn_800A66F4(mon->exp, def, roster);
        if (roster != NULL) {
            for (s = 0; s < 3; s++) {
                sid = mon->skill[s];
                sk = fn_800A5660(sid);
                if (sk != NULL) {
                    roster->skill[s].id = sid;
                    roster->skill[s].uses = sk->max_uses;
                }
            }
        }
    }
    fn_800A6AE8(1, 0, u->marshal, u->monster[0].id, u->monster[1].id, u->monster[2].id);
    fn_800A75D8(1, 0, 1);
    for (k = 0; k < ARMY_MONSTERS; k++) {
        fn_800A7770(1, u->monster[k].id, 1);
        fn_800A73AC(1, u->monster[k].id, 0);
    }
    fn_8009E1F8(3, b->scene_arg);
    fn_800A7050(b->variant);
    fn_800A69F4(1, 0, 0, 1);
    fn_800AE710(0, 0);
    fn_800AE710(1, 0);
    return 1;
}

int fn_800A7B1C(void)
{
    int story = fn_800A7218();
    int mission = fn_800A71DC();
    int clear = (u8) fn_800A6D1C();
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
    if (mission < 0 || mission >= lbl_8015AFFC[story]) {
        return 0;
    }
    for (i = 0; i < STORY_COUNT; i++) {
        if (clear & (1 << i)) {
            cleared++;
        }
    }
    bonus = cleared * 30;
    for (i = 0; i < ROSTER_COUNT; i++) {
        fn_800A66F4(1, fn_800A58D4(i), fn_800A6C94(1, i));
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        fn_800A75D8(1, i, 0);
        fn_800A6AE8(1, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    u = lbl_8018C380[story][mission].enemy;
    for (i = 0; i < ARMY_SLOTS; i++, u++) {
        fn_800A5C28(u->marshal_exp + bonus, fn_800A568C(u->marshal), fn_800A6BF0(1, i));
        if (u->marshal < MARSHAL_COUNT) {
            for (k = 0; k < ARMY_MONSTERS; k++) {
                mon = &u->monster[k];
                id = mon->id;
                def = fn_800A58D4(id);
                roster = fn_800A6C94(1, id);
                fn_800A66F4(mon->exp + bonus, def, roster);
                if (roster != NULL) {
                    for (s = 0; s < 3; s++) {
                        sid = mon->skill[s];
                        sk = fn_800A5660(sid);
                        if (sk != NULL) {
                            roster->skill[s].id = sid;
                            roster->skill[s].uses = sk->max_uses;
                        }
                    }
                }
            }
            fn_800A6AE8(1, i, u->marshal, u->monster[0].id, u->monster[1].id, u->monster[2].id);
            fn_800A75D8(1, i, 1);
            for (k = 0; k < ARMY_MONSTERS; k++) {
                fn_800A7770(1, u->monster[k].id, 1);
                fn_800A73AC(1, u->monster[k].id, i);
            }
        }
    }
    for (i = 0; i < ARMY_SLOTS; i++) {
        fn_800A69F4(1, i, i, 1);
    }
    return 1;
}

int fn_800A7DD8(int slot)
{
    int story = fn_800A7218();
    const UnitSetup* u;
    int k;

    if (slot < 0 || slot >= MARSHAL_SLOTS) {
        return 0;
    }
    u = &lbl_8015B000[story][slot];
    if (u->marshal >= MARSHAL_COUNT) {
        return 0;
    }
    fn_800A6AE8(0, slot, u->marshal, u->monster[0].id, u->monster[1].id, u->monster[2].id);
    fn_800A75D8(0, slot, 1);
    for (k = 0; k < ARMY_MONSTERS; k++) {
        fn_800A7770(0, u->monster[k].id, 1);
        fn_800A73AC(0, u->monster[k].id, slot);
    }
    return 1;
}

int fn_800A7EB8(void)
{
    int story = fn_800A7218();
    int mission = fn_800A71DC();
    int n = 0;
    int i;

    if (mission >= lbl_8015AFFC[story]) {
        return 0;
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        if (fn_800A7300(0, i) < MARSHAL_UNDEPLOYED) {
            fn_800A69F4(0, n, i, 1);
            n++;
        }
    }
    while (n < ARMY_SLOTS) {
        fn_800A69F4(0, n, 10, 1);
        n++;
    }
    return 1;
}

void fn_800A7F74(int flags)
{
    GameData* g = &lbl_801BCA80;
    int story = fn_800A7218();
    MarshalRec* m;
    MonsterRoster* roster;
    const SkillDef* sk;
    int i;
    int k;

    if (flags >= 0) {
        if (flags & 0x80) {
            flags = flags & 0x7F;
            for (i = 0; i < ROSTER_COUNT; i++) {
                fn_800A6648(flags, fn_800A58D4(i), fn_800A6C94(0, i));
            }
            for (i = 0; i < MARSHAL_SLOTS; i++) {
                fn_800A5B7C(flags, fn_800A568C(lbl_8015B000[story][i].marshal), &g->player.marshals[story][i]);
            }
            return;
        }
        for (i = 0; i < MARSHAL_SLOTS; i++) {
            fn_800A6AE8(0, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
        }
        flags = flags & 0x7F;
        for (i = 0; i < ROSTER_COUNT; i++) {
            fn_800A66F4(flags, fn_800A58D4(i), fn_800A6C94(0, i));
        }
        for (i = 0; i < ROSTER_COUNT; i++) {
            if (fn_800A56B8(i, 2)) {
                fn_800A7770(0, i, 1);
            }
        }
        for (i = 0; i < MARSHAL_SLOTS; i++) {
            m = &g->player.marshals[story][i];
            fn_800A5C28(flags, fn_800A568C(lbl_8015B000[story][i].marshal), m);
            if (lbl_8015B000[story][i].marshal < MARSHAL_COUNT) {
                m->unlocked = 1;
                m->seen = 1;
                fn_800A6AE8(0, i, lbl_8015B000[story][i].marshal, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
            }
        }
        for (i = 0; i < SKILL_CARD_SLOTS; i++) {
            fn_800A6F10(i, SKILL_NONE);
        }
        for (i = 0; i < SKILL_COUNT; i++) {
            sk = fn_800A5660(i);
            if (sk != NULL && sk->start_stock) {
                for (k = 0; k < 3; k++) {
                    fn_800A6EBC(i);
                }
            }
        }
        fn_800A6E80();
        return;
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        fn_800A6AE8(0, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    for (i = 0; i < ROSTER_COUNT; i++) {
        fn_800A73AC(0, i, ROSTER_UNASSIGNED);
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        if (lbl_8015B000[story][i].marshal < MARSHAL_COUNT && fn_800A76B8(0, i)) {
            fn_800A6AE8(0, i, lbl_8015B000[story][i].marshal, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
        }
    }
}

void fn_800A8280(void)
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

    story = fn_800A7218();
    clear = (u8) fn_800A6D1C();
    cleared = 0;

    for (i = 0; i < STORY_COUNT; i++) {
        if (clear & (1 << i)) {
            cleared++;
        }
    }
    bonus = cleared * 30;
    fn_800A715C(0);
    fn_800A6D98(0);
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        fn_800A6AE8(0, i, MARSHAL_COUNT, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        u = &lbl_8015B000[story][i];
        if (u->marshal < MARSHAL_COUNT) {
            for (k = 0; k < ARMY_MONSTERS; k++) {
                mon = &u->monster[k];
                id = mon->id;
                if (!fn_800A7814(0, id)) {
                    fn_800A6648(mon->exp + bonus, fn_800A58D4(id), fn_800A6C94(0, id));
                }
            }
        }
    }
    for (i = 0; i < MARSHAL_SLOTS; i++) {
        fn_800A75D8(0, i, 0);
        fn_800A7228(0, i, MARSHAL_UNDEPLOYED);
    }
    for (i = 0; i < ROSTER_COUNT; i++) {
        fn_800A6C94(0, i);
        fn_800A73AC(0, i, ROSTER_UNASSIGNED);
    }
    fn_800A6E80();
}

void fn_800A8428(void)
{
    int j;
    int n;
    GameData* g = &lbl_801BCA80;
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
    fn_80090918(g->skill_cards, 0, GAME_OFFSETOF(GameData, player) - GAME_OFFSETOF(GameData, skill_cards));
    fn_80090918(&g->player, 0, sizeof(PlayerData));
    fn_80090918(&g->opponent, 0, sizeof(OpponentData));
    fn_800A702C(1000);
    fn_800A6D98(0);
    fn_800A6D08(0);
    fn_800A71EC(0);
    fn_800A715C(0);
    fn_800A7124(7);
    fn_800A70B8(7);
    fn_800A7050(0);
    if (fn_800CABE8()) {
        fn_800A6D74(fn_800DB040());
        fn_800A6D50(fn_800DB028());
    }
    for (i = 0; i < SKILL_CARD_SLOTS; i++) {
        fn_800A6F10(i, SKILL_NONE);
    }
    for (i = 0; i < SIDE_COUNT; i++) {
        for (j = 0; j < ROSTER_COUNT; j++) {
            fn_800A66F4(1, fn_800A58D4(j), fn_800A6C94(i, j));
        }
    }
    for (i = 0; i < STORY_COUNT; i++) {
        for (n = 0; n < MARSHAL_SLOTS; n++) {
            m = &g->player.marshals[i][n];
            um = &lbl_8015B000[i][n];
            fn_800A5C28(um->marshal_exp, fn_800A568C(um->marshal), m);
            if (um->marshal < MARSHAL_COUNT) {
                if (n == 0) {
                    m->unlocked = 1;
                    m->seen = 1;
                }
                for (k = 0; k < ARMY_MONSTERS; k++) {
                    mon = &um->monster[k];
                    id = mon->id;
                    def = fn_800A58D4(id);
                    roster = fn_800A6C94(0, id);
                    fn_800A66F4(mon->exp, def, roster);
                    if (roster != NULL) {
                        for (s = 0; s < 3; s++) {
                            sid = mon->skill[s];
                            sk = fn_800A5660(sid);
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
