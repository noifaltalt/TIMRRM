#ifndef INTERSECTION_H
#define INTERSECTION_H

#include <stdlib.h>
#include "records/records.h"
#include "datastructs/queue.h"

typedef struct _Intersection Intersection;

QUEUE_DECLARE(Coordinates)

Coordinates computeIntersection(Coordinates roadStart, Coordinates roadEnd, Coordinates railStart, Coordinates railEnd);
Coordinates intersectTwoSegments(const Txsg* road_seg, const Txsg* rail_seg);
Coordinates intersect_one_segment(const Txsg* road_seg, const Txsg* rail, size_t rail_count);
void intersections(const Txsg* roads, size_t road_count, const Txsg* rail, size_t rail_count, Intersection *out);

#endif
