/*
 * Moves and draws a pool of oriented strip trails (FxTail, 0x38 bytes). Each
 * trail is a list of `nseg` segments whose offsets come from a byte table (4
 * bytes per step: two differences of byte pairs, then a third from one byte or
 * a pair, scaled to the trail's width and by the age). Every segment is
 * oriented along its own direction (two angles from the offset) and drawn as
 * two crossed quads of half length `length` that stretch from the segment's
 * start (offset minus `lim` steps, lim = age capped at `fade`) to its end. A
 * trail fades out over its last 16 frames unless flag 0x40 is set; variant
 * selects an atlas cell, flag 0x04 the texture mode 2.
 */
#include "effect/lib/atlas_tbl.inc"

static s32 fx_tails_step(FxTail* t, GfxOT* ot, s32 count)
{
    FxQuad78 q;
    Mtx seg_mtx;
    Mtx view;
    Mtx turn_mtx;
    Mtx m;
    Vec corner[4];
    f32 depth[4];
    Vec dir;
    Vec rot;
    s32 i;
    s32 tick;
    s32 age;
    u8 idx;
    s32 j;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 lim;
    f32 len;
    f32 mag1;
    f32 mag2;
    f32 seg_scale;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            t++;
        }
        if (t->life == 0) {
            tick = 0;
        } else if (t->delay != 0) {
            t->delay--;
            tick = 0;
        } else {
            t->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        age = t->life_max - t->life;
        idx = t->seed;
        if (age < t->fade) {
            lim = (f32)age;
        } else {
            lim = (f32)t->fade;
        }
        t->length = t->length + t->dlength;
        q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        if (t->flags & 2) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        if (t->variant != 0) {
            prim_set_tex(&q.hdr, t->tex, 0, 0, 0, 1, 1);
            fx_cell_uv78(&q, t->variant);
        } else if (t->flags & 4) {
            static const GfxUV a0 = { 0.0f, 0.0f };
            static const GfxUV a1 = { 2.0f, 0.0f };
            static const GfxUV a2 = { 2.0f, 2.0f };
            static const GfxUV a3 = { 0.0f, 2.0f };

            prim_set_tex(&q.hdr, t->tex, 0, 2, 2, 1, 1);
            q.v[0].uv = a0;
            q.v[1].uv = a1;
            q.v[2].uv = a2;
            q.v[3].uv = a3;
        } else {
            static const GfxUV b0 = { 0.0f, 0.0f };
            static const GfxUV b1 = { 1.0f, 0.0f };
            static const GfxUV b2 = { 1.0f, 1.0f };
            static const GfxUV b3 = { 0.0f, 1.0f };

            prim_set_tex(&q.hdr, t->tex, 0, 0, 0, 1, 1);
            q.v[0].uv = b0;
            q.v[1].uv = b1;
            q.v[2].uv = b2;
            q.v[3].uv = b3;
        }
        q.v[0].color = q.v[1].color = q.v[2].color = t->color_a;
        q.v[3].color = t->color_b;
        if (t->life < 16 && !(t->flags & 0x40)) {
            q.v[0].color.a = q.v[1].color.a = q.v[2].color.a = (t->color_a.a >> 4) * t->life;
            q.v[3].color.a = (t->color_b.a >> 4) * t->life;
        }
        corner[0].z = 0.0f;
        corner[0].y = 0.0f;
        corner[0].x = 0.0f;
        math_mtx_euler(m, corner);
        math_mtx_translate_apply(m, &t->pos);
        PSMTXConcat(view, m, m);
        for (j = 0; j < t->nseg; j++) {
            seg_scale = t->scale;
            dx = seg_scale * (f32)(t->table[idx] - t->table[idx + 1]) / 255.0f;
            dy = seg_scale * (f32)(t->table[idx + 2] - t->table[idx + 3]) / 255.0f;
            idx += 4;
            if (t->flags & 1) {
                dz = seg_scale * (f32)t->table[idx++] / 255.0f;
            } else {
                dz = seg_scale * (f32)(t->table[idx] - t->table[idx + 1]) / 255.0f;
                idx += 2;
            }
            if (t->zfactor != 0.0f) {
                dz = dz * t->zfactor;
            }
            dir.x = dx * (f32)age;
            dir.y = dz * (f32)age;
            dir.z = dy * (f32)age;
            len = fx_sqrtf(dir.x * dir.x + dir.z * dir.z);
            rot.x = fx_atan2(len, dir.y);
            rot.y = fx_atan2(dir.x, dir.z);
            rot.z = 0.0f;
            math_mtx_euler(turn_mtx, &rot);
            PSMTXConcat(m, turn_mtx, seg_mtx);
            mag1 = PSVECMag(&dir);
            dir.x = dir.x - dx * lim;
            dir.y = dir.y - dz * lim;
            dir.z = dir.z - dy * lim;
            mag2 = PSVECMag(&dir);
            corner[0].x = corner[1].x = corner[2].x = corner[3].x = 0.0f;
            len = t->length;
            corner[1].z = 0.0f;
            corner[2].z = len;
            corner[0].z = -len;
            corner[3].z = 0.0f;
            corner[0].y = corner[2].y = mag1;
            corner[1].y = mag1 + len;
            corner[3].y = mag2;
            if (math_prim_to_view(corner, seg_mtx, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
            corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
            len = t->length;
            corner[1].x = 0.0f;
            corner[2].x = len;
            corner[0].x = -len;
            corner[3].x = 0.0f;
            if (math_prim_to_view(corner, seg_mtx, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
