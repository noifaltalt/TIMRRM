#ifndef RECORDS_H
#define RECORDS_H

typedef struct {
    double lat;
    double lon;
} Point;

typedef struct {
    Point startpoint;
    Point endpoint;
} Txsg;

typedef struct {
    Txsg start;
    Txsg end;
} TransportSegment;

typedef struct {
    Point stopCoords;
    long arrival_time;
    long departure_time;
} Stop;

#endif
