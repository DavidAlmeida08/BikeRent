#include <stdio.h>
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

/**
  @brief Saves the rental array to the persistent rentals data file.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rentals_count Number of rentals currently stored in the array.
*/
void save_rentals(RENTAL* rental_array, unsigned int rentals_count) {
    FILE* rentals_file = safe_fopen(RENTALS_TXT, "wb");

    fprintf(rentals_file, "<id> <bike_id> <dia_inicio> <mes_inicio> <ano_inicio> <hora_inicio> <dia_fim> <mes_fim> <ano_fim> <hora_fim> <aberto>\n\n");
    for (unsigned int i = 0; i < rentals_count; i++) {
        fprintf(rentals_file, "%d %d %d %d %d %02d:%02d %d %d %d %02d:%02d %d\n",
            rental_array[i].id,
            rental_array[i].bike->id,
            rental_array[i].date.day,
            rental_array[i].date.month,
            rental_array[i].date.year,
            rental_array[i].start_time.hour,
            rental_array[i].start_time.minute,
            rental_array[i].end_date.day,
            rental_array[i].end_date.month,
            rental_array[i].end_date.year,
            rental_array[i].end_time.hour,
            rental_array[i].end_time.minute,
            rental_array[i].open
        );
    }

    fclose(rentals_file);
}