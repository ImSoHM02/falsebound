/*
 * Monster / card menu (scenes 1 and 2): the roster list, formation editor, skill card list and
 * ranking pages. See include/game/unit_800C204C.h for the state and docs/game-structs.md.
 *
 * Build notes (docs/matching-notes.md, "game/unit_800C204C.c"): this unit is in progress (first
 * batch: 0x800C204C-0x800C4BF4). The functions are written in reverse address order.
 */
#include <stdio.h>
#include <game/asset_path.h>
#include <game/card.h>
#include <game/card_data.h>
#include <game/marshal.h>
#include <game/text.h>
#include <game/unit_80026718.h>
#include <game/unit_800A9AB8.h>
#include <game/unit_800C204C.h>

CardMenu lbl_801BFC00;

/* Index of the monster slot of the formation (lbl_8017AA38, .rodata): the order the monsters are listed in. */
static const u8 lbl_8017AA38[4] = { 1, 0, 2, 0 };

void fn_800C243C(TextBlock* block, int page, u8 alpha)
{
    CardMenu* m = &lbl_801BFC00;
    u8 mode;
    CardMenuRow* row;
    int i;
    u32 t;

    mode = m->mode[page];
    t = lbl_8017AA38[m->sel];
    if (mode < CARD_MENU_PAGES) {
        row = lbl_8018C950[mode];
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
                            if (m->unk1436 & (1 << k)) {
                                n++;
                            }
                        }
                        if (n >= m->unk1456 && !(m->unk1436 & bit)) {
                            row->enabled = 0;
                        }
                        if ((m->unk1434 & bit) || !(m->unk1432 & bit)) {
                            row->enabled = 0;
                        }
                    }
                    if (row->code == 10 && fn_800C7BE4(m->cur) == 0) {
                        row->enabled = 0;
                    }
                    break;
                case 1: {
                    Formation* f;
                    if (row->code == 0) {
                        f = fn_800A6A88(m->side, m->cur);
                        if (f == NULL || f->marshal >= MARSHAL_COUNT || f->monster[t] >= ROSTER_COUNT) {
                            row->enabled = 0;
                        }
                    }
                    break;
                }
                case 3: {
                    Formation* f;
                    if (row->code == 2 || row->code == 4) {
                        f = fn_800A6A88(m->side, m->cur);
                        if (f == NULL || f->marshal >= MARSHAL_COUNT || f->monster[t] >= ROSTER_COUNT) {
                            row->enabled = 0;
                        }
                    }
                    break;
                }
                case 4: {
                    u8 id = m->list[m->unk144A + (m->unk1449 + m->unk144B) * 3];
                    if (row->code == 0 && (fn_800A7814(m->side, id) == 0 || fn_800A7448(m->side, id) < 10)) {
                        row->enabled = 0;
                    }
                    if (row->code == 3 && fn_800A7550(m->side, id) == 0) {
                        row->enabled = 0;
                    }
                    break;
                }
                case 6:
                    if ((row->code == 2 || row->code == 3) && fn_800C8134(m->cur, t, m->unk144C) == 0) {
                        row->enabled = 0;
                    }
                    break;
                case 7:
                    if (row->code == 0 || row->code == 2 || row->code == 3) {
                        int v = fn_800A7000(m->unk144E + m->unk1450);
                        const SkillDef* def = fn_800A5660(v);
                        if (def != NULL) {
                            if (def->category == 4) {
                                if (row->code == 0) {
                                    row->enabled = 0;
                                }
                                if (row->code == 2) {
                                    if (!(m->skill_seen[v / 8] & (1 << (v % 8)))) {
                                        row->enabled = 0;
                                    }
                                }
                            } else {
                                if (row->code == 0) {
                                    if (!(m->skill_seen[v / 8] & (1 << (v % 8)))) {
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
                fn_800AADB0(block, page, i, row->msg, row->code, row->enabled, alpha);
            }
        }
    }
}

void fn_800C23A4(void)
{
    int i;
    int j;
    RankEntry* e;

    for (i = 0; i < RANK_ENTRIES; i++) {
        e = fn_800A4F74(i);
        if (e != NULL && e->marshal_id < MARSHAL_COUNT) {
            fn_8009005C(ASSET_GENERAL, e->marshal_id, e->marshal_id);
            for (j = 0; j < ARMY_MONSTERS; j++) {
                fn_8009005C(ASSET_PICTURE, e->monster[j].id, fn_800A5580(e->monster[j].id));
            }
        }
    }
}

int fn_800C2330(void)
{
    int found = 0;
    int i;
    RankEntry* e;

    for (i = 0; i < RANK_ENTRIES; i++) {
        e = fn_800A4F74(i);
        if (e != NULL && e->marshal_id < MARSHAL_COUNT) {
            found = 1;
        }
    }
    if (found) {
        fn_800C5910(0x80);
    }
    return found;
}

void fn_800C21E0(ArmySlotMonster* m, int kind, int idx, int* name, int* desc)
{
    const MonsterDef* def;
    MonsterRoster* roster;
    int a = -1;
    int b = -1;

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
        const u8* t = (const u8*) &def->trait[idx];
        if (t[0] != 0 && t[0] <= m->stats.level) {
            b = t[1] + 0x7FE;
            a = 0x321 + m->id * 3 + idx;
        }
        break;
    }
    case 1:
        if (idx == 0) {
            if (def->unk1A[8] != 0 && def->unk1A[8] <= m->stats.level) {
                a = m->id + 0x1AB;
                b = m->id + 0x690;
            }
        } else if (idx == 1) {
            if (def->unk1A[12] != 0 && def->unk1A[12] <= m->stats.level) {
                a = m->id + 0x266;
                b = m->id + 0x747;
            }
        }
        break;
    case 2: {
        int s = roster->skill[idx].id;
        if (s >= 0 && s < SKILL_COUNT) {
            a = s;
            b = s + 0x819;
        }
        break;
    }
    }
    if (name != NULL) {
        *name = a;
    }
    if (desc != NULL) {
        *desc = b;
    }
}

void fn_800C204C(int kind, int flag, int msg_a, int msg_b, int alpha)
{
    fn_800ACB0C(1, 304.0f, 88.0f, 320.0f, 156.0f, alpha);
    if (msg_a < 0 || msg_b < 0) {
        return;
    }
    switch (kind) {
    case 0:
        fn_800C4530(0x80, msg_a, (u8) alpha | 0x80808000, (u8) alpha | 0x3000, 328.0f, 100.0f, 24.0f, 24.0f, 0.0f, 272.0f, 120.0f);
        break;
    case 1: {
        int icon = 0x35;
        if (flag == 0) {
            icon = 0x36;
        }
        fn_800ABB84(icon, 329.0f, 113.0f, 26.0f, 26.0f, alpha);
        fn_800C4530(0x80, msg_a, (u8) alpha | 0x80808000, (u8) alpha | 0x3000, 342.0f, 100.0f, 24.0f, 24.0f, 0.0f, 272.0f, 120.0f);
        break;
    }
    case 2:
        fn_800C3EFC(msg_a, 0x13C, 0x65, 0x1A, 0x1A, (u8) alpha | 0x80808000, 0);
        break;
    }
    fn_800C4530(0x18, msg_b, (u8) alpha | 0x60606000, (u8) alpha | 0x3000, 316.0f, 132.0f, 24.0f, 24.0f, 0.0f, 296.0f, 104.0f);
}
