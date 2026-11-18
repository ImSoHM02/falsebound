/*
 * Like fx_tails_step, for the 0x40-byte pool entries (FxTail2): the fade length
 * is a byte, the scale, the z factor and the length have their own fields, the
 * trail has its own rotation, and a segment reads five table bytes (the third
 * offset from a single byte, raised by 0.5 when it is below 0.5 and flag 0x01
 * is set, and scaled by zscale * scale).
 */
#include "effect/lib/atlas_tbl.inc"

static s32 fx_tails2_step(FxTail2* t, GfxOT* ot, s32 count)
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
    f32 rise;
    f32 lim;
    f32 len;
    f32 mag1;
    f32 mag2;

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
        if (age < (s32)t->fade) {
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
        math_mtx_euler(m, &t->rot);
        math_mtx_translate_apply(m, &t->pos);
        PSMTXConcat(view, m, m);
        for (j = 0; j < t->nseg; j++) {
            dx = t->scale * (f32)(t->table[idx] - t->table[idx + 1]) / 255.0f;
            dy = t->scale * (f32)(t->table[idx + 2] - t->table[idx + 3]) / 255.0f;
            idx += 4;
            rise = (f32)t->table[idx++] / 255.0f;
            if ((t->flags & 1) && rise < 0.5f) {
                rise += 0.5f;
            }
            dz = rise * (t->zscale * t->scale);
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
