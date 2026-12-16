/*
 * Example / test for udo_latLngToHex2d.
 *
 * udo_latLngToHex2d converts a latitude/longitude (in radians) into the
 * icosahedral face containing it and 2D hex coordinates (Vec2d) relative to
 * that face's centre, scaled for the given H3 resolution.
 *
 * This program:
 *   1. Prints the face and Vec2d for a few well-known places at one resolution.
 *   2. Shows how the Vec2d grows by sqrt(7) per resolution step.
 *   3. Cross-checks the result against the public API: converting the face and
 *      Vec2d to an H3 index must give the same cell as latLngToCell.
 *
 * Note: udo_latLngToHex2d is an internal (non-public) function, so this
 * example includes internal headers and must be built against the h4 build.
 */

#include <math.h>
#include <stdio.h>

#include "coordijk.h"
#include "faceijk.h"
#include "h3Index.h"
#include "h3api.h"

typedef struct {
    const char *name;
    double latDeg;
    double lngDeg;
} Place;

/* Returns 1 if udo_latLngToHex2d agrees with latLngToCell, 0 otherwise.
 *
 * The face + Vec2d are converted to IJK coordinates and then to an H3 index,
 * which must equal the cell that latLngToCell returns. (Comparing FaceIJK
 * directly would not work: near icosahedron edges a cell's "home" face can
 * differ from the face nearest the point, while both describe the same cell.)
 */
static int checkAgainstH3(const LatLng *g, int res) {
    FaceIJK fijk;
    Vec2d v;
    udo_latLngToHex2d(g, res, &fijk.face, &v);
    _hex2dToCoordIJK(&v, &fijk.coord);
    H3Index fromHex2d = _faceIjkToH3(&fijk, res);

    H3Index expected;
    if (latLngToCell(g, res, &expected) != E_SUCCESS) return 0;

    return fromHex2d == expected;
}

int main(void) {
    const Place places[] = {
        {"San Francisco", 37.7749, -122.4194},
        {"Newcastle upon Tyne", 54.9783, -1.6178},
        {"Lagos", 6.5244, 3.3792},
        {"Sydney", -33.8688, 151.2093},
        {"North Pole", 90.0, 0.0},
    };
    const int numPlaces = sizeof(places) / sizeof(places[0]);
    const int res = 9;

    /* 1. Face and Vec2d for each place */
    printf("1. udo_latLngToHex2d at resolution %d\n", res);
    printf("%-22s %5s %14s %14s\n", "place", "face", "x", "y");
    for (int i = 0; i < numPlaces; i++) {
        LatLng g = {degsToRads(places[i].latDeg),
                    degsToRads(places[i].lngDeg)};
        int face;
        Vec2d v;
        udo_latLngToHex2d(&g, res, &face, &v);
        printf("%-22s %5d %14.6f %14.6f\n", places[i].name, face, v.x, v.y);
    }

    /* 2. Same point across resolutions: distance from face centre grows by
     *    sqrt(7) per step (the angle also rotates on odd, Class III, res). */
    printf("\n2. %s across resolutions\n", places[0].name);
    printf("%3s %5s %14s %14s %14s\n", "res", "face", "x", "y", "|v|");
    LatLng sf = {degsToRads(places[0].latDeg), degsToRads(places[0].lngDeg)};
    for (int r = 0; r <= 5; r++) {
        int face;
        Vec2d v;
        udo_latLngToHex2d(&sf, r, &face, &v);
        printf("%3d %5d %14.6f %14.6f %14.6f\n", r, face, v.x, v.y,
               sqrt(v.x * v.x + v.y * v.y));
    }

    /* 3. Cross-check against latLngToCell over a grid of points and all
     *    resolutions. */
    int checks = 0, failures = 0;
    for (double lat = -89.5; lat <= 89.5; lat += 2.5) {
        for (double lng = -179.5; lng <= 179.5; lng += 2.5) {
            LatLng g = {degsToRads(lat), degsToRads(lng)};
            for (int r = 0; r <= MAX_H3_RES; r++) {
                checks++;
                if (!checkAgainstH3(&g, r)) {
                    failures++;
                    if (failures <= 5)
                        printf("  mismatch at lat=%.2f lng=%.2f res=%d\n",
                               lat, lng, r);
                }
            }
        }
    }
    printf("\n3. Cross-check against latLngToCell: %d/%d agree\n",
           checks - failures, checks);

    if (failures == 0) {
        printf("PASS\n");
        return 0;
    }
    printf("FAIL\n");
    return 1;
}
