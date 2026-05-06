#include "../inc/Records/records.h"

#include <stdlib.h>
#include <math.h>

// Make a dynamic array for Intersections
typedef struct {
    Point* data;
    size_t size;
    size_t capacity;
} Intersection;


Intersection init(Intersection* list){
    list->data = NULL;
    list->size = 0;
    list->capacity = 0;
}

void intersection_append(Intersection* list, Point p){
    if(list->size == list->capacity){
        list->capacity = list->capacity ? list->capacity * 2 : 4;
        list->data = realloc(list->data, list->capacity * sizeof(Point));
    }
    list->data[list->size++] = p;
}

void intersection_extend(Intersection* dst, const Intersection* src){
    for(size_t i = 0; i < src->size; i++){
        intersection_append(dst,src->data[i]);
    }
}

void intersection_free(Intersection* list){
    free(list->data);
    list->data = NULL;
    list->size = 0;
    list->capacity = 0;
}

void computeIntersection(Point roadStart, Point roadEnd, Point railStart, Point railEnd, Intersection *out){

    double r_lat = roadEnd.lat - roadStart.lat;
    double r_lon = roadEnd.lon - roadStart.lon;

    double s_lat = railEnd.lat - railStart.lat;
    double s_lon = railEnd.lat - railEnd.lon;

    double parallel = (r_lat * s_lon) - (r_lon - s_lat);

    if(fabs(parallel) < 1e-9){
        return;
    }

    double q_px = railStart.lon - roadStart.lon;
    double q_py = railStart.lat - roadStart.lat;

    double t = ((q_px * s_lon) - (q_py * s_lat)) / parallel;
    double u = ((q_px * r_lon) - (q_px * r_lat)) / parallel;

    if (t >= 0 && t <= 1 && u >= 0 && u <= 1){
        Point intersection = {
            .lat = roadStart.lat + t * r_lat,
            .lon = roadStart.lon + t * r_lon
        };
        intersection_append(out,intersection);
    }
}

void intersect_two_segments(const Txsg* road_seg, const Txsg* rail_seg, Intersection *out){
    computeIntersection(
        road_seg->startpoint, road_seg->endpoint, rail_seg->startpoint, rail_seg->endpoint, out
    );
}

void intersect_one_segment(const Txsg* road_seg, const Txsg* rail, size_t rail_count, Intersection *out){

    Intersection result;
    init(&result);

    if(rail_count == 0){
        return;
    }

    const Txsg* rail_seg = &rail[0];

    const Txsg* rest = rail + 1;
    size_t rest_count = rail_count - 1;

    intersect_two_segments(road_seg,rail_seg,out);

    intersect_one_segment(road_seg, rest, rail_count,out);

}

void intersections(const Txsg* roads, size_t road_count, const Txsg* rail, size_t rail_count, Intersection *out){

    if (road_count == 0){
        return;
    }

    const Txsg* road_seg = &roads[0];

    const Txsg* rest = roads + 1;
    size_t rest_count = road_count -1;

    intersect_one_segment(road_seg, rail, rail_count,out);
    intersections(rest,rest_count,rail,rail_count,out);

}
