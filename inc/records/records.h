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

typedef struct _Stop {
    int stop_id;
    Coordinates stop_coords;
    long arrival_time;
    long departure_time;
} Stop;

typedef struct _Trip {
    int trip_id;
    int route_id;
} Trip;

#endif
