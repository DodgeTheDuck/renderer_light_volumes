#pragma once
#include "core.h"

typedef struct KeyState {
    bool pressed;
} KeyState;

typedef struct MouseState {
    bool left_button_pressed;
    bool right_button_pressed;
    float x;
    float y;
} MouseState;

extern KeyState key_states[512];
extern MouseState mouse_state;

KeyState* input_get_key_state(int key);
void input_update_key_state(int key, bool is_pressed);

MouseState* input_get_mouse_state(void);
void input_update_mouse_position(float x, float y);
void input_update_mouse_button_state(bool left_button_pressed, bool right_button_pressed);