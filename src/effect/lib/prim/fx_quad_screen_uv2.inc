/*
 * Texture coordinates of a quad that samples the screen copy, from the camera-space positions already in the
 * quad: each corner is projected on the 640 x 480 screen (focal length 633; flag 1 stretches its depth by
 * 1 + t first) and mapped to [0, 1] (y flipped). With flag 2 the coordinates are pulled towards their
 * centroid by 1 - t. All are clamped to [0, 1].
 */
static void fx_quad_screen_uv2(FxQuad* q, s32 flags, f32 t)
{
    f32 s0, s1, s2, s3;
    f32 cu, cv;

    if (flags & 1) {
        s0 = 633.0f / -(q->v[0].pos.z + q->v[0].pos.z * t);
        s1 = 633.0f / -(q->v[1].pos.z + q->v[1].pos.z * t);
        s2 = 633.0f / -(q->v[2].pos.z + q->v[2].pos.z * t);
        s3 = 633.0f / -(q->v[3].pos.z + q->v[3].pos.z * t);
    } else {
        s0 = 633.0f / -q->v[0].pos.z;
        s1 = 633.0f / -q->v[1].pos.z;
        s2 = 633.0f / -q->v[2].pos.z;
        s3 = 633.0f / -q->v[3].pos.z;
    }
    q->v[0].uv.u = 0.5f + q->v[0].pos.x * s0 / 640.0f;
    q->v[0].uv.v = 1.0f - (0.5f + q->v[0].pos.y * s0 / 480.0f);
    q->v[1].uv.u = 0.5f + q->v[1].pos.x * s1 / 640.0f;
    q->v[1].uv.v = 1.0f - (0.5f + q->v[1].pos.y * s1 / 480.0f);
    q->v[2].uv.u = 0.5f + q->v[2].pos.x * s2 / 640.0f;
    q->v[2].uv.v = 1.0f - (0.5f + q->v[2].pos.y * s2 / 480.0f);
    q->v[3].uv.u = 0.5f + q->v[3].pos.x * s3 / 640.0f;
    q->v[3].uv.v = 1.0f - (0.5f + q->v[3].pos.y * s3 / 480.0f);
    if (flags & 2) {
        cu = (q->v[3].uv.u + (q->v[2].uv.u + (q->v[0].uv.u + q->v[1].uv.u))) * 0.25f;
        cv = (q->v[3].uv.v + (q->v[2].uv.v + (q->v[0].uv.v + q->v[1].uv.v))) * 0.25f;
        q->v[0].uv.u = cu + t * (q->v[0].uv.u - cu);
        q->v[0].uv.v = cv + t * (q->v[0].uv.v - cv);
        q->v[1].uv.u = cu + t * (q->v[1].uv.u - cu);
        q->v[1].uv.v = cv + t * (q->v[1].uv.v - cv);
        q->v[2].uv.u = cu + t * (q->v[2].uv.u - cu);
        q->v[2].uv.v = cv + t * (q->v[2].uv.v - cv);
        q->v[3].uv.u = cu + t * (q->v[3].uv.u - cu);
        q->v[3].uv.v = cv + t * (q->v[3].uv.v - cv);
    }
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
    }
    if (1.0f < q->v[3].uv.v) {
        q->v[3].uv.v = 1.0f;
    }
}
