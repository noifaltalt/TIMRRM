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

Point make_point(double lat, double lon);

Txsg make_txsg(Point startpoint, Point endpoint);

TransportSegment make_transportSegment(Txsg start, Txsg end);

#endif
