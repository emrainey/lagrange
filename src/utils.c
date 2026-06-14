/***********************************************************************
 *    Title:  util.c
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

double random_d(double low, double high) {
    double r;
    static unsigned int seed;

    seed = rand() % 9828394823;
    seed %= 12098838295;
    srand(seed);

    r = rand() % (int)(high - low);
    r += low;
    // printf("random_d(): r = %lf\n",r);
    return r;
}

int random_i(int low, int high) {
    return ((rand() / RAND_MAX) * (high - low) + low);
}
