/***********************************************************************
 *    Title:  display.c
 *    Author: Erik Rainey
 *    Date:   04/26/99
 ***********************************************************************/

/***********************************************************************
 *INCLUDE
 ***********************************************************************/

#include <stdarg.h>
#include <stdlib.h>
#include <strings.h>
#include "lagrange.h"

/***********************************************************************
 *STATICS (VAR's, PROTOTYPES, and STRUCTS)
 ***********************************************************************/

void drawframe(void);

static void RenderScreenText(void);

#ifdef RENDER_BACKGROUNDSTARS
static void RenderBackgroundStars(void);
#endif

static void print2DText(int x, int y, void *font, char *format, ...);
static void print3DText(Vec p, void *font, char *format, ...);

static void RenderEllipticalOrbit(double x, double y, double a, double b, double e, double theta, double dt);
static void RenderLogGrid(void);
static void RenderTrails(void);

Vec text;

GLfloat light_ambient[] = {0, 0, 0, 1};
GLfloat light_diffuse[] = {1, 1, 1, 1};
GLfloat light_position[] = {0, 0, 0, 1};

GLfloat mat_ambient[] = {0, 0, 0, 1};
GLfloat mat_diffuse[] = {0.5, 0.5, 0.5, 1};
GLfloat mat_specular[] = {1, 1, 1, 1};
GLfloat mat_shiny = 100;
GLfloat mat_emission[] = {0, 0, 0, 1};

static void drawSphere(double radius, int slices, int stacks) {
    GLUquadric *quad = gluNewQuadric();
    if (quad) {
        gluQuadricDrawStyle(quad, GLU_FILL);
        gluQuadricNormals(quad, GLU_SMOOTH);
        gluSphere(quad, radius, slices, stacks);
        gluDeleteQuadric(quad);
    }
}

/***********************************************************************
 *GLOBAL FUNCTIONS
 ***********************************************************************/
void initscreen(void) {
    glClearColor(0, 0, 0, 1);

    text.x = 0;
    text.y = 0;
    text.z = 0;
    glEnable(GL_CULL_FACE);

    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, &mat_shiny);
    glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);

    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
}

void drawscreen(void) {
    static int i;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // puts camera into the scene
    placecamera();

    glEnable(GL_COLOR_MATERIAL);

    /* Draw the grid */
    RenderLogGrid();

    // draw the Lagrange points
    if (RenderText) {
        RenderEllipticalOrbit(0, 0, B2.a, B2.b, B2.e, 0, 0.01);
        glColor3ub(255, 255, 255);
        for (i = 0; i < 5; i++) {
            text.x = lpoints[i].p.x;
            text.y = lpoints[i].p.y;
            text.z = lpoints[i].p.z - 100;
            print3DText(text, GLUT_BITMAP_HELVETICA_10, "L%d", i + 1);
        }
    }
    glColor3ub(255, 255, 255);
    glPushMatrix();
    glBegin(GL_POINTS);
    for (i = 0; i < 5; i++) {
        glVertex3f(lpoints[i].p.x, lpoints[i].p.y, lpoints[i].p.z);
    }
    glEnd();
    glPopMatrix();

    // now render the background stars
#ifdef RENDER_BACKGROUNDSTARS
    RenderBackgroundStars();
#endif

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    if (MotionBlur) {
        /* Draw Current Frame */
        drawframe();

        /* Load the accumulation buffer with 50% of the current frame */
        glAccum(GL_LOAD, 0.5);

        /* Draw the last 10 frames and accumulate 5% for each */
        for (i = 1; i <= AccumCount; i++) {
            drawframe();
            glAccum(GL_ACCUM, 0.05);
        };

        /* Display the final scene */
        glAccum(GL_RETURN, 1.0);
    } else
        drawframe();

    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_COLOR_MATERIAL);

    // this is will render all the screen text
    RenderScreenText();
}

