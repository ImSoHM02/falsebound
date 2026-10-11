/*
 * The texture atlas table of the sprites, strips and motes (FxAtlas, fxlib.h). A file-scope static const is emitted into .rodata
 * whether or not anything reads it, so only the bodies that copy it include this file (guarded: once per module).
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
#endif
