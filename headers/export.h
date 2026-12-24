#pragma once

#include "../headers/main.h"

// Export modes 
#define ALL_BIKES '*'
#define AVAILABLE 'D'
#define RENTED 'A'
#define MAINTENECE 'M'
#define ALL_RENTALS 2

void export_data(
    BIKE* bike_array, unsigned int bike_count, 
    RENTAL* rental_array, unsigned int rental_count 
);
void export_bikes(BIKE* bike_array, unsigned int bike_count, char target);
void export_rentals(RENTAL* rental_array, unsigned int rental_count, int target);