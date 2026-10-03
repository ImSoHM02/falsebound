// Adapted from doldecomp/melee src/MetroTRK/nubinit.h @ 3a2a8c0
#ifndef GALE01_326AD8
#define GALE01_326AD8

#include <Runtime/platform.h>

#include <MetroTRK/dserror.h>

DSError TRKInitializeNub(void);
DSError TRKTerminateNub(void);
void TRKNubWelcome(void);
DSError TRKInitializeEndian(void);

extern bool gTRKBigEndian;

#endif
