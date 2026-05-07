#ifndef RECORDS_H
#define RECORDS_H

typedef struct _Coordinates {
    double lat;
    double lon;
} Coordinates;

typedef struct _Txsg {
    Coordinates start_point;
    Coordinates end_point;
} Txsg;

typedef struct {
    Txsg start;
    Txsg end;
} TransportSegment;

typedef struct _Stop {
    Coordinates stop_coords;
    long arrival_time;
    long departure_time;
} Stop;

#endif
