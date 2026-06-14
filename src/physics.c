/***********************************************************************
 *    Title:  physics.c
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

void VecAdd(Vec *out, Vec a, Vec b) {
    out->x = a.x + b.x;
    out->y = a.y + b.y;
    out->z = a.z + b.z;
}

void VecScale(Vec *v, double s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void VecSub(Vec *out, Vec a, Vec b) {
    out->x = a.x - b.x;
    out->y = a.y - b.y;
    out->z = a.z - b.z;
}

double VecAbs(Vec v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

void VecNormalize(Vec *v) {
    double mag;

    mag = VecAbs(*v);
    if (mag == 0.0)
        return;

    v->x /= mag;
    v->y /= mag;
    v->z /= mag;
}

Vec gravity(Body one, Body two) {
    // returns the gravity Vec resulting from body one on body two. i.e. Sun, Earth
    static double F;
    static double r;
    static Vec a;

    a.x = -(two.p.x - one.p.x);
    a.y = -(two.p.y - one.p.y);
    a.z = -(two.p.z - one.p.z);

    r = VecAbs(a);
    F = (G * one.mass * two.mass) / (pow(r, 2));
    VecNormalize(&a);
    VecScale(&a, F);
    return a;
}

double EventHorizion(Body blackhole) {
    // returns the radius of the black hole's event horizion
    return (2 * G * blackhole.mass) / (pow(C, 2));
}

void LagrangePointOne(Vec *D, Body one, Body two) {
    static double d1;

    VecSub(D, two.p, one.p);
    d1 = VecAbs(*D) / (1 + sqrt(one.mass / two.mass));
    VecNormalize(D);
    VecScale(D, d1);
}

void kepler_firstlaw(Vec *v, double a, double b, double t) {
    // this vector will later be rotated
    v->x = a * cos(2 * PI * t);
    v->y = b * sin(2 * PI * t);
    v->z = 0;
}

double kepler_thirdlaw_period(double radius) {
    return sqrt((radius * radius * radius));
}

double kepler_thirdlaw_radius(double period) {
    return pow(pow(period, 2), (double)(1 / 3));
}
