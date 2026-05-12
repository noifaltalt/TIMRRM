#ifndef SPEEDESTIMATION_H
#define SPEEDESTIMATION_H

#include "records/records.h"
#include "sqlite3.h"

extern double calculateSpeed(Stop* fromStop, Stop* toStop);
extern double calculateDistance(Coordinates toStop, Coordinates fromStop);
extern long calculateTransitTime(long arrival_time, long departure_time);

#endif
