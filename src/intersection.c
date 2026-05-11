#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <stdint.h>
#include <stdlib.h>

#include "intersection.h"
#include "datastructs/dynamic_array.h"
#include "datastructs/queue.h"
#include "records/records.h"

DYNAMIC_ARRAY_DEFINE(Coordinates)
QUEUE_DEFINE(Coordinates)

//Note: with some luck we can take the pointer and to the array

/*
 * computeIntersection
 * Calculates an intersection points between 4 sets of Coordinates. Returns either a 1, if an intersection point is found, or 0
 * if an intersection point is not found
 *
 * The data definition for the Coordinates structure can be found in /inc/records/records.h
 */
Coordinates computeIntersection(Coordinates roadStart, Coordinates roadEnd, Coordinates railStart, Coordinates railEnd){
	Coordinates intersection = {
   		intersection.lat = (double) SIZE_MAX,
     	intersection.lon = (double) SIZE_MAX,
    };

	double r_lat = roadEnd.lat - roadStart.lat;
    double r_lon = roadEnd.lon - roadStart.lon;

    double s_lat = railEnd.lat - railStart.lat;
    double s_lon = railEnd.lat - railEnd.lon;

    double parallel = (r_lat * s_lon) - (r_lon - s_lat);

    if(SDL_fabs(parallel) < 1e-9) return intersection;

    double q_px = railStart.lon - roadStart.lon;
    double q_py = railStart.lat - roadStart.lat;

    double t = ((q_px * s_lon) - (q_py * s_lat)) / parallel;
    double u = ((q_px * r_lon) - (q_px * r_lat)) / parallel;

    if (t >= 0 && t <= 1 && u >= 0 && u <= 1) {
        intersection.lat = roadStart.lat + t * r_lat;
        intersection.lon = roadStart.lon + t * r_lon;
    }

    return intersection;
}

/*
 * intersectTwoSegments
 * Calculates the intersection point between a ROAD Txsg and a RAIL Txsg
 */
Coordinates intersectTwoSegments(const Txsg* road_seg, const Txsg* rail_seg){
    return computeIntersection(
        road_seg->start_point, road_seg->end_point, rail_seg->start_point, rail_seg->end_point
    );
}

/*
 * intersectOneSegment
 * Calculates the intersection point between a ROAD TxSG and a RAIL Network
 *
 * The definition of TxSG can be found in inc/records/records.h
 */
Coordinates intersectOneSegment(const Txsg* road_seg, const Txsg* rail, size_t rail_count){

    Coordinates intersection = {
        intersection.lat = (double) SIZE_MAX,
        intersection.lon = (double) SIZE_MAX,
    };

    if (rail_count == 0) return intersection;

    const Txsg* rail_seg = &rail[0];
    const Txsg* rest = rail + 1;
    //size_t rest_count = rail_count - 1;

    intersection = intersectTwoSegments(road_seg, rail_seg);
    intersectOneSegment(road_seg, rest, rail_count);

    return intersection;
}

/*
 * intersections
 * Calculates the intersection points between a ROAD Network and a RAIL Network
 *
 *
 */
void intersections(const Txsg* roads, size_t road_count, const Txsg* rail, size_t rail_count, Intersection *out){
    if (road_count == 0) return;

    const Txsg* road_seg = &roads[0];

    const Txsg* rest = roads + 1;
    size_t rest_count = road_count -1;

    Coordinates intersection = intersectOneSegment(road_seg, rail, rail_count);
    intersections(rest, rest_count, rail, rail_count, out);

    out->point = intersection;
}
