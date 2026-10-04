// Adapted from doldecomp/melee src/sysdolphin/baselib/texpdag.c @ 3a2a8c0
#include "texpdag.h"

#include <placeholder.h>
#include <string.h>

#include "debug.h"
#include "texp.h"
#include "tobj.h"

int assign_reg(int num, UNUSED u32* arg1, HSD_TExpDag* list, const int* order)
{
    u8 color_refs[4] = { 0 };
    u8 alpha_refs[4] = { 0 };
    HSD_TETev* tev;
    HSD_TExpDag* dag_entry;
    int idx;
    int i;
    int min_color_reg = 4;
    int min_alpha_reg = 4;
    int ref_count;
    int j;
    HSD_TETev* tev2;
    PAD_STACK(4);

    for (idx = num - 1; idx >= 0; idx--) {
        dag_entry = &list[order[idx]];
        tev = dag_entry->tev;

        for (i = 0; i < 4; i++) {
            if (HSD_TExpGetType(tev->c_in[i].exp) == HSD_TE_TEV) {
                if (tev->c_in[i].sel == 1) {
                    color_refs[tev->c_in[i].exp->tev.c_dst] -= 1;
                } else {
                    alpha_refs[tev->c_in[i].exp->tev.a_dst] -= 1;
                }
            }
            if (HSD_TExpGetType(tev->a_in[i].exp) == HSD_TE_TEV) {
                alpha_refs[tev->a_in[i].exp->tev.a_dst] -= 1;
            }
        }

        tev2 = dag_entry->tev;
        ref_count = tev2->c_ref;
        if (ref_count > 0) {
            for (j = 3; j >= 0; j--) {
                if (color_refs[j] == 0) {
                    color_refs[j] = ref_count;
                    tev2->c_dst = j;
                    if (min_color_reg > j) {
                        min_color_reg = j;
                    }
                    break;
                }
            }
        }
        ref_count = tev2->a_ref;
        if (ref_count > 0) {
            for (j = 3; j >= 0; j--) {
                if (alpha_refs[j] == 0) {
                    alpha_refs[j] = ref_count;
                    tev2->a_dst = j;
                    if (min_alpha_reg > j) {
                        min_alpha_reg = j;
                    }
                    break;
                }
            }
        }
    }
    return (4 - min_color_reg) + (4 - min_alpha_reg);
}

void order_dag(int num, u32* dep, u32* full_dep, HSD_TExpDag* list, int depth,
               int idx, u32 done_set, u32 ready_set, int* order, int* min,
               int* min_order)
{
    int* sp8;
    int* spC;
    int* sp10;
    HSD_TExpDag* dag;
    int dep_bits;
    u32 blocked;
    u32 full_bits;
    int score;
    int i;

    done_set |= 1 << idx;
    ready_set &= ~(1 << idx);
    order[depth++] = (u8) idx;

    if (depth == num) {
        score = assign_reg(num, dep, list, order);
        if (score < *min) {
            *min = score;
            for (i = 0; i < num; i++) {
                min_order[i] = order[i];
            }
        }
    } else {
        {
            dep_bits = dep[idx];
            blocked = ready_set | dep_bits;
            full_bits = 0;
            for (i = 0; i < num; i++) {
                if (blocked & (1 << i)) {
                    full_bits |= full_dep[i];
                }
            }
        }
        dag = &list[idx];
        ready_set = blocked & ~full_bits;
        if (dag->nb_dep == 1 && (ready_set & dep_bits)) {
            sp8 = order;
            spC = min;
            sp10 = min_order;
            order_dag(num, dep, full_dep, list, depth, dag->depend[0]->idx,
                      done_set, ready_set, sp8, spC, sp10);
        } else {
            for (i = 0; i < num; i++) {
                if (ready_set & (1 << i)) {
                    sp8 = order;
                    spC = min;
                    sp10 = min_order;
                    order_dag(num, dep, full_dep, list, depth, i, done_set,
                              ready_set, sp8, spC, sp10);
                }
            }
        }
    }
}

void CalcDistance(HSD_TExp** tevs, int* dist, HSD_TExp* tev, int num,
                  int depth)
{
    HSD_TExp** p;
    int idx;
    int i;

    p = tevs;
    idx = 0;
    for (i = 0; i < num; i++) {
        if (*p == tev) {
            if (dist[idx] < depth) {
                dist[idx] = depth;
                for (i = 0; i < 4; i++) {
                    if (tev->tev.c_in[i].type == 1) {
                        CalcDistance(tevs, dist, tev->tev.c_in[i].exp, num,
                                     depth + 1);
                    }
                    if (tev->tev.a_in[i].type == 1) {
                        CalcDistance(tevs, dist, tev->tev.a_in[i].exp, num,
                                     depth + 1);
                    }
                }
            }
            return;
        }
        p++;
        idx++;
    }
}

#define HSD_TEXP_MAX_NUM 32

int HSD_TExpMakeDag(HSD_TExp* root, HSD_TExpDag* list)
{
    HSD_TExp* sp94[HSD_TEXP_MAX_NUM];
    int sp14[32];
    int n;
    int j;
    HSD_TExp** base;
    int i;
    int k;
    int l;
    int idx;
    int num;
    HSD_TExpDag* dag;

    HSD_ASSERT(0xEE, HSD_TExpGetType(root) == HSD_TE_TEV);

    base = sp94;
    n = 0;
    base[n++] = root;
    for (j = 0; j < n; j++) {
        HSD_TExp* tmp;
        HSD_ASSERT(0xF6, j<HSD_TEXP_MAX_NUM);
        tmp = sp94[j];
        for (i = 0; i < 4; i++) {
            if (tmp->tev.c_in[i].type == HSD_TE_TEV) {
                for (k = 0; k < n; k++) {
                    if (base[k] == tmp->tev.c_in[i].exp) {
                        break;
                    }
                }
                if (k >= n) {
                    sp94[n++] = tmp->tev.c_in[i].exp;
                }
            }
        }

        for (i = 0; i < 4; i++) {
            if (tmp->tev.a_in[i].type == HSD_TE_TEV) {
                for (k = 0; k < n; k++) {
                    if (base[k] == tmp->tev.a_in[i].exp) {
                        break;
                    }
                }
                if (k >= n) {
                    sp94[n++] = tmp->tev.a_in[i].exp;
                }
            }
        }
    }

    num = n;
    for (n = 0; n < num; n++) {
        sp14[n] = -1;
    }

    CalcDistance(&sp94[0], &sp14[0], sp94[0], num, 0);
    for (idx = 0; idx < num; idx++) {
        for (j = idx + 1; j < num; j++) {
            if (sp14[j - 1] > sp14[j]) {
                {
                    HSD_TExp* tmp = sp94[j - 1];
                    sp94[j - 1] = sp94[j];
                    sp94[j] = tmp;
                }

                {
                    int tmp = sp14[j - 1];
                    sp14[j - 1] = sp14[j];
                    sp14[j] = tmp;
                }
            }
        }
    }

    for (j = num - 1; j >= 0; j--) {
        HSD_TExp* tmp;
        dag = &list[j];
        tmp = sp94[j];
        dag->idx = (u8) j;
        dag->nb_ref = 0;
        dag->nb_dep = 0;
        dag->tev = &tmp->tev;
        for (idx = 0; idx < 4; idx++) {
            if (tmp->tev.c_in[idx].type == HSD_TE_TEV) {
                for (l = j; l < num; l++) {
                    if (tmp->tev.c_in[idx].exp == sp94[l]) {
                        HSD_TExpDag* dep_entry = &list[l];
                        for (l = 0; l < dag->nb_dep; l++) {
                            if (dag->depend[l] == dep_entry) {
                                break;
                            }
                        }
                        if (l >= (int) dag->nb_dep) {
                            dag->depend[dag->nb_dep++] = dep_entry;
                            dep_entry->nb_ref++;
                        }
                        break;
                    }
                }
                HSD_ASSERT(0x145, l < num);
            }
        }

        for (idx = 0; idx < 4; idx++) {
            if (tmp->tev.a_in[idx].type == HSD_TE_TEV) {
                for (l = j; l < num; l++) {
                    if (tmp->tev.a_in[idx].exp == sp94[l]) {
                        u8 dep_count2 = dag->nb_dep;
                        HSD_TExpDag* dep_entry2 = &list[l];
                        for (l = 0; l < (int) dep_count2; l++) {
                            if (dag->depend[l] == dep_entry2) {
                                break;
                            }
                        }
                        if (l >= dag->nb_dep) {
                            dag->depend[dag->nb_dep++] = dep_entry2;
                            dep_entry2->nb_ref++;
                        }
                        break;
                    }
                }
                HSD_ASSERT(0x15B, l < num);
            }
        }
    }
    return num;
}

