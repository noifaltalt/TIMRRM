#include <math.h>
#include <sqlite3.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "../inc/Records/records.h"

#define EARTH_RADIUS 6371000.0

/*
 * Methods related to establishing a database connection should go into the initializer, not here
 */
sqlite3 *db;
char *zErrMsg = 0;
int rc;


void establishConnection() {

    rc = sqlite3_open("timrrn.sqlite", &db);

    if(rc){
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    } else {
        fprintf(stderr, "Opened database sucessfuly");
    }
}

void closeConnection(){
    sqlite3_close(db);
}

double calculateDistance(Stop* fromStop, Stop* toStop){

    double phi1 = fromStop->stopCoords.lat * M_PI / 180.0;
    double phi2 = toStop->stopCoords.lat * M_PI / 180.0;
    double deltaPhi = (toStop->stopCoords.lat - fromStop->stopCoords.lat) * M_PI / 180.0;
    double deltaLambda = (toStop->stopCoords.lon - fromStop->stopCoords.lon) * M_PI / 180.0;

    double a = pow(sin(deltaPhi / 2.0), 2) +
               cos(phi1) * cos(phi2) *
               pow(sin(deltaLambda / 2.0),2);

    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

    return EARTH_RADIUS * c;

}

long calculateTransitTime(Stop* fromStop, Stop* toStop){
    long totalTravelTime = toStop->arrival_time - fromStop->departure_time;

    return totalTravelTime;
}
