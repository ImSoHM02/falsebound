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
static const GfxUV fx_tail_uv2[4] = { { 0.0f, 0.0f }, { 2.0f, 0.0f }, { 2.0f, 2.0f }, { 0.0f, 2.0f } };
static const GfxUV fx_tail_uv1[4] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };

static s32 fx_tails_step(FxTail* t, GfxOT* ot, s32 count)
{
    FxAtlas atlas;
    FxQuad78 q;
    Mtx m3;
    Mtx view;
    Mtx m2;
    Mtx m;
    Vec c[4];
    f32 depth;
    Vec d;
    Vec rot;
    GfxUV uvt[4];
    s32 i;
    s32 j;
    s32 tick;
    s32 age;
    u8 idx;
    f32 lim;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 mag1;
    f32 mag2;
    f32 x;
    f32 y;
    f32 z;
    u8* p;

    fn_80093340(view);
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
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x78;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.hdr.next = NULL;
        fn_8009FA6C(&q.hdr, 1);
        fn_8009FAD4(&q.hdr, 1);
        if (t->flags & 2) {
            q.hdr.flags |= 0x40000;
        }
        if (t->variant != 0) {
            atlas = fx_atlas_tbl;
            fn_8009F7DC(&q.hdr, t->tex, 0, 0, 0, 1, 1);
            uvt[0].u = atlas.c[t->variant][0];
            uvt[0].v = atlas.c[t->variant][2];
            uvt[1].u = atlas.c[t->variant][1];
            uvt[1].v = atlas.c[t->variant][2];
            uvt[2].u = atlas.c[t->variant][1];
            uvt[2].v = atlas.c[t->variant][3];
            uvt[3].u = atlas.c[t->variant][0];
            uvt[3].v = atlas.c[t->variant][3];
            q.v[0].uv = uvt[0];
            q.v[1].uv = uvt[1];
            q.v[2].uv = uvt[2];
            q.v[3].uv = uvt[3];
        } else if (t->flags & 4) {
            fn_8009F7DC(&q.hdr, t->tex, 0, 2, 2, 1, 1);
            q.v[0].uv = fx_tail_uv2[0];
            q.v[1].uv = fx_tail_uv2[1];
            q.v[2].uv = fx_tail_uv2[2];
            q.v[3].uv = fx_tail_uv2[3];
        } else {
            fn_8009F7DC(&q.hdr, t->tex, 0, 0, 0, 1, 1);
            q.v[0].uv = fx_tail_uv1[0];
            q.v[1].uv = fx_tail_uv1[1];
            q.v[2].uv = fx_tail_uv1[2];
            q.v[3].uv = fx_tail_uv1[3];
        }
        q.v[0].color = t->color_a;
        q.v[1].color = t->color_a;
        q.v[2].color = t->color_a;
        q.v[3].color = t->color_b;
        if (t->life < 16 && !(t->flags & 0x40)) {
            q.v[2].color.a = (t->color_a.a >> 4) * t->life;
            q.v[1].color.a = (t->color_a.a >> 4) * t->life;
            q.v[0].color.a = (t->color_a.a >> 4) * t->life;
            q.v[3].color.a = (t->color_b.a >> 4) * t->life;
        }
        c[0].z = 0.0f;
        c[0].y = 0.0f;
        c[0].x = 0.0f;
        fn_800A28F4(m, c);
        fn_800A2894(m, &t->pos);
        PSMTXConcat(view, m, m);
        for (j = 0; j < t->nseg; j++) {
            p = t->table + idx;
            dx = t->scale * (f32)(p[0] - p[1]) / 255.0f;
            dy = t->scale * (f32)(p[2] - p[3]) / 255.0f;
            idx += 4;
            if (t->flags & 1) {
                dz = t->scale * (f32)t->table[idx] / 255.0f;
                idx += 1;
            } else {
                dz = t->scale * (f32)(t->table[idx] - t->table[idx + 1]) / 255.0f;
                idx += 2;
            }
            if (t->zfactor != 0.0f) {
                dz = dz * t->zfactor;
            }
            d.x = dx * (f32)age;
            d.z = dy * (f32)age;
            d.y = dz * (f32)age;
            len = d.x * d.x + d.z * d.z;
            if (len > 0.0f) {
                len = fx_sqrtf(len);
            }
            rot.x = fx_atan2(len, d.y);
            rot.y = fx_atan2(d.x, d.z);
            rot.z = 0.0f;
            fn_800A28F4(m2, &rot);
            PSMTXConcat(m, m2, m3);
            x = d.x - dx * lim;
            y = d.y - dz * lim;
            z = d.z - dy * lim;
            mag1 = PSVECMag(&d);
            d.x = x;
            d.y = y;
            d.z = z;
            mag2 = PSVECMag(&d);
            c[3].z = 0.0f;
            c[2].z = 0.0f;
            c[1].z = 0.0f;
            c[0].x = 0.0f;
            c[0].y = mag1;
            c[0].z = -t->length;
            c[1].x = 0.0f;
            c[1].y = mag1 + t->length;
            c[2].x = 0.0f;
            c[2].y = mag1;
            c[2].z = t->length;
            c[3].x = 0.0f;
            c[3].y = mag2;
            if (fn_800A2598(c, m3, &q.hdr, &depth) != 0) {
                fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
            }
            c[3].z = 0.0f;
            c[2].z = 0.0f;
            c[1].z = 0.0f;
            c[0].z = 0.0f;
            c[2].x = t->length;
            c[0].x = -t->length;
            c[1].x = 0.0f;
            c[3].x = 0.0f;
            if (fn_800A2598(c, m3, &q.hdr, &depth) != 0) {
                fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    return 1;
}
