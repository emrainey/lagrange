/***********************************************************************
 *    Title:  camera.c
 *    Author: Erik Rainey
 *    Date:   04/26/99
 ***********************************************************************/

/***********************************************************************
 *INCLUDE
 ***********************************************************************/

#include "lagrange.h"

#include <string.h>

/***********************************************************************
 *GLOBAL FUNCTIONS
 ***********************************************************************/

void initcamera(void) {
    memset(&camera, 0, sizeof(Camera));

    camera.radius = 2000;
    camera.theta = PI / 2;
    camera.phi = PI / 2;
}

void placecamera(void) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(40.0, (GLfloat)WindowWidth / WindowHeight, 1, 10000000);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(camera.from.x, camera.from.y, camera.from.z, camera.at.x, camera.at.y, camera.at.z, 0, 0, 1);
}

void movecamera(void) {
    // now we figure out the from vector
    // take the "at" location and add the sphereical translated coordinates
    camera.from.x = camera.at.x + camera.radius * cos(PI / 2 - camera.phi) * cos(camera.theta);
    camera.from.y = camera.at.y + camera.radius * cos(PI / 2 - camera.phi) * sin(camera.theta);
    camera.from.z = camera.at.z + camera.radius * cos(camera.phi);
}
