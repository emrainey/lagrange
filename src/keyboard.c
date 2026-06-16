/***********************************************************************
 *    Title:  keyboard.c
 *    Author: Erik Rainey
 *    Date:   04/26/99
 ***********************************************************************/

/***********************************************************************
 *INCLUDE
 ***********************************************************************/

#include "lagrange.h"

/***********************************************************************
 *GLOBAL FUNCTIONS
 ***********************************************************************/

static double last_mouse_x = 0;
static double last_mouse_y = 0;
static int right_mouse_pressed = 0;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window, GLFW_TRUE);
                break;
            case GLFW_KEY_W:
                camera.phi -= PI / 200;
                if (camera.phi <= 0) camera.phi = 0.0001;
                break;
            case GLFW_KEY_S:
                camera.phi += PI / 200;
                if (camera.phi >= PI) camera.phi = PI - 0.0001;
                break;
            case GLFW_KEY_D:
                camera.theta += PI / 100;
                break;
            case GLFW_KEY_A:
                camera.theta -= PI / 100;
                break;
            case GLFW_KEY_Q:
                if (camera.radius < ACCEL_RADIUS)
                    camera.accel = 40;
                else if (camera.radius < MAX_ZOOM)
                    camera.accel += 20;
                camera.radius += camera.accel;
                if (camera.radius >= MAX_ZOOM) camera.radius = MAX_ZOOM;
                break;
            case GLFW_KEY_E:
                if (camera.radius < ACCEL_RADIUS)
                    camera.accel = 40;
                else if (camera.radius < MAX_ZOOM)
                    camera.accel -= 20;
                if (camera.accel < 40) camera.accel = 40;
                camera.radius -= camera.accel;
                if (camera.radius <= MIN_ZOOM) camera.radius = MIN_ZOOM;
                break;
            case GLFW_KEY_R:
                TOGGLE(RenderText);
                TOGGLE(RenderOrbit);
                break;
            case GLFW_KEY_F:
                TOGGLE(RenderMovement);
                break;
            case GLFW_KEY_C:
                RenderVectorField = (RenderVectorField + 1) % 3;
                break;
            case GLFW_KEY_X:
                if (B3.mass < 1.0e20) {
                    B3.mass = 2.0 * pow(10, 27);
                } else {
                    B3.mass = 2.0 * pow(10, 10);
                }
                break;
            case GLFW_KEY_1: spawn_at_lagrange(0); break;
            case GLFW_KEY_2: spawn_at_lagrange(1); break;
            case GLFW_KEY_3: spawn_at_lagrange(2); break;
            case GLFW_KEY_4: spawn_at_lagrange(3); break;
            case GLFW_KEY_5: spawn_at_lagrange(4); break;
            case GLFW_KEY_V: {
                GLFWmonitor* monitor = glfwGetPrimaryMonitor();
                const GLFWvidmode* mode = glfwGetVideoMode(monitor);
                glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                break;
            }
            case GLFW_KEY_B: {
                glfwSetWindowMonitor(window, NULL, 50, 50, WindowWidth / 2, WindowHeight / 2, 0);
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                break;
            }
            case GLFW_KEY_H:
                TOGGLE(RenderHelp);
                break;
            case GLFW_KEY_G:
                init(1);
                break;
            case GLFW_KEY_M:
                TOGGLE(MotionBlur);
                break;
            case GLFW_KEY_COMMA:
                AccumCount++;
                if (AccumCount == 11) AccumCount = 10;
                break;
            case GLFW_KEY_PERIOD:
                AccumCount--;
                if (AccumCount == 0) AccumCount = 1;
                break;
            default:
                break;
        }
    }
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            right_mouse_pressed = 1;
            glfwGetCursorPos(window, &last_mouse_x, &last_mouse_y);
        } else if (action == GLFW_RELEASE) {
            right_mouse_pressed = 0;
        }
    }
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    if (right_mouse_pressed) {
        double dx = xpos - last_mouse_x;
        double dy = ypos - last_mouse_y;

        camera.theta -= dx * 0.005;
        camera.phi -= dy * 0.005;

        if (camera.phi <= 0) camera.phi = 0.0001;
        if (camera.phi >= PI) camera.phi = PI - 0.0001;

        last_mouse_x = xpos;
        last_mouse_y = ypos;
    }
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.radius -= yoffset * 200.0;
    if (camera.radius < MIN_ZOOM) camera.radius = MIN_ZOOM;
    if (camera.radius > MAX_ZOOM) camera.radius = MAX_ZOOM;
}
