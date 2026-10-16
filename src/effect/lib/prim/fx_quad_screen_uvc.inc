/*
 * fx_quad_screen_uv with a fifth point (z034, z163, z181): the centre c is projected too, its screen coordinates are
 * returned through cu_out / cv_out and c itself is replaced by its projection on the screen plane (z = -633).
 */
static void fx_quad_screen_uvc(FxQuad* q, Vec* p, Vec* c, f32* cu_out, f32* cv_out, f32 t)
{
    f32 s0, s1, s2, s3, sc;
    f32 cu, cv;

    s0 = 633.0f / -p[0].z;
    s1 = 633.0f / -p[1].z;
    s2 = 633.0f / -p[2].z;
    s3 = 633.0f / -p[3].z;
    sc = 633.0f / -c->z;
    q->v[0].uv.u = 0.5f + p[0].x * s0 / 640.0f;
    q->v[0].uv.v = 1.0f - (0.5f + p[0].y * s0 / 480.0f);
    q->v[1].uv.u = 0.5f + p[1].x * s1 / 640.0f;
    q->v[1].uv.v = 1.0f - (0.5f + p[1].y * s1 / 480.0f);
    q->v[2].uv.u = 0.5f + p[2].x * s2 / 640.0f;
    q->v[2].uv.v = 1.0f - (0.5f + p[2].y * s2 / 480.0f);
    q->v[3].uv.u = 0.5f + p[3].x * s3 / 640.0f;
    q->v[3].uv.v = 1.0f - (0.5f + p[3].y * s3 / 480.0f);
    *cu_out = 0.5f + c->x * sc / 640.0f;
    *cv_out = 1.0f - (0.5f + c->y * sc / 480.0f);
    c->x = c->x * sc;
    c->y = c->y * sc;
    c->z = -633.0f;
    cu = (q->v[3].uv.u + (q->v[2].uv.u + (q->v[0].uv.u + q->v[1].uv.u))) / 4.0f;
    cv = (q->v[3].uv.v + (q->v[2].uv.v + (q->v[0].uv.v + q->v[1].uv.v))) / 4.0f;
    q->v[0].uv.u = cu + t * (q->v[0].uv.u - cu);
    q->v[0].uv.v = cv + t * (q->v[0].uv.v - cv);
    q->v[1].uv.u = cu + t * (q->v[1].uv.u - cu);
    q->v[1].uv.v = cv + t * (q->v[1].uv.v - cv);
    q->v[2].uv.u = cu + t * (q->v[2].uv.u - cu);
    q->v[2].uv.v = cv + t * (q->v[2].uv.v - cv);
    q->v[3].uv.u = cu + t * (q->v[3].uv.u - cu);
    q->v[3].uv.v = cv + t * (q->v[3].uv.v - cv);
    q->v[0].pos.x = p[0].x;
    q->v[0].pos.y = p[0].y;
    q->v[0].pos.z = p[0].z;
    q->v[1].pos.x = p[1].x;
    q->v[1].pos.y = p[1].y;
    q->v[1].pos.z = p[1].z;
    q->v[2].pos.x = p[2].x;
    q->v[2].pos.y = p[2].y;
    q->v[2].pos.z = p[2].z;
    q->v[3].pos.x = p[3].x;
    q->v[3].pos.y = p[3].y;
    q->v[3].pos.z = p[3].z;
    if (q->v[0].uv.u < 0.0f) {
        q->v[0].uv.u = 0.0f;
    } else if (1.0f < q->v[0].uv.u) {
        q->v[0].uv.u = 1.0f;
    }
    if (q->v[1].uv.u < 0.0f) {
        q->v[1].uv.u = 0.0f;
    } else if (1.0f < q->v[1].uv.u) {
        q->v[1].uv.u = 1.0f;
    }
    if (q->v[2].uv.u < 0.0f) {
        q->v[2].uv.u = 0.0f;
    } else if (1.0f < q->v[2].uv.u) {
        q->v[2].uv.u = 1.0f;
    }
    if (q->v[3].uv.u < 0.0f) {
        q->v[3].uv.u = 0.0f;
    } else if (1.0f < q->v[3].uv.u) {
        q->v[3].uv.u = 1.0f;
    }
    if (q->v[0].uv.v < 0.0f) {
        q->v[0].uv.v = 0.0f;
    } else if (1.0f < q->v[0].uv.v) {
        q->v[0].uv.v = 1.0f;
    }
    if (q->v[1].uv.v < 0.0f) {
        q->v[1].uv.v = 0.0f;
    } else if (1.0f < q->v[1].uv.v) {
        q->v[1].uv.v = 1.0f;
    }
    if (q->v[2].uv.v < 0.0f) {
        q->v[2].uv.v = 0.0f;
    } else if (1.0f < q->v[2].uv.v) {
        q->v[2].uv.v = 1.0f;
    }
    if (q->v[3].uv.v < 0.0f) {
        q->v[3].uv.v = 0.0f;
        return;
    }
    if (1.0f < q->v[3].uv.v) {
        q->v[3].uv.v = 1.0f;
    }
}
