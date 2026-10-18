#include <dolphin/pad.h>
#include <game/pad.h>
#include <sysdolphin/baselib/controller.h>

u8 game_pad_get_analog(s32 port, s32 kind)
{
    if (port < 0 || port >= 4) {
        return 0;
    }
    switch (kind) {
    case 0:
        return game_pad_analog_a(port);
    case 1:
        return game_pad_analog_b(port);
    case 2:
        return game_pad_analog_l(port);
    case 3:
        return game_pad_analog_r(port);
    default:
        return 0;
    }
}

u8 game_pad_analog_r(u8 port)
{
    return HSD_PadCopyStatus[port].analogR;
}

u8 game_pad_analog_l(u8 port)
{
    return HSD_PadCopyStatus[port].analogL;
}

u8 game_pad_analog_b(u8 port)
{
    return HSD_PadCopyStatus[port].analogB;
}

u8 game_pad_analog_a(u8 port)
{
    return HSD_PadCopyStatus[port].analogA;
}

s8 game_pad_get_stick(s32 port, s32 kind)
{
    if (port < 0 || port >= 4) {
        return 0;
    }
    switch (kind) {
    case 0:
        return game_pad_stick_x(port);
    case 1:
        return game_pad_stick_y(port);
    case 2:
        return game_pad_substick_x(port);
    case 3:
        return game_pad_substick_y(port);
    default:
        return 0;
    }
}

u8 game_pad_substick_y(u8 port)
{
    return HSD_PadCopyStatus[port].subStickY;
}

u8 game_pad_substick_x(u8 port)
{
    return HSD_PadCopyStatus[port].subStickX;
}

u8 game_pad_stick_y(u8 port)
{
    return HSD_PadCopyStatus[port].stickY;
}

u8 game_pad_stick_x(u8 port)
{
    return HSD_PadCopyStatus[port].stickX;
}

u32 game_pad_query_ports(u32 port_mask, s32 kind, u32 bits)
{
    u32 result = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (port_mask & (1 << i)) {
            result |= game_pad_query(i, kind, bits);
        }
    }
    return result;
}

u32 game_pad_query(s32 port, s32 kind, u32 bits)
{
    if (port < 0 || port >= 4) {
        return 0;
    }
    switch (kind) {
    case 0:
        return bits & game_pad_held(port);
    case 1:
        return bits & game_pad_trigger(port);
    case 2:
        return bits & game_pad_repeat(port);
    case 3:
        return bits & game_pad_released(port);
    default:
        return 0;
    }
}

u32 game_pad_released(u8 port)
{
    return HSD_PadCopyStatus[port].release;
}

u32 game_pad_repeat(u8 port)
{
    return HSD_PadCopyStatus[port].repeat;
}

u32 game_pad_trigger(u8 port)
{
    return HSD_PadCopyStatus[port].trigger;
}

u32 game_pad_held(u8 port)
{
    return HSD_PadCopyStatus[port].button;
}

int game_pad_set_stick_mode(s32 mode)
{
    GamePadState* pad = &game_pad;

    if (mode < 0 || mode >= 3) {
        return 0;
    }
    pad->stick_mode = mode;
    return 1;
}

void game_pad_adjust_sticks(void)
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

s32 game_pad_update(void)
{
    HSD_PadRenewStatus();
    game_pad_adjust_sticks();
    return HSD_PadGetResetSwitch();
}

void game_pad_set_repeat(s32 start, s32 interval)
{
    game_pad_set_repeat_raw(start, interval);
}

void game_pad_set_repeat_raw(s32 start, s32 interval)
{
    HSD_PadLibData.repeat_start = start;
    HSD_PadLibData.repeat_interval = interval;
}

void game_pad_init(void)
{
    HSD_PadInit(5, game_pad.queue, 0, NULL);
    game_pad_set_repeat(10, 2);
    game_pad_set_stick_mode(2);
}

GamePadState game_pad;
