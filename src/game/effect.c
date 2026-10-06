#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <game/battle.h>
#include <game/camera.h>
#include <game/card_data.h>
#include <game/effect.h>
#include <game/math.h>
#include <game/model.h>
#include <game/text.h>
#include <game/unit_800A9AB8.h>
#include <sysdolphin/baselib/cobj.h>

/* One popup that passed the visibility test in fn_800ADE38: its index and its position in camera space. */
typedef struct PopupSort {
    s32 index;
    Vec view;
} PopupSort;

BattleState lbl_801BF7E0;

/* @fn fn_800ACDB8 */
s32 fn_800ACDB8(s32 mask, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* part_mask, s32 flag)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_80097550(fn_800AE52C(side, mon), life, blend, color_from, color_to, part_mask, flag);
    }
    return 0;
}

/* @fn fn_800ACE40 */
s32 fn_800ACE40(s32 mask, s32 index, Vec* out)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_8009575C(fn_800AE52C(side, mon), index, out);
    }
    return 0;
}

/* @fn fn_800ACEB0 */
s32 fn_800ACEB0(s32 mask, s32 index, s32 value)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_80095844(fn_800AE52C(side, mon), index, value);
    }
    return 0;
}

/* @fn fn_800ACF20 */
s32 fn_800ACF20(s32 mask, Vec* rot)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_80095B90(fn_800AE52C(side, mon), rot);
    }
    return 0;
}

/* @fn fn_800ACF80 */
s32 fn_800ACF80(s32 mask, Vec* out)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_80095C14(fn_800AE52C(side, mon), out);
    }
    return 0;
}

/* @fn fn_800ACFE0 */
s32 fn_800ACFE0(s32 mask, Vec* out)
{
    Vec v;
    s32 side;
    s32 mon;
    s32 n = 0;

    if (out == NULL) {
        return 0;
    }
    out->x = out->y = out->z = 0.0f;
    while (fn_800AE47C(&mask, &side, &mon) != 0) {
        if (fn_80095CF8(fn_800AE52C(side, mon), &v) != 0) {
            n++;
            out->x += v.x;
            out->y += v.y;
            out->z += v.z;
        }
    }
    if (n == 0) {
        return 0;
    }
    out->x /= (f32) n;
    out->y /= (f32) n;
    out->z /= (f32) n;
    return 1;
}

/* @fn fn_800AD120 */
s32 fn_800AD120(s32 mask, Vec* out)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_80095CF8(fn_800AE52C(side, mon), out);
    }
    return 0;
}

/* @fn fn_800AD180 */
s32 fn_800AD180(s32 mask, Vec* out)
{
    Vec v;
    s32 side;
    s32 mon;

    fn_800A2ACC(&lbl_801BF7E0.look_dir, &v);
    v.y += 3.1415927f;
    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_800AD20C(side, mon, &v, out);
    }
    return 1;
}

/* @fn effect_dead_neg_one */
/* Stand-in (fakematch class): the pool of the original has -1.0f between pi (fn_800AD180) and 0.5f (fn_800AD20C), from
 * code the linker dropped or that the compiler removed. Unreferenced here; the linker drops it as well. */
f32 effect_dead_neg_one(f32 x)
{
    return x * -1.0f;
}

/* @fn fn_800AD20C */
s32 fn_800AD20C(s32 side, s32 mon, Vec* rot, Vec* out)
{
    Mtx m;
    Vec off;
    Vec rot_local;
    s32 slot;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (mon < 0 || mon >= BATTLE_MONSTERS) {
        return 0;
    }
    slot = fn_800AE52C(side, mon);
    if (fn_800AD378(side, mon, out) == 0) {
        return 0;
    }
    if (rot == NULL) {
        if (fn_80095C14(slot, &rot_local) == 0) {
            return 0;
        }
        rot = &rot_local;
    }
    if (fn_800A5828(fn_8009A25C(slot), (f32*) &off) == 0) {
        return 0;
    }
    off.x = 0.0f;
    off.y *= 0.5f;
    off.z *= 0.5f;
    fn_800A28F4(m, rot);
    PSMTXMultVec(m, &off, &off);
    out->x += off.x;
    out->y += off.y;
    out->z += off.z;
    return 1;
}

