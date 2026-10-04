// Original decompilation work for this project. See particle.h.
#ifndef SYSDOLPHIN_BASELIB_PSAPPSRT_H
#define SYSDOLPHIN_BASELIB_PSAPPSRT_H

#include <Runtime/platform.h>

#include <sysdolphin/baselib/forward.h>

/// Preallocate @a num appSRT records of @a size bytes each. Returns how many
/// were allocated.
int psInitAppSRT(int num, int size);

/// Give @a gp a fresh appSRT (translate/rotate/scale record) with the given
/// status.
HSD_psAppSRT* psAddGeneratorAppSRT_begin(HSD_Generator* gp, s32 status);

/// Preallocate @a num particles and clear the particle list heads.
int psInitParticleAlloc(int num);

#endif
