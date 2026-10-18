/*
 * Copy of fx_strips_step_b159 for z008 (the same code; its literals sit elsewhere in z008's pool). Variant of fx_strips_step for b159 (FxStripB, 0x34 bytes, the texture fixed to id 0x2D): the strips stand on the
 * ground (the segments run from 0 up to |x| instead of from -x to x), their length grows by scale_a per frame up to
 * half the life and shrinks again after it, flag 0x02 halves the texture's v range and flag 0x01 sets the
 * screen-copy flag (fx_strips_step: clears it).
 */
#include "effect/lib/atlas_tbl.inc"
static s32 fx_strips_step_z008(FxStripB* strip, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx mv;
    Mtx view;
    Vec c[4];
    f32 depth;
    s32 i;
    s32 m;
    s32 tick;
    u8 idx;
    u8* p;
    f32 x, y, z;
    f32 u0, u1, v0, v1;
    s32 age;
    s32 grow;
    GameTexBuf* tex;

    cam_copy_view_mtx(view);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            strip++;
        }
        if (strip->life == 0) {
            tick = 0;
        } else if (strip->delay != 0) {
            strip->delay--;
            tick = 0;
        } else {
            strip->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        idx = strip->seed;
        math_mtx_euler(mv, &strip->rot);
        math_mtx_translate_apply(mv, &strip->pos);
        PSMTXConcat(view, mv, mv);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 0, 0);
        if (strip->variant != 0) {
        FxAtlas atlas = fx_atlas_tbl;
        GfxUV t[4];
            u0 = atlas.c[strip->variant][0];
            u1 = atlas.c[strip->variant][1];
            v0 = atlas.c[strip->variant][2];
            v1 = atlas.c[strip->variant][3];
            t[0].u = u0;
            t[0].v = v0;
            t[1].u = u1;
            t[1].v = v0;
            t[2].u = u1;
            t[2].v = v1;
            t[3].u = u0;
            t[3].v = v1;
            q.v[0].uv = t[0];
            q.v[1].uv = t[1];
            q.v[2].uv = t[2];
            q.v[3].uv = t[3];
        } else {
            GfxUV full[4] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };

            q.v[0].uv = full[0];
            q.v[1].uv = full[1];
            q.v[2].uv = full[2];
            q.v[3].uv = full[3];
        }
        if (strip->flags & 2) {
            q.v[2].uv.v = q.v[0].uv.v + 0.5f * (q.v[2].uv.v - q.v[0].uv.v);
            q.v[3].uv.v = q.v[0].uv.v + 0.5f * (q.v[3].uv.v - q.v[0].uv.v);
        }
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        if (strip->flags & 1) {
            q.hdr.flags |= 0x40000;
        }
        q.color = strip->color;
        if (strip->life < 16 && !(strip->flags & 0x40)) {
            q.color.a = (strip->color.a >> 4) * strip->life;
        }
        grow = (strip->life_max >> 1) & 0x7F;
        age = strip->life_max - strip->life;
        for (m = 0; m < strip->nseg; m++) {
            p = strip->table + idx;
            idx += 6;
            if (grow < age) {
                x = strip->scale_a * (f32)(strip->life_max - age) * (f32)(p[0] - p[1]) / 255.0f;
            } else {
                x = (f32)(age + 1) * strip->scale_a * (f32)(p[0] - p[1]) / 255.0f;
            }
            y = strip->scale_b * (f32)(p[2] - p[3]) / 255.0f;
            z = strip->scale_b * (f32)(p[4] - p[5]) / 255.0f;
            if (x < 0.0f) {
                x *= -1.0f;
            }
            c[0].x = -strip->half + y;
            c[0].y = x;
            c[0].z = z;
            c[1].x = strip->half + y;
            c[1].y = x;
            c[1].z = z;
            c[2].x = strip->half + y;
            c[2].y = 0.0f;
            c[2].z = z;
            c[3].x = -strip->half + y;
            c[3].y = 0.0f;
            c[3].z = z;
            if (math_prim_to_view(c, mv, &q.hdr, &depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
            c[0].x = y;
            c[0].y = x;
            c[0].z = -strip->half + z;
            c[1].x = y;
            c[1].y = x;
            c[1].z = strip->half + z;
            c[2].x = y;
            c[2].y = 0.0f;
            c[2].z = strip->half + z;
            c[3].x = y;
            c[3].y = 0.0f;
            c[3].z = -strip->half + z;
            if (math_prim_to_view(c, mv, &q.hdr, &depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
    return 1;
}
