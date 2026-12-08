#ifndef SAVE_H
#define SAVE_H

#include <stdio.h>
#include "../headers/main.h"

#define BICICLETAS_TXT "./data/bicicletas.txt"
#define TARIFARIO_TXT "./data/tarifario.txt"

void save_bikes(BIKE* bike_array);
void save_fees(FEE* btt_fee, FEE* estrada_fee, FEE* infantil_fee, FEE* eletrica_fee);

#endif // SAVE_H