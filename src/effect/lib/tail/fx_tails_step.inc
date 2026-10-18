/*
 * Moves and draws a pool of oriented strip trails (FxTail, 0x38 bytes). Each
 * trail is a list of `nseg` segments whose offsets come from a byte table (4
 * bytes per step: two differences of byte pairs, then a third from one byte or
 * a pair, scaled to the trail's width and by the age); every segment is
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
    Mtx m3;
    Mtx view;
    Mtx m2;
    Mtx m;
    Vec c[4];
    f32 depth[4];
    Vec d;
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
    f32 sc;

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
        q.hdr.flags = 0x886;
        q.hdr.tag = 0x78;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        if (t->flags & 2) {
            q.hdr.flags |= 0x40000;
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
        c[0].z = 0.0f;
        c[0].y = 0.0f;
        c[0].x = 0.0f;
        math_mtx_euler(m, c);
        math_mtx_translate_apply(m, &t->pos);
        PSMTXConcat(view, m, m);
        for (j = 0; j < t->nseg; j++) {
            sc = t->scale;
            dx = sc * (f32)(t->table[idx] - t->table[idx + 1]) / 255.0f;
            dy = sc * (f32)(t->table[idx + 2] - t->table[idx + 3]) / 255.0f;
            idx += 4;
            if (t->flags & 1) {
                dz = sc * (f32)t->table[idx++] / 255.0f;
            } else {
                dz = sc * (f32)(t->table[idx] - t->table[idx + 1]) / 255.0f;
                idx += 2;
            }
            if (t->zfactor != 0.0f) {
                dz = dz * t->zfactor;
            }
            d.x = dx * (f32)age;
            d.y = dz * (f32)age;
            d.z = dy * (f32)age;
            len = fx_sqrtf(d.x * d.x + d.z * d.z);
            rot.x = fx_atan2(len, d.y);
            rot.y = fx_atan2(d.x, d.z);
            rot.z = 0.0f;
            math_mtx_euler(m2, &rot);
            PSMTXConcat(m, m2, m3);
            mag1 = PSVECMag(&d);
            d.x = d.x - dx * lim;
            d.y = d.y - dz * lim;
            d.z = d.z - dy * lim;
            mag2 = PSVECMag(&d);
            c[0].x = c[1].x = c[2].x = c[3].x = 0.0f;
            len = t->length;
            c[1].z = 0.0f;
            c[2].z = len;
            c[0].z = -len;
            c[3].z = 0.0f;
            c[0].y = c[2].y = mag1;
            c[1].y = mag1 + len;
            c[3].y = mag2;
            if (math_prim_to_view(c, m3, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
            c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;
            len = t->length;
            c[1].x = 0.0f;
            c[2].x = len;
            c[0].x = -len;
            c[3].x = 0.0f;
            if (math_prim_to_view(c, m3, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
