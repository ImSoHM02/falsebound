/*
 * Moves and draws a pool of falling sparks (FxRktSpark, 0x20 bytes): each frame vel.y drops by grav / 100 and the
 * spark moves by vel; unless flag 0x02 is set it stops at the ground (y = 0) and with flag 0x01 bounces back with
 * 0.7 of its speed. Each spark is drawn as a textured line strip through its next, current and previous position,
 * yellow at the head fading to dark red at the tail. The line width is the first entry's `width`; the strips are
 * submitted between two cursor marks of the prim buffer.
 */
static inline void fx_rkt_mix(GXColor* out, GXColor a, GXColor b)
{
    out->r = (a.r + b.r) >> 1;
    out->g = (a.g + b.g) >> 1;
    out->b = (a.b + b.b) >> 1;
    out->a = (a.a + b.a) >> 1;
}

static s32 fx_rkt_sparks_step(FxRktSpark* s, GfxOT* ot, s32 count)
{
    FxTri60 q;
    Mtx view;
    Vec p[3];
    f32 depth[3];
    u8* cursor;
    GameTexBuf* tex;
    s32 i;
    s32 tick;

    cursor = fn_800A0A24();
    gfx_queue_line_width(s->width, 5, NULL, 0);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            s++;
        }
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
        p[2] = s->pos;
        s->vel.y = s->vel.y - 0.01f * (f32)s->grav;
        s->pos.x = s->pos.x + s->vel.x;
        s->pos.y = s->pos.y + s->vel.y;
        s->pos.z = s->pos.z + s->vel.z;
        if (!(s->flags & 2) && s->pos.y < 0.0f) {
            s->pos.y = 0.0f;
            if (s->flags & 1) {
                s->vel.y = -(0.7f * s->vel.y);
            }
        }
        q.hdr.flags = 0x882;
        q.hdr.count_m1 = 2;
        q.hdr.tex_layers = 0;
        q.hdr.tag = 0x60;
        q.hdr.vtx_prog = 0x9DB9DB9DBull;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        {
            GXColor c_head = { 0xA0, 0xA0, 0x40, 0x80 };
            GXColor c_tail = { 0x60, 0x20, 0x00, 0x40 };

            fx_rkt_mix(&q.v[1].color, c_head, c_tail);
            q.v[0].color = c_head;
            q.v[2].color = c_tail;
        }
        prim_set_tex(&q.hdr, tex, 0, 2, 0, 0, 0);
        {
            GfxUV t0 = { 0.0f, 0.5f };
            GfxUV t1 = { 0.0f, 0.5f };
            GfxUV t2 = { 0.0f, 0.5f };

            q.v[0].uv = t0;
            q.v[1].uv = t1;
            q.v[2].uv = t2;
        }
        p[1] = s->pos;
        p[0].x = p[1].x + s->vel.x;
        p[0].y = p[1].y + s->vel.y;
        p[0].z = p[1].z + s->vel.z;
        if (math_prim_to_view(p, view, &q.hdr, depth) != 0) {
            gfx_submit(&q.hdr, NULL, (u32)(4.0f * depth[0]));
        }
    }
    gfx_queue_line_width(-1, -1, NULL, 0);
    fn_800A0958((GfxPrim*)cursor, ot, 0);
    return 1;
}
