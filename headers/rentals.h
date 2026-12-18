#ifndef RENTALS_H
#define RENTALS_H

#include "../headers/main.h"

#define INITIAL_LINE_RENTALS 3

#define MIN_HOUR 0
#define MAX_HOUR 23
#define MIN_MINUTE 0
#define MAX_MINUTE 59

RENTAL* get_rentals_from_instalation(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count);
RENTAL* get_rentals_from_data(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count);
void create_rental(BIKE* bike_array, unsigned int bike_count, RENTAL* rentals_array, unsigned int* rental_count);

#endif // RENTALS_H