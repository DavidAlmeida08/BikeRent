#ifndef INSTALATION_H
#define INSTALATION_H

#include <stdio.h>
#include "../headers/main.h"

#define INITIAL_LINE_BIKE 3   // iNitial line for the Bike instalation file

BIKE* create_bike_array(FILE* instalation_file, unsigned int* out_count);

#endif