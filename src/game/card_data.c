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
void fn_800AE710(int a, int b);
int fn_800CABE8(void);
int fn_800DB028(void);
int fn_800DB040(void);
int HSD_Rand(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Ids 0xB4..0xB6 are aliases of 0xA1..0xA3. */
#define ROSTER_ALIAS(id) \
    if ((id) >= 0xB4 && (id) <= 0xB6) { \
        (id) -= 0x13; \
    }

/* Static tables, defined in card_data_tables.inc at the end of the file (so they land after the float literals in .rodata). */
extern const u32 lbl_8015B230[]; /* ArenaDef[20] */
extern const u32 lbl_80167170[]; /* StageDef[30] */
extern const MonsterDef lbl_80175540[MONSTER_COUNT];
extern const MarshalDef lbl_80177F9E[MARSHAL_COUNT];
extern const u16 lbl_801781D8[100];
extern const u8 lbl_801782A0[12][20][5];
extern const u8 lbl_80178750[10][3];
extern const u16 lbl_8017876E[3][11][5];
extern const u8 lbl_801788B8[5];
extern const SkillDef lbl_801788BE[SKILL_COUNT];
extern const u16 lbl_80179092[0xBC];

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

u8 fn_800A523C(void)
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

u8 fn_800A52C0(void)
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

const u8* fn_800A5900(int id)
{
    if (id < 0 || id >= 30) {
        return NULL;
    }
    return (const u8*) lbl_80167170 + id * 0x7A0;
}

const u8* fn_800A592C(int id)
{
    if (id < 0 || id >= 20) {
        return NULL;
    }
    return (const u8*) lbl_8015B230 + id * 0x990;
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

#include "game/card_data_tables.inc"
