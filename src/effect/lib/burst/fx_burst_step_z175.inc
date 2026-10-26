/* fx_burst_step for z175: the same code on FxBurst2 (2 bursts, 60 sprites, 3 rings). The free-slot searches still scan 100 sprites and 9 rings as in b039 (an original slip: past the end of z175's pools). */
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
} fx_ring_colors = { { 0x60, 0x60, 0x60, 0x40 }, { 0x20, 0x20, 0x20, 0x00 } };

static s32 fx_burst_step_z175(FxBurst2* b, GfxOT* ot, s32 frame)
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
    f32 ka;
    f32 kb;
    f32 kc;
    f32 rad;
    f32 sp;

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
            ka = 4.0f * amt;
            kb = 0.8f * amt;
            delay = 0;
            for (lap = 0; lap < 3; lap++) {
                slot = fx_find_free_ring(b->rings, 9);
                if (slot >= 0) {
                    FxRing* r = &b->rings[slot];

                    r->life = 0x18;
                    r->delay = delay;
                    r->pad2 = 0x18;
                    r->flags = 0;
                    r->tex = (GameTexBuf*)asset_get_image(4, 0, 0x34);
                    r->segs = 9;
                    r->color_a = fx_ring_colors.a;
                    r->color_b = fx_ring_colors.b;
                    r->inner = ka;
                    r->outer = r->inner - 4.0f;
                    r->d_inner = kb;
                    r->d_outer = 0.2f;
                    r->du = 0.5f;
                    r->pos = pos;
                    r->pos.y = r->pos.y + 0.5f;
                    r->rot.y = 0.13f * lap;
                }
                delay += 3;
            }
            kc = 0.4f * amt;
            ang = -90;
            for (j = 0; j < n; j++) {
                slot = fx_find_free_sprite(b->sprites, 100);
                if (slot >= 0) {
                    FxSprite* s = &b->sprites[slot];

                    s->life_max = 0x18;
                    s->life = 0x18;
                    s->delay = (rand() >> 4) & 7;
                    s->flags = rand() & 0x30;
                    s->type = b->mode;
                    s->spin = 0xF;
                    s->tint = 0;
                    s->alpha = (rand() >> 4) & 0xF;
                    s->size = 2.0f;
                    s->size_rate = kc;
                    s->pos = pos;
                    s->pos.y = s->pos.y + 0.1f;
                    rad = 3.1415927f * ang / 180.0f;
                    sp = amt * (1.0f + (f32)((rand() >> 4) % 30 - 15) / 100.0f);
                    s->vel.x = sp * (f32)sin(rad);
                    s->vel.y = 1.4f + (f32)((rand() >> 4) % 150 - 75) / 100.0f;
                    s->vel.z = side * (sp * (f32)cos(rad));
                }
                ang += 6;
            }
        } else {
            kc = 0.3f * amt;
            ang = -90;
            for (j = 0; j < n; j++) {
                slot = fx_find_free_sprite(b->sprites, 100);
                if (slot >= 0) {
                    FxSprite* s = &b->sprites[slot];
                    s32 d;

                    d = (rand() >> 4) & 7;
                    s->life_max = s->life = ((rand() >> 4) & 0xF) + 0x12;
                    s->delay = d;
                    s->flags = rand() & 0x30;
                    s->type = b->mode;
                    s->spin = 0;
                    s->tint = (rand() >> 4) & 0xF;
                    s->alpha = (rand() >> 4) & 0xF;
                    s->size = 0.2f;
                    s->size_rate = kc;
                    s->pos = pos;
                    rad = 3.1415927f * ang / 180.0f;
                    sp = amt * (1.3f + (f32)((rand() >> 4) % 30 - 15) / 100.0f);
                    s->vel.x = sp * (f32)sin(rad);
                    s->vel.y = 0.02f;
                    s->vel.z = side * (sp * (f32)cos(rad));
                }
                ang += 6;
            }
        }
    }
    fx_sprites_step(b->sprites, ot, 60);
    fx_rings_step(b->rings, ot, 3);
    return 1;
}
