#include "mj360/controller_map.h"

#include <stdio.h>
#include <string.h>

static int checks;
static int failures;

static void check(int condition, const char *name) {
    ++checks;
    if (!condition) {
        ++failures;
        fprintf(stderr, "FAIL: %s\n", name);
    }
}

static int has(const Mj360PspInput *input, uint16_t bit) {
    return (input->buttons & bit) != 0;
}

static int close_to(float a, float b) {
    float difference = a - b;
    if (difference < 0.0f)
        difference = -difference;
    return difference < 0.015f;
}

int main(void) {
    Mj360ControllerConfig config = mj360_controller_default_config();
    Mj360XboxPad pad;
    memset(&pad, 0, sizeof pad);

    Mj360PspInput out = mj360_map_controller(&pad, &config);
    check(out.buttons == 0 && close_to(out.analog_x, 0.0f) && close_to(out.analog_y, 0.0f),
        "disconnected controller produces neutral PSP input");

    pad.connected = true;
    pad.buttons = MJ360_PAD_A | MJ360_PAD_B | MJ360_PAD_X | MJ360_PAD_Y;
    out = mj360_map_controller(&pad, &config);
    check(has(&out, MJ360_PSP_CROSS), "Xbox A maps to PSP Cross");
    check(has(&out, MJ360_PSP_CIRCLE), "Xbox B maps to PSP Circle");
    check(has(&out, MJ360_PSP_SQUARE), "Xbox X maps to PSP Square");
    check(has(&out, MJ360_PSP_TRIANGLE), "Xbox Y maps to PSP Triangle");

    pad.buttons = MJ360_PAD_START | MJ360_PAD_BACK | MJ360_PAD_LEFT_SHOULDER | MJ360_PAD_RIGHT_SHOULDER;
    out = mj360_map_controller(&pad, &config);
    check(has(&out, MJ360_PSP_START), "Start maps to PSP Start");
    check(has(&out, MJ360_PSP_SELECT), "Back maps to PSP Select");
    check(has(&out, MJ360_PSP_L), "LB maps to PSP L");
    check(has(&out, MJ360_PSP_R), "RB maps to PSP R");

    pad.buttons = MJ360_PAD_DPAD_UP | MJ360_PAD_DPAD_DOWN | MJ360_PAD_DPAD_LEFT | MJ360_PAD_DPAD_RIGHT;
    out = mj360_map_controller(&pad, &config);
    check(has(&out, MJ360_PSP_UP) && has(&out, MJ360_PSP_DOWN) &&
          has(&out, MJ360_PSP_LEFT) && has(&out, MJ360_PSP_RIGHT),
          "physical D-pad maps in all four directions");

    pad.buttons = 0;
    pad.left_trigger = 255;
    pad.right_trigger = 255;
    out = mj360_map_controller(&pad, &config);
    check(!has(&out, MJ360_PSP_L) && !has(&out, MJ360_PSP_R),
        "triggers do not duplicate shoulder buttons by default");
    config.triggers_as_shoulders = true;
    out = mj360_map_controller(&pad, &config);
    check(has(&out, MJ360_PSP_L) && has(&out, MJ360_PSP_R),
        "optional trigger-as-shoulder mapping works");
    config.triggers_as_shoulders = false;

    pad.left_trigger = 0;
    pad.right_trigger = 0;
    pad.left_x = 6000;
    pad.left_y = -7000;
    out = mj360_map_controller(&pad, &config);
    check(close_to(out.analog_x, 0.0f) && close_to(out.analog_y, 0.0f),
        "left-stick deadzone suppresses small drift");

    pad.left_x = 32767;
    pad.left_y = -32768;
    out = mj360_map_controller(&pad, &config);
    check(close_to(out.analog_x, 1.0f) && close_to(out.analog_y, -1.0f),
        "left stick normalizes both full-scale directions");

    config.invert_analog_y = true;
    out = mj360_map_controller(&pad, &config);
    check(close_to(out.analog_y, 1.0f), "invert-Y option flips the PSP analog Y axis");
    config.invert_analog_y = false;

    pad.left_x = 0;
    pad.left_y = 0;
    pad.right_x = 32767;
    pad.right_y = 0;
    out = mj360_map_controller(&pad, &config);
    check(has(&out, MJ360_PSP_RIGHT), "right stick maps horizontally to PSP D-pad by default");
    config.right_stick_to_dpad = false;
    out = mj360_map_controller(&pad, &config);
    check(!has(&out, MJ360_PSP_RIGHT), "right-stick camera mapping can be disabled");

    pad.connected = false;
    pad.buttons = MJ360_PAD_A | MJ360_PAD_DPAD_UP;
    out = mj360_map_controller(&pad, &config);
    check(out.buttons == 0, "disconnected controller ignores stale button bits");

    printf("%s: %d controller-map checks, %d failures\n",
        failures == 0 ? "PASS" : "FAIL", checks, failures);
    return failures == 0 ? 0 : 1;
}
