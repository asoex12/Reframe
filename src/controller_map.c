#include "mj360/controller_map.h"

#include <stddef.h>

static int clamp_deadzone(int16_t value) {
    int result = value;
    if (result < 0)
        return 0;
    if (result > 32766)
        return 32766;
    return result;
}

static float normalize_axis(int16_t raw, int16_t deadzone) {
    const int value = raw;
    const int magnitude = value < 0 ? -value : value;
    const int dz = clamp_deadzone(deadzone);
    if (magnitude <= dz)
        return 0.0f;

    const float denominator = (float)(32767 - dz);
    const float numerator = (float)(magnitude - dz);
    float normalized = denominator > 0.0f ? numerator / denominator : 1.0f;
    if (normalized > 1.0f)
        normalized = 1.0f;
    return value < 0 ? -normalized : normalized;
}

static void set_if(uint16_t *buttons, bool condition, uint16_t bit) {
    if (condition)
        *buttons = (uint16_t)(*buttons | bit);
}

Mj360ControllerConfig mj360_controller_default_config(void) {
    Mj360ControllerConfig config;
    config.left_stick_deadzone = 7849;
    config.right_stick_deadzone = 8689;
    config.right_stick_dpad_threshold = 0.60f;
    config.trigger_threshold = 30;
    config.right_stick_to_dpad = true;
    config.invert_analog_y = false;
    config.triggers_as_shoulders = false;
    return config;
}

Mj360PspInput mj360_map_controller(const Mj360XboxPad *pad, const Mj360ControllerConfig *config_in) {
    Mj360PspInput output = {0, 0.0f, 0.0f};
    if (pad == NULL || !pad->connected)
        return output;

    const Mj360ControllerConfig defaults = mj360_controller_default_config();
    const Mj360ControllerConfig *config = config_in != NULL ? config_in : &defaults;
    const uint16_t raw = pad->buttons;

    /* Face buttons follow the standard PPSSPP-friendly Xbox layout. */
    set_if(&output.buttons, (raw & MJ360_PAD_A) != 0, MJ360_PSP_CROSS);
    set_if(&output.buttons, (raw & MJ360_PAD_B) != 0, MJ360_PSP_CIRCLE);
    set_if(&output.buttons, (raw & MJ360_PAD_X) != 0, MJ360_PSP_SQUARE);
    set_if(&output.buttons, (raw & MJ360_PAD_Y) != 0, MJ360_PSP_TRIANGLE);

    set_if(&output.buttons, (raw & MJ360_PAD_START) != 0, MJ360_PSP_START);
    set_if(&output.buttons, (raw & MJ360_PAD_BACK) != 0, MJ360_PSP_SELECT);
    set_if(&output.buttons, (raw & MJ360_PAD_LEFT_SHOULDER) != 0, MJ360_PSP_L);
    set_if(&output.buttons, (raw & MJ360_PAD_RIGHT_SHOULDER) != 0, MJ360_PSP_R);

    set_if(&output.buttons, (raw & MJ360_PAD_DPAD_UP) != 0, MJ360_PSP_UP);
    set_if(&output.buttons, (raw & MJ360_PAD_DPAD_DOWN) != 0, MJ360_PSP_DOWN);
    set_if(&output.buttons, (raw & MJ360_PAD_DPAD_LEFT) != 0, MJ360_PSP_LEFT);
    set_if(&output.buttons, (raw & MJ360_PAD_DPAD_RIGHT) != 0, MJ360_PSP_RIGHT);

    if (config->triggers_as_shoulders) {
        set_if(&output.buttons, pad->left_trigger >= config->trigger_threshold, MJ360_PSP_L);
        set_if(&output.buttons, pad->right_trigger >= config->trigger_threshold, MJ360_PSP_R);
    }

    output.analog_x = normalize_axis(pad->left_x, config->left_stick_deadzone);
    output.analog_y = normalize_axis(pad->left_y, config->left_stick_deadzone);
    if (config->invert_analog_y)
        output.analog_y = -output.analog_y;

    if (config->right_stick_to_dpad) {
        const float right_x = normalize_axis(pad->right_x, config->right_stick_deadzone);
        const float right_y = normalize_axis(pad->right_y, config->right_stick_deadzone);
        const float threshold = config->right_stick_dpad_threshold < 0.1f ? 0.1f :
            (config->right_stick_dpad_threshold > 1.0f ? 1.0f : config->right_stick_dpad_threshold);
        set_if(&output.buttons, right_y >= threshold, MJ360_PSP_UP);
        set_if(&output.buttons, right_y <= -threshold, MJ360_PSP_DOWN);
        set_if(&output.buttons, right_x <= -threshold, MJ360_PSP_LEFT);
        set_if(&output.buttons, right_x >= threshold, MJ360_PSP_RIGHT);
    }

    return output;
}
