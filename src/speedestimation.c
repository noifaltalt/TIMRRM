#include <math.h>
#include "sqlite3.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "records/records.h"

/*
 * Methods related to establishing a database connection should go into the initializer, not here
 */
sqlite3 *db;
char *zErrMsg = 0;
int rc;

void establishConnection(void) {

    rc = sqlite3_open("timrrn.sqlite", &db);

    if(rc){
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    } else {
        fprintf(stderr, "Opened database sucessfuly");
    }
}

void closeConnection(void){
    sqlite3_close(db);
}
