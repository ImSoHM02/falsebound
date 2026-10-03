// Adapted from doldecomp/melee libs/dolphin/src/dolphin/pad/__pad.h @ 3a2a8c0
#ifndef _DOLPHIN_PAD_INTERNAL_H_
#define _DOLPHIN_PAD_INTERNAL_H_

typedef void (*PADCallback)(void);

static PADCallback PADSetSamplingCallback(PADCallback);
void SIRefreshSamplingRate(void);
int SIIsChanBusy(int);

#endif
