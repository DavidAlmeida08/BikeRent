#include <stdio.h>
#include <string.h>
#include "../headers/main.h"
#include "../headers/instalation.h"
#include "../headers/utils.h"


/**
  @brief Runs the initial installation by loading bikes and fees from files and updating config.txt.
  @param bike_array Pointer to the BIKE array pointer to be allocated and populated.
  @param btt_fee Pointer to the FEE struct for BTT bikes.
  @param estrada_fee Pointer to the FEE struct for ESTRADA bikes.
  @param infantil_fee Pointer to the FEE struct for INFANTIL bikes.
  @param eletrica_fee Pointer to the FEE struct for ELETRICA bikes.
*/
void run_instalation(BIKE** bike_array, FEE* btt_fee, FEE* estrada_fee,
            FEE* infantil_fee, FEE* eletrica_fee) {

    FILE* bike_instalation = safe_fopen(BICICLETAS_INSTALATION_TXT, "r");
    *bike_array = create_bike_array(bike_instalation);
    fclose(bike_instalation);

    FILE* fees_instalation = safe_fopen(TARIFARIO_INSTALATION_TXT, "r");
    create_fees(fees_instalation, btt_fee, estrada_fee, infantil_fee, eletrica_fee);
    fclose(fees_instalation);

    // Update the value in the config value
    FILE* config_file = safe_fopen(CONFIG_TXT, "w");
    fprintf(config_file, "true");
    fclose(config_file);
    printf("Instalation complete\n");
}

/**
  @brief Reads bike data from the installation file and creates an array of BIKE structs.
  @param installation_file Pointer to the installation file opened in read mode.
  @param out_count Pointer where the total number of successfully read bikes will be stored.
  @return BIKE* Pointer to the dynamically allocated array, or NULL if any parameter is invalid.
*/
BIKE* create_bike_array(FILE* installation_file) {
    // Allocate space for the array of BIKE structs
    BIKE* arr = (BIKE*)safe_allocation(MAX_CAPACITY * sizeof(BIKE));
    
    char line[256];
    unsigned int current = 1;
    unsigned int count = 0;   // Array index

    while (fgets(line, sizeof(line), installation_file) != NULL) {
        if (current < INITIAL_LINE_BIKE) {
            current++;
            continue;
        }

        if (count >= MAX_CAPACITY) break;

        // Scan elementes of the line(id, type, state) into the struct
        if (sscanf(line, "%d %s %c", &arr[count].id, arr[count].type, &arr[count].state) != 3) {
            current++;
            continue;
        }

        count++;
        current++;
    }

    return arr;
}

/**
  @brief Reads tariff data from the installation file and populates the FEE structs for each bike type.
  @param instalation_file Pointer to the tariff installation file opened in read mode.
  @param btt_fee Pointer to the FEE struct for BTT bikes.
  @param estrada_fee Pointer to the FEE struct for ESTRADA bikes.
  @param infantil_fee Pointer to the FEE struct for INFANTIL bikes.
  @param eletrica_fee Pointer to the FEE struct for ELETRICA bikes.
*/
void create_fees(FILE* instalation_file, FEE* btt_fee, FEE* estrada_fee,
            FEE* infantil_fee, FEE* eletrica_fee) {

    char line[256];
    char type[MAX_TYPE_LEN];
    float hourly = 0.0f;
    float daily = 0.0f;

    while (fgets(line, sizeof(line), instalation_file) != NULL) {
        if (sscanf(line, "%s %f %f", type, &hourly, &daily) != 3) {
            continue;
        }

        // Chose target based on type read in the file
        FEE* target = NULL;
        if (strcmp(type, "BTT") == 0) {
            target = btt_fee;
        } else if (strcmp(type, "ESTRADA") == 0) {
            target = estrada_fee;
        } else if (strcmp(type, "INFANTIL") == 0) {
            target = infantil_fee;
        } else if (strcmp(type, "ELETRICA") == 0) {
            target = eletrica_fee;
        }

        // Set struct fields with the values from the file
        if (target != NULL) {
            target->hourly_price = hourly;
            target->dayly_price = daily;
        }
    }
}
