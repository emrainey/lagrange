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
    if (mag == 0.0) return;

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
    double R;
    double r;
    Vec dir;

    VecSub(&dir, two.p, one.p);
    R = VecAbs(dir);
    r = R * cbrt(two.mass / (3.0 * one.mass));
    VecNormalize(&dir);
    VecScale(&dir, R - r);
    VecAdd(D, one.p, dir);
}

void LagrangePointTwo(Vec *D, Body one, Body two) {
    double R;
    double r;
    Vec dir;

    VecSub(&dir, two.p, one.p);
    R = VecAbs(dir);
    r = R * cbrt(two.mass / (3.0 * one.mass));
    VecNormalize(&dir);
    VecScale(&dir, R + r);
    VecAdd(D, one.p, dir);
}

void LagrangePointThree(Vec *D, Body one, Body two) {
    double R;
    double r_L3;
    Vec dir;

    VecSub(&dir, two.p, one.p);
    R = VecAbs(dir);
    r_L3 = R * (1.0 + (7.0 / 12.0) * (two.mass / one.mass));
    VecNormalize(&dir);
    VecScale(&dir, -r_L3);
    VecAdd(D, one.p, dir);
}

void LagrangePointFour(Vec *D, Body one, Body two) {
    Vec dir;
    double c = cos(PI / 3.0);
    double s = sin(PI / 3.0);
    double rx, ry;

    VecSub(&dir, two.p, one.p);
    rx = dir.x * c - dir.y * s;
    ry = dir.x * s + dir.y * c;
    dir.x = rx;
    dir.y = ry;
    VecAdd(D, one.p, dir);
}

void LagrangePointFive(Vec *D, Body one, Body two) {
    Vec dir;
    double c = cos(PI / 3.0);
    double s = sin(PI / 3.0);
    double rx, ry;

    VecSub(&dir, two.p, one.p);
    rx = dir.x * c + dir.y * s;
    ry = -dir.x * s + dir.y * c;
    dir.x = rx;
    dir.y = ry;
    VecAdd(D, one.p, dir);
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
