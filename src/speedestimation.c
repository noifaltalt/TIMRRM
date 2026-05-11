#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_log.h>

#include "speedestimation.h"

#define EARTH_RADIUS_METERS 6371000.0

double calculateDistance(Stop* fromStop, Stop* toStop){
    double phi1 = fromStop->stop_coords.lat * SDL_PI_D / 180.0;
    double phi2 = toStop->stop_coords.lat * SDL_PI_D / 180.0;
    double deltaPhi = (toStop->stop_coords.lat - fromStop->stop_coords.lat) * SDL_PI_D / 180.0;
    double deltaLambda = (toStop->stop_coords.lon - fromStop->stop_coords.lon) * SDL_PI_D / 180.0;

    double a = SDL_pow(SDL_sin(deltaPhi / 2.0), 2.0) +
               SDL_cos(phi1) * SDL_cos(phi2) *
               SDL_pow(SDL_sin(deltaLambda / 2.0),2);

    double c = 2.0 * SDL_atan2(SDL_sqrt(a), SDL_sqrt(1.0 - a));

    return EARTH_RADIUS_METERS * c;

}

long calculateTransitTime(Stop* fromStop, Stop* toStop){
    long totalTravelTime = toStop->arrival_time - fromStop->departure_time;

    return totalTravelTime;
}
