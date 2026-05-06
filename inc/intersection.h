#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "../inc/Records/records.h"
#include <stdlib.h>

typedef struct {
    Point* data;
    size_t size;
    size_t capacity;
} Intersection;

Intersection init(Intersection* list);

void intersection_append(Intersection* list, Point p);

void intersection_extend(Intersection* dst, const Intersection* src);

void intersection_free(Intersection* list);

void computeIntersection(Point roadStart, Point roadEnd, Point railStart, Point railEnd, Intersection* out);

void intersect_two_segments(const Txsg* road_seg, const Txsg* rail_seg, Intersection* out);

void intersect_one_segment(const Txsg* road_seg, const Txsg* rail, size_t rail_count, Intersection* out);

void intersections(const Txsg* roads, size_t road_count, const Txsg* rail, size_t rail_count, Intersection *out);


#endif
