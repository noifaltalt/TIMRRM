#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_log.h>

#include "speedestimation.h"

#define EARTH_RADIUS_METERS 6371000.0

double calculateSpeed(Stop* fromStop, Stop* toStop){

    long travelTime = calculateTransitTime(toStop->arrival_time, fromStop->departure_time);
    double distance = calculateDistance(toStop->stop_coords,fromStop->stop_coords);

    double speed = distance / travelTime;

    return speed;
}


/*
 * Haversine distance calculation will give straight line from Point A to Point B
 * A different implementation or possibly a routing algorithm is needed to give a proper route estimation
 * and distance calculator
 */
double calculateDistance(Coordinates toStop, Coordinates fromStop){
    double phi1 = fromStop.lat * SDL_PI_D / 180.0;
    double phi2 = toStop.lat * SDL_PI_D / 180.0;
    double deltaPhi = (toStop.lat - fromStop.lat) * SDL_PI_D / 180.0;
    double deltaLambda = (toStop.lon - fromStop.lon) * SDL_PI_D / 180.0;

    double a = SDL_pow(SDL_sin(deltaPhi / 2.0), 2.0) +
               SDL_cos(phi1) * SDL_cos(phi2) *
               SDL_pow(SDL_sin(deltaLambda / 2.0),2);

    double c = 2.0 * SDL_atan2(SDL_sqrt(a), SDL_sqrt(1.0 - a));

    return EARTH_RADIUS_METERS * c;

}

long calculateTransitTime(long arrival_time, long departure_time){
    long totalTravelTime = arrival_time - departure_time;

    return totalTravelTime;
}
