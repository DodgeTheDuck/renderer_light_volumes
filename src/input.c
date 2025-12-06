#include "input.h"

KeyState key_states[512] = {0};
MouseState mouse_state = {0};

KeyState* input_get_key_state(int key) {
    if (key < 0 || key >= 512) {
        return NULL;
    }
    return &key_states[key];
}

void input_update_key_state(int key, bool is_pressed) {
    if (key < 0 || key >= 512) {
        return;
    }
    key_states[key].pressed = is_pressed;
}

MouseState* input_get_mouse_state(void) {
    return &mouse_state;
}

void input_update_mouse_position(float x, float y) {
    mouse_state.x = x;
    mouse_state.y = y;
}

void input_update_mouse_button_state(bool left_button_pressed, bool right_button_pressed) {
    mouse_state.left_button_pressed = left_button_pressed;
    mouse_state.right_button_pressed = right_button_pressed;
}