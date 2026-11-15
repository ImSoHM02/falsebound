/* Same code as fx_burst_step, with other field offsets and constants. */
/*
 * Spawns and runs the bursts of an explosion effect (FxBurst). Up to 8
 * bursts fire when the frame counter reaches their trigger frame: each
 * takes the position of its target model (offset by off_x/off_z, on the
 * ground) and, in the ring variant (mode 2), starts three expanding rings
 * and 30 or 60 sparks; in the other variant only sparks of another kind.
 * The sparks leave in a fan from -90 degrees in 6 degree steps with random
 * speeds. Afterwards both pools (100 sprites, 9 rings) are stepped and
 * drawn. Returns 0 for hidden sprite types, else 1.
 */
static const struct {
    GXColor a;
    GXColor b;
} fx_ring_colors = { { 0x60, 0x60, 0x60, 0x24 }, { 0x20, 0x20, 0x20, 0x00 } };

static s32 fx_burst_step_r1(FxBurst* b, GfxOT* ot, s32 frame)
{
    Vec pos;
    s32 i;
    s32 lap;
    s32 j;
    s32 ang;
    s32 delay;
    s32 n;
    s16 slot;
    f32 side;
    f32 amt;
    f32 ring_inner;
    f32 ring_grow;
    f32 grow_rate;
    f32 rad;
    f32 speed;

    if (fx_type_hidden((u8)b->mode) != 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (b->trigger[i] != frame) {
            continue;
        }
        battle_model_center(b->target, &pos);
        pos.x = pos.x + b->off_x;
        pos.y = 0.0f;
        pos.z = pos.z + b->off_z;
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
            ring_inner = 4.0f * amt;
            ring_grow = 0.8f * amt;
            delay = 0;
            for (lap = 0; lap < 3; lap++) {
                slot = fx_find_free_ring(b->rings, 9);
                if (slot >= 0) {
                    FxRing* ring = &b->rings[slot];

                    ring->life = 0x18;
                    ring->delay = delay;
                    ring->pad2 = 0x18;
                    ring->flags = 0;
                    ring->tex = (GameTexBuf*)asset_get_image(4, 0, 0x34);
                    ring->segs = 9;
                    ring->color_a = fx_ring_colors.a;
                    ring->color_b = fx_ring_colors.b;
                    ring->inner = ring_inner;
                    ring->outer = ring->inner - 4.0f;
                    ring->d_inner = ring_grow;
                    ring->d_outer = 0.2f;
                    ring->du = 0.5f;
                    ring->pos = pos;
                    ring->pos.y = ring->pos.y + 0.5f;
                    ring->rot.y = 0.13f * lap;
                }
                delay += 3;
            }
            grow_rate = 0.4f * amt;
            ang = -90;
            for (j = 0; j < n; j++) {
                slot = fx_find_free_sprite(b->sprites, 100);
                if (slot >= 0) {
                    FxSprite* spr = &b->sprites[slot];

                    spr->life_max = 0x18;
                    spr->life = 0x18;
                    spr->delay = (rand() >> 4) & 7;
                    spr->flags = rand() & 0x30;
                    spr->type = b->mode;
                    spr->spin = 0xF;
                    spr->tint = 0;
                    spr->alpha = (rand() >> 4) & 0xF;
                    spr->size = 2.0f;
                    spr->size_rate = grow_rate;
                    spr->pos = pos;
                    spr->pos.y = spr->pos.y + 0.1f;
                    rad = 3.1415927f * ang / 180.0f;
                    speed = amt * (1.0f + (f32)((rand() >> 4) % 30 - 15) / 100.0f);
                    spr->vel.x = speed * (f32)sin(rad);
                    spr->vel.y = 1.4f + (f32)((rand() >> 4) % 150 - 75) / 100.0f;
                    spr->vel.z = side * (speed * (f32)cos(rad));
                }
                ang += 6;
            }
        } else {
            grow_rate = 0.3f * amt;
            ang = -90;
            for (j = 0; j < n; j++) {
                slot = fx_find_free_sprite(b->sprites, 100);
                if (slot >= 0) {
                    FxSprite* spr = &b->sprites[slot];
                    s32 rnd_delay;

                    rnd_delay = (rand() >> 4) & 7;
                    spr->life_max = spr->life = ((rand() >> 4) & 0xF) + 0x12;
                    spr->delay = rnd_delay;
                    spr->flags = rand() & 0x30;
                    spr->type = b->mode;
                    spr->spin = 0;
                    spr->tint = (rand() >> 4) & 0xF;
                    spr->alpha = (rand() >> 4) & 0xF;
                    spr->size = 0.2f;
                    spr->size_rate = grow_rate;
                    spr->pos = pos;
                    rad = 3.1415927f * ang / 180.0f;
                    speed = amt * (1.3f + (f32)((rand() >> 4) % 30 - 15) / 100.0f);
                    spr->vel.x = speed * (f32)sin(rad);
                    spr->vel.y = 0.02f;
                    spr->vel.z = side * (speed * (f32)cos(rad));
                }
                ang += 6;
            }
        }
    }
    fx_sprites_step(b->sprites, ot, 100);
    fx_rings_step(b->rings, ot, 9);
    return 1;
}
