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
    FxQuad1C q;
    Mtx mv;
    Mtx view;
    Mtx cam;
    Vec c[4];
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
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &d->pos);
        PSMTXConcat(view, cam, mv);
        q.hdr.flags = 0x806;
        q.hdr.tag = 0x70;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        if (d->variant != 0) {
            prim_set_tex(&q.hdr, d->tex, 0, 0, 0, 1, 1);
            fx_cell_uv1c(&q, d->variant);
        } else if (d->flags & 2) {
            static const GfxUV a0 = { 0.0f, 0.0f };
            static const GfxUV a1 = { 2.0f, 0.0f };
            static const GfxUV a2 = { 2.0f, 2.0f };
            static const GfxUV a3 = { 0.0f, 2.0f };

            prim_set_tex(&q.hdr, d->tex, 0, 2, 2, 1, 1);
            q.v[0].uv = a0;
            q.v[1].uv = a1;
            q.v[2].uv = a2;
            q.v[3].uv = a3;
        } else {
            static const GfxUV b0 = { 0.0f, 0.0f };
            static const GfxUV b1 = { 1.0f, 0.0f };
            static const GfxUV b2 = { 1.0f, 1.0f };
            static const GfxUV b3 = { 0.0f, 1.0f };

            prim_set_tex(&q.hdr, d->tex, 0, 0, 0, 1, 1);
            q.v[0].uv = b0;
            q.v[1].uv = b1;
            q.v[2].uv = b2;
            q.v[3].uv = b3;
        }
        prim_set_blend_mode(&q.hdr, d->blend);
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        q.color = d->color;
        if (!(d->flags & 0x40) && d->life < 16) {
            q.color.a = (d->color.a >> 4) * d->life;
        }
        if ((d->flags & 4) && (d->life & 1)) {
            q.color.a = d->color.a >> 1;
        }
        sz = d->size;
        c[1].x = c[2].x = sz;
        c[0].x = c[3].x = -sz;
        c[0].y = c[1].y = sz;
        c[2].y = c[3].y = -sz;
        c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;
        if (math_prim_to_view(c, mv, &q.hdr, depth) == 0) {
            continue;
        }
        switch ((d->flags >> 4) & 3) {
        case 1:
            t = q.v[3].pos;
            q.v[3].pos = q.v[2].pos;
            q.v[2].pos = q.v[1].pos;
            q.v[1].pos = q.v[0].pos;
            q.v[0].pos = t;
            break;
        case 2: {
            Vec t1;
            Vec t0;

            t0 = q.v[0].pos;
            q.v[0].pos = q.v[2].pos;
            q.v[2].pos = t0;
            t1 = q.v[1].pos;
            q.v[1].pos = q.v[3].pos;
            q.v[3].pos = t1;
            break;
        }
        case 3:
            u = q.v[0].pos;
            q.v[0].pos = q.v[1].pos;
            q.v[1].pos = q.v[2].pos;
            q.v[2].pos = q.v[3].pos;
            q.v[3].pos = u;
            break;
        }
        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
    }
    return 1;
}
