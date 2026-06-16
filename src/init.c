/***********************************************************************
 *    Title:  init.c
 *    Author: Erik Rainey
 *    Date:   04/26/99
 ***********************************************************************/

/***********************************************************************
 *INCLUDE
 ***********************************************************************/

#include "lagrange.h"

#include <string.h>

/***********************************************************************
 *STATICS (VAR's, PROTOTYPES, and STRUCTS)
 ***********************************************************************/
#ifdef RENDER_BACKGROUNDSTARS
static void initstars(void);
#endif

/***********************************************************************
 *GLOBAL FUNCTIONS
 ***********************************************************************/

void init(int reinit) {
    int i, j;
    memset(&B1, 0, sizeof(Body));
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 64; j++) {
            B1.texture[i][j].r = 255;
            B1.texture[i][j].g = 255;
            B1.texture[i][j].b = 0;
            B1.texture[i][j].a = 255;
        }
    }
    B1.mass = 1.99 * pow(10, 30);
    B1.radius = 100;

    memset(&B2, 0, sizeof(Body));
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 64; j++) {
            B2.texture[i][j].r = 0;
            B2.texture[i][j].g = 0;
            B2.texture[i][j].b = 255;
            B2.texture[i][j].a = 255;
        }
    }

    B2.mass = 1.90 * pow(10, 28);
    B2.radius = 80;
    B2.a = B2.b = 10000;    // 7.7783*pow(10,8);
    B2.e = 1;

#ifdef DEBUG
    printf("B1.mass=%lf\nB2.mass=%lf\nB2.a=%lf\n", B1.mass, B2.mass, B2.a);
#endif

    memset(&B3, 0, sizeof(Body));
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 64; j++) {
            B3.texture[i][j].r = 128;
            B3.texture[i][j].g = 0;
            B3.texture[i][j].b = 128;
            B3.texture[i][j].a = 255;
        }
    }

    B3.mass = 2.0 * pow(10, 10);
    B3.radius = 50;

    B3.p.x = random_d(-10000, 10000);
    B3.p.y = random_d(-10000, 10000);
    B3.p.z = random_d(-10000, 10000);

    B3.v.x = random_d(-700, 700);
    B3.v.y = random_d(-700, 700);
    B3.v.z = random_d(-700, 700);

#ifdef DEBUG
    printf("B3.p = {%lf,%lf,%lf}\n", B3.p.x, B3.p.y, B3.p.z);
#endif

    /* now the lagrange points */
    memset(lpoints, 0, 5 * sizeof(LagrangePoint));

    RenderText = 1;
    RenderOrbit = 0;
    RenderMovement = 1;
    RenderHelp = 0;
    RenderVectorField = 0;

    for (B3_Trail.index = 0; B3_Trail.index < TRAIL_LEN; B3_Trail.index++) {
        B3_Trail.trail[B3_Trail.index].x = B3.p.x;
        B3_Trail.trail[B3_Trail.index].y = B3.p.y;
        B3_Trail.trail[B3_Trail.index].z = B3.p.z;
    }
    B3_Trail.index = 0;

    if (reinit != 0) return;

    initcamera();
    initscreen();

#ifdef RENDER_BACKGROUNDSTARS
    initstars();
#endif
}

/***********************************************************************
 *STATIC FUNCTIONS
 ***********************************************************************/
#ifdef RENDER_BACKGROUNDSTARS
static void initstars(void) {
    int i;
    double theta, phi, r;

    r = 1000000;

    for (i = 0; i < NUM_STARS; i++) {
        srand((unsigned)time(NULL));
        theta = random_d(-2 * PI, 2 * PI);
        phi = random_d(0, PI);
        BackgroundStars[i].x = r * cos(theta) * cos(PI / 2 - phi);
        BackgroundStars[i].y = r * sin(theta) * cos(PI / 2 - phi);
        BackgroundStars[i].z = r * cos(phi);
    }
}
#endif

/***********************************************************************
 *END
 ***********************************************************************/
