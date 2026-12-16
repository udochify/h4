// #include <h3/h3api.h>
#include "h3api.h"
#include <inttypes.h>
#include <stdio.h>
#include <vec3d.h>
#include <faceijk.h>


int main(int argc, char *argv[]) {
    Vec3d v1 = {0.1, 0.2, 0.3};
    Vec3d v2 = {0.4, 0.5, 0.6};

    double azimuth = udo_test_vec3AzimuthRads(v1, v2);
    printf("v1: (%f, %f, %f)\n", v1.x, v1.y, v1.z);
    printf("v2: (%f, %f, %f)\n", v2.x, v2.y, v2.z);
    printf("Azimuth: %f\n", azimuth);
    printf("Testing UDOs\n");
}