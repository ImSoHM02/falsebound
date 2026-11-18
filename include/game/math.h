/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Geometry helpers (src/game/math.c, 0x800A1FB8-0x800A2BA8). They cover intersection
 * and plane tests, the "view space" transforms the 3D effect code uses to place
 * things on the HUD, Euler-angle matrices and the pitch/yaw of a direction.
 * Angles are radians. A NULL view matrix means the current camera's view
 * matrix (cam_get_view_mtx_ptr).
 */
#ifndef GAME_MATH_H
#define GAME_MATH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/gxstate.h>

/*
 * Plane n . p + d = 0 with an un-normalised normal. math_plane_from_points fills it from
 * three points, so len is |n|. Every distance has to be divided by it.
 */
typedef struct GamePlane {
    /* 0x00 */ Vec normal;
    /* 0x0C */ f32 d;
    /* 0x10 */ f32 len; /* |normal| */
} GamePlane;            /* size 0x14 */

/* Intersection of the line a -> b with the plane (does not clamp to the segment); 0 when it is parallel to the
   plane. */
s32 math_plane_intersect_line(GamePlane* plane, Vec* a, Vec* b, Vec* out);
/* Signed distance of p from the plane; 0.0 when the plane is degenerate (len < 1e-6). */
f32 math_plane_distance(GamePlane* plane, Vec* p);
/* Plane through three points. */
void math_plane_from_points(Vec* a, Vec* b, Vec* c, GamePlane* out);
/* 2D intersection of the segments p0 -> p1 and q0 -> q1 (x and y only); 0 when parallel or when the point lies outside
   either segment. */
s32 math_segment_intersect_2d(Vec2* p0, Vec2* p1, Vec2* q0, Vec2* q1, Vec2* out);
/* Centroid of count points (out is zeroed first); 0 when count is 0. */
s32 math_centroid(s32 count, Vec* points, Vec* out);
/* Depth of v in view space (-z of the transformed point); view NULL = current camera. */
f32 math_view_depth(MtxPtr view, Vec* v);
/* out = the camera-space point (x, y, z) in world space (current camera's inverse view matrix); 0 when out is NULL. */
s32 math_cam_to_world(Vec* out, f32 x, f32 y, f32 z);
/* The same for a point (x, y) on the image plane, z = -633 (the focal length of a 640 x 480 screen, see
   cam_get_focal_length). */
s32 math_image_plane_to_world(Vec* out, f32 x, f32 y);
/*
 * Takes count_m1 + 1 vertices from src through view and writes them over the
 * position slots of prim. The data area is walked with the vtx_prog nibbles:
 * 0xB skips a colour, 0xD a uv pair, 0x9 consumes one src vertex. Returns
 * whether the average depth is at least 0.1; *depth (optional) gets it.
 */
s32 math_prim_to_view(Vec* src, MtxPtr view, GfxPrim* prim, f32* depth);
/* *view_pos = pos * view, *depth = -view_pos->z (both optional); 1 when depth >= 0.1. */
s32 math_world_to_view(Vec* pos, MtxPtr view, Vec* view_pos, f32* depth);
/* out = scale (or identity) followed by the rotation rot, then the translation trans; each of the three is optional. */
void math_build_srt(Mtx out, Vec* scale, Vec* rot, Vec* trans);
/* m = translate(t) * m. */
void math_mtx_translate_apply(Mtx m, Vec* t);
/* m = translate(t). */
void math_mtx_translate(Mtx m, Vec* t);
/* m = Rz(rot.z) * Ry(rot.y) * Rx(rot.x), no translation. */
void math_mtx_euler(Mtx m, Vec* rot);
/* m = scale(s) * m. */
void math_mtx_scale_apply(Mtx m, Vec* s);
/* m = scale(s). */
void math_mtx_scale(Mtx m, Vec* s);
/* Rotation matrix that looks along dir (math_dir_to_euler then math_mtx_euler). */
void math_mtx_look_dir(Vec* dir, Mtx out);
/* out = (pitch, yaw, 0) of the direction dir. */
void math_dir_to_euler(Vec* dir, Vec* out);
/* atan2f(y, x) with the x == 0 case handled (+-pi/2). */
f32 math_atan2(f32 y, f32 x);

#endif /* GAME_MATH_H */
