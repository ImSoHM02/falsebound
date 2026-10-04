#include <dolphin/pad.h>
#include <game/pad.h>
#include <sysdolphin/baselib/controller.h>

u8 fn_80092A08(s32 port, s32 kind)
{
    if (port < 0 || port >= 4) {
        return 0;
    }
    switch (kind) {
    case 0:
        return fn_80092AEC(port);
    case 1:
        return fn_80092AD0(port);
    case 2:
        return fn_80092AB4(port);
    case 3:
        return fn_80092A98(port);
    default:
        return 0;
    }
}

u8 fn_80092A98(u8 port)
{
    return HSD_PadCopyStatus[port].analogR;
}

u8 fn_80092AB4(u8 port)
{
    return HSD_PadCopyStatus[port].analogL;
}

u8 fn_80092AD0(u8 port)
{
    return HSD_PadCopyStatus[port].analogB;
}

u8 fn_80092AEC(u8 port)
{
    return HSD_PadCopyStatus[port].analogA;
}

s8 fn_80092B08(s32 port, s32 kind)
{
    if (port < 0 || port >= 4) {
        return 0;
    }
    switch (kind) {
    case 0:
        return fn_80092BFC(port);
    case 1:
        return fn_80092BE0(port);
    case 2:
        return fn_80092BC4(port);
    case 3:
        return fn_80092BA8(port);
    default:
        return 0;
    }
}

u8 fn_80092BA8(u8 port)
{
    return HSD_PadCopyStatus[port].subStickY;
}

u8 fn_80092BC4(u8 port)
{
    return HSD_PadCopyStatus[port].subStickX;
}

u8 fn_80092BE0(u8 port)
{
    return HSD_PadCopyStatus[port].stickY;
}

u8 fn_80092BFC(u8 port)
{
    return HSD_PadCopyStatus[port].stickX;
}

u32 fn_80092C18(u32 port_mask, s32 kind, u32 bits)
{
    u32 result = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (port_mask & (1 << i)) {
            result |= fn_80092C84(i, kind, bits);
        }
    }
    return result;
}

u32 fn_80092C84(s32 port, s32 kind, u32 bits)
{
    if (port < 0 || port >= 4) {
        return 0;
    }
    switch (kind) {
    case 0:
        return bits & fn_80092D84(port);
    case 1:
        return bits & fn_80092D68(port);
    case 2:
        return bits & fn_80092D4C(port);
    case 3:
        return bits & fn_80092D30(port);
    default:
        return 0;
    }
}

u32 fn_80092D30(u8 port)
{
    return HSD_PadCopyStatus[port].release;
}

u32 fn_80092D4C(u8 port)
{
    return HSD_PadCopyStatus[port].repeat;
}

u32 fn_80092D68(u8 port)
{
    return HSD_PadCopyStatus[port].trigger;
}

u32 fn_80092D84(u8 port)
{
    return HSD_PadCopyStatus[port].button;
}

int fn_80092D9C(s32 mode)
{
    GamePadState* pad = &game_pad;

    if (mode < 0 || mode >= 3) {
        return 0;
    }
    pad->stick_mode = mode;
    return 1;
}

void fn_80092DC8(void)
{
    PADStatus status;
    GamePadState* pad = &game_pad;
    HSD_PadStatus* p = HSD_PadCopyStatus;
    int i;

    if (pad->stick_mode != 0) {
        for (i = 0; i < 4; i++, p++) {
            status.button = 0;
            status.stickX = p->stickX;
            status.stickY = p->stickY;
            status.substickX = p->subStickX;
            status.substickY = p->subStickY;
            status.triggerLeft = p->analogL;
            status.triggerRight = p->analogR;
            status.analogA = p->analogA;
            status.analogB = p->analogB;
            status.err = 0;
            PADClamp(&status);
            if (pad->stick_mode == 1) {
                if (status.stickX > 0) {
                    status.stickX += 15;
                }
                if (status.stickX < 0) {
                    status.stickX -= 15;
                }
                if (status.stickY > 0) {
                    status.stickY += 15;
                }
                if (status.stickY < 0) {
                    status.stickY -= 15;
                }
                if (status.substickX > 0) {
                    status.substickX += 15;
                }
                if (status.substickX < 0) {
                    status.substickX -= 15;
                }
                if (status.substickY > 0) {
                    status.substickY += 15;
                }
                if (status.substickY < 0) {
                    status.substickY -= 15;
                }
                if (status.triggerLeft != 0) {
                    status.triggerLeft += 30;
                }
                if (status.triggerRight != 0) {
                    status.triggerRight += 30;
                }
                if (status.analogA != 0) {
                    status.analogA += 30;
                }
                if (status.analogB != 0) {
                    status.analogB += 30;
                }
            }
            p->stickX = status.stickX;
            p->stickY = status.stickY;
            p->subStickX = status.substickX;
            p->subStickY = status.substickY;
            p->analogL = status.triggerLeft;
            p->analogR = status.triggerRight;
            p->analogA = status.analogA;
            p->analogB = status.analogB;
        }
    }
}

s32 fn_80092FC0(void)
{
    HSD_PadRenewStatus();
    fn_80092DC8();
    return HSD_PadGetResetSwitch();
}

void fn_80092FE8(s32 start, s32 interval)
{
    fn_80093008(start, interval);
}

void fn_80093008(s32 start, s32 interval)
{
    HSD_PadLibData.repeat_start = start;
    HSD_PadLibData.repeat_interval = interval;
}

void fn_8009301C(void)
{
    HSD_PadInit(5, game_pad.queue, 0, NULL);
    fn_80092FE8(10, 2);
    fn_80092D9C(2);
}

GamePadState game_pad;
