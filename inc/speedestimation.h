#ifndef SPEEDESTIMATION_H
#define SPEEDESTIMATION_H


#include "../inc/Records/records.h"


// Remove database connection methods from header file

void establishConnection();

void closeConnetion();

double calculateDistance(Stop* fromStop, Stop* toStop);

long calculateTransitTime(Stop* fromStop, Stop* toStop);



#endif
