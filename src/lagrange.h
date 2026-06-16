/*****************************************************************************
 *
 *    Lagrangian Point Simulation
 *
 *    by: Erik Rainey
 *  04/26/99
 *
 *
 ****************************************************************************/

/*****************************************************************************
 *
 * INCLUDES
 *
 ****************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

/* OPENGL AND GLFW INCLUDES */
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#if defined(__APPLE__)
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/gl.h>
#include <GL/glu.h>
#endif
#include "font8x8.h"

#ifndef GLUT_BITMAP_HELVETICA_10
#define GLUT_BITMAP_HELVETICA_10 ((void*)0)
#endif

/*****************************************************************************
 *
 * DEFINES
 *
 ****************************************************************************/

#define G                        (0.0000000000667)   //Graviational constant of the universe
#define C                       (300000000)         //Speed of Light (m/s)
#define PI                      (3.141592653)
#define AU                      (1000)
#define SIGMA                   (0.0000000567)

#define FPS                     (30)
#define MIN_FRAMES              (30)

#define ACCEL_RADIUS            (3000)
#define MAX_ZOOM                (100000)
#define MIN_ZOOM                (1000)
#define TRAIL_LEN               (10000)

#define KEPLER_FUDGE            (8333)
#define GRAVITY_FUDGE           (pow(10,-21))

#define NUM_STARS               (10000)

/*****************************************************************************
 *
 * DEBUG
 *
 ****************************************************************************/

#undef PRINT_KEY
#undef DEBUG
#undef BUILD_DATE
#undef PHYSICS_DEBUG
#undef RENDER_BACKGROUNDSTARS

/*****************************************************************************
 *
 * ERROR CODES
 *
 ****************************************************************************/


/*****************************************************************************
 *
 * MACROS
 *
 ****************************************************************************/

#define TOGGLE(a)   a=(a+1)%2

/*****************************************************************************
 *
 * enum's, typedef's and struct's
 *
 ****************************************************************************/

typedef unsigned char byte;

typedef struct _vec {
    float x, y, z;
} Vec;

typedef struct _color
{
    byte r,g,b,a;
} Color;

typedef struct _body
{
    Vec p, v;
    double mass;
    double radius;
    double a;
    double b;
    double e;
    double t;
    Color texture[64][64];
} Body;

typedef struct _camera {
    Vec from;                        //position of camera
    Vec at;                            //where camera points
    Vec up;                            //orientation of camera

    Vec pan;                        //Vector to pan to new object
    double pan_reps;                //Number of times the pan will be calculated to reach the specified target

    int state;

    struct _body *targetbody;        //body which the camera points to
    double radius;                    //distance away from the target
    double theta;                    //in radians
    double phi;                        //in radians
    double accel;

} Camera;

typedef struct _point {
    Vec p,v,f;
} LagrangePoint;

typedef struct _trail {
    int index;
    Vec trail[TRAIL_LEN];
} Trail;



/*****************************************************************************
 *
 * GLOBAL VARIABLES
 *
 ****************************************************************************/

Camera camera;

int WindowHeight;
int WindowWidth;

int RenderText;
int RenderOrbit;
int RenderMovement;
int RenderHelp;
int RenderVectorField;

int MotionBlur;
int AccumCount;

double DepthBufferMax;

clock_t Start, Finish, Timer;
double Fps;
int Frames;

Body B1, B2, B3;
Trail B3_Trail;
LagrangePoint lpoints[5];

#ifdef RENDER_BACKGROUNDSTARS
    Vec BackgroundStars[NUM_STARS];
#endif


/*****************************************************************************
 *
 * FUNCTION METHODS
 *
 ****************************************************************************/

void movesystem(void);

void initcamera(void);
void placecamera(void);
void movecamera(void);
void updatecamera(void);

void initscreen(void);
void drawscreen(void);
void reshapescreen(int width, int height);
void RenderGravityVectorField(void);
void spawn_at_lagrange(int index);

void init(int reinit);

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

int random_i(int low, int high);
double random_d(double low, double high);

void VecAdd(Vec *out, Vec a, Vec b);
void VecScale(Vec *v, double s);
void VecSub(Vec *out, Vec a, Vec b);
double VecAbs(Vec v);
void VecNormalize(Vec *v);

// physics.c
Vec gravity(Body one, Body two);
double EventHorizion(Body blackhole);
void LagrangePointOne(Vec *D, Body one, Body two);
void LagrangePointTwo(Vec *D, Body one, Body two);
void LagrangePointThree(Vec *D, Body one, Body two);
void LagrangePointFour(Vec *D, Body one, Body two);
void LagrangePointFive(Vec *D, Body one, Body two);
void  kepler_firstlaw(Vec *v, double a, double b,double t);
double kepler_thirdlaw_period(double radius);
double kepler_thirdlaw_radius(double period);