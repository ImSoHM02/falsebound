/*
 * Map scene (SCENE_MAP = 6): the real-time map layer. See
 * include/game/unit_800060C8.h, include/game/map.h and docs/game-structs.md.
 *
 * Build notes (docs/matching-notes.md, "game/unit_800060C8.c"):
 *  - Region A is built with `-inline deferred,auto`, which emits the functions
 *    and the data in reverse source order. The functions are therefore written
 *    in reverse address order: the highest address first, the lowest (the
 *    first function of the unit) last, and the .bss objects in reverse order of
 *    their addresses.
 *  - The unit is matched in batches by address order. A new batch adds its
 *    functions ABOVE the ones that are already here.
 */
#include <stdio.h>
#include <math.h>
#include <game/unit_80026718.h>
#include <game/unit_800060C8.h>

/* @@NEXT_BATCH_ABOVE@@ */

int fn_800060C8(void)
{
    /*D1*/
    PushEntry* top;
    int s3;
    MapUnit* b;
    PushEntry* sp;
    int s4;
    f32 lim;
    PushEntry stack[16];
    f32 dz;
    Vec sum = { 0.0f, 0.0f, 0.0f };
    Vec d = { 0.0f, 0.0f, 0.0f };
    f32* opx;
    int i0;
    int s1;
    f32* opz;
    f32 nlim;
    MapUnit* a;
    f32 dx;
    MapUnit* cur;
    MapScene* g = &g_map;
    int i3;
    int i1;
    int n;
    MapUnit* o;
    f32* orad;
    int i4;
    int s2;
    int owner;
    int i2;
    int j;
    f32 len;
    int count;

    sp = stack;
    for (i0 = 0; i0 < 16; i0++, sp++) {
        sp->side = 0xFF;
        sp->idx = 0xFF;
    }
    if (g->sel_player != 0xFF) {
        a = &g_map_units[0][g->sel_player];
    }
    if (g->sel_enemy != 0xFF) {
        b = &g_map_units[1][g->sel_enemy];
    }
    if (g->sel_node != 0xFF) {
        owner = ((MapNode*) g_map_units[2][g->sel_node].data)->owner;
        switch (owner) {
        case 0:
            a = &g_map_units[2][g->sel_node];
            dz = b->z - a->z;
            dx = b->x - a->x;
            len = sqrtf(dx * dx + dz * dz);
            b->push_z = (dz / len) * (2.0f * a->radius + b->radius) + a->z;
            b->push_x = (dx / len) * (2.0f * a->radius + b->radius) + a->x;
            lim = 1408.0f - b->radius;
            if (b->push_x > lim) {
                b->push_x = lim;
            }
            nlim = -lim;
            if (b->push_x < nlim) {
                b->push_x = nlim;
            }
            if (b->push_z > lim) {
                b->push_z = lim;
            }
            if (b->push_z < nlim) {
                b->push_z = nlim;
            }
            fn_8001B768((Vec*) &b->push_x);
            b->flags |= 0x40000;
            b->push_timer = 10;
            if (fn_800AE69C() == 1) {
                b->timer = 0;
            } else {
                b->timer = 0x96;
            }
            stack[0].side = 1;
            stack[0].idx = g->sel_enemy;
            break;
        case 1:
            b = &g_map_units[2][g->sel_node];
            dz = a->z - b->z;
            dx = a->x - b->x;
            len = sqrtf(dx * dx + dz * dz);
            a->push_z = (dz / len) * (2.0f * b->radius + a->radius) + b->z;
            a->push_x = (dx / len) * (2.0f * b->radius + a->radius) + b->x;
            lim = 1408.0f - a->radius;
            if (a->push_x > lim) {
                a->push_x = lim;
            }
            nlim = -lim;
            if (a->push_x < nlim) {
                a->push_x = nlim;
            }
            if (a->push_z > lim) {
                a->push_z = lim;
            }
            if (a->push_z < nlim) {
                a->push_z = nlim;
            }
            fn_8001B768((Vec*) &a->push_x);
            a->flags |= 0x40000;
            a->push_timer = 10;
            if (fn_800AE69C() == 0) {
                a->timer = 0;
            } else {
                a->timer = 0x96;
            }
            stack[0].side = 0;
            stack[0].idx = g->sel_player;
            break;
        default:
            return 0;
        }
        printf("type %d\nb %x\np %f\ne %f\n", owner, g->sel_node, a->radius, b->radius);
    }
    if (g->sel_node == 0xFF) {
        dz = b->z - a->z;
        dx = b->x - a->x;
        len = sqrtf(dx * dx + dz * dz);
        a->push_z = 2.0f * (b->radius * (dz / len)) + a->z;
        a->push_x = 2.0f * (b->radius * (dx / len)) + a->x;
        fn_8001B768((Vec*) &a->push_x);
        a->flags |= 0x40000;
        a->push_timer = 10;
        if (fn_800AE69C() == 0) {
            a->timer = 0;
        } else {
            a->timer = 0x96;
        }
        dz = a->z - b->z;
        dx = a->x - b->x;
        len = sqrtf(dx * dx + dz * dz);
        b->push_z = 2.0f * (a->radius * (dz / len)) + b->z;
        b->push_x = 2.0f * (a->radius * (dx / len)) + b->x;
        fn_8001B768((Vec*) &b->push_x);
        b->flags |= 0x40000;
        b->push_timer = 10;
        if (fn_800AE69C() == 1) {
            b->timer = 0;
        } else {
            b->timer = 0x96;
        }
        if (a->radius != b->radius) {
            if (a->radius > b->radius) {
                stack[0].side = 0;
                stack[0].idx = g->sel_player;
            } else if (b->radius > a->radius) {
                stack[0].side = 1;
                stack[0].idx = g->sel_enemy;
            }
        } else {
            stack[0].idx = 0xFF;
            stack[0].side = 0xFF;
        }
    }
    if ((g->sel_node == 0xFF && a->radius != b->radius) || g->sel_node != 0xFF) {
        n = 0;
        while (stack[0].side != 0xFF && stack[0].idx != 0xFF) {
            top = &stack[n];
        again:
            cur = &g_map_units[top->side][top->idx];
            for (s1 = 0; s1 < 2; s1++) {
                if (s1 == 0) {
                    count = g->player_units;
                } else if (s1 == 1) {
                    count = g->enemy_units;
                }
                for (i1 = 0; i1 < count; i1++) {
                    if (TestBit(g_map_units[s1][i1].flags, MAPUNIT_ACTIVE) && !TestBit(g_map_units[s1][i1].flags, MAPUNIT_PUSHED)
                        && fn_8002CFE0((Vec*) &cur->push_x, (Vec*) &g_map_units[s1][i1].x, cur->radius, g_map_units[s1][i1].radius)) {
                        dz = g_map_units[s1][i1].z - cur->push_z;
                        dx = g_map_units[s1][i1].x - cur->push_x;
                        len = sqrtf(dx * dx + dz * dz);
                        top[1].side = s1;
                        n++;
                        top[1].idx = i1;
                        top++;
                        g_map_units[s1][i1].push_z = (dz / len) * (cur->radius + g_map_units[s1][i1].radius) + cur->push_z;
                        g_map_units[s1][i1].push_x = (dx / len) * (cur->radius + g_map_units[s1][i1].radius) + cur->push_x;
                        g_map_units[s1][i1].flags |= 0x40000;
                        g_map_units[s1][i1].push_timer = 10;
                        goto again;
                    }
                }
            }
            if (n == 0) {
                stack[0].side = 0xFF;
                stack[0].idx = 0xFF;
            } else {
                stack[n].side = 0xFF;
                stack[n].idx = 0xFF;
                n--;
            }
        }
        {
            for (s2 = 0; s2 < 2; s2++) {
                if (s2 == 0) {
                    count = g->player_units;
                } else if (s2 == 1) {
                    count = g->enemy_units;
                }
                for (i2 = 0; i2 < count; i2++) {
                    o = &g_map_units[s2][i2];
                    if (TestBit(o->flags, MAPUNIT_ACTIVE) && TestBit(o->flags, MAPUNIT_PUSHED)) {
                        orad = &o->radius;
                        opx = &o->push_x;
                        opz = &o->push_z;
                        for (j = 0; j < g->node_count; j++) {
                            if (fn_8002CFE0((Vec*) opx, (Vec*) &g_map_units[2][j].x, *orad, g_map_units[2][j].radius)) {
                                dz = *opz - g_map_units[2][j].z;
                                dx = *opx - g_map_units[2][j].x;
                                len = sqrtf(dx * dx + dz * dz);
                                d.z = (dz / len) * (g_map_units[2][j].radius + *orad);
                                d.x = (dx / len) * (g_map_units[2][j].radius + *orad);
                                sum.z = sum.z + (d.z - dz);
                                sum.x = sum.x + (d.x - dx);
                                printf("[%d][%d]-%d\n", s2, i2, j);
                                printf("(%f,%f)\n\n", sum.z, sum.x);
                            }
                        }
                    }
                }
            }
        }
        {
            for (s3 = 0; s3 < 2; s3++) {
                if (s3 == 0) {
                    count = g->player_units;
                } else if (s3 == 1) {
                    count = g->enemy_units;
                }
                for (i3 = 0; i3 < count; i3++) {
                    o = &g_map_units[s3][i3];
                    if (TestBit(o->flags, MAPUNIT_PUSHED)) {
                        o->push_z += sum.z;
                        o->push_x += sum.x;
                        fn_8001B768((Vec*) &o->push_x);
                    }
                }
            }
        }
    }
    {
        for (s4 = 0; s4 < 2; s4++) {
            if (s4 == 0) {
                count = g->player_units;
            } else if (s4 == 1) {
                count = g->enemy_units;
            }
            for (i4 = 0; i4 < count; i4++) {
                g_map_units[s4][i4].flags &= ~0x40000;
            }
        }
    }
    return 0;
}

MapCamera lbl_80195D2C;
MapUnit lbl_80190DA8[3][MAP_UNITS_PER_SIDE];
MapScene lbl_8018E280;
