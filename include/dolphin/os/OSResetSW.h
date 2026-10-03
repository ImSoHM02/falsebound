// Adapted from doldecomp/melee libs/dolphin/include/dolphin/os/OSResetSW.h @ 3a2a8c0
#ifndef _DOLPHIN_OSRESETSW_H_
#define _DOLPHIN_OSRESETSW_H_

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*OSResetCallback)(void);

OSResetCallback OSSetResetCallback(OSResetCallback callback);
BOOL OSGetResetSwitchState();
BOOL OSGetResetButtonState(void);

#ifdef __cplusplus
}
#endif

#endif
