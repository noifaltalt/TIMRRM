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

Point make_point(double lat, double lon){
    Point p = { .lat = lat, .lon = lon};
    return p;
}

Txsg make_txsg(Point startpoint, Point endpoint){
    Txsg txsg = { .startpoint = startpoint, .endpoint = endpoint};
    return txsg;
}

TransportSegment make_transportSegment(Txsg start, Txsg end){
    TransportSegment transportSegment = { .start = start, .end = end};
    return transportSegment;
}
