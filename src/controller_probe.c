#include "mj360/controller_map.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include <xsdk/gpu.h>
#include <xsdk/kernel.h>
#include <xsdk/log.h>
#include <xsdk/present.h>
#include <xsdk/splash.h>
#include <xsdk/text.h>

#define PROBE_TITLE "Majong PPSSPP 360 - Controller Setup"
#define BG_COLOR 0xFF101A2Au
#define TEXT_COLOR 0xFFF0F4FFu
#define MUTED_COLOR 0xFF9CB0D0u
#define ACTIVE_COLOR 0xFF55E6A5u

static bool psp_has(const Mj360PspInput *input, uint16_t button) {
    return (input->buttons & button) != 0;
}

static void draw_button_line(uint32_t y, const char *label, bool active) {
    char line[80];
    (void)snprintf(line, sizeof line, "%s : %s", label, active ? "PRESSED" : "-");
    xsdk_text_draw(76, (int32_t)y, 2, active ? ACTIVE_COLOR : MUTED_COLOR, line);
}

static bool run(uint32_t width, uint32_t height) {
    Mj360ControllerConfig config = mj360_controller_default_config();
    uint32_t last_input_result = UINT32_MAX;
    bool keep_running = true;

    while (keep_running) {
        INPUT_STATE raw = {0};
        const uint32_t input_result = XamInputGetState(0, 0, &raw);
        if (input_result != last_input_result) {
            xsdk_log_write("controller_probe: XamInputGetState -> 0x%08X", (unsigned)input_result);
            last_input_result = input_result;
        }
        if (input_result != ERROR_SUCCESS)
            raw = (INPUT_STATE){0};

        Mj360XboxPad pad = {
            .connected = input_result == ERROR_SUCCESS,
            .buttons = raw.gamepad.buttons,
            .left_trigger = raw.gamepad.left_trigger,
            .right_trigger = raw.gamepad.right_trigger,
            .left_x = raw.gamepad.thumb_lx,
            .left_y = raw.gamepad.thumb_ly,
            .right_x = raw.gamepad.thumb_rx,
            .right_y = raw.gamepad.thumb_ry,
        };
        const Mj360PspInput mapped = mj360_map_controller(&pad, &config);

        /* Both stick clicks together close this diagnostic without stealing Back/Select. */
        if ((pad.buttons & MJ360_PAD_LEFT_THUMB) && (pad.buttons & MJ360_PAD_RIGHT_THUMB))
            break;

        uint32_t address = 0;
        const NTSTATUS begin = xsdk_present_begin(&address, 5000);
        if (!NT_SUCCESS(begin)) {
            xsdk_log_write("controller_probe: xsdk_present_begin failed: 0x%08X", (unsigned)begin);
            return false;
        }

        xsdk_gpu_set_target(width, height);
        xsdk_text_draw(76, 44, 3, TEXT_COLOR, PROBE_TITLE);
        xsdk_text_draw(76, 112, 2, TEXT_COLOR, "Xbox 360 -> PSP default mapping");
        xsdk_text_draw(76, 164, 2, MUTED_COLOR, "A=Cross   B=Circle   X=Square   Y=Triangle");
        xsdk_text_draw(76, 204, 2, MUTED_COLOR, "LB=L   RB=R   Start=Start   Back=Select");
        xsdk_text_draw(76, 244, 2, MUTED_COLOR, "D-pad=PSP D-pad   Left stick=PSP analog");
        xsdk_text_draw(76, 284, 2, MUTED_COLOR, "Right stick=PSP D-pad / camera (default ON)");

        if (pad.connected) {
            draw_button_line(348, "A / CROSS", psp_has(&mapped, MJ360_PSP_CROSS));
            draw_button_line(378, "B / CIRCLE", psp_has(&mapped, MJ360_PSP_CIRCLE));
            draw_button_line(408, "X / SQUARE", psp_has(&mapped, MJ360_PSP_SQUARE));
            draw_button_line(438, "Y / TRIANGLE", psp_has(&mapped, MJ360_PSP_TRIANGLE));
            draw_button_line(468, "LB / L", psp_has(&mapped, MJ360_PSP_L));
            draw_button_line(498, "RB / R", psp_has(&mapped, MJ360_PSP_R));
            draw_button_line(528, "START", psp_has(&mapped, MJ360_PSP_START));
            draw_button_line(558, "BACK / SELECT", psp_has(&mapped, MJ360_PSP_SELECT));
            char analog[96];
            char dpad[96];
            (void)snprintf(analog, sizeof analog, "Analog: X %+.2f   Y %+.2f", mapped.analog_x, mapped.analog_y);
            (void)snprintf(dpad, sizeof dpad, "D-pad PSP: U%s D%s L%s R%s",
                psp_has(&mapped, MJ360_PSP_UP) ? "*" : "-",
                psp_has(&mapped, MJ360_PSP_DOWN) ? "*" : "-",
                psp_has(&mapped, MJ360_PSP_LEFT) ? "*" : "-",
                psp_has(&mapped, MJ360_PSP_RIGHT) ? "*" : "-");
            xsdk_text_draw(76, 594, 1, TEXT_COLOR, analog);
            xsdk_text_draw(76, 620, 1, TEXT_COLOR, dpad);
            xsdk_text_draw(76, 668, 1, MUTED_COLOR, "Hold LS + RS clicks together to exit this test");
        } else {
            xsdk_text_draw(76, 390, 2, 0xFFFFC26Bu, "CONTROLLER NOT CONNECTED - checking port 1");
            xsdk_text_draw(76, 440, 2, MUTED_COLOR, "Connect an Xbox 360 controller to continue");
        }

        xsdk_gpu_resolve(address, width, height, BG_COLOR);
        xsdk_present_end();
    }
    return true;
}

int main(void) {
    xsdk_log_write("controller_probe: starting Xbox 360 to PSP input test");
    (void)xsdk_splash_show(1200);

    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("controller_probe: xsdk_gpu_open failed: 0x%08X", (unsigned)status);
        return 1;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, 2, 1, &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("controller_probe: xsdk_present_open failed: 0x%08X", (unsigned)status);
        (void)xsdk_gpu_close();
        return 1;
    }

    status = xsdk_text_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("controller_probe: xsdk_text_open failed: 0x%08X", (unsigned)status);
        xsdk_present_close();
        (void)xsdk_gpu_close();
        return 1;
    }

    const bool passed = run(width, height);
    xsdk_text_close();
    xsdk_present_close();
    status = xsdk_gpu_close();
    if (!NT_SUCCESS(status))
        xsdk_log_write("controller_probe: xsdk_gpu_close failed: 0x%08X", (unsigned)status);
    xsdk_log_write("controller_probe: %s", passed ? "finished" : "failed");
    return passed ? 0 : 1;
}
