/*
 * Spawns and runs the bursts of an explosion effect (FxBurst). Up to 8
 * bursts fire when the frame counter reaches their trigger frame: each
 * takes the position of its target model (offset by off_x/off_z, on the
 * ground) and, in the ring variant (mode 2), starts three expanding rings
 * and 30 or 60 sparks; in the other variant only sparks of another kind.
 * The sparks leave in a fan from -90 degrees in 6 degree steps with random
 * speeds. Afterwards both pools (100 sprites, 9 rings) are stepped and
 * drawn. Returns 0 for hidden sprite types, else 1.
 *
 * Shape notes (from the registers of the original): the ring delay and the
 * spark angle are products of the loop counter (j * 3, j * 6 - 90), not
 * running variables; one scratch int `k` holds the spark slot of the ring
 * variant and the spark delay of the other variant. The ring colours are
 * writable statics in the original (their loads stay behind the colour_a
 * store); FX_BURST_COLOR_QUAL keeps them const for every module that has not
 * linked yet, and a linking module defines it empty and carries the
 * `data_type` pragma (docs/effect-lib.md, "Link lane U").
 */

#ifndef FX_BURST_COLOR_QUAL
#define FX_BURST_COLOR_QUAL const
#endif

static s32 fx_burst_step(FxBurst* b, GfxOT* ot, s32 frame)
{
    static FX_BURST_COLOR_QUAL GXColor c_ring_a = { 0x60, 0x60, 0x60, 0x40 };
    static FX_BURST_COLOR_QUAL GXColor c_ring_b = { 0x20, 0x20, 0x20, 0x00 };
    Vec pos;
    s32 j;
    s32 i;
    s32 n;
    s32 slot;
    s32 k;
    f32 side;
    f32 amt;
    f32 sp;

    if (fx_type_hidden((u8)b->mode) != 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (b->trigger[i] != frame) {
            continue;
        }
        battle_model_center(b->target, &pos);
        pos.x = pos.x + b->off_x;
        pos.z = pos.z + b->off_z;
        pos.y = 0.0f;
        amt = 1.0f;
        switch (b->kind[i]) {
        case 0:
            side = b->side;
            n = 30;
            break;
        case 1:
            side = -b->side;
            n = 30;
            break;
        case 2:
            side = b->side;
            n = 60;
            break;
        case 3:
            side = b->side;
            n = 60;
            amt = 1.4f;
            break;
        }
        if (b->mode == 2) {
            for (j = 0; j < 3; j++) {
                slot = fx_find_free_ring(b->rings, 9);
                if (slot >= 0) {
                    b->rings[slot].life = b->rings[slot].pad2 = 0x18;
                    b->rings[slot].delay = j * 3;
                    b->rings[slot].flags = 0;
                    b->rings[slot].tex = (GameTexBuf*)asset_get_image(4, 0, 0x34);
                    b->rings[slot].segs = 9;
                    b->rings[slot].color_a = c_ring_a;
                    b->rings[slot].color_b = c_ring_b;
                    b->rings[slot].inner = 4.0f * amt;
                    b->rings[slot].outer = b->rings[slot].inner - 4.0f;
                    b->rings[slot].d_inner = 0.8f * amt;
                    b->rings[slot].d_outer = 0.2f;
                    b->rings[slot].du = 0.5f;
                    b->rings[slot].pos = pos;
                    b->rings[slot].pos.y += 0.5f;
                    b->rings[slot].rot.y = 0.13f * j;
                }
            }
            for (j = 0; j < n; j++) {
                k = fx_find_free_sprite(b->sprites, 100);
                if (k >= 0) {
                    s32 d;

                    d = (rand() >> 4) & 7;
                    b->sprites[k].life = b->sprites[k].life_max = 0x18;
                    b->sprites[k].delay = d;
                    b->sprites[k].flags = rand() & 0x30;
                    b->sprites[k].type = b->mode;
                    b->sprites[k].spin = 0xF;
                    b->sprites[k].tint = 0;
                    b->sprites[k].alpha = (rand() >> 4) & 0xF;
                    b->sprites[k].size = 2.0f;
                    b->sprites[k].size_rate = 0.4f * amt;
                    b->sprites[k].pos = pos;
                    b->sprites[k].pos.y += 0.1f;
                    sp = amt * (1.0f + (f32)((rand() >> 4) % 30 - 15) / 100.0f);
                    b->sprites[k].vel.x = sp * (f32)sin(3.1415927f * (j * 6 - 90) / 180.0f);
                    b->sprites[k].vel.y = 1.4f + (f32)((rand() >> 4) % 150 - 75) / 100.0f;
                    b->sprites[k].vel.z = side * (sp * (f32)cos(3.1415927f * (j * 6 - 90) / 180.0f));
                }
            }
        } else {
            for (j = 0; j < n; j++) {
                slot = fx_find_free_sprite(b->sprites, 100);
                if (slot >= 0) {
                    s32 l;

                    k = (rand() >> 4) & 7;
                    l = ((rand() >> 4) & 0xF) + 0x12;
                    b->sprites[slot].life_max = l;
                    b->sprites[slot].life = l;
                    b->sprites[slot].delay = k;
                    b->sprites[slot].flags = rand() & 0x30;
                    b->sprites[slot].type = b->mode;
                    b->sprites[slot].spin = 0;
                    b->sprites[slot].tint = (rand() >> 4) & 0xF;
                    b->sprites[slot].alpha = (rand() >> 4) & 0xF;
                    b->sprites[slot].size = 0.2f;
                    b->sprites[slot].size_rate = 0.3f * amt;
                    b->sprites[slot].pos = pos;
                    sp = amt * (1.3f + (f32)((rand() >> 4) % 30 - 15) / 100.0f);
                    b->sprites[slot].vel.x = sp * (f32)sin(3.1415927f * (j * 6 - 90) / 180.0f);
                    b->sprites[slot].vel.y = 0.02f;
                    b->sprites[slot].vel.z = side * (sp * (f32)cos(3.1415927f * (j * 6 - 90) / 180.0f));
                }
            }
        }
    }
    fx_sprites_step(b->sprites, ot, 100);
    fx_rings_step(b->rings, ot, 9);
    return 1;
}
