#pragma once

#include <stdio.h>
#include "../headers/main.h"

#define BICICLETAS_INSTALATION_TXT "./instalation_files/Bicicletas_instalacao.txt"
#define TARIFARIO_INSTALATION_TXT "./instalation_files/Tarifario_instalacao.txt"

BIKE* install_bikes(unsigned int* bike_count, int mode);
void install_fees(FEE* btt_fee, FEE* estrada_fee, FEE* infantil_fee, FEE* eletrica_fee, int mode);
BIKE* create_bike_array(FILE* instalation_file, unsigned int* bike_count);
void create_fees(FILE* instalation_file , FEE* btt_fee, FEE* estrada_fee, 
            FEE* infantil_fee, FEE* eletrica_fee);
void bike_to_maintenence(BIKE* bike_array, unsigned int bike_count, int bike_id);
void revert_bike_to_maintenence(BIKE* bike_array, unsigned int bike_count, int bike_id);
void link_bike_fees(BIKE* bike_array, unsigned int bike_count, FEE* btt_fee, FEE* estrada_fee,
            FEE* infantil_fee, FEE* eletrica_fee);