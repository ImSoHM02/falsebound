/*
 * Stand-in (fakematch class, docs/hard-functions.md, ruled 2026-10-27) for the literals of a stripped screen-quad body
 * of z042: its pool holds the run 320 -320 240 -240 8 between fx_z042_drop_rings_draw's 0.0078125 and fx_vz069_water_place_z042's -600, and no
 * instruction loads the 320.0f or the -240.0f (fx_z042_wall_place reuses the others). These are the screen-quad family values
 * (half the 640 x 480 screen), in a corner order no known library body uses (lanes SL123, SL125 searched every target
 * module and library .inc). Nothing calls this function; the linker drops it.
 */
static void fx_z042_quad_dead(f32* k)
{
    k[0] = 320.0f;
    k[1] = -320.0f;
    k[2] = 240.0f;
    k[3] = -240.0f;
    k[4] = 8.0f;
}
