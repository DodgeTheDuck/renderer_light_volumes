#pragma once
#include "core.h"
#include <GLFW/glfw3.h>

void gui_init(GLFWwindow *window);
void gui_shutdown(void);
void gui_render(void);

void gui_on_key(GLFWwindow *window, int key, int scancode, int action, int mods);
void gui_on_char(GLFWwindow *window, unsigned int codepoint);
void gui_on_mouse_button(GLFWwindow *window, int button, int action, int mods);
void gui_on_scroll(GLFWwindow *window, double xoffset, double yoffset);
void gui_on_cursor_pos(GLFWwindow *window, double xpos, double ypos);