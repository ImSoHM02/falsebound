/* Patched from fx_init_tex23: same layout, other start values. */
/*
 * Loads image 23 of asset group 4 for an effect and sets the state fields
 * that go with it (a table of angles 0x1000 .. 0x4000, a colour, zeros).
 * Returns 5 (finished) if the image is not available, else 0.
 */
static s32 fx_init_tex23_p1(void* unused, s32 unused2, FxTexInit* s)
{
    s32 r;

    s->tex = (GameTexBuf*)fn_8008FC84(4, 0, 0x17);
    s->v1c = 0;
    s->v18 = 0;
    s->f30 = 80.0f;
    s->ang[0] = 0x1000;
    s->v4c = 0;
    s->ang[1] = 0x2000;
    s->v50 = 0;
    s->ang[2] = 0x3000;
    s->v54 = 0;
    s->ang[3] = 0x4000;
    s->v58 = 0;
    s->color.r = 0x40;
    s->color.g = 0x60;
    s->color.b = 0xFF;
    s->color.a = 0x20;
    s->v44 = 0;
    r = 5;
    if (s->tex != NULL) {
        r = 0;
    }
    return r;
}
