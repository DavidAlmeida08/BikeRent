#ifndef RENTALS_H
#define RENTALS_H

#include "../headers/main.h"

RENTAL* get_rentals_from_instalation(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count);
RENTAL* get_rentals_from_data(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count);

#endif // RENTALS_H