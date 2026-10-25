/* The step, place and draw bodies of the 48-particle trail (include/effect/lib/fxtr48.h); every name is #defined to the module's own symbol before the include. */
static void fx_tr48_step(FxTr48Work* w, int cmd, FxTr48Fx* fx)
{
    FxTr48Scratch s;
    int i;
    int done;
    int j;
    int result;

    fn_800A1998();
    fx->end = w->b0;
    result = 0;
    fx_tr48_trail_place(w, fx, &s);
    fx_tr48_rings_place(w, fx, &s);
    fx_tr48_sparks_place(w, fx, &s);
    fx_tr48_trail_draw(w, fx, &s);
    fx_tr48_rings_draw(w, fx, &s);
    fx_tr48_sparks_draw(w, fx, &s);
    done = 0;
    for (i = 0; i < FX_TR48_N; i++) {
        if (0xFFFF <= fx->progress && fx->prog[i] < 0) {
            fx->prog[i] = 0x4000;
        } else {
            fx->prog[i] = fx->prog[i] + fx->speed;
        }
        if (fx->prog[i] >= 0x4000) {
            if (fx->state[i] == 0) {
                fx->state[i] = 1;
            }
            if (fx->ring_state[i] == 0) {
                fx->ring_state[i] = 1;
            }
            if (fx->spark_state[i] == 0) {
                fx->spark_state[i] = 1;
            }
            if (fx->progress < 0xFFFF) {
                fx->prog[i] = fx->prog[i] - 0x4000;
                fx->target[i] = fx->joint[FX_MOD(i, fx->joint_count)];
            } else {
                fx->state[i] = 0xA;
                done++;
                fx->prog[i] = 0x4000;
            }
        }
        if (fx->state[i] == 1 || fx->state[i] == 0xA) {
            fx->state[i]++;
            fx->origin[i] = s.trail[i][0];
        }
    }
    if (done >= FX_TR48_N) {
        result = 1;
    }
    done = 0;
    for (i = 0; i < FX_TR48_N; i++) {
        if (fx->ring_state[i] == 1) {
            w->running = 1;
            for (j = 0; j < 8; j++) {
                if (0xFFFF <= fx->progress && fx->ring_prog[i][j] < 0) {
                    fx->ring_prog[i][j] = 0x4000;
                } else {
                    fx->ring_prog[i][j] += fx->ring_accel * fx->time + fx->ring_speed;
                }
                if (fx->ring_prog[i][j] >= 0x4000) {
                    fx->ring_prog[i][j] = 0x4000;
                    if (j + 1 == 8) {
                        if (fx->state[i] != 0xB) {
                            int k;

                            fx->ring_state[i] = 0;
                            for (k = 0; k < 8; k++) {
                                fx->ring_prog[i][k] = 0;
                            }
                        } else {
                            fx->ring_state[i] = 2;
                        }
                    }
                }
            }
        }
        if (fx->ring_state[i] == 2) {
            done++;
        }
    }
    if (done >= FX_TR48_N) {
        result++;
        w->running = 0;
    }
    done = 0;
    for (i = 0; i < FX_TR48_N; i++) {
        if (fx->spark_state[i] == 1) {
            for (j = 0; j < 16; j++) {
                if (0xFFFF <= fx->progress && fx->spark_prog[i][j] < 0) {
                    fx->spark_prog[i][j] = 0x4000;
                } else {
                    fx->spark_prog[i][j] += fx->spark_accel * fx->time + fx->spark_speed;
                }
                if (fx->spark_prog[i][j] >= 0x4000) {
                    fx->spark_prog[i][j] = 0x4000;
                    if (j + 1 == 16) {
                        if (fx->state[i] != 0xB) {
                            int k;

                            fx->spark_state[i] = 0;
                            for (k = 0; k < 16; k++) {
                                fx->spark_prog[i][k] = 0;
                            }
                        } else {
                            fx->spark_state[i] = 2;
                        }
                    }
                }
            }
        }
        if (fx->spark_state[i] == 2) {
            done++;
        }
    }
    if (done >= FX_TR48_N) {
        result++;
    }
    fx->time = fx->time + 1;
    if (result == 3) {
        fx->progress = 0x10000;
        w->running = 0;
    }
}