void drawframe(void) {
    static int i, j;

    // draw the "Sun"
    light_position[0] = camera.from.x;
    light_position[1] = camera.from.y;
    light_position[2] = camera.from.z;
    light_position[3] = 1;
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    glColor3ub(255, 255, 0);
    glPushMatrix();
    drawSphere(B1.radius, 20, 20);
    glPopMatrix();

    if (RenderText) {
        text.x = B1.p.x;
        text.y = B1.p.y;
        text.z = B1.p.z - B1.radius - 100;

        glColor3ub(255, 255, 255);
        glDisable(GL_LIGHTING);
        print3DText(
            text, GLUT_BITMAP_HELVETICA_10, "Mass=%1.2fx10^%i", (B1.mass / pow(10, (int)lround(log10(B1.mass)))), (int)lround(log10(B1.mass))
        );
        glEnable(GL_LIGHTING);
    }

    /************************************************/

    // draw B2
    light_position[0] = -B2.p.x;
    light_position[1] = -B2.p.y;
    light_position[2] = -B2.p.z;
    light_position[3] = 1.0;
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    glColor3ub(0, 0, 255);
    glPushMatrix();
    glTranslated(B2.p.x, B2.p.y, B2.p.z);
    drawSphere(B2.radius, 20, 20);
    glPopMatrix();

    if (RenderText) {
        text.x = B2.p.x;
        text.y = B2.p.y;
        text.z = B2.p.z - B2.radius - 100;
        glDisable(GL_LIGHTING);
        glColor3ub(255, 255, 255);
        print3DText(
            text, GLUT_BITMAP_HELVETICA_10, "Mass=%1.2fx10^%i", (B2.mass / pow(10, (int)lround(log10(B2.mass)))), (int)lround(log10(B2.mass))
        );
        glEnable(GL_LIGHTING);
    }

    /************************************************/

    // draw B3
    light_position[0] = -B3.p.x;
    light_position[1] = -B3.p.y;
    light_position[2] = -B3.p.z;
    light_position[3] = 1.0;
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    glColor3ub(128, 0, 128);
    glPushMatrix();
    glTranslated(B3.p.x, B3.p.y, B3.p.z);
    drawSphere(B3.radius, 20, 20);
    glPopMatrix();

    if (RenderText) {
        text.x = B3.p.x;
        text.y = B3.p.y;
        text.z = B3.p.z - B3.radius - 100;
        glDisable(GL_LIGHTING);
        glColor3ub(255, 255, 255);
        print3DText(text, GLUT_BITMAP_HELVETICA_10, "Mass=%1.2fx10^%i", (B3.mass / pow(10, (log10(B3.mass)))), (int)lround(log10(B3.mass)));
        glEnable(GL_LIGHTING);
    }

    // this will render the trail from the body.
    RenderTrails();

    /************************************************/

    Frames++;
    Finish = clock();
    if (Frames >= MIN_FRAMES) {
        Fps = (double)Frames / ((double)(Finish - Start) / CLOCKS_PER_SEC);
        Start = clock();
        Frames = 0;
    }
}

void reshapescreen(int width, int height) {
    WindowWidth = width;
    WindowHeight = height;
    glViewport(0, 0, width, height);
    placecamera();
}

/***********************************************************************
 *STATIC FUNCTIONS
 ***********************************************************************/
/*****************************************************************************
 *
 *
 *
 ****************************************************************************/
static void print3DText(Vec p, void *font, char *format, ...) {
    int i, len;
    va_list args;
    static char buffer[255];
    (void)font;

    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    glRasterPos3d(p.x, p.y, p.z);
    len = strlen(buffer);

    glPixelStorei(GL_UNPACK_LSB_FIRST, GL_TRUE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (i = 0; i < len; i++) {
        GLubyte char_bitmap[8];
        for (int row = 0; row < 8; row++) {
            char_bitmap[row] = (GLubyte)font8x8_basic[(unsigned char)buffer[i]][7 - row];
        }
        glBitmap(8, 8, 0, 0, 8, 0, char_bitmap);
    }
}
/*****************************************************************************
 *
 *
 *
 *
 ****************************************************************************/
static void print2DText(int x, int y, void *font, char *format, ...) {
    int i, len;
    va_list args;
    static char buffer[255];
    (void)font;

    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    glRasterPos2i(x, y);
    len = strlen(buffer);

    glPixelStorei(GL_UNPACK_LSB_FIRST, GL_TRUE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (i = 0; i < len; i++) {
        GLubyte char_bitmap[8];
        for (int row = 0; row < 8; row++) {
            char_bitmap[row] = (GLubyte)font8x8_basic[(unsigned char)buffer[i]][7 - row];
        }
        glBitmap(8, 8, 0, 0, 8, 0, char_bitmap);
    }
}

/*****************************************************************************
 *
 *
 *
 ****************************************************************************/
static void RenderScreenText(void) {
    int start_point = 0;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, (float)WindowWidth, (float)WindowHeight, 0.0, 0.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glColor3f(1.0, 1.0, 1.0);

    start_point += 15;
    if (RenderText) {
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "f.p.s.: %lf", Fps);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "Run Time: %lf secs", (float)Timer / CLOCKS_PER_SEC);
#ifdef DEBUG
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "L1.p = {%lf,%lf,%lf}", lpoints[0].p.x, lpoints[0].p.y, lpoints[0].p.z);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "B2.p = {%lf,%lf,%lf}", B2.p.x, B2.p.y, B2.p.z);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "B3.p = {%lf,%lf,%lf}", B3.p.x, B3.p.y, B3.p.z);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "B3.v = {%lf,%lf,%lf}", B3.v.x, B3.v.y, B3.v.z);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "Camera: p={%lf,%lf,%lf}", camera.from.x, camera.from.y, camera.from.z);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "        radius=%lf", camera.radius);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "        theta=%lf phi=%lf", camera.theta, camera.phi);
        print2DText(5, start_point += 15, GLUT_BITMAP_HELVETICA_10, "        accel=%lf", camera.accel);
