/*
 * The texture atlas table of the sprites, strips and motes (FxAtlas, fxlib.h). A file-scope static const is emitted
 * into .rodata whether or not anything reads it, so only the bodies that copy it include this file (guarded: once per
 * module).
 */
#ifndef FXLIB_ATLAS_TBL
#define FXLIB_ATLAS_TBL
static const FxAtlas fx_atlas_tbl = { {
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
} };

/*
 * The texture coordinates of a quad's four corners from an atlas cell c = {u0, u1, v0, v1}: (u0, v0), (u1, v0),
 * (u1, v1), (u0, v1). Inlined into the steps that draw atlas sprites. The zero initialisers of the four corner
 * locals are templates, created where the helper is parsed, so they follow the atlas at the head of .rodata
 * (the 78-byte quad's at 0xF0, the one-colour quad's at 0x110).
 */
static inline void fx_cell_uv78(FxQuad78* q, s32 cell)
{
    FxAtlas atlas = fx_atlas_tbl;
    f32* c = atlas.c[cell];
    GfxUV t0 = { 0.0f, 0.0f };
    GfxUV t1 = { 0.0f, 0.0f };
    GfxUV t2 = { 0.0f, 0.0f };
    GfxUV t3 = { 0.0f, 0.0f };
    f32 v1, v0, u1, u0;

    u0 = c[0];
    u1 = c[1];
    v0 = c[2];
    v1 = c[3];
    t0.u = u0;
    t0.v = v0;
    t1.u = u1;
    t1.v = v0;
    t2.u = u1;
    t2.v = v1;
    t3.u = u0;
    t3.v = v1;
    q->v[0].uv = t0;
    q->v[1].uv = t1;
    q->v[2].uv = t2;
    q->v[3].uv = t3;
}
static inline void fx_cell_uv1c(FxQuad1C* q, s32 cell)
{
    FxAtlas atlas = fx_atlas_tbl;
    f32* c = atlas.c[cell];
    GfxUV t0 = { 0.0f, 0.0f };
    GfxUV t1 = { 0.0f, 0.0f };
    GfxUV t2 = { 0.0f, 0.0f };
    GfxUV t3 = { 0.0f, 0.0f };
    f32 v1, v0, u1, u0;

    u0 = c[0];
    u1 = c[1];
    v0 = c[2];
    v1 = c[3];
    t0.u = u0;
    t0.v = v0;
    t1.u = u1;
    t1.v = v0;
    t2.u = u1;
    t2.v = v1;
    t3.u = u0;
    t3.v = v1;
    q->v[0].uv = t0;
    q->v[1].uv = t1;
    q->v[2].uv = t2;
    q->v[3].uv = t3;
}
#endif
