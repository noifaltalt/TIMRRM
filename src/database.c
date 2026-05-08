#include <SDL3/SDL_log.h>

#include "sqlite3.h"

#define EARTH_RADIUS_METERS 6371000.0

/*
 * Methods related to establishing a database connection should go into the initializer, not here
 */
sqlite3 *db;
char *zErrMsg = 0;
int rc;

void establishConnection(void) {
    rc = sqlite3_open("timrrn.sqlite", &db);

    SDL_LogInfo(0, "Opening database");
    if (rc) {
        SDL_LogError(0, "Can't open database: %s\n", sqlite3_errmsg(db));
        return;
    }
}

void closeConnection(void){
    sqlite3_close(db);
}
