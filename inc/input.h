#ifndef INPUT_H
#define INPUT_H

#include <genesis.h>

typedef struct
{
    u8 left_held;
    u8 right_held;
    u8 up_held;
    u8 down_held;
    u8 shoot_held;
    u8 bomb_pressed;
    u8 focus_held;
    u8 start_pressed;
    u16 raw_buttons;
} ShmupInput;

void input_init(void);
void input_read(ShmupInput *input);

#endif