/* @fn fn_800AD378 */
s32 fn_800AD378(s32 side, s32 mon, Vec* out)
{
    const MonsterDef* d0;
    const MonsterDef* d1;
    const MonsterDef* d2;
    s32 id0;
    s32 id1;
    s32 id2;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (mon < 0 || mon >= BATTLE_MONSTERS) {
        return 0;
    }
    id0 = fn_8009A25C(fn_800AE52C(side, 0));
    id1 = fn_8009A25C(fn_800AE52C(side, 1));
    id2 = fn_8009A25C(fn_800AE52C(side, 2));
    d0 = fn_800A58D4(id0);
    d1 = fn_800A58D4(id1);
    d2 = fn_800A58D4(id2);
    out->y = out->x = 0.0f;
    out->z = 40.0f;
    switch (mon) {
    case 1:
        if (d0 != NULL) {
            out->x += (f32) d0->size_x / 20.0f;
        } else {
            out->x += 10.0f;
        }
        if (d1 != NULL) {
            out->x += (f32) d1->size_x / 20.0f;
            out->z += (f32) d1->size_z / 20.0f;
        } else {
            out->x += 10.0f;
            out->z += 10.0f;
        }
        break;
    case 0:
        if (d0 != NULL) {
            out->z += (f32) d0->size_z / 20.0f;
        } else {
            out->z += 10.0f;
        }
        break;
    case 2:
        if (d0 != NULL) {
            out->x -= (f32) d0->size_x / 20.0f;
        } else {
            out->x -= 10.0f;
        }
        if (d2 != NULL) {
            out->x -= (f32) d2->size_x / 20.0f;
            out->z += (f32) d2->size_z / 20.0f;
        } else {
            out->x -= 10.0f;
            out->z += 10.0f;
        }
        break;
    }
    if (side == 1) {
        out->x *= -1.0f;
        out->z *= -1.0f;
    }
    return 1;
}

/* @fn fn_800AD684 */
s32 fn_800AD684(s32 side, s32 mon)
{
    Vec pos;

    if (fn_800AD378(side, mon, &pos) != 0) {
        return fn_80095C74(fn_800AE52C(side, mon), &pos);
    }
    return 0;
}

/* @fn fn_800ADE38 */
void fn_800ADE38(void)
{
    BattlePopup* p = lbl_801BF7E0.popup;
    PopupSort e[BATTLE_POPUPS];
    s32 rank[BATTLE_POPUPS];
    Vec pos;
    MtxPtr view;
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    view = HSD_CObjGetViewingMtxPtrDirect(fn_800944B4(0));
    n = 0;
    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind != BATTLE_POPUP_FREE && fn_80095CF8(p->model_slot, &pos) != 0
            && fn_800A2768(&pos, view, &e[n].view, NULL) != 0) {
            e[n].index = i;
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        rank[i] = 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (e[i].view.z > e[j].view.z) {
                rank[i]++;
            } else {
                rank[j]++;
            }
        }
    }
    for (k = 0; k < n; k++) {
        for (j = 0; j < n; j++) {
            if (k == rank[j]) {
                fn_800AD6E4(&lbl_801BF7E0.popup[e[j].index], &e[j].view);
            }
        }
    }
}

/* @fn fn_800AE080 */
s32 fn_800AE080(void)
{
    BattlePopup* p = lbl_801BF7E0.popup;
    s32 active = 0;
    s32 i;

    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind != BATTLE_POPUP_FREE) {
            s16 limit = p->target;
            s16 cur = p->shown;

            if (cur < limit) {
                s16 next = cur + p->step;

                if (next < limit) {
                    limit = next;
                }
                p->shown = limit;
            } else if (p->age >= p->age_max) {
                if (p->delay != 0) {
                    p->delay--;
                } else if (p->hold != 0) {
                    p->hold--;
                } else {
                    p->kind = BATTLE_POPUP_FREE;
                }
            }
            if (p->age < p->age_max) {
                p->age++;
            }
            active = 1;
        }
    }
    return active;
}

/* @fn fn_800AE140 */
s32 fn_800AE140(s32 slot)
{
    BattlePopup* p = lbl_801BF7E0.popup;
    s32 count = 0;
    s32 i;

    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind != BATTLE_POPUP_FREE && p->model_slot == slot) {
            if (p->kind == 5) {
                count++;
            }
            count++;
        }
    }
    return count;
}

