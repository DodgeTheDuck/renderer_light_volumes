#include "glfw_callbacks.h"
#include "gui.h"
#include <stdio.h>

void error_callback(int error, const char *description)
{
    fprintf(stderr, "Error (%d): %s\n", error, description);
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    gui_on_key(window, key, scancode, action, mods);

    (void)scancode;
    (void)mods;

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);

    bool is_pressed = (action == GLFW_PRESS || action == GLFW_REPEAT);
    input_update_key_state(key, is_pressed);

}

void cursor_position_callback(GLFWwindow *window, double xpos, double ypos)
{
    gui_on_cursor_pos(window, xpos, ypos);
    (void)window;
    input_update_mouse_position((float)xpos, (float)ypos);
}

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
    gui_on_mouse_button(window, button, action, mods);
    (void)window;
    (void)mods;

    MouseState *mouse_state = input_get_mouse_state();
    bool is_pressed = (action == GLFW_PRESS);
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        input_update_mouse_button_state(is_pressed, mouse_state->right_button_pressed);
    }
    else if (button == GLFW_MOUSE_BUTTON_RIGHT)
    {
        input_update_mouse_button_state(mouse_state->left_button_pressed, is_pressed);
    }
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    gui_on_scroll(window, xoffset, yoffset);
}

void char_callback(GLFWwindow *window, unsigned int codepoint)
{
    gui_on_char(window, codepoint);
}
