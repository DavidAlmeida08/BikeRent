#ifndef SAVE_H
#define SAVE_H

#include "../headers/main.h"

void save_bikes(BIKE* bike_array, unsigned int bike_count);
void save_fees(FEE* btt_fee, FEE* estrada_fee, FEE* infantil_fee, FEE* eletrica_fee);
void save_rentals(RENTAL* rental_array, unsigned int rentals_count);

#endif // SAVE_H