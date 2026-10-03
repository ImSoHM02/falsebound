// Metrowerks CW runtime: default heap setup for GameCube. Written for this
// game's runtime revision (not in doldecomp/melee).
#include <dolphin/os.h>

extern volatile OSHeapHandle __OSCurrHeap;

static void InitDefaultHeap(void)
{
    void* arenaLo;
    void* arenaHi;
    OSHeapHandle heap;

    OSReport("GCN_Mem_Alloc.c : InitDefaultHeap. No Heap Available\n");
    OSReport("Metrowerks CW runtime library initializing default heap\n");

    arenaLo = OSGetArenaLo();
    arenaHi = OSGetArenaHi();

    arenaLo = OSInitAlloc(arenaLo, arenaHi, 1);
    OSSetArenaLo(arenaLo);

    arenaLo = (void*) (((u32) arenaLo + 31) & ~31);
    arenaHi = (void*) ((u32) arenaHi & ~31);

    heap = OSCreateHeap(arenaLo, arenaHi);
    OSSetCurrentHeap(heap);
    OSSetArenaLo(arenaLo = arenaHi);
}

void __sys_free(void* ptr)
{
    if (__OSCurrHeap == -1) {
        InitDefaultHeap();
    }

    OSFreeToHeap(__OSCurrHeap, ptr);
}
