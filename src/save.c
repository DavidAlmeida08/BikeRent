#include <stdio.h>
#include "../headers/main.h"
#include "../headers/utils.h"

/**
  @brief Saves the bike array to the persistent binary bikes file.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of bikes currently stored in the array.
*/
void save_bikes(BIKE* bike_array, unsigned int bike_count) {
    FILE* bike_file = safe_fopen(BICICLETAS_BIN, "wb");

    fwrite(&bike_count, sizeof(unsigned int), 1, bike_file);
    fwrite(bike_array, sizeof(BIKE), bike_count, bike_file);

    fclose(bike_file);
}

/**
  @brief Saves the tariff prices for each bike type to the persistent binary tariff file.
  @param btt_fee Pointer to the FEE struct for BTT bikes.
  @param estrada_fee Pointer to the FEE struct for ESTRADA bikes.
  @param infantil_fee Pointer to the FEE struct for INFANTIL bikes.
  @param eletrica_fee Pointer to the FEE struct for ELETRICA bikes.
*/
void save_fees(
    FEE* btt_fee, FEE* estrada_fee,
    FEE* infantil_fee, FEE* eletrica_fee
) {
    FILE* fees_file = safe_fopen(TARIFARIO_BIN, "wb");

    fwrite(btt_fee, sizeof(FEE), 1, fees_file);
    fwrite(estrada_fee, sizeof(FEE), 1, fees_file);
    fwrite(infantil_fee, sizeof(FEE), 1, fees_file);
    fwrite(eletrica_fee, sizeof(FEE), 1, fees_file);

    fclose(fees_file);
}

/**
  @brief Saves the rental array to the persistent binary rentals file.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rentals_count Number of rentals currently stored in the array.
*/
void save_rentals(RENTAL* rental_array, unsigned int rentals_count) {
    FILE* rentals_file = safe_fopen(RENTALS_BIN, "wb");

    fwrite(&rentals_count, sizeof(unsigned int), 1, rentals_file);
    // Write each rental struct followed by its bike ID so pointers can be rebuilt on load
    for (unsigned int i = 0; i < rentals_count; i++) {
        int bike_id = (rental_array[i].bike != NULL) ? rental_array[i].bike->id : 0;
        fwrite(&rental_array[i], sizeof(RENTAL), 1, rentals_file);
        fwrite(&bike_id, sizeof(int), 1, rentals_file);
    }

    fclose(rentals_file);
}