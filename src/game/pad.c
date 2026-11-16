#include <dolphin/pad.h>
#include <game/pad.h>
#include <sysdolphin/baselib/controller.h>

/* Analog value of a port by kind: 0 A, 1 B, 2 L, 3 R. */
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

/* Analog R trigger of a port. */
u8 game_pad_analog_r(u8 port)
{
    return HSD_PadCopyStatus[port].analogR;
}

/* Analog L trigger. */
u8 game_pad_analog_l(u8 port)
{
    return HSD_PadCopyStatus[port].analogL;
}

/* Analog B button. */
u8 game_pad_analog_b(u8 port)
{
    return HSD_PadCopyStatus[port].analogB;
}

/* Analog A button. */
u8 game_pad_analog_a(u8 port)
{
    return HSD_PadCopyStatus[port].analogA;
}

/* Stick value of a port by kind: 0 main stick x, 1 main stick y, 2 C-stick x, 3 C-stick y. */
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

/* C-stick y of a port. */
u8 game_pad_substick_y(u8 port)
{
    return HSD_PadCopyStatus[port].subStickY;
}

/* C-stick x. */
u8 game_pad_substick_x(u8 port)
{
    return HSD_PadCopyStatus[port].subStickX;
}

/* Main stick y. */
u8 game_pad_stick_y(u8 port)
{
    return HSD_PadCopyStatus[port].stickY;
}

/* Main stick x. */
u8 game_pad_stick_x(u8 port)
{
    return HSD_PadCopyStatus[port].stickX;
}

/* OR of game_pad_query over the ports set in port_mask. */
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

/* The buttons among `bits` of a port by kind: 0 held, 1 newly pressed, 2 repeat, 3 released. */
u32 game_pad_query(s32 port, s32 kind, u32 bits)
{
    if (port < 0 || port >= 4) {
        return 0;
    }
    switch (kind) {
    case PAD_Q_HELD:
        return bits & game_pad_held(port);
    case PAD_Q_TRIGGER:
        return bits & game_pad_trigger(port);
    case PAD_Q_REPEAT:
        return bits & game_pad_repeat(port);
    case PAD_Q_RELEASE:
        return bits & game_pad_released(port);
    default:
        return 0;
    }
}

/* Buttons released this frame. */
u32 game_pad_released(u8 port)
{
    return HSD_PadCopyStatus[port].release;
}

/* Buttons repeating this frame. */
u32 game_pad_repeat(u8 port)
{
    return HSD_PadCopyStatus[port].repeat;
}

/* Buttons newly pressed this frame. */
u32 game_pad_trigger(u8 port)
{
    return HSD_PadCopyStatus[port].trigger;
}

/* Buttons held. */
u32 game_pad_held(u8 port)
{
    return HSD_PadCopyStatus[port].button;
}

/* Sets the stick mode (0 raw, 1 clamped and pushed outwards, 2 clamped). Returns 0 when out of range. */
int game_pad_set_stick_mode(s32 mode)
{
    GamePadState* pad = &game_pad;

    if (mode < 0 || mode >= 3) {
        return 0;
    }
    pad->stick_mode = mode;
    return 1;
}

/* Clamps the sticks and triggers of all four ports with PADClamp; mode 1 then pushes them away from the centre. */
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

/* Per-frame pad update. Returns the reset switch state. */
s32 game_pad_update(void)
{
    HSD_PadRenewStatus();
    game_pad_adjust_sticks();
    return HSD_PadGetResetSwitch();
}

/* Sets the button repeat delay and interval in frames. */
void game_pad_set_repeat(s32 start, s32 interval)
{
    game_pad_set_repeat_raw(start, interval);
}

/* Stores the button repeat delay and interval. */
void game_pad_set_repeat_raw(s32 start, s32 interval)
{
    HSD_PadLibData.repeat_start = start;
    HSD_PadLibData.repeat_interval = interval;
}

/* Pad init: five-frame queue, repeat after 10 frames every 2, clamped sticks. */
void game_pad_init(void)
{
    HSD_PadInit(5, game_pad.queue, 0, NULL);
    game_pad_set_repeat(10, 2);
    game_pad_set_stick_mode(2);
}

GamePadState game_pad;
