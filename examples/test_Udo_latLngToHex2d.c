#include "h3api.h"
#include "h3Index.h"

typedef struct {
    const char *name;
    double latDeg;
    double lngDeg;
} Place;

int main(void) {

    const Place place = {"Newcastle upon Tyne", 54.9783, -1.6178};

    LatLng g = {degsToRads(place.latDeg), degsToRads(place.lngDeg)};
    int face;
    Vec2d v;

    udo_latLngToHex2d(&g, 9, &face, &v);

    printf("%-22s %5d %14.6f %14.6f\n", place.name, face, v.x, v.y);

}
