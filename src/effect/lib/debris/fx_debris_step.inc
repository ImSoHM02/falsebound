/*
 * Moves and draws a pool of debris sprites (FxDebris, 0x34 bytes): like
 * fx_sprites_step, but with gravity (vy += accel), a bounce on the ground
 * (flag 0x01 reverses vy damped by a constant, flag 0x08 ends the sprite
 * instead), a texture atlas cell per sprite (variant 1..14, 0 = the whole
 * texture; flag 0x02 selects another texture mode) and a blend mode of its
 * own. The sprite fades out over its last 16 frames unless flag 0x40 is set;
 * flag 0x04 dims every second frame; flags bits 4..5 rotate the corners.
 */
#include "effect/lib/atlas_tbl.inc"

static s32 fx_debris_step(FxDebris* d, GfxOT* ot, s32 count)
{
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec corners[4];
    Vec t;
    f32 depth[4];
    Vec u;
    s32 i;
    s32 tick;
    f32 sz;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            d++;
        }
        if (d->life == 0) {
            tick = 0;
        } else if (d->delay != 0) {
            d->delay--;
            tick = 0;
        } else {
            d->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        d->vel.y = d->vel.y + d->accel;
        d->pos.x = d->pos.x + d->vel.x;
        d->pos.y = d->pos.y + d->vel.y;
        d->pos.z = d->pos.z + d->vel.z;
        if (d->pos.y < 0.0f) {
            d->pos.y = 0.0f;
            if (d->flags & 8) {
                d->life = 0;
            } else if (d->flags & 1) {
                d->vel.y = -(0.7f * d->vel.y);
            }
        }
        d->size = d->size + d->dsize;
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &d->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.count_m1 = 3;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        if (d->variant != 0) {
            prim_set_tex(&quad.hdr, d->tex, 0, 0, 0, 1, 1);
            fx_cell_uv1c(&quad, d->variant);
        } else if (d->flags & 2) {
            static const GfxUV a0 = { 0.0f, 0.0f };
            static const GfxUV a1 = { 2.0f, 0.0f };
            static const GfxUV a2 = { 2.0f, 2.0f };
            static const GfxUV a3 = { 0.0f, 2.0f };

            prim_set_tex(&quad.hdr, d->tex, 0, 2, 2, 1, 1);
            quad.v[0].uv = a0;
            quad.v[1].uv = a1;
            quad.v[2].uv = a2;
            quad.v[3].uv = a3;
        } else {
            static const GfxUV b0 = { 0.0f, 0.0f };
            static const GfxUV b1 = { 1.0f, 0.0f };
            static const GfxUV b2 = { 1.0f, 1.0f };
            static const GfxUV b3 = { 0.0f, 1.0f };

            prim_set_tex(&quad.hdr, d->tex, 0, 0, 0, 1, 1);
            quad.v[0].uv = b0;
            quad.v[1].uv = b1;
            quad.v[2].uv = b2;
            quad.v[3].uv = b3;
        }
        prim_set_blend_mode(&quad.hdr, d->blend);
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        quad.color = d->color;
        if (!(d->flags & 0x40) && d->life < 16) {
            quad.color.a = (d->color.a >> 4) * d->life;
        }
        if ((d->flags & 4) && (d->life & 1)) {
            quad.color.a = d->color.a >> 1;
        }
        sz = d->size;
        corners[1].x = corners[2].x = sz;
        corners[0].x = corners[3].x = -sz;
        corners[0].y = corners[1].y = sz;
        corners[2].y = corners[3].y = -sz;
        corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0.0f;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) == 0) {
            continue;
        }
        switch ((d->flags >> 4) & 3) {
        case 1:
            t = quad.v[3].pos;
            quad.v[3].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[0].pos;
            quad.v[0].pos = t;
            break;
        case 2: {
            Vec t1;
            Vec t0;

            t0 = quad.v[0].pos;
            quad.v[0].pos = quad.v[2].pos;
            quad.v[2].pos = t0;
            t1 = quad.v[1].pos;
            quad.v[1].pos = quad.v[3].pos;
            quad.v[3].pos = t1;
            break;
        }
        case 3:
            u = quad.v[0].pos;
            quad.v[0].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[3].pos;
            quad.v[3].pos = u;
            break;
        }
        gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
    }
    return 1;
}
