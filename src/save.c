#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"
#include "../headers/utils.h"

/**
  @brief Saves the bike array to the persistent bikes data file.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of bikes currently stored in the array.
*/
void save_bikes(BIKE* bike_array, unsigned int bike_count){
    FILE* bike_file = safe_fopen(BICICLETAS_TXT, "wb"); 

    fprintf(bike_file, "<id> <tipo> <estado>\n\n");  
    for (unsigned int i = 0; i < bike_count; i++) {
        fprintf(bike_file, "%d %s %c\n", bike_array[i].id, bike_array[i].type, bike_array[i].state);
    }

    fclose(bike_file);
}

/**
  @brief Saves the tariff prices for each bike type to the persistent tariff data file.
  @param btt_fee Pointer to the FEE struct for BTT bikes.
  @param estrada_fee Pointer to the FEE struct for ESTRADA bikes.
  @param infantil_fee Pointer to the FEE struct for INFANTIL bikes.
  @param eletrica_fee Pointer to the FEE struct for ELETRICA bikes.
*/
void save_fees(FEE* btt_fee, FEE* estrada_fee, FEE* infantil_fee, FEE* eletrica_fee) {
    FILE* fees_file = safe_fopen(TARIFARIO_TXT, "wb");

    fprintf(fees_file, "<tipo> <precoHora> <precoDia>\n");
    fprintf(fees_file, "BTT %f %f\n", btt_fee->hourly_price, btt_fee->dayly_price);
    fprintf(fees_file, "ESTRADA %f %f\n", estrada_fee->hourly_price, estrada_fee->dayly_price);
    fprintf(fees_file, "ELETRICA %f %f\n", eletrica_fee->hourly_price, eletrica_fee->dayly_price);
    fprintf(fees_file, "INFANTIL %f %f\n", infantil_fee->hourly_price, infantil_fee->dayly_price);

    fclose(fees_file);
}
