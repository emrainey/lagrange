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

int main(int argc, char* argv[]) {
    char title[80];

    sprintf(title, "Lagrange Point Simulation: by Erik Rainey.");

    DepthBufferMax = 1000;
    MotionBlur = 0;
    AccumCount = 0;

    Timer = 0;

    init(0);

    glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE | GLUT_MULTISAMPLE);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(640, 480);
    glutInit(&argc, argv);

    glutCreateWindow(title);

    glutKeyboardFunc(keyboardevent);
    glutSpecialFunc(speckeyevent);
    glutDisplayFunc(drawscreen);
    glutReshapeFunc(reshapescreen);
    glutIdleFunc(movesystem);

    Fps = 25;
    Start = clock();

    glutMainLoop();
}
