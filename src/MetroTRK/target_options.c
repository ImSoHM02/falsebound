// MetroTRK serial I/O option. Written for this game (not in doldecomp/melee).
#include "target_options.h"

static u8 gUseSerialIO;

// -inline deferred emits functions in reverse source order.
void SetUseSerialIO(u8 enabled)
{
    gUseSerialIO = enabled;
}

u8 GetUseSerialIO(void)
{
    return gUseSerialIO;
}
