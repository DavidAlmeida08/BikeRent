#include <stdio.h>
#include <string.h>
#include "../headers/instalation.h"
#include "../headers/utils.h"
#include "../headers/main.h"

/**
  @brief Counts and prints the number of bikes by state (available, rented, maintenance, and T).
  @param array Pointer to the array of BIKE structs.
  @param bike_count Number of bikes currently stored in the array.
*/
void print_bikes(BIKE* array, unsigned int bike_count) {
    unsigned int rented = 0, available = 0, maintenence = 0, t = 0;

    for (unsigned int i = 0; i < bike_count; i++) {
        char c = array[i].state;
        if (c == 'D') available++;
        if (c == 'M') maintenence++;
        if (c == 'A') rented++;
        if (c == 'T') t++;
    }
    
    printf(
        "Bicicletas Disponíveis: %u\n"
        "Bicicletas Alugadas: %u\n"
        "Bicicletas em Manutenção: %u\n"
        "T: %u \n",
        available, rented, maintenence, t 
    );
}