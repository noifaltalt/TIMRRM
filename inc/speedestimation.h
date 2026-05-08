#ifndef SPEEDESTIMATION_H
#define SPEEDESTIMATION_H

#include "records/records.h"
#include "sqlite3.h"

// Remove database connection methods from header file
extern void establishConnection(void);
extern void closeConnetion(void);
extern double calculateDistance(Stop* fromStop, Stop* toStop);
extern long calculateTransitTime(Stop* fromStop, Stop* toStop);

#endif
