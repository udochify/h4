#include <inttypes.h>

#include "h3api.h"
#include "h3Index.h"

typedef struct {
    const char *name;
    double latDeg;
    double lngDeg;
} Place;

int main(void) {
    const Place place = {"Newcastle upon Tyne", 54.9781, -1.6175};

    const int res = 3;
    H3Index h3;
    int face;
    Vec2d v_place;
    Vec2d v_cell;

    LatLng g = {degsToRads(place.latDeg), degsToRads(place.lngDeg)};

    udo_latLngToHex2d(&g, res, &face, &v_place);

    printf("Place 2d Hex:\n");
    printf("%-22s %5d %14.6f %14.6f\n", place.name, face, v_place.x, v_place.y);

    latLngToCell(&g, res, &h3);

    cellToHex2d(h3, &face, &v_cell);

    printf("Cell 2d Hex:\n");
    printf("%20" PRIx64 " %5d %14.6f %14.6f\n", h3, face, v_cell.x, v_cell.y);    
}
