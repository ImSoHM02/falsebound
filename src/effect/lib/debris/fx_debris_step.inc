/*
 * Moves and draws a pool of debris sprites (FxDebris, 0x34 bytes): like
 * fx_sprites_step, but with gravity (vy += accel), a bounce on the ground
 * (flag 0x01 reverses vy damped by a constant, flag 0x08 ends the sprite
 * instead), a texture atlas cell per sprite (variant 1..14, 0 = the whole
 * texture; flag 0x02 selects another texture mode) and a blend mode of its
 * own. The sprite fades out over its last 16 frames unless flag 0x40 is set;
 * flag 0x04 dims every second frame; flags bits 4..5 rotate the corners.
 */
static const GfxUV fx_debris_uv2[4] = { { 0.0f, 0.0f }, { 2.0f, 0.0f }, { 2.0f, 2.0f }, { 0.0f, 2.0f } };
static const GfxUV fx_debris_uv1[4] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };

static s32 fx_debris_step(FxDebris* d, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx view;
    Mtx cam;
    Mtx mv;
    Vec c[4];
    f32 depth;
    s32 i;
    s32 tick;
    f32 sz;

    fn_80093340(view);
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
        d->vel.y = d->accel + d->vel.y;
        d->pos.x = d->vel.x + d->pos.x;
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
        fn_800930D8(cam);
        fn_800A2894(cam, &d->pos);
        PSMTXConcat(view, cam, mv);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        if (d->variant != 0) {
            f32 atlas[15][4] = {
                { 0.0f, 0.0f, 0.0f, 0.0f },
                { 0.0f, 0.125f, 0.0f, 0.25f },
                { 0.125f, 0.25f, 0.0f, 0.25f },
                { 0.25f, 0.375f, 0.0f, 0.25f },
                { 0.375f, 0.5f, 0.0f, 0.25f },
                { 0.0f, 0.125f, 0.25f, 0.5f },
                { 0.125f, 0.25f, 0.25f, 0.5f },
                { 0.25f, 0.375f, 0.25f, 0.5f },
                { 0.375f, 0.5f, 0.25f, 0.5f },
                { 0.5f, 0.75f, 0.0f, 0.5f },
                { 0.75f, 1.0f, 0.0f, 0.5f },
                { 0.0f, 0.25f, 0.5f, 1.0f },
                { 0.25f, 0.5f, 0.5f, 1.0f },
                { 0.5f, 0.75f, 0.5f, 1.0f },
                { 0.75f, 1.0f, 0.5f, 1.0f },
            };
            GfxUV t[4] = { { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } };

            fn_8009F7DC(&q.hdr, d->tex, 0, 0, 0, 1, 1);
            t[0].u = atlas[d->variant][0];
            t[0].v = atlas[d->variant][2];
            t[1].u = atlas[d->variant][1];
            t[1].v = atlas[d->variant][2];
            t[2].u = atlas[d->variant][1];
            t[2].v = atlas[d->variant][3];
            t[3].u = atlas[d->variant][0];
            t[3].v = atlas[d->variant][3];
            q.v[0].uv = t[0];
            q.v[1].uv = t[1];
            q.v[2].uv = t[2];
            q.v[3].uv = t[3];
        } else if (d->flags & 2) {
            fn_8009F7DC(&q.hdr, d->tex, 0, 2, 2, 1, 1);
            q.v[0].uv = fx_debris_uv2[0];
            q.v[1].uv = fx_debris_uv2[1];
            q.v[2].uv = fx_debris_uv2[2];
            q.v[3].uv = fx_debris_uv2[3];
        } else {
            fn_8009F7DC(&q.hdr, d->tex, 0, 0, 0, 1, 1);
            q.v[0].uv = fx_debris_uv1[0];
            q.v[1].uv = fx_debris_uv1[1];
            q.v[2].uv = fx_debris_uv1[2];
            q.v[3].uv = fx_debris_uv1[3];
        }
        fn_8009FA6C(&q.hdr, d->blend);
        fn_8009FAD4(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        q.color = d->color;
        if (!(d->flags & 0x40) && d->life < 16) {
            q.color.a = (d->color.a >> 4) * d->life;
        }
        if ((d->flags & 4) && (d->life & 1)) {
            q.color.a = d->color.a >> 1;
        }
        sz = d->size;
        c[0].x = -sz;
        c[0].y = sz;
        c[0].z = 0.0f;
        c[1].x = sz;
        c[1].y = sz;
        c[1].z = 0.0f;
        c[2].x = sz;
        c[2].y = -sz;
        c[2].z = 0.0f;
        c[3].x = -sz;
        c[3].y = -sz;
        c[3].z = 0.0f;
        if (fn_800A2598(c, mv, &q.hdr, &depth) == 0) {
            continue;
        }
        switch ((d->flags >> 4) & 3) {
        case 1: {
            Vec t = q.v[3].pos;
            q.v[3].pos = q.v[2].pos;
            q.v[2].pos = q.v[1].pos;
            q.v[1].pos = q.v[0].pos;
            q.v[0].pos = t;
            break;
        }
        case 2: {
            Vec t0 = q.v[0].pos;
            Vec t1 = q.v[1].pos;
            q.v[0].pos = q.v[2].pos;
            q.v[2].pos = t0;
            q.v[1].pos = q.v[3].pos;
            q.v[3].pos = t1;
            break;
        }
        case 3: {
            Vec t = q.v[0].pos;
            q.v[0].pos = q.v[1].pos;
            q.v[1].pos = q.v[2].pos;
            q.v[2].pos = q.v[3].pos;
            q.v[3].pos = t;
            break;
        }
        }
        fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
    }
    return 1;
}