static void make_dependancy_mtx(int num, HSD_TExpDag* list, u32* dep_mtx)
{
    HSD_TExpDag* dag;
    int i, j;

    for (i = 0; i < num; i++) {
        dep_mtx[i] = 0;
        dag = &list[i];
        for (j = 0; j < dag->nb_dep; j++) {
            dep_mtx[i] |= 1 << dag->depend[j]->idx;
        }
    }
}

void make_full_dependancy_mtx(int num, const u32* dep, u32* full)
{
    int i, j, k;
    bool changed;
    u32 bits;
    u32 flag;
    u32 old;

    for (i = 0; i < num; i++) {
        full[i] = dep[i];
    }
    do {
        changed = false;
        for (j = 0; j < num; j++) {
            flag = 1 << j;
            old = full[j];
            bits = old;
            for (k = 0; k < num; k++) {
                if ((flag & full[k]) != 0) {
                    u32 old = full[k];
                    full[k] |= bits;
                    if (old != full[k]) {
                        changed = true;
                    }
                }
            }
        }
    } while (changed != false);
}

void HSD_TExpSchedule(int num, HSD_TExpDag* list, HSD_TExp** result,
                      HSD_TExpRes* resource)
{
    static int c_in[4] = { GX_CC_C0, GX_CC_C1, GX_CC_C2, GX_CC_CPREV };
    static int a_in[4] = { GX_CC_A0, GX_CC_A1, GX_CC_A2, GX_CC_APREV };
    static int args[5] = { GX_CA_A0, GX_CA_A1, GX_CA_A2, GX_CA_APREV };

    u32 dep_mtx[32];
    u32 full_dep_matrix[32];
    u32 order[32];
    u32 min_order[32];

    int i, j;
    int min;

    min = 5;
    memset(min_order, 0, sizeof(min_order));
    make_dependancy_mtx(num, list, dep_mtx);
    make_full_dependancy_mtx(num, dep_mtx, full_dep_matrix);
    order_dag(num, dep_mtx, full_dep_matrix, list, 0, 0, 0, 0, (int*) order,
              &min, (int*) min_order);

    for (i = 0; i < num; i++) {
        result[i] = (HSD_TExp*) list[min_order[i]].tev;
        if (result[i]->tev.c_dst != 0xFF) {
            resource->reg[result[i]->tev.c_dst + 4].color = 3;

            for (j = 0; j < 4; j++) {
                if (HSD_TExpGetType(result[i]->tev.c_in[j].exp) == HSD_TE_TEV)
                {
                    if (result[i]->tev.c_in[j].sel == 1) {
                        result[i]->tev.c_in[j].arg =
                            c_in[result[i]->tev.c_in[j].exp->tev.c_dst];
                    } else {
                        result[i]->tev.c_in[j].arg =
                            a_in[result[i]->tev.c_in[j].exp->tev.c_dst];
                    }
                }
            }
        }
        if (result[i]->tev.a_dst != 0xFF) {
            resource->reg[result[i]->tev.a_dst + 4].alpha = 1;

            for (j = 0; j < 4; j++) {
                if (HSD_TExpGetType(result[i]->tev.a_in[j].exp) == HSD_TE_TEV)
                {
                    result[i]->tev.a_in[j].arg =
                        args[result[i]->tev.a_in[j].exp->tev.a_dst];
                }
            }
        }
    }
}

struct Clear {
    HSD_TExp* exp;
    int arg;
};

static HSD_TEArg HSD_TExpDag_804D5FF8 = { 0x00, 0x07, 0xFF };

