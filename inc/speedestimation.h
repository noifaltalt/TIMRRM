#ifndef SPEEDESTIMATION_H
#define SPEEDESTIMATION_H

#include <sqlite3.h>

// Remove database connection methods from header file

void establishConnection();

void closeConnetion();

double calculateDistance();




#endif
