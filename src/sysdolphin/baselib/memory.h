// Adapted from doldecomp/melee src/sysdolphin/baselib/memory.h @ 3a2a8c0
#ifndef _memory_h_
#define _memory_h_

#include <Runtime/platform.h>

void HSD_Free(void* ptr);
void* HSD_MemAlloc(ssize_t size);

#endif