static void fx_tr48_trail_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    int p;
    int i;
    s32 a = 0x5863;
    s32 b = 0x2356;
    int q;
    int k;
    Vec v;
    Vec d;

    for (i = 0; i < FX_TR48_N; i++) {
        p = fx->prog[i];

        if (p >= 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            fx->target[i] = fx->joint[FX_MOD(i, fx->joint_count)];
        }
        q = p;
        for (k = 0; k < 2; k++) {
            f32 y;
            f32 r;

            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
            }
            y = fx->radius * fn_800A99F4(a + 0x4000);
            r = fx->radius * fn_800A99F4(a);
            v.x = r * fn_800A99F4(b);
            v.y = y;
            v.z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&fx->end, &v, &v);
            PSVECSubtract(&v, &fx->target[i], &d);
            s->trail[i][k].x = d.x * q / 16384.0f;
            s->trail[i][k].y = d.y * q / 16384.0f;
            s->trail[i][k].z = d.z * q / 16384.0f;
            PSVECAdd(&fx->target[i], &s->trail[i][k], &s->trail[i][k]);
            q -= fx->step;
        }
        if (p < 0x3000) {
            s->trail_alpha[i] = fx->color[3];
        } else {
            s->trail_alpha[i] = fx->color[3] * (0x4000 - p) / 4096;
        }
        s->trail_alpha[i] = fx->color[3];
        a += 0x2358;
        b += 0x5358;
    }
}

static void fx_tr48_trail_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    FxTr48Line q;
    f32 depth;
    int i;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    GfxOT* ot = fn_800A1998();

    q.hdr.flags = 0x82;
    q.hdr.tag = 0x38;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < FX_TR48_N; i++) {
        if (fx->prog[i] > 0 && fx->prog[i] < 0x4000) {
            r = fx->color[0];
            g = fx->color[1];
            b = fx->color[2];
            a = s->trail_alpha[i];
            q.c0.r = r;
            q.c0.g = g;
            q.c0.b = b;
            q.c0.a = 0;
            q.c1.r = r;
            q.c1.g = g;
            q.c1.b = b;
            q.c1.a = a;
            math_prim_to_view(s->trail[i], w->view, &q.hdr, &depth);
            gfx_submit(&q.hdr, ot, 4.0f * depth);
        }
    }
}

static void fx_tr48_rings_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    int i;
    int j;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;

    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 8; j++) {
            int p = fx->ring_prog[i][j];
            f32 r;
            f32 y;
            f32 x;

            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
            }
            r = fx->ring_r0 * fn_800A99F4(p);
            y = r * fn_800A99F4(a + 0x4000);
            x = r * fn_800A99F4(a);
            s->ring_scale[i][j] = fn_800A99F4(p) * (fx->ring_r2 + fx->ring_r1 * fn_800A99F4(c));
            s->ring_pos[i][j].x = x * fn_800A99F4(b);
            s->ring_pos[i][j].y = y;
            s->ring_pos[i][j].z = x * fn_800A99F4(b + 0x4000);
            PSVECAdd(&fx->origin[i], &s->ring_pos[i][j], &s->ring_pos[i][j]);
            if (p < 0x2000) {
                s->ring_alpha[i][j] = fx->ring_color[3];
            } else {
                s->ring_alpha[i][j] = fx->ring_color[3] * (0x4000 - p) / 0x2000;
            }
            c += 0x5853;
            a += 0x2358;
            b += 0x5358;
        }
    }
}

static void fx_tr48_rings_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    GfxOT* ot = fn_800A1998();
    FxTr48Quad q;
    FxPrim1 pt;
    Vec v;
    f32 depth;
    int i;
    int j;
    int spin = fx->ring_spin * fx->time;

    pt.hdr.flags = 0;
    pt.hdr.tag = 0x28;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = 0x9B;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBULL;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, fx->tex[0], 0);
    q.uv0.u = 0.0f;
    q.uv0.v = 0.0f;
    q.uv1.u = 1.0f;
    q.uv1.v = 0.0f;
    q.uv2.u = 1.0f;
    q.uv2.v = 1.0f;
    q.uv3.u = 0.0f;
    q.uv3.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 8; j++) {
            if (fx->ring_prog[i][j] > 0 && fx->ring_prog[i][j] < 0x4000) {
                int ang;
                f32 sc;
                f32 d;
                f32 c;
                u8 cr;
                u8 cg;
                u8 cb;
                u8 ca;

                ang = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = fx->ring_color[0];
                cg = fx->ring_color[1];
                cb = fx->ring_color[2];
                ca = s->ring_alpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->ring_pos[i][j], w->view, &pt.pos, &depth);
                v = pt.pos;
                sc = s->ring_scale[i][j];
                c = sc * fn_800A99F4(ang - 0x2000);
                d = sc * fn_800A99F4(ang + 0x2000);
                q.p0 = v;
                q.p1 = v;
                q.p2 = v;
                q.p3 = v;
                q.p0.x += c;
                q.p0.y += d;
                q.p1.x -= d;
                q.p1.y += c;
                q.p2.x -= c;
                q.p2.y -= d;
                q.p3.x += d;
                q.p3.y -= c;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
            }
        }
    }
}

