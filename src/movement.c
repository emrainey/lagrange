/***********************************************************************
 *    Title:  movement.c
 *    Author: Erik Rainey
 *    Date:   04/26/99
 ***********************************************************************/

/***********************************************************************
 *INCLUDE
 ***********************************************************************/

#include "lagrange.h"

/***********************************************************************
 *STATICS (VAR's, PROTOTYPES, and STRUCTS)
 ***********************************************************************/

static void AddTrailPoint(Vec a);
static Vec gravity_accel(Body source, Body target, double mu_required);

static Vec gravity_accel(Body source, Body target, double mu_required) {
    Vec a;
    a.x = -(target.p.x - source.p.x);
    a.y = -(target.p.y - source.p.y);
    a.z = -(target.p.z - source.p.z);

    double r = VecAbs(a);
    if (r < source.radius) r = source.radius;

    double mag = (source.mass / B1.mass) * (mu_required / (r * r));

    VecNormalize(&a);
    VecScale(&a, mag);
    return a;
}

/***********************************************************************
 *GLOBAL FUNCTIONS
 ***********************************************************************/

void movesystem(void) {
    static Vec temp;
    static Vec F1, F2;
    static int i, j;
    static clock_t diff;

    diff = Timer;
    Timer = clock();
    diff = Timer - diff;

    movecamera();

    // move B2
    if (RenderMovement) B2.t = B2.t + KEPLER_FUDGE * (1 / ((double)Fps * kepler_thirdlaw_period(B2.a)));
    if (B2.t > 1)
        B2.t -= 1;
    else if (B2.t < -1)
        B2.t += 1;

    kepler_firstlaw(&temp, B2.a, B2.b, B2.t);
    VecAdd(&(B2.v), B2.p, temp);
    VecAdd(&(B2.p), temp, B1.p);

    // move lagrange points
    LagrangePointOne(&(lpoints[0].p), B1, B2);
    LagrangePointTwo(&(lpoints[1].p), B1, B2);
    LagrangePointThree(&(lpoints[2].p), B1, B2);
    LagrangePointFour(&(lpoints[3].p), B1, B2);
    LagrangePointFive(&(lpoints[4].p), B1, B2);

    // B3 !!!
    if (RenderMovement) {
        double period = kepler_thirdlaw_period(B2.a);
        double omega = 2.0 * PI * KEPLER_FUDGE * (1.0 / ((double)Fps * period));
        double mu_required = omega * omega * B2.a * B2.a * B2.a;

        F1 = gravity_accel(B1, B3, mu_required);
        F2 = gravity_accel(B2, B3, mu_required);
#ifdef PHYSICS_DEBUG
        printf("movement(): F1={%lf,%lf,%lf}\n", F1.x, F1.y, F1.z);
        printf("movement(): F2={%lf,%lf,%lf}\n", F2.x, F2.y, F2.z);
#endif
        VecAdd(&(B3.v), B3.v, F1);
        VecAdd(&(B3.v), B3.v, F2);

        VecAdd(&(B3.p), B3.p, B3.v);
    }

    // Update trail
    if (RenderMovement) AddTrailPoint(B3.p);
}

void spawn_at_lagrange(int index) {
    if (index < 0 || index >= 5) return;

    LagrangePointOne(&(lpoints[0].p), B1, B2);
    LagrangePointTwo(&(lpoints[1].p), B1, B2);
    LagrangePointThree(&(lpoints[2].p), B1, B2);
    LagrangePointFour(&(lpoints[3].p), B1, B2);
    LagrangePointFive(&(lpoints[4].p), B1, B2);

    B3.p = lpoints[index].p;
    B3.p.x += random_d(-50, 50);
    B3.p.y += random_d(-50, 50);
    B3.p.z = 0.0;

    double period = kepler_thirdlaw_period(B2.a);
    double omega = 2.0 * PI * KEPLER_FUDGE * (1.0 / ((double)Fps * period));

    B3.v.x = -omega * B3.p.y;
    B3.v.y = omega * B3.p.x;
    B3.v.z = 0.0;

    for (int idx = 0; idx < TRAIL_LEN; idx++) {
        B3_Trail.trail[idx] = B3.p;
    }
    B3_Trail.index = 0;
}

/***********************************************************************
 *STATIC FUNCTIONS
 ***********************************************************************/

static void AddTrailPoint(Vec a) {
    /* here we update all the trails of the bodies */
    B3_Trail.trail[B3_Trail.index].x = B3.p.x;
    B3_Trail.trail[B3_Trail.index].y = B3.p.y;
    B3_Trail.trail[B3_Trail.index].z = B3.p.z;
    B3_Trail.index = (B3_Trail.index + 1) % TRAIL_LEN;    // this creates a circular buffer
}
