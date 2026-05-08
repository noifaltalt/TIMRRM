#ifndef INTERSECTION_H
#define INTERSECTION_H

#include <stdlib.h>
#include "records/records.h"
#include "datastructs/queue.h"

typedef struct _Intersection { Coordinates point; } Intersection;

QUEUE_DECLARE(Coordinates)

extern Coordinates computeIntersection(Coordinates roadStart, Coordinates roadEnd, Coordinates railStart, Coordinates railEnd);
extern Coordinates intersectTwoSegments(const Txsg* road_seg, const Txsg* rail_seg);
extern Coordinates intersectOneSegment(const Txsg* road_seg, const Txsg* rail, size_t rail_count);
extern void intersections(const Txsg* roads, size_t road_count, const Txsg* rail, size_t rail_count, Intersection *out);

#endif