int SimplifySrc(HSD_TExp* arg0)
{
    int i;
    bool result;

    result = false;
    i = 0;

    for (; i < 4; i++) {
        if (arg0->tev.c_in[i].type == HSD_TE_TEV) {
            HSD_TExp* src = arg0->tev.c_in[i].exp;
            u8 sel = arg0->tev.c_in[i].sel;
            if (HSD_TExpSimplify(src) != 0) {
                result = true;
            }
            if (sel == HSD_TE_RGB) {
                switch (src->tev.c_op) {
                case 0xFF:
                    HSD_TExpUnref(src, sel);
                    result = true;
                    arg0->tev.c_in[i] = HSD_TExpDag_804D5FF8;
                    break;
                case GX_TEV_ADD:
                    if (src->tev.c_in[0].sel == HSD_TE_0 &&
                        src->tev.c_in[1].sel == HSD_TE_0 &&
                        src->tev.c_bias == 0 && src->tev.c_scale == 0)
                    {
                        switch (src->tev.c_in[3].type) {
                        case HSD_TE_IMM:
                            arg0->tev.c_in[i] = src->tev.c_in[3];
                            HSD_TExpRef(arg0->tev.c_in[i].exp,
                                        arg0->tev.c_in[i].sel);
                            HSD_TExpUnref(src, sel);
                            result = true;
                            break;
                        case HSD_TE_TEV:
                            if (i == 3 && src->tev.c_clamp != 0 &&
                                src->tev.c_range == 1)
                            {
                                break;
                            }
                            arg0->tev.c_in[i] = src->tev.c_in[3];
                            HSD_TExpRef(arg0->tev.c_in[i].exp,
                                        arg0->tev.c_in[i].sel);
                            HSD_TExpUnref(src, sel);
                            result = true;
                            break;
                        case HSD_TE_TEX:
                            if ((arg0->tev.tex == NULL ||
                                 arg0->tev.tex == src->tev.tex) &&
                                (arg0->tev.tex_swap == 0xFF ||
                                 src->tev.tex_swap == 0xFF ||
                                 arg0->tev.tex_swap == src->tev.tex_swap))
                            {
                                arg0->tev.c_in[i] = src->tev.c_in[3];
                                arg0->tev.tex = src->tev.tex;
                                if (arg0->tev.tex_swap == 0xFF) {
                                    arg0->tev.tex_swap = src->tev.tex_swap;
                                }
                                HSD_TExpUnref(src, sel);
                                result = true;
                            }
                            break;
                        case HSD_TE_RAS:
                            if ((arg0->tev.chan == 0xFF ||
                                 arg0->tev.chan == src->tev.chan) &&
                                (arg0->tev.ras_swap == 0xFF ||
                                 src->tev.ras_swap == 0xFF ||
                                 arg0->tev.ras_swap == src->tev.ras_swap))
                            {
                                arg0->tev.c_in[i] = src->tev.c_in[3];
                                arg0->tev.chan = src->tev.chan;
                                if (arg0->tev.ras_swap == 0xFF) {
                                    arg0->tev.ras_swap = src->tev.ras_swap;
                                }
                                HSD_TExpUnref(src, sel);
                                result = true;
                            }
                            break;
                        }
                    }
                    break;
                }
            } else {
                switch (src->tev.a_op) {
                case GX_TEV_ADD:
                    break;
                case 0xFF:
                    HSD_TExpUnref(src, sel);
                    result = true;
                    arg0->tev.c_in[i] = HSD_TExpDag_804D5FF8;
                    break;
                }
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (arg0->tev.a_in[i].type == HSD_TE_TEV) {
            HSD_TExp* src = arg0->tev.a_in[i].exp;
            u8 sel = arg0->tev.a_in[i].sel;
            HSD_TExpSimplify(src);
            switch (src->tev.a_op) {
            case 0xFF:
                HSD_TExpUnref(src, sel);
                result = true;
                arg0->tev.a_in[i] = HSD_TExpDag_804D5FF8;
                break;
            case GX_TEV_ADD:
                if (src->tev.a_in[0].sel == HSD_TE_0 &&
                    src->tev.a_in[1].sel == HSD_TE_0 && src->tev.a_bias == 0 &&
                    src->tev.a_scale == 0)
                {
                    switch (src->tev.a_in[3].type) {
                    case HSD_TE_IMM:
                        arg0->tev.a_in[i] = src->tev.a_in[3];
                        HSD_TExpRef(arg0->tev.a_in[i].exp,
                                    arg0->tev.a_in[i].sel);
                        HSD_TExpUnref(src, sel);
                        result = true;
                    case HSD_TE_TEV:
                        if (i == 3 && src->tev.a_clamp != 0 &&
                            src->tev.a_range == 1)
                        {
                            break;
                        }
                        arg0->tev.a_in[i] = src->tev.a_in[3];
                        HSD_TExpRef(arg0->tev.a_in[i].exp,
                                    arg0->tev.a_in[i].sel);
                        HSD_TExpUnref(src, sel);
                        result = true;
                        break;
                    case HSD_TE_TEX:
                        if (arg0->tev.tex == NULL ||
                            arg0->tev.tex == src->tev.tex)
                        {
                            arg0->tev.a_in[i] = src->tev.a_in[3];
                            arg0->tev.tex = src->tev.tex;
                            HSD_TExpUnref(src, sel);
                            result = true;
                        }
                        break;
                    case HSD_TE_RAS:
                        if (arg0->tev.chan == 0xFF ||
                            arg0->tev.chan == src->tev.chan)
                        {
                            arg0->tev.a_in[i] = src->tev.a_in[3];
                            arg0->tev.chan = src->tev.chan;
                            HSD_TExpUnref(src, sel);
                            result = true;
                        }
                        break;
                    }
                }
                break;
            }
        }
    }
    return result;
}

#define CLEAR_ARG(arg)                                                        \
    do {                                                                      \
        (arg) = HSD_TExpDag_804D5FF8;                                         \
    } while (0)

#define BIAS_TO_INT(bias) ((bias) == 1 ? 1 : ((bias) == 2 ? -1 : 0))
#define INT_TO_BIAS(v) ((v) == 1 ? 1 : ((v) == -1 ? 2 : 0))
#define RESOURCE_CONFLICT(tex_obj, chan_id, src_exp)                          \
    ((((tex_obj) != NULL) && ((src_exp)->tev.tex != NULL) &&                  \
      ((tex_obj) != (src_exp)->tev.tex)) ||                                   \
     (((chan_id) != 0xFF) && ((src_exp)->tev.chan != 0xFF) &&                 \
      ((chan_id) != (src_exp)->tev.chan)))

int SimplifyThis(HSD_TExp* arg0)
{
    int i;
    int color_tex;
    int alpha_tex;
    int color_ras;
    int alpha_ras;
    int result;
    int changed;
    int op;

    result = 0;
    do {
        color_tex = -1;
        alpha_tex = -1;
        color_ras = -1;
        alpha_ras = -1;

        for (i = 0; i < 4; i++) {
            switch (arg0->tev.c_in[i].type) {
            case HSD_TE_TEX:
                color_tex = i;
                break;
            case HSD_TE_RAS:
                color_ras = i;
                break;
            }
            switch (arg0->tev.a_in[i].type) {
            case HSD_TE_TEX:
                alpha_tex = i;
                break;
            case HSD_TE_RAS:
                alpha_ras = i;
                break;
            }
        }

        if (color_tex == -1 && alpha_tex == -1) {
            arg0->tev.tex = NULL;
            arg0->tev.tex_swap = 0xFF;
        }
        if (color_ras == -1 && alpha_ras == -1) {
            arg0->tev.chan = 0xFF;
            arg0->tev.ras_swap = 0xFF;
        }

        changed = 0;
        if (arg0->tev.a_op == 0xFF || arg0->tev.a_op == 0xE ||
            arg0->tev.a_op == 0xF || arg0->tev.a_op == 0 || arg0->tev.a_op == 1)
        {
            if (arg0->tev.c_op != 0xFF && arg0->tev.c_ref == 0) {
                arg0->tev.c_op = 0xFF;
                for (i = 0; i < 4; i++) {
                    HSD_TExpUnref(arg0->tev.c_in[i].exp,
                                  arg0->tev.c_in[i].sel);
                    arg0->tev.c_in[i] = HSD_TExpDag_804D5FF8;
                }
                changed = 1;
            }

            switch (arg0->tev.c_op) {
            case 0:
            case 1:
                if (arg0->tev.c_in[2].sel == HSD_TE_0) {
                    if (arg0->tev.c_in[1].sel != HSD_TE_0) {
                        HSD_TExpUnref(arg0->tev.c_in[1].exp,
                                      arg0->tev.c_in[1].sel);
                        changed = 1;
                        CLEAR_ARG(arg0->tev.c_in[1]);
                    }
                    if (arg0->tev.c_op == 0 &&
                        arg0->tev.c_in[3].sel == HSD_TE_0)
                    {
                        changed = 1;
                        arg0->tev.c_in[3] = arg0->tev.c_in[0];
                        CLEAR_ARG(arg0->tev.c_in[0]);
                        arg0->tev.c_clamp = 1;
                    }
                }
                if (arg0->tev.c_in[2].sel == HSD_TE_1) {
                    if (arg0->tev.c_in[0].sel != HSD_TE_0) {
                        HSD_TExpUnref(arg0->tev.c_in[0].exp,
                                      arg0->tev.c_in[0].sel);
                        changed = 1;
                        CLEAR_ARG(arg0->tev.c_in[0]);
                    }
                    if (arg0->tev.c_op == 0 &&
                        arg0->tev.c_in[3].sel == HSD_TE_0)
                    {
                        changed = 1;
                        arg0->tev.c_in[3] = arg0->tev.c_in[1];
                        CLEAR_ARG(arg0->tev.c_in[1]);
                        CLEAR_ARG(arg0->tev.c_in[2]);
                    }
                }
                if (arg0->tev.c_in[0].sel == HSD_TE_0 &&
                    arg0->tev.c_in[1].sel == HSD_TE_1)
                {
                    changed = 1;
                    arg0->tev.c_in[0] = arg0->tev.c_in[2];
                    CLEAR_ARG(arg0->tev.c_in[1]);
                    CLEAR_ARG(arg0->tev.c_in[2]);
                }
                if (arg0->tev.c_in[0].sel == HSD_TE_0 &&
                    arg0->tev.c_in[1].sel == HSD_TE_0 &&
                    arg0->tev.c_in[3].sel == HSD_TE_0 && arg0->tev.c_bias == 0)
                {
                    arg0->tev.c_op = 0xFF;
                    HSD_TExpUnref(arg0->tev.c_in[2].exp,
                                  arg0->tev.c_in[2].sel);
                    changed = 1;
                    CLEAR_ARG(arg0->tev.c_in[2]);
                }
                break;
            case 8:
            case 10:
            case 12:
            case 14:
                if (arg0->tev.c_in[2].sel == HSD_TE_0) {
                    arg0->tev.c_op = 0;
                    HSD_TExpUnref(arg0->tev.c_in[0].exp,
                                  arg0->tev.c_in[0].sel);
                    CLEAR_ARG(arg0->tev.c_in[0]);
                    HSD_TExpUnref(arg0->tev.c_in[1].exp,
                                  arg0->tev.c_in[1].sel);
                    changed = 1;
                    CLEAR_ARG(arg0->tev.c_in[1]);
                } else if (arg0->tev.c_in[0].sel == HSD_TE_0) {
                    arg0->tev.c_op = 0;
                    HSD_TExpUnref(arg0->tev.c_in[1].exp,
                                  arg0->tev.c_in[1].sel);
                    CLEAR_ARG(arg0->tev.c_in[1]);
                    HSD_TExpUnref(arg0->tev.c_in[2].exp,
                                  arg0->tev.c_in[2].sel);
                    changed = 1;
                    CLEAR_ARG(arg0->tev.c_in[2]);
                }
                break;
            case 9:
            case 11:
            case 13:
            case 15:
                if (arg0->tev.c_in[2].sel == HSD_TE_0) {
                    arg0->tev.c_op = 0;
                    HSD_TExpUnref(arg0->tev.c_in[0].exp,
                                  arg0->tev.c_in[0].sel);
                    CLEAR_ARG(arg0->tev.c_in[0]);
                    HSD_TExpUnref(arg0->tev.c_in[1].exp,
                                  arg0->tev.c_in[1].sel);
                    changed = 1;
                    CLEAR_ARG(arg0->tev.c_in[1]);
                } else if (arg0->tev.c_in[0].sel == HSD_TE_0 &&
                           arg0->tev.c_in[1].sel == HSD_TE_0)
                {
                    arg0->tev.c_op = 0;
                    changed = 1;
                    arg0->tev.c_in[0] = arg0->tev.c_in[2];
                    CLEAR_ARG(arg0->tev.c_in[2]);
                }
                break;
            }
        }

        if (arg0->tev.a_op != 0xFF && arg0->tev.a_ref == 0) {
            arg0->tev.a_op = 0xFF;
            for (i = 0; i < 4; i++) {
                HSD_TExpUnref(arg0->tev.a_in[i].exp, arg0->tev.a_in[i].sel);
                CLEAR_ARG(arg0->tev.a_in[i]);
            }
            changed = 1;
        }

        switch (arg0->tev.a_op) {
        case 0:
        case 1:
            if (arg0->tev.a_in[2].sel == HSD_TE_0) {
                if (arg0->tev.a_in[1].sel != HSD_TE_0) {
                    HSD_TExpUnref(arg0->tev.a_in[1].exp,
                                  arg0->tev.a_in[1].sel);
                    changed = 1;
                    CLEAR_ARG(arg0->tev.a_in[1]);
                }
                if (arg0->tev.a_op == 0 && arg0->tev.a_in[3].sel == HSD_TE_0) {
                    changed = 1;
                    arg0->tev.a_in[3] = arg0->tev.a_in[0];
                    CLEAR_ARG(arg0->tev.a_in[0]);
                }
            }
            if (arg0->tev.a_in[2].sel == HSD_TE_1) {
                if (arg0->tev.a_in[0].sel != HSD_TE_0) {
                    HSD_TExpUnref(arg0->tev.a_in[0].exp,
                                  arg0->tev.a_in[0].sel);
                    changed = 1;
                    CLEAR_ARG(arg0->tev.a_in[0]);
                }
                if (arg0->tev.a_op == 0 && arg0->tev.a_in[3].sel == HSD_TE_0) {
                    changed = 1;
                    arg0->tev.a_in[3] = arg0->tev.a_in[1];
                    CLEAR_ARG(arg0->tev.a_in[1]);
                    CLEAR_ARG(arg0->tev.a_in[2]);
                }
            }
            if (arg0->tev.a_in[0].sel == HSD_TE_0 &&
                arg0->tev.a_in[1].sel == HSD_TE_0 &&
                arg0->tev.a_in[3].sel == HSD_TE_0)
            {
                arg0->tev.a_op = 0xFF;
                changed = 1;
            }
            break;

        case 8:
        case 9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
            if (arg0->tev.a_in[2].sel == HSD_TE_0) {
                arg0->tev.a_op = 0;
                HSD_TExpUnref(arg0->tev.a_in[0].exp, arg0->tev.a_in[0].sel);
                CLEAR_ARG(arg0->tev.a_in[0]);
                HSD_TExpUnref(arg0->tev.a_in[1].exp, arg0->tev.a_in[1].sel);
                changed = 1;
                CLEAR_ARG(arg0->tev.a_in[1]);
            }
            break;

        case 0xE:
            if (arg0->tev.a_in[2].sel == HSD_TE_0) {
                arg0->tev.a_op = 0;
                HSD_TExpUnref(arg0->tev.a_in[0].exp, arg0->tev.a_in[0].sel);
                CLEAR_ARG(arg0->tev.a_in[0]);
                HSD_TExpUnref(arg0->tev.a_in[1].exp, arg0->tev.a_in[1].sel);
                changed = 1;
                CLEAR_ARG(arg0->tev.a_in[1]);
            } else if (arg0->tev.a_in[0].sel == HSD_TE_0) {
                arg0->tev.a_op = 0;
                HSD_TExpUnref(arg0->tev.a_in[1].exp, arg0->tev.a_in[1].sel);
                CLEAR_ARG(arg0->tev.a_in[1]);
                HSD_TExpUnref(arg0->tev.a_in[2].exp, arg0->tev.a_in[2].sel);
                changed = 1;
                CLEAR_ARG(arg0->tev.a_in[2]);
            }
            break;

        case 0xF:
            if (arg0->tev.a_in[2].sel == HSD_TE_0) {
                arg0->tev.a_op = 0;
                HSD_TExpUnref(arg0->tev.a_in[0].exp, arg0->tev.a_in[0].sel);
                CLEAR_ARG(arg0->tev.a_in[0]);
                HSD_TExpUnref(arg0->tev.a_in[1].exp, arg0->tev.a_in[1].sel);
                changed = 1;
                CLEAR_ARG(arg0->tev.a_in[1]);
            } else if (arg0->tev.a_in[0].sel == HSD_TE_0 &&
                       arg0->tev.a_in[1].sel == HSD_TE_0)
            {
                arg0->tev.a_op = 0;
                changed = 1;
                arg0->tev.a_in[0] = arg0->tev.a_in[2];
                CLEAR_ARG(arg0->tev.a_in[2]);
            }
            break;
        }

        if (changed != 0) {
            result = 1;
        }
    } while (changed != 0);

    return result;
}

#define MERGE_RESOURCES(dst, src)                                             \
    do {                                                                      \
        if ((dst)->tev.tex == NULL) {                                         \
            (dst)->tev.tex = (src)->tev.tex;                                  \
        }                                                                     \
        if ((dst)->tev.chan == 0xFF) {                                        \
            (dst)->tev.chan = (src)->tev.chan;                                \
        }                                                                     \
        if ((dst)->tev.tex_swap == 0xFF) {                                    \
            (dst)->tev.tex_swap = (src)->tev.tex_swap;                        \
        }                                                                     \
        if ((dst)->tev.ras_swap == 0xFF) {                                    \
            (dst)->tev.ras_swap = (src)->tev.ras_swap;                        \
        }                                                                     \
    } while (0)

#define CALC_CONFLICT(conflict, dst, src)                                     \
    do {                                                                      \
        if ((dst)->tev.tex != NULL && (src)->tev.tex != NULL &&               \
            (dst)->tev.tex != (src)->tev.tex)                                 \
        {                                                                     \
            conflict = 1;                                                     \
        } else if ((dst)->tev.chan != 0xFF && (src)->tev.chan != 0xFF &&      \
                   (dst)->tev.chan != (src)->tev.chan)                        \
        {                                                                     \
            conflict = 1;                                                     \
        } else {                                                              \
            conflict = 0;                                                     \
        }                                                                     \
    } while (0)

static inline bool HasConflict(HSD_TExp* a, HSD_TExp* b)
{
    if (a->tev.tex != NULL && b->tev.tex != NULL && a->tev.tex != b->tev.tex) {
        return true;
    }
    if (a->tev.chan != 0xFF && b->tev.chan != 0xFF &&
        a->tev.chan != b->tev.chan)
    {
        return true;
    }
    return false;
}

static inline bool HasCnstColor(HSD_TExp* e)
{
    return e->tev.c_in[0].type == HSD_TE_CNST ||
           e->tev.c_in[1].type == HSD_TE_CNST ||
           e->tev.c_in[2].type == HSD_TE_CNST ||
           e->tev.c_in[3].type == HSD_TE_CNST;
}

static inline bool HasCnstAlpha(HSD_TExp* e)
{
    return e->tev.a_in[0].type == HSD_TE_CNST ||
           e->tev.a_in[1].type == HSD_TE_CNST ||
           e->tev.a_in[2].type == HSD_TE_CNST ||
           e->tev.a_in[3].type == HSD_TE_CNST;
}

static inline int ScaleMul(int scale)
{
    int mul;
    switch (scale) {
    case 0:
        mul = 2;
        break;
    case 1:
        mul = 4;
        break;
    case 2:
        mul = 8;
        break;
    case 3:
        mul = 1;
        break;
    default:
        mul = 2;
        break;
    }
    return mul;
}

static inline bool MulToScale(int mul, u8* scale)
{
    switch (mul) {
    case 1:
        *scale = 3;
        break;
    case 2:
        *scale = 0;
        break;
    case 4:
        *scale = 1;
        break;
    case 8:
        *scale = 2;
        break;
    default:
        return false;
    }
    return true;
}

static inline bool IntToBias(int v, u8* bias)
{
    switch (v) {
    case 0:
        *bias = 0;
        return true;
    case 1:
        *bias = 1;
        return true;
    case -1:
        *bias = 2;
        return true;
    default:
        return false;
    }
}

static inline bool CalcScale(u8 s1, u8 s2, u8* out)
{
    return MulToScale(ScaleMul(s1) * ScaleMul(s2) / 2, out);
}

int SimplifyByMerge(HSD_TExp* arg0)
{
    HSD_TExp* child;
    int result;
    int merged;
    int i;
    int conflict;
    int v;
    u8 type3;
    u8 type0;
    u8 sel0;
    HSD_TExp* exp0;
    u8 sel3;
    u8 child_sel;
    u8 new_bias;
    u8 new_scale;
    HSD_TEArg tmp_c;
    HSD_TEArg tmp_a;

    result = 0;
    do {
        merged = 0;

        /* color, A input */
        if ((arg0->tev.c_op == GX_TEV_ADD || arg0->tev.c_op == GX_TEV_SUB) &&
            arg0->tev.c_in[2].sel == HSD_TE_0)
        {
            child = arg0->tev.c_in[0].exp;
            child_sel = arg0->tev.c_in[0].sel;
            if (arg0->tev.c_in[0].type == HSD_TE_TEV && arg0->tev.c_in[0].sel == HSD_TE_RGB &&
                child->tev.c_range == 0 && child->tev.c_in[3].sel == HSD_TE_0)
            {
                conflict = HasConflict(arg0, child);
                if (conflict == 0) {
                    if (!(HasCnstColor(arg0) && HasCnstColor(child))) {
                        goto merge_ca;
                    }
                }
            }
            sel3 = arg0->tev.c_in[3].sel;
            child = arg0->tev.c_in[3].exp;
            child_sel = sel3;
            if (arg0->tev.c_op != GX_TEV_ADD) {
                goto end_ca;
            }
            if (arg0->tev.c_in[3].type != HSD_TE_TEV) {
                goto end_ca;
            }
            if (sel3 != HSD_TE_RGB) {
                goto end_ca;
            }
            if (child->tev.c_range != 0 || child->tev.c_in[3].sel != HSD_TE_0) {
                goto end_ca;
            }
            conflict = HasConflict(arg0, child);
            if (conflict != 0) {
                goto end_ca;
            }
            if (HasCnstColor(arg0) && HasCnstColor(child)) {
                goto end_ca;
            }
            if (arg0->tev.c_in[0].type == HSD_TE_TEV) {
                if (arg0->tev.c_in[0].sel == HSD_TE_RGB) {
                    if (arg0->tev.c_in[0].exp->tev.c_range != 0 && arg0->tev.c_in[0].exp->tev.c_clamp != 1) {
                        goto end_ca;
                    }
                } else {
                    if (arg0->tev.c_in[0].exp->tev.a_range != 0 && arg0->tev.c_in[0].exp->tev.a_clamp != 1) {
                        goto end_ca;
                    }
                }
            }
            tmp_c = arg0->tev.c_in[0];
            arg0->tev.c_in[0] = arg0->tev.c_in[3];
            arg0->tev.c_in[3] = tmp_c;
merge_ca:
            if (child->tev.c_scale == 0) {
                {
                    int cb;
                    int op;
                    int ab;
                    cb = child->tev.c_bias;
                    ab = arg0->tev.c_bias;
                    op = arg0->tev.c_op;
                    switch (cb) {
                    case 1:
                        v = 1;
                        break;
                    case 2:
                        v = -1;
                        break;
                    default:
                        v = 0;
                        break;
                    }
                    if (op == GX_TEV_SUB) {
                        v = -v;
                    }
                    switch (ab) {
                    case 1:
                        v += 1;
                        break;
                    case 2:
                        v -= 1;
                        break;
                    }
                    if (!IntToBias(v, &new_bias)) {
                        goto end_ca;
                    }
                }
                new_scale = arg0->tev.c_scale;
            } else {
                if (arg0->tev.c_in[3].sel != HSD_TE_0 ||
                    arg0->tev.c_bias != 0)
                {
                    goto end_ca;
                }
                if (!CalcScale(arg0->tev.c_scale, child->tev.c_scale, &new_scale))
                {
                    goto end_ca;
                }
                new_bias = child->tev.c_bias;
            }
            if (arg0->tev.c_op == GX_TEV_SUB) {
                arg0->tev.c_op = child->tev.c_op == 0;
            } else {
                arg0->tev.c_op = child->tev.c_op;
            }
            for (i = 0; i < 3; i++) {
                arg0->tev.c_in[i] = child->tev.c_in[i];
                HSD_TExpRef(arg0->tev.c_in[i].exp, arg0->tev.c_in[i].sel);
            }
            arg0->tev.c_bias = new_bias;
            arg0->tev.c_scale = new_scale;
            HSD_TExpUnref(child, child_sel);
            MERGE_RESOURCES(arg0, child);
            merged = 1;
        }
end_ca:

        /* color, D input */
        type3 = arg0->tev.c_in[3].type;
        child = arg0->tev.c_in[3].exp;
        child_sel = arg0->tev.c_in[3].sel;
        if (type3 != HSD_TE_TEV) {
            goto end_cd;
        }
        if (child_sel != HSD_TE_RGB) {
            goto end_cd;
        }
        conflict = HasConflict(arg0, child);
        if (conflict != 0) {
            goto end_cd;
        }
        if (HasCnstColor(arg0) && HasCnstColor(child)) {
            goto end_cd;
        }
        if (child->tev.c_range != 0 && child->tev.c_clamp == 1) {
            if (arg0->tev.c_in[0].sel != HSD_TE_0 ||
                arg0->tev.c_in[2].sel != HSD_TE_0 || arg0->tev.c_bias != 0 ||
                arg0->tev.c_scale == 3)
            {
                goto end_cd;
            }
            if (!CalcScale(arg0->tev.c_scale, child->tev.c_scale, &new_scale))
            {
                goto end_cd;
            }
            merged = 1;
            arg0->tev.c_bias = child->tev.c_bias;
            arg0->tev.c_scale = new_scale;
            if (arg0->tev.c_clamp != 1) {
                arg0->tev.c_clamp = child->tev.c_clamp;
            }
            MERGE_RESOURCES(arg0, child);
            for (i = 0; i < 4; i++) {
                HSD_TExp* old_exp = arg0->tev.c_in[i].exp;
                u8 old_sel = arg0->tev.c_in[i].sel;
                arg0->tev.c_in[i] = child->tev.c_in[i];
                HSD_TExpRef(arg0->tev.c_in[i].exp, arg0->tev.c_in[i].sel);
                HSD_TExpUnref(old_exp, old_sel);
            }
            goto end_cd;
        }
        if (!(arg0->tev.a_op == 0xFF || arg0->tev.a_op == 0xE ||
              arg0->tev.a_op == 0xF || arg0->tev.a_op <= 1))
        {
            if (child->tev.c_in[0].sel != HSD_TE_0 ||
                child->tev.c_in[1].sel != HSD_TE_0 ||
                child->tev.c_in[2].sel != HSD_TE_0)
            {
                goto end_cd;
            }
        }
        if (child->tev.c_scale == 0) {
            if (!((arg0->tev.c_in[0].sel == HSD_TE_0 &&
                   arg0->tev.c_in[2].sel == HSD_TE_0) ||
                  (child->tev.c_in[0].sel == HSD_TE_0 &&
                   child->tev.c_in[2].sel == HSD_TE_0)))
            {
                goto end_cd;
            }
            {
                int cb;
                int ab;
                cb = child->tev.c_bias;
                ab = arg0->tev.c_bias;
                switch (cb) {
                case 1:
                    v = 1;
                    break;
                case 2:
                    v = -1;
                    break;
                default:
                    v = 0;
                    break;
                }
                switch (ab) {
                case 1:
                    v += 1;
                    break;
                case 2:
                    v -= 1;
                    break;
                }
                if (!IntToBias(v, &new_bias)) {
                    goto end_cd;
                }
            }
            new_scale = arg0->tev.c_scale;
        } else {
            if (arg0->tev.c_in[0].sel != HSD_TE_0 ||
                arg0->tev.c_in[1].sel != HSD_TE_0 ||
                arg0->tev.c_in[2].sel != HSD_TE_0 || arg0->tev.c_bias != 0)
            {
                goto end_cd;
            }
            if (!CalcScale(arg0->tev.c_scale, child->tev.c_scale, &new_scale))
            {
                goto end_cd;
            }
            new_bias = child->tev.c_bias;
        }
        arg0->tev.c_in[3] = child->tev.c_in[3];
        merged = 1;
        HSD_TExpRef(arg0->tev.c_in[3].exp, arg0->tev.c_in[3].sel);
        arg0->tev.c_bias = new_bias;
        arg0->tev.c_scale = new_scale;
        MERGE_RESOURCES(arg0, child);
        if (!(child->tev.c_in[0].sel == HSD_TE_0 &&
              child->tev.c_in[1].sel == HSD_TE_0 &&
              child->tev.c_in[2].sel == HSD_TE_0))
        {
            for (i = 0; i < 3; i++) {
                HSD_TExp* old_exp = arg0->tev.c_in[i].exp;
                u8 old_sel = arg0->tev.c_in[i].sel;
                arg0->tev.c_in[i] = child->tev.c_in[i];
                HSD_TExpRef(arg0->tev.c_in[i].exp, arg0->tev.c_in[i].sel);
                HSD_TExpUnref(old_exp, old_sel);
            }
        }
        HSD_TExpUnref(child, child_sel);
end_cd:

        /* alpha, A input */
        if ((arg0->tev.a_op == GX_TEV_ADD || arg0->tev.a_op == GX_TEV_SUB) &&
            arg0->tev.a_in[2].sel == HSD_TE_0)
        {
            child_sel = arg0->tev.a_in[0].sel;
            child = arg0->tev.a_in[0].exp;
            if (arg0->tev.a_in[0].type == HSD_TE_TEV && child->tev.a_range == 0 &&
                child->tev.a_in[3].sel == HSD_TE_0)
            {
                conflict = HasConflict(arg0, child);
                if (conflict == 0) {
                    if (!(HasCnstAlpha(arg0) && HasCnstAlpha(child))) {
                        goto merge_aa;
                    }
                }
            }
            child = arg0->tev.a_in[3].exp;
            child_sel = arg0->tev.a_in[3].sel;
            if (arg0->tev.a_op != GX_TEV_ADD) {
                goto end_aa;
            }
            if (arg0->tev.a_in[3].type != HSD_TE_TEV) {
                goto end_aa;
            }
            if (child->tev.a_range != 0 || child->tev.a_in[3].sel != HSD_TE_0) {
                goto end_aa;
            }
            conflict = HasConflict(arg0, child);
            if (conflict != 0) {
                goto end_aa;
            }
            if (HasCnstAlpha(child) && HasCnstAlpha(child)) {
                goto end_aa;
            }
            if (arg0->tev.a_in[0].type == HSD_TE_TEV) {
                if (arg0->tev.a_in[0].exp->tev.a_range != 0 && arg0->tev.a_in[0].exp->tev.a_clamp != 1) {
                    goto end_aa;
                }
            }
            tmp_a = arg0->tev.a_in[0];
            arg0->tev.a_in[0] = arg0->tev.a_in[3];
            arg0->tev.a_in[3] = tmp_a;
merge_aa:
            if (child->tev.a_scale == 0) {
                {
                    int cb;
                    int op;
                    int ab;
                    cb = child->tev.a_bias;
                    ab = arg0->tev.a_bias;
                    op = arg0->tev.a_op;
                    switch (cb) {
                    case 1:
                        v = 1;
                        break;
                    case 2:
                        v = -1;
                        break;
                    default:
                        v = 0;
                        break;
                    }
                    if (op == GX_TEV_SUB) {
                        v = -v;
                    }
                    switch (ab) {
                    case 1:
                        v += 1;
                        break;
                    case 2:
                        v -= 1;
                        break;
                    }
                    if (!IntToBias(v, &new_bias)) {
                        goto end_aa;
                    }
                }
                new_scale = arg0->tev.a_scale;
            } else {
                if (arg0->tev.a_in[3].sel != HSD_TE_0 ||
                    arg0->tev.a_bias != 0)
                {
                    goto end_aa;
                }
                if (!CalcScale(arg0->tev.a_scale, child->tev.a_scale, &new_scale))
                {
                    goto end_aa;
                }
                new_bias = child->tev.a_bias;
            }
            if (arg0->tev.a_op == GX_TEV_SUB) {
                arg0->tev.a_op = child->tev.a_op == 0;
            } else {
                arg0->tev.a_op = child->tev.a_op;
            }
            for (i = 0; i < 3; i++) {
                arg0->tev.a_in[i] = child->tev.a_in[i];
                HSD_TExpRef(arg0->tev.a_in[i].exp, arg0->tev.a_in[i].sel);
            }
            arg0->tev.a_bias = new_bias;
            arg0->tev.a_scale = new_scale;
            HSD_TExpUnref(child, child_sel);
            MERGE_RESOURCES(arg0, child);
            merged = 1;
        }
end_aa:

        /* alpha, D input */
        type3 = arg0->tev.a_in[3].type;
        child = arg0->tev.a_in[3].exp;
        child_sel = arg0->tev.a_in[3].sel;
        if (type3 != HSD_TE_TEV) {
            goto end_ad;
        }
        conflict = HasConflict(arg0, child);
        if (conflict != 0) {
            goto end_ad;
        }
        if (HasCnstAlpha(arg0) && HasCnstAlpha(child)) {
            goto end_ad;
        }
        if (child->tev.a_range != 0 && child->tev.a_clamp == 1) {
            if (arg0->tev.a_in[0].sel != HSD_TE_0 ||
                arg0->tev.a_in[2].sel != HSD_TE_0 || arg0->tev.a_bias != 0 ||
                arg0->tev.a_scale == 3)
            {
                goto end_ad;
            }
            if (!CalcScale(arg0->tev.a_scale, child->tev.a_scale, &new_scale))
            {
                goto end_ad;
            }
            merged = 1;
            arg0->tev.a_bias = child->tev.a_bias;
            arg0->tev.a_scale = new_scale;
            if (arg0->tev.a_clamp != 1) {
                arg0->tev.a_clamp = child->tev.a_clamp;
            }
            MERGE_RESOURCES(arg0, child);
            for (i = 0; i < 4; i++) {
                HSD_TExp* old_exp = arg0->tev.a_in[i].exp;
                u8 old_sel = arg0->tev.a_in[i].sel;
                arg0->tev.a_in[i] = child->tev.a_in[i];
                HSD_TExpRef(arg0->tev.a_in[i].exp, arg0->tev.a_in[i].sel);
                HSD_TExpUnref(old_exp, old_sel);
            }
            goto end_ad;
        }
        if (child->tev.a_scale == 0) {
            if (!((arg0->tev.a_in[0].sel == HSD_TE_0 &&
                   arg0->tev.a_in[2].sel == HSD_TE_0) ||
                  (child->tev.a_in[0].sel == HSD_TE_0 &&
                   child->tev.a_in[2].sel == HSD_TE_0)))
            {
                goto end_ad;
            }
            {
                int cb;
                int ab;
                cb = child->tev.a_bias;
                ab = arg0->tev.a_bias;
                switch (cb) {
                case 1:
                    v = 1;
                    break;
                case 2:
                    v = -1;
                    break;
                default:
                    v = 0;
                    break;
                }
                switch (ab) {
                case 1:
                    v += 1;
                    break;
                case 2:
                    v -= 1;
                    break;
                }
                if (!IntToBias(v, &new_bias)) {
                    goto end_ad;
                }
            }
            new_scale = arg0->tev.a_scale;
        } else {
            if (arg0->tev.a_in[0].sel != HSD_TE_0 ||
                arg0->tev.a_in[1].sel != HSD_TE_0 ||
                arg0->tev.a_in[2].sel != HSD_TE_0 || arg0->tev.a_bias != 0)
            {
                goto end_ad;
            }
            if (!CalcScale(arg0->tev.a_scale, child->tev.a_scale, &new_scale))
            {
                goto end_ad;
            }
            new_bias = child->tev.a_bias;
        }
        arg0->tev.a_in[3] = child->tev.a_in[3];
        merged = 1;
        HSD_TExpRef(arg0->tev.a_in[3].exp, arg0->tev.a_in[3].sel);
        arg0->tev.a_bias = new_bias;
        arg0->tev.a_scale = new_scale;
        MERGE_RESOURCES(arg0, child);
        if (!(child->tev.a_in[0].sel == HSD_TE_0 &&
              child->tev.a_in[1].sel == HSD_TE_0 &&
              child->tev.a_in[2].sel == HSD_TE_0))
        {
            for (i = 0; i < 3; i++) {
                HSD_TExp* old_exp = arg0->tev.a_in[i].exp;
                u8 old_sel = arg0->tev.a_in[i].sel;
                arg0->tev.a_in[i] = child->tev.a_in[i];
                HSD_TExpRef(arg0->tev.a_in[i].exp, arg0->tev.a_in[i].sel);
                HSD_TExpUnref(old_exp, old_sel);
            }
        }
        HSD_TExpUnref(child, child_sel);
end_ad:

        if (merged != 0) {
            result = 1;
        }
    } while (merged != 0);

    return result;
}

void fn_8008E014(HSD_TExp* texp)
{
    int range = 0;
    int i;

    if (texp->tev.c_in[3].sel != HSD_TE_0) {
        switch (HSD_TExpGetType(texp->tev.c_in[3].exp)) {
        case HSD_TE_TEV:
            if (texp->tev.c_in[3].sel == HSD_TE_RGB) {
                if (texp->tev.c_in[3].exp->tev.c_clamp != 1 &&
                    texp->tev.c_in[3].exp->tev.c_range == 1)
                {
                    texp->tev.c_range = 1;
                    goto alpha;
                }
                range = 0x100;
            } else {
                if (texp->tev.c_in[3].exp->tev.a_clamp != 1 &&
                    texp->tev.c_in[3].exp->tev.a_range == 1)
                {
                    texp->tev.c_range = 1;
                    goto alpha;
                }
                range = 0x100;
            }
            break;
        default:
            range = 0x100;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (texp->tev.c_in[i].sel != HSD_TE_0) {
            if (texp->tev.c_op == GX_TEV_SUB) {
                texp->tev.c_range = 1;
                goto alpha;
            }
            range += 0x100;
            break;
        }
    }
    switch (texp->tev.c_bias) {
    case 1:
        range += 0x80;
        break;
    case 2:
        texp->tev.c_range = 1;
        goto alpha;
    }
    switch (texp->tev.c_scale) {
    case 1:
        range <<= 1;
        break;
    case 2:
        range <<= 2;
        break;
    case 3:
        range /= 2;
        break;
    }
    texp->tev.c_range = range > 0x100;
alpha:
    range = 0;
    if (texp->tev.a_in[3].sel != HSD_TE_0) {
        switch (HSD_TExpGetType(texp->tev.a_in[3].exp)) {
        case HSD_TE_TEV:
            if (texp->tev.a_in[3].exp->tev.a_clamp != 1 &&
                texp->tev.a_in[3].exp->tev.a_range == 1)
            {
                texp->tev.a_range = 1;
                return;
            }
            range = 0x100;
            break;
        default:
            range = 0x100;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (texp->tev.a_in[i].sel != HSD_TE_0) {
            if (texp->tev.a_op == GX_TEV_SUB) {
                texp->tev.a_range = 1;
                return;
            }
            range += 0x100;
            break;
        }
    }
    switch (texp->tev.a_bias) {
    case 1:
        range += 0x80;
        break;
    case 2:
        texp->tev.a_range = 1;
        return;
    }
    switch (texp->tev.a_scale) {
    case 1:
        range <<= 1;
        break;
    case 2:
        range <<= 2;
        break;
    case 3:
        range /= 2;
        break;
    }
    texp->tev.a_range = range > 0x100;
}

int HSD_TExpSimplify(HSD_TExp* texp)
{
    HSD_TExp* cur;
    int res = false;
    if (HSD_TExpGetType(texp) != HSD_TE_TEV) {
        return false;
    }
    if (SimplifySrc(texp) != 0) {
        res = true;
    }
    if (SimplifyThis(texp) != 0) {
        res = true;
    }
    if (SimplifyByMerge(cur = texp) != 0) {
        res = true;
    }
    fn_8008E014(cur);
    return res;
}

int HSD_TExpSimplify2(HSD_TExp* texp_)
{
/// @todo Redundant cast and assignment matches
#ifdef MUST_MATCH
    HSD_TExp* texp = (HSD_TExp*) texp_;
#else
    HSD_TExp* texp = texp_;
#endif
    HSD_TExp* src_exp;
    u8 src_sel;
    int i;

    for (i = 0; i < 4; i++) {
        src_exp = texp->tev.c_in[i].exp;
        src_sel = texp->tev.c_in[i].sel;
        if (texp->tev.c_in[i].type == HSD_TE_TEV && src_sel == 1 &&
            IsThroughColor(src_exp))
        {
            switch (src_exp->tev.c_in[3].type) {
            case HSD_TE_KONST:
                if (texp->tev.kcsel == 0xFF) {
                    texp->tev.kcsel = src_exp->tev.kcsel;
                } else if (texp->tev.kcsel != src_exp->tev.kcsel) {
                    break;
                }
                /* fallthrough */
            case HSD_TE_IMM:
                texp->tev.c_in[i] = src_exp->tev.c_in[3];
                HSD_TExpRef(texp->tev.c_in[i].exp, texp->tev.c_in[i].sel);
                HSD_TExpUnref(src_exp, src_sel);
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        src_exp = texp->tev.a_in[i].exp;
        src_sel = texp->tev.a_in[i].sel;
        if (texp->tev.a_in[i].type == HSD_TE_TEV && IsThroughAlpha(src_exp)) {
            switch (src_exp->tev.a_in[3].type) {
            case HSD_TE_KONST:
                if (texp->tev.kasel == 0xFF) {
                    texp->tev.kasel = src_exp->tev.kasel;
                } else if (texp->tev.kasel != src_exp->tev.kasel) {
                    break;
                }
                /* fallthrough */
            case HSD_TE_IMM:
                texp->tev.a_in[i] = src_exp->tev.a_in[3];
                HSD_TExpRef(texp->tev.a_in[i].exp, texp->tev.a_in[i].sel);
                HSD_TExpUnref(src_exp, src_sel);
                break;
            }
        }
    }
    return 0;
}