/* @fn fn_800AE1F0 */
s32 fn_800AE1F0(s32 kind, s32 slot, u16 target, s32 duration, s8 delay, s8 age_max, s8 hold)
{
    BattlePopup* p = lbl_801BF7E0.popup;
    s32 i;

    if (slot < 0 || slot >= 0x14) {
        return 0;
    }
    if (kind < 0 || kind >= BATTLE_POPUP_FREE) {
        return 0;
    }
    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind == BATTLE_POPUP_FREE) {
            s32 d;
            s32 h;

            p->shown = 0;
            p->target = target;
            d = 1;
            if (duration > 1) {
                d = duration;
            }
            p->step = (d + target - 1) / d;
            p->age = 0;
            h = 1;
            if (age_max > 1) {
                h = age_max;
            }
            p->age_max = h;
            h = 1;
            if (hold > 1) {
                h = hold;
            }
            p->hold = p->hold_initial = h;
            p->delay = delay;
            p->row = fn_800AE140(slot);
            p->model_slot = slot;
            p->kind = kind;
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800AE304 */
s32 fn_800AE304(s32 flags, s32 mask)
{
    s32 side;
    s32 mon;
    s32 result = 0;

    while (fn_800AE47C(&mask, &side, &mon) != 0) {
        if (fn_800AE398(flags, side, mon) != 0) {
            result |= (1 << mon) << (side * 8);
        }
    }
    return result;
}

/* @fn fn_800AE398 */
s32 fn_800AE398(s32 flags, s32 side, s32 mon)
{
    s32 i;

    if ((flags & 1) && fn_800B799C(side, mon) == 0) {
        return 0;
    }
    if ((flags & 2) && fn_800B7960(side, mon) == 0) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if ((flags & (1 << (i + 3))) && fn_800B791C(side, mon, i) == 0) {
            return 0;
        }
    }
    if ((flags & 0x400) && fn_800B786C(side, mon) == 0) {
        return 0;
    }
    return 1;
}

/* @fn fn_800AE47C */
s32 fn_800AE47C(s32* mask, s32* side, s32* mon)
{
    s32 bits;
    s32 i;
    s32 j;
    s32 shift;

    if (mask == NULL || side == NULL || mon == NULL) {
        return 0;
    }
    bits = *mask;
    if (bits == 0) {
        return 0;
    }
    shift = 0;
    for (i = 0; i < BATTLE_SIDES; i++, shift += 8) {
        for (j = 0; j < BATTLE_MONSTERS; j++) {
            s32 bit = 1 << j;

            if (bits & (bit << shift)) {
                if (side != NULL) {
                    *side = i;
                }
                if (mon != NULL) {
                    *mon = j;
                }
                *mask &= ~(bit << (i * 8));
                return 1;
            }
        }
    }
    return 0;
}

/* @fn fn_800AE52C */
s32 fn_800AE52C(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    if (mon < 0 || mon >= BATTLE_MONSTERS) {
        return -1;
    }
    return b->side[side].model_slot[mon];
}

/* @fn fn_800AE578 */
void fn_800AE578(s32 flags)
{
    BattleState* b = &lbl_801BF7E0;

    if (flags & 0x10) {
        b->side[0].model_slot[0] = 0;
        b->side[0].model_slot[1] = 1;
        b->side[0].model_slot[2] = 2;
        b->side[1].model_slot[0] = 3;
        b->side[1].model_slot[1] = 4;
        b->side[1].model_slot[2] = 5;
        return;
    }
    b->side[0].model_slot[1] = 0x10;
    b->side[0].model_slot[0] = b->side[0].army_slot;
    b->side[0].model_slot[2] = 0x11;
    b->side[1].model_slot[0] = b->side[1].army_slot + 8;
    b->side[1].model_slot[1] = 0x12;
    b->side[1].model_slot[2] = 0x13;
}

/* @fn fn_800AE5FC */
s32 fn_800AE5FC(s32 side)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    return b->side[side].flag_b0 != 0;
}

/* @fn fn_800AE63C */
s32 fn_800AE63C(s32 side, s32 value)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (value < 0 || value >= 2) {
        return 0;
    }
    b->side[side].flag_b0 = value == 1;
    return 1;
}

/* @fn fn_800AE69C */
u8 fn_800AE69C(void)
{
    return lbl_801BF7E0.unk415;
}

/* @fn fn_800AE6AC */
s32 fn_800AE6AC(s32 side)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    return b->side[side].unk104;
}

/* @fn fn_800AE6DC */
s32 fn_800AE6DC(s32 side)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    return b->side[side].army_slot;
}

/* @fn fn_800AE710 */
s32 fn_800AE710(s32 side, s32 slot)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (slot < 0 || slot >= 8) {
        return 0;
    }
    b->side[side].army_slot = slot;
    return 1;
}
