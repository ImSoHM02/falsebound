// Adapted from doldecomp/melee src/MetroTRK/flush_cache.h @ 3a2a8c0
#ifndef _METROTRK_FLUSH_CACHE_H
#define _METROTRK_FLUSH_CACHE_H

#include <Runtime/platform.h>

ASM void TRK_flush_cache(u32 addr, u32 length);

#endif
