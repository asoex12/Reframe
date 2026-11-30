#ifndef MJ360_CONTROLLER_MAP_H
#define MJ360_CONTROLLER_MAP_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Xbox 360 / xSDK XINPUT-compatible INPUT_GAMEPAD button masks. */
enum {
    MJ360_PAD_DPAD_UP       = 0x0001,
    MJ360_PAD_DPAD_DOWN     = 0x0002,
    MJ360_PAD_DPAD_LEFT     = 0x0004,
    MJ360_PAD_DPAD_RIGHT    = 0x0008,
    MJ360_PAD_START         = 0x0010,
    MJ360_PAD_BACK          = 0x0020,
    MJ360_PAD_LEFT_THUMB    = 0x0040,
    MJ360_PAD_RIGHT_THUMB   = 0x0080,
    MJ360_PAD_LEFT_SHOULDER = 0x0100,
    MJ360_PAD_RIGHT_SHOULDER= 0x0200,
    MJ360_PAD_A             = 0x1000,
    MJ360_PAD_B             = 0x2000,
    MJ360_PAD_X             = 0x4000,
    MJ360_PAD_Y             = 0x8000,
};

/* Stable PSP-side logical buttons. Values are internal to Majong, not SDL codes. */
enum {
    MJ360_PSP_UP       = 1u << 0,
    MJ360_PSP_DOWN     = 1u << 1,
    MJ360_PSP_LEFT     = 1u << 2,
    MJ360_PSP_RIGHT    = 1u << 3,
    MJ360_PSP_START    = 1u << 4,
    MJ360_PSP_SELECT   = 1u << 5,
    MJ360_PSP_L         = 1u << 6,
    MJ360_PSP_R         = 1u << 7,
    MJ360_PSP_CROSS     = 1u << 8,
    MJ360_PSP_CIRCLE    = 1u << 9,
    MJ360_PSP_SQUARE    = 1u << 10,
    MJ360_PSP_TRIANGLE  = 1u << 11,
};

typedef struct {
    bool connected;
    uint16_t buttons;
    uint8_t left_trigger;
    uint8_t right_trigger;
    int16_t left_x;
    int16_t left_y;
    int16_t right_x;
    int16_t right_y;
} Mj360XboxPad;

typedef struct {
    uint16_t buttons;
    /* Normalized to [-1.0, +1.0]. Positive Y means up. */
    float analog_x;
    float analog_y;
} Mj360PspInput;

typedef struct {
    int16_t left_stick_deadzone;
    int16_t right_stick_deadzone;
    float right_stick_dpad_threshold;
    uint8_t trigger_threshold;
    bool right_stick_to_dpad;
    bool invert_analog_y;
    bool triggers_as_shoulders;
} Mj360ControllerConfig;

/* Defaults: XInput-like deadzones, right stick as PSP D-pad/camera, Y not inverted. */
Mj360ControllerConfig mj360_controller_default_config(void);
Mj360PspInput mj360_map_controller(const Mj360XboxPad *pad, const Mj360ControllerConfig *config);

#ifdef __cplusplus
}
#endif
#endif
