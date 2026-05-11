#ifndef DATABASE_H
#define DATABASE_H

#include <records/records.h>

void establishConnection(void);

void closeConnection(void);

void routeId(void);

void tripId(Trip* trip);

void arr_time(Stop* toStop, Trip* trip);

void dep_time(Stop* fromStop, Trip* trip);


#endif
