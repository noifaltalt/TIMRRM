#include <SDL3/SDL_log.h>
#include <SDL3/SDL_time.h>
#include <stdio.h>

#include "sqlite3.h"
#include "records/records.h"
#include "datastructs/dynamic_array.h"

#define EARTH_RADIUS_METERS 6371000.0
DYNAMIC_ARRAY_DEFINE(Trip)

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

/*
 * Method to add routeId to Trip struct
 */
void routeId(void){

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT route_id FROM routes", -1, &stmt, NULL);

    while(sqlite3_step(stmt) == SQLITE_ROW){
        Trip trip = {
            trip.trip_id = (int) SIZE_MAX,
            trip.route_id = sqlite3_column_int(stmt,0),
        };
    }

    SDL_LogInfo(4, "Routes loaded succsefully");
    sqlite3_finalize(stmt);
}

/*
 * Method to get tripId for a train route
 * Needs route_id from trip struct in order for it to get trip_id
 *
 */
void tripId(Trip trip){

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, "SELECT trip_id FROM trips WHERE route_id = ?", -1, &stmt, NULL);

    sqlite3_bind_int(stmt,1,trip.route_id);

    while(sqlite3_step(stmt) == SQLITE_ROW){
        int trip_id = sqlite3_column_int(stmt,0);

        trip.trip_id = (int) trip_id;

    }

    SDL_LogInfo(4,"Trips loaded succesfully");
    sqlite3_finalize(stmt);
}

/*
 * Method for extracting arrival time to a station
 * Needs the stop pointer for the stop_id, and the Trip pointer for the trip_id
 * Adds the arrival time into the arrival_time var in Stop struct
 *
 */
void arr_time(Stop* toStop, Trip trip){

    // this can be done with time.h
    // we might need to account for UTC +2 [EET] (UTC +3 [EEST])
    // current implementation gets local time of user
    SDL_Time ticks;
    SDL_DateTime dt;
    SDL_GetCurrentTime(&ticks);
    SDL_TimeToDateTime(ticks, &dt,true);

    char current_time[9];
    snprintf(current_time, sizeof(current_time), "%02d:%02d:%02d" ,dt.hour,dt.minute,dt.second);

    sqlite3_stmt *statement;
    sqlite3_prepare_v2(db, "SELECT arrival_time FROM stop_times WHERE stop_id = ? AND trip_id = ? AND arrival_time >= ?",-1,&statement,NULL);

    sqlite3_bind_int(statement, 1, toStop->stop_id);
    sqlite3_bind_int(statement, 2, trip.trip_id);
    sqlite3_bind_text(statement, 3, current_time,-1,SQLITE_TRANSIENT);

    while(sqlite3_step(statement) == SQLITE_ROW){
        const char* arrival_time_char = (const char*) sqlite3_column_text(statement,0);

        int hours, minutes, seconds;
        sscanf(arrival_time_char, "%d:%d:%d", &hours, &minutes, &seconds);

        hours = hours / 3600;
        minutes = minutes / 60;

        long arrival_time = hours + minutes + seconds;

        toStop->arrival_time = arrival_time;

    }

    sqlite3_finalize(statement);
}


/*
 * Method for extracting departure time from a station
 * Needs the from Stop pointer for the stop_id, and the Trip pointer for the trip id
 * Adds the departure time into the long departure_time var in Stop struct
 *
 */
void dep_time(Stop* fromStop, Trip trip){

    // this can be done with time.h
    // we might need to account for UTC +2 [EET] (UTC +3 [EEST])
    // current implementation gets local time of user
    SDL_Time ticks;
    SDL_DateTime dt;
    SDL_GetCurrentTime(&ticks);
    SDL_TimeToDateTime(ticks, &dt,true);

    char current_time[9];
    snprintf(current_time, sizeof(current_time), "%02d:%02d:%02d" ,dt.hour,dt.minute,dt.second);


    sqlite3_stmt *statement;
    sqlite3_prepare_v2(db, "SELECT departure_time FROM stop_times WHERE stop_id = ? AND trip_id = ? AND departure_time >= ?",-1,&statement,NULL);

    sqlite3_bind_int(statement, 1, fromStop->stop_id);
    sqlite3_bind_int(statement, 2, trip.trip_id);
    sqlite3_bind_text(statement,3, current_time, -1, SQLITE_TRANSIENT);

    while(sqlite3_step(statement) == SQLITE_ROW){
        const char* departure_time_char = (const char*) sqlite3_column_text(statement,0);

        int hours, minutes, seconds;
        sscanf(departure_time_char, "%d:%d:%d", &hours, &minutes, &seconds);

        hours = hours / 3600;
        minutes = minutes / 60;

        long departure_time = hours + minutes + seconds;

        fromStop->departure_time = departure_time;

    }

    sqlite3_finalize(statement);
}
