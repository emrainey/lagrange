/***********************************************************************
 *    Title:  main.c
 *    Author: Erik Rainey
 *    Date:   04/26/99
 ***********************************************************************/

/***********************************************************************
 *INCLUDE
 ***********************************************************************/

#include "lagrange.h"

/***********************************************************************
 *MAIN
 ***********************************************************************/

static void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    reshapescreen(width, height);
}

int main(int argc, char* argv[]) {
    char title[80];

    sprintf(title, "Lagrange Point Simulation: by Erik Rainey.");

    DepthBufferMax = 1000;
    MotionBlur = 0;
    AccumCount = 0;

    Timer = 0;

    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWwindow* window = glfwCreateWindow(640, 480, title, NULL, NULL);
    if (!window) {
        fprintf(stderr, "Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glfwGetFramebufferSize(window, &WindowWidth, &WindowHeight);
    reshapescreen(WindowWidth, WindowHeight);

    init(0);

    Fps = 25;
    Start = clock();

    while (!glfwWindowShouldClose(window)) {
        movesystem();
        drawscreen();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
