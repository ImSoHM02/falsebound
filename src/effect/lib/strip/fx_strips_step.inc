/*
 * Moves and draws a pool of cross-shaped strips (FxStrip, 0x38 bytes). Each
 * strip is a list of `nseg` segments whose offsets come from a byte table
 * (6 bytes per segment: three differences of byte pairs, scaled to the
 * segment's length and width); every segment is drawn as two perpendicular
 * quads. Strips with variant 0 use the whole texture, the others one cell of
 * a 4 x 4 atlas (the table below). The strip fades out over its last 16
 * frames unless flag 0x40 is set; flag 0x01 keeps the screen-copy flag off.
 */
#include "effect/lib/atlas_tbl.inc"
static s32 fx_strips_step(FxStrip* strip, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx view;
    Mtx mv;
    Vec c[4];
    f32 depth[4];
    s32 i;
    s32 m;
    s32 tick;
    u8 idx;
    u8* p;
    f32 x, y, z;
    s32 span;
    f32 fa, fb, fc;

    cam_copy_view_mtx(view);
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
        prim_set_tex(&q.hdr, strip->tex, 0, 0, 0, 0, 0);
        if (strip->variant != 0) {
            fx_cell_uv1c(&q, strip->variant);
        } else {
            GfxUV t0 = { 0.0f, 0.0f };
            GfxUV t1 = { 1.0f, 0.0f };
            GfxUV t2 = { 1.0f, 1.0f };
            GfxUV t3 = { 0.0f, 1.0f };

            q.v[0].uv = t0;
            q.v[1].uv = t1;
            q.v[2].uv = t2;
            q.v[3].uv = t3;
        }
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        if (!(strip->flags & 1)) {
            q.hdr.flags |= 0x40000;
        }
        q.color = strip->color;
        if (strip->life < 16 && !(strip->flags & 0x40)) {
            q.color.a = (strip->color.a >> 4) * strip->life;
        }
        span = strip->life_max - strip->life + 1;
        for (m = 0; m < strip->nseg; m++) {
            x = span * strip->scale_a;
            fa = strip->table[idx] - strip->table[idx + 1];
            fb = strip->table[idx + 2] - strip->table[idx + 3];
            fc = strip->table[idx + 4] - strip->table[idx + 5];
            idx += 6;
            x = x * fa / 255.0f;
            y = strip->scale_b * fb / 255.0f;
            z = strip->scale_b * fc / 255.0f;
            c[0].x = -strip->half + y;
            c[0].y = x;
            c[0].z = z;
            c[1].x = strip->half + y;
            c[1].y = x;
            c[1].z = z;
            c[2].x = strip->half + y;
            c[2].y = -x;
            c[2].z = z;
            c[3].x = -strip->half + y;
            c[3].y = -x;
            c[3].z = z;
            if (math_prim_to_view(c, mv, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
            c[0].z = -strip->half + z;
            c[0].y = x;
            c[0].x = y;
            c[1].z = strip->half + z;
            c[1].y = x;
            c[1].x = y;
            c[2].z = strip->half + z;
            c[2].y = -x;
            c[2].x = y;
            c[3].z = -strip->half + z;
            c[3].y = -x;
            c[3].x = y;
            if (math_prim_to_view(c, mv, &q.hdr, depth) != 0) {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}
