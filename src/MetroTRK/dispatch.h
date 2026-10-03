// Adapted from doldecomp/melee src/MetroTRK/dispatch.h @ 3a2a8c0
#ifndef _METROTRK_DISPATCH_H
#define _METROTRK_DISPATCH_H

#include <MetroTRK/dserror.h>
#include <MetroTRK/msgbuf.h>

/* 3276A8 */ DSError TRKInitializeDispatcher(void);
/* 3276BC */ DSError TRKDispatchMessage(MessageBuffer* buf);

#endif
