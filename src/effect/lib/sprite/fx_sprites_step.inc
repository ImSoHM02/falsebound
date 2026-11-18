/*
 * Moves and draws a pool of billboard sprites (FxSprite, 0x28 bytes each).
 * A sprite waits `delay` frames, then lives `life` frames. Its size grows by
 * size_rate and it drifts along vel with a wobble (sin/cos of its age) except
 * for type 2, which falls straight. The quad is drawn facing the camera,
 * tinted from the per-type table below, fading in over its last 16 frames
 * unless flag 0x40 is set; flags bits 4..5 rotate the corners.
 * `ot` is the ordering table, `count` the pool size.
 */
static s32 fx_sprites_step(FxSprite* sprites, GfxOT* ot, s32 count)
{
    struct {
        u8 color[4];
        s32 blend;
    } tint[19] = {
        { { 0x4B, 0x46, 0x28, 0x60 }, 0 }, { { 0x50, 0x40, 0x30, 0x30 }, 0 }, { { 0x80, 0x80, 0x80, 0x80 }, 1 },
        { { 0x50, 0x40, 0x30, 0x50 }, 0 }, { { 0x80, 0x80, 0x70, 0x30 }, 0 }, { { 0x50, 0x40, 0x30, 0x50 }, 0 },
        { { 0x60, 0x50, 0x58, 0x30 }, 0 }, { { 0x80, 0x80, 0x80, 0x60 }, 1 }, { { 0x58, 0x60, 0x58, 0x30 }, 0 },
        { { 0x60, 0x60, 0x60, 0x40 }, 0 }, { { 0x80, 0x80, 0x80, 0x60 }, 1 }, { { 0x80, 0x80, 0x80, 0x40 }, 0 },
        { { 0x80, 0x80, 0x80, 0x40 }, 0 }, { { 0x80, 0x80, 0x80, 0x40 }, 0 }, { { 0x80, 0x80, 0x80, 0x40 }, 0 },
        { { 0x50, 0x40, 0x30, 0x50 }, 0 }, { { 0x80, 0x80, 0x80, 0x60 }, 1 }, { { 0x80, 0x80, 0x80, 0x20 }, 0 },
        { { 0x80, 0x80, 0x80, 0x20 }, 0 },
    };
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec corner[4];
    Vec t;
    f32 depth[4];
    Vec t3;
    Vec t1;
    Vec t0;
    FxSprite* s;
    s32 i;
    s32 tick;
    s32 hidden;
    f32 radians;
    f32 k;
    TplDescriptor* desc;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            sprites++;
        }
        s = sprites;
        if (s->life == 0) {
            tick = 0;
        } else if (s->delay != 0) {
            s->delay--;
            tick = 0;
        } else {
            s->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        if (s->type == 14 || s->type > 16) {
            hidden = 1;
        } else {
            hidden = 0;
        }
        if (hidden != 0) {
            continue;
        }
        k = 180.0f / s->life_max * (s->life_max - s->life);
        s->vel.y = s->vel.y - 0.01f * s->spin;
        if (s->type != 2) {
            f32 w;
            f32 c;

            radians = 3.1415927f * k / 180.0f;
            c = cos(radians);
            w = 0.5f * (1.0f + c);
            s->pos.x = s->pos.x + s->vel.x * w;
            s->pos.z = s->pos.z + s->vel.z * w;
            s->pos.y = s->pos.y + s->vel.y;
            c = sin(radians);
            s->size = s->size + s->size_rate * (0.5f * (1.0f + c));
            if (s->pos.y < 0.0f) {
                s->pos.y = 0.0f;
            }
        } else {
            s->pos.x = s->pos.x + s->vel.x;
            s->pos.z = s->pos.z + s->vel.z;
            s->pos.y = s->pos.y + s->vel.y;
            s->size = s->size + s->size_rate;
            if (s->pos.y < 0.0f) {
                s->pos.y = 0.0f;
                s->life = 0;
            }
        }
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &s->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.count_m1 = 3;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        if (s->type != 2) {
            if (tint[s->type].blend == 0) {
                desc = asset_get_image(4, 0, 1);
            } else {
                desc = asset_get_image(4, 0, 0);
            }
        } else {
            desc = asset_get_image(4, 0, 0x33);
        }
        prim_set_tex(&quad.hdr, (GameTexBuf*)desc, 0, 0, 0, 1, 1);
        {
            GfxUV u0 = { 0.0f, 0.0f };
            GfxUV u1 = { 1.0f, 0.0f };
            GfxUV u2 = { 1.0f, 1.0f };
            GfxUV u3 = { 0.0f, 1.0f };
            quad.v[0].uv = u0;
            quad.v[1].uv = u1;
            quad.v[2].uv = u2;
            quad.v[3].uv = u3;
        }
        prim_set_blend_mode(&quad.hdr, tint[s->type].blend);
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        quad.color.r = s->tint + tint[s->type].color[0];
        quad.color.g = s->tint + tint[s->type].color[1];
        quad.color.b = s->tint + tint[s->type].color[2];
        quad.color.a = s->alpha + tint[s->type].color[3];
        if (!(s->flags & 0x40) && s->life < 16) {
            quad.color.a = ((quad.color.a >> 4) & 0xF) * s->life;
        }
        corner[1].x = corner[2].x = s->size;
        corner[0].x = corner[3].x = -s->size;
        corner[0].y = corner[1].y = s->size;
        corner[2].y = corner[3].y = -s->size;
        corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
        if (math_prim_to_view(corner, model_view, &quad.hdr, depth) == 0) {
            continue;
        }
        switch ((s->flags >> 4) & 3) {
        case 1:
            t = quad.v[3].pos;
            quad.v[3].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[0].pos;
            quad.v[0].pos = t;
            break;
        case 2:
            t0 = quad.v[0].pos;
            quad.v[0].pos = quad.v[2].pos;
            quad.v[2].pos = t0;
            t1 = quad.v[1].pos;
            quad.v[1].pos = quad.v[3].pos;
            quad.v[3].pos = t1;
            break;
        case 3:
            t3 = quad.v[0].pos;
            quad.v[0].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[3].pos;
            quad.v[3].pos = t3;
            break;
        }
        gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
    }
    return 1;
}
