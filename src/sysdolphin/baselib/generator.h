// Original decompilation work for this project. See particle.h.
#ifndef SYSDOLPHIN_BASELIB_GENERATOR_H
#define SYSDOLPHIN_BASELIB_GENERATOR_H

#include <Runtime/platform.h>

#include <sysdolphin/baselib/forward.h>

#include <sysdolphin/baselib/cobj.h>

/// Preallocate @a num generators and reset the generator state.
void psInitGenerator(int num);

/// Create a generator from command list @a id of @a bank on link @a linkNo.
HSD_Generator* psAddGenerator(s32 linkNo, s32 bank, s32 id);

/// psAddGenerator, then attach the generator to @a jobj (HSD_JObjSetDPtclCallback
/// signature).
HSD_Generator* psAddGeneratorJObj(s32 linkNo, s32 bank, s32 id, HSD_JObj* jobj);

/// psAddGeneratorJObj that also records the generator in the tracked list
/// (HSD_JObjSetSPtclCallback signature).
HSD_Generator* psAddGeneratorJObjTracked(s32 linkNo, s32 bank, s32 id,
                                         HSD_JObj* jobj);

/// Replace the camera the particle system uses.
void psSetCamera(HSD_CObj* cobj);

/// Not linked in this game (see generator.c).
f32 psGeneratorEmit(HSD_Generator* gen);

#endif
