#ifndef INSTALATION_H
#define INSTALATION_H

#include <stdio.h>
#include "../headers/main.h"

#define BICICLETAS_INSTALATION_TXT "./instalation_files/Bicicletas_instalacao.txt"
#define TARIFARIO_INSTALATION_TXT "./instalation_files/Tarifario_instalacao.txt"

#define INITIAL_LINE_BIKE 3   // initial line for the Bike instalation file

void run_instalation(BIKE** bike_array, FEE* btt_fee, FEE* estrada_fee,
            FEE* infantil_fee, FEE* eletrica_fee);
BIKE* create_bike_array(FILE* instalation_file);
void create_fees(FILE* instalation_file , FEE* btt_fee, FEE* estrada_fee, 
            FEE* infantil_fee, FEE* eletrica_fee);

#endif