// MetroTRK serial I/O option. Written for this game (not in doldecomp/melee).
#include "target_options.h"

static u8 gUseSerialIO;

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
void SetUseSerialIO(u8 enabled)
{
    gUseSerialIO = enabled;
}

u8 GetUseSerialIO(void)
{
    return gUseSerialIO;
}