#endif
#ifdef BUILD_DATE
        print2DText(5, WindowHeight - 5, GLUT_BITMAP_HELVETICA_10, "Compiled on %s at %s", __DATE__, __TIME__);
#endif
    }
    if (RenderHelp) {
        start_point = WindowHeight / 4;

        print2DText(WindowWidth / 3, start_point, GLUT_BITMAP_HELVETICA_10, "Help Menu");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "-----------------------------------");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "Movement keys:");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(w) rotate up (s) rotate down");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(a) rotate left (d) rotate right");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(q) zoom out (e) zoom in");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "Special keys:");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(h) help");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(r) toggle screen text");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(f) toggle movement");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(g) reset environment");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(v) fullscreen (b) 1/4 size screen");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(m) motion blur");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "(ESC) exit");
        print2DText(WindowWidth / 3, start_point += 15, GLUT_BITMAP_HELVETICA_10, "Hit (h) to make this go away");
    }
}

/*****************************************************************************
 *
 *
 *
 ****************************************************************************/
static void RenderEllipticalOrbit(double x, double y, double a, double b, double e, double theta, double dt) {
    double t;
    Vec p1, p2;

    glColor3ub(128, 128, 128);

    glBegin(GL_LINES);
    for (t = 0; t < 1.0; t += dt) {
        p1.x = x + a * cos(2 * PI * t);
        p1.y = y + b * sin(2 * PI * t);
        p1.z = 0;
        glVertex3f(p1.x, p1.y, p1.z);
        p2.x = x + a * cos(2 * PI * (t + dt));
        p2.y = y + b * sin(2 * PI * (t + dt));
        p2.z = 0;
        glVertex3f(p2.x, p2.y, p2.z);
    }
    glEnd();
}

/*****************************************************************************
 *
 *
 *
 ****************************************************************************/
static void RenderLogGrid(void) {
    double t;
    Vec p1, p2;
    int scalar, order;
    double theta;

    glColor3ub(64, 64, 64);

    glBegin(GL_LINES);
    for (theta = 0; theta <= 2 * PI; theta += PI / 12) {
        p1.x = 0;
        p1.y = 0;
        p1.z = 0;
        glVertex3f(p1.x, p1.y, p1.z);
        p2.x = 90000 * cos(theta);
        p2.y = 90000 * sin(theta);
        p2.z = 0;
        glVertex3f(p2.x, p2.y, p2.z);
    }

    for (order = 3; order < 5; order++) {
        for (scalar = 1; scalar < 10; scalar++) {
            for (t = 0; t < 1.0; t += 0.01) {
                p1.x = scalar * pow(10, order) * cos(2 * PI * t);
                p1.y = scalar * pow(10, order) * sin(2 * PI * t);
                p1.z = 0;
                glVertex3f(p1.x, p1.y, p1.z);
                p2.x = scalar * pow(10, order) * cos(2 * PI * (t + 0.01));
                p2.y = scalar * pow(10, order) * sin(2 * PI * (t + 0.01));
                p2.z = 0;
                glVertex3f(p2.x, p2.y, p2.z);
            }
        }
    }
    glEnd();
}

/*****************************************************************************
 * RenderTrails
 *      essentailly we draw our way down the string working from the last
 *  position that the object was at. (Reverse drawing)
 ****************************************************************************/
static void RenderTrails(void) {
    int index1, index2;
    int count;

    index1 = B3_Trail.index - 1;
    if (index1 < 0) index1 = TRAIL_LEN - 1;

    glColor3ub(196, 0, 0);
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);
    for (count = 0; count < TRAIL_LEN; count++) {
        if (count == (TRAIL_LEN - 1)) break;
        glVertex3f(B3_Trail.trail[index1].x, B3_Trail.trail[index1].y, B3_Trail.trail[index1].z);
        // index2 = index1 - 1; but wrap if nessesary
        index2 = index1 - 1;
        if (index2 < 0) index2 = TRAIL_LEN - 1;
        glVertex3f(B3_Trail.trail[index2].x, B3_Trail.trail[index2].y, B3_Trail.trail[index2].z);
        // this is so we can work our way down the trail
        index1 = index2;
    }
    glEnd();
    glEnable(GL_LIGHTING);
}
/*****************************************************************************
 *
 *
 *
 ****************************************************************************/
#ifdef RENDER_BACKGROUNDSTARS
static void RenderBackgroundStars(void) {
    int i;

    glColor3ub(255, 255, 255);
    glBegin(GL_POINTS);

    for (i = 0; i < NUM_STARS; i++) glVertex3f(BackgroundStars[i].x, BackgroundStars[i].y, BackgroundStars[i].z);

    glEnd();
}
#endif
