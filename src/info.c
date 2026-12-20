#include <stdio.h>
#include "../headers/utils.h"
#include "../headers/main.h"
#include "../headers/rentals.h"

/**
  @brief Counts and prints the number of bikes by state (available, rented, maintenance, and T).
  @param array Pointer to the array of BIKE structs.
  @param bike_count Number of bikes currently stored in the array.
*/
void print_bikes(BIKE* array, unsigned int bike_count) {
    unsigned int rented = 0, available = 0, maintenence = 0;

    for (unsigned int i = 0; i < bike_count; i++) {
        char c = array[i].state;
        if (c == 'D') available++;
        if (c == 'M') maintenence++;
        if (c == 'A') rented++;
    }
    
    printf(
        "Bicicletas Disponíveis: %u\n"
        "Bicicletas Alugadas: %u\n"
        "Bicicletas em Manutenção: %u\n\n",
        available, rented, maintenence
    );
}

void print_rental_info(RENTAL* rental_array, unsigned int rental_count, int rental_id) {
    RENTAL* target = find_rental_by_id(rental_array, rental_count, rental_id);

    if (target == NULL) {
        printf("Aluguer nao encontrado.\n");
        return;
    }

    printf(
        "Aluguer ID: %d\n"
        "Data: %02d/%02d/%04d\n"
        "Tipo de Bicicleta: %s\n"
        "Hora de Inicio: %02d:%02d\n",
        target->id,
        target->date.day, target->date.mounth, target->date.year,
        target->bike->type,
        target->start_time.hour, target->start_time.minute
    );

    // Display rental status, end time or cancellation status 
    if (target->open == RENTAL_OPEN) printf("Hora de Fim: Em curso (--:--)\n\n");
    else if (target->open == RENTAL_CANCELLED) printf("Hora de fim: Aluguer Cancelado\n\n");
    else printf("Hora de Fim: %02d:%02d\n\n", target->end_time.hour, target->end_time.minute);
}