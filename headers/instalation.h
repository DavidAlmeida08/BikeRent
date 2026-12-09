#ifndef INSTALATION_H
#define INSTALATION_H

#include <stdio.h>
#include "../headers/main.h"

#define BICICLETAS_INSTALATION_TXT "./instalation_files/Bicicletas_instalacao.txt"
#define TARIFARIO_INSTALATION_TXT "./instalation_files/Tarifario_instalacao.txt"

#define INITIAL_LINE_BIKE 3   // initial line for the Bike instalation file

void install_bikes(BIKE** bike_array, unsigned int* bike_count, int mode);
void install_fees(FEE* btt_fee, FEE* estrada_fee, FEE* infantil_fee, FEE* eletrica_fee, int mode);
BIKE* create_bike_array(FILE* instalation_file, unsigned int* bike_count);
void create_fees(FILE* instalation_file , FEE* btt_fee, FEE* estrada_fee, 
            FEE* infantil_fee, FEE* eletrica_fee);

#endif