// Adapted from doldecomp/melee src/MetroTRK/mainloop.h @ 3a2a8c0
#ifndef _METROTRK_MAINLOOP_H
#define _METROTRK_MAINLOOP_H

#include <MetroTRK/nubevent.h>

void TRKHandleRequestEvent(NubEvent*);
void TRKHandleSupportEvent(NubEvent* ev);
void TRKIdle(void);
void TRKNubMainLoop(void);

#endif