static void fx_tr48_sparks_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    int i;
    int j;
    int k;
    int p;
    int q;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;

    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 16; j++) {
            p = fx->spark_prog[i][j];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
            }
            q = p;
            for (k = 0; k < 2; k++) {
                f32 r;
                f32 y;
                f32 x;

                r = fx->spark_r0 * fn_800A99F4(q);
                y = r * fn_800A99F4(a + 0x4000);
                x = r * fn_800A99F4(a);
                s->spark_scale[i][j] = fn_800A99F4(q) * (fx->spark_r2 + fx->spark_r1 * fn_800A99F4(c));
                s->spark_pos[i][j][k].x = x * fn_800A99F4(b);
                s->spark_pos[i][j][k].y = y;
                s->spark_pos[i][j][k].z = x * fn_800A99F4(b + 0x4000);
                PSVECAdd(&fx->origin[i], &s->spark_pos[i][j][k], &s->spark_pos[i][j][k]);
                if (p < 0x2000) {
                    s->spark_alpha[i][j] = fx->spark_color[3];
                } else {
                    s->spark_alpha[i][j] = fx->spark_color[3] * (0x4000 - p) / 0x2000;
                }
                q -= fx->spark_step;
            }
            c += 0x5853;
            a += 0x2358;
            b += 0x5358;
        }
    }
}

static void fx_tr48_sparks_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s)
{
    GfxOT* ot = fn_800A1998();
    FxPrim1 pt;
    FxTr48Quad q;
    FxTr48Line ln;
    Vec v;
    f32 depth;
    f32 v1;
    f32 u1;
    f32 v0;
    f32 u0;
    int i;
    int j;
    int spin = fx->spark_spin * fx->time;

    pt.hdr.flags = 0;
    pt.hdr.tag = 0x28;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = 0x9B;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBULL;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    ln.hdr.flags = 0x82;
    ln.hdr.tag = 0x38;
    ln.hdr.count_m1 = 1;
    ln.hdr.tex_layers = 0;
    ln.hdr.vtx_prog = 0x9B9B;
    ln.hdr.next = NULL;
    prim_set_mtx(&ln.hdr, 1);
    v1 = (f32)(fx->tex_v0 + fx->tex_v1 - 1) / fx->tex_h;
    u0 = (f32)(fx->tex_u0 + 1) / fx->tex_w;
    u1 = (f32)(fx->tex_u0 + fx->tex_u1 - 1) / fx->tex_w;
    v0 = (f32)(fx->tex_v0 + 1) / fx->tex_h;
    prim_set_tex_keep_mode(&q.hdr, fx->tex[1], 0);
    q.uv0.u = u0;
    q.uv0.v = v0;
    q.uv1.u = u1;
    q.uv1.v = v0;
    q.uv2.u = u1;
    q.uv2.v = v1;
    q.uv3.u = u0;
    q.uv3.v = v1;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_blend_mode(&ln.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_blend_mode(&ln.hdr, 0);
    for (i = 0; i < FX_TR48_N; i++) {
        for (j = 0; j < 16; j++) {
            if (fx->spark_prog[i][j] > 0 && fx->spark_prog[i][j] < 0x4000) {
                int ang;
                f32 d;
                f32 c;
                u8 cr;
                u8 cg;
                u8 cb;
                u8 ca;

                ang = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = fx->spark_color[0];
                cg = fx->spark_color[1];
                cb = fx->spark_color[2];
                ca = s->spark_alpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->spark_pos[i][j][0], w->view, &pt.pos, &depth);
                v = pt.pos;
                /* u0 is reused for the spark size: as a second job of a variable it is a compiler temp (register colouring) */
                u0 = s->spark_scale[i][j];
                c = u0 * fn_800A99F4(ang - 0x2000);
                d = u0 * fn_800A99F4(ang + 0x2000);
                q.p0 = v;
                q.p1 = v;
                q.p2 = v;
                q.p3 = v;
                q.p0.x += c;
                q.p0.y += d;
                q.p1.x -= d;
                q.p1.y += c;
                q.p2.x -= c;
                q.p2.y -= d;
                q.p3.x += d;
                q.p3.y -= c;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
                cr = fx->spark_color[0];
                cg = fx->spark_color[1];
                cb = fx->spark_color[2];
                ca = s->spark_alpha[i][j];
                ln.c0.r = cr;
                ln.c0.g = cg;
                ln.c0.b = cb;
                ln.c0.a = ca;
                ln.c1.r = cr;
                ln.c1.g = cg;
                ln.c1.b = cb;
                ln.c1.a = 0;
                math_prim_to_view(s->spark_pos[i][j], w->view, &ln.hdr, &depth);
                gfx_submit(&ln.hdr, ot, 4.0f * depth);
            }
        }
    }
}
