#include "input.h"

static u16 previous_buttons;

static u16 read_all_buttons(void)
{
    return JOY_readJoypad(JOY_1) | JOY_readJoypad(JOY_2);
}

void input_init(void)
{
    JOY_init();
    JOY_setSupport(PORT_1, JOY_SUPPORT_3BTN);
    JOY_setSupport(PORT_2, JOY_SUPPORT_3BTN);
    JOY_update();
    previous_buttons = read_all_buttons();
}

void input_read(ShmupInput *input)
{
    u16 buttons;
    u16 pressed;

    JOY_update();
    buttons = read_all_buttons();
    pressed = buttons & ~previous_buttons;

    input->left_held = (buttons & BUTTON_LEFT) != 0;
    input->right_held = (buttons & BUTTON_RIGHT) != 0;
    input->up_held = (buttons & BUTTON_UP) != 0;
    input->down_held = (buttons & BUTTON_DOWN) != 0;
    input->shoot_held = (buttons & BUTTON_A) != 0;
    input->bomb_pressed = (pressed & BUTTON_B) != 0;
    input->focus_held = (buttons & BUTTON_C) != 0;
    input->start_pressed = (pressed & BUTTON_START) != 0;
    input->raw_buttons = buttons;

    previous_buttons = buttons;
}
