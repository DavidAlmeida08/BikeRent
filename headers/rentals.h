#pragma once

#include "../headers/main.h"

#define INITIAL_LINE_RENTALS 3

RENTAL* get_rentals_from_instalation(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count);
RENTAL* get_rentals_from_data(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count);
void create_rental(BIKE* bike_array, unsigned int bike_count, RENTAL* rentals_array, unsigned int* rental_count);
void finish_rental(RENTAL* rentals_array, unsigned int* rental_count, int rental_id);