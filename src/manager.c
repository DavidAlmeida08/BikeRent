#include <stdio.h>
#include <string.h>
#include "../headers/manager.h"
#include "../headers/utils.h"
#include "../headers/main.h"

/**
  @brief Loads bike data from either the text installation file or the saved binary session file.
  @param bike_count Pointer where the total number of loaded bikes will be stored.
  @param mode Loading mode (INSTALL for initial setup, GET_DATA for saved binary data).
  @return BIKE* Pointer to the dynamically allocated array of BIKE structs.
*/
BIKE* install_bikes(unsigned int* bike_count, int mode) {
    // Load from initial text file on first run, or from binary file on subsequent runs
    if (mode == INSTALL) {
        FILE* file = safe_fopen(BICICLETAS_INSTALATION_TXT, "r");
        BIKE* bike_array = create_bike_array(file, bike_count);
        fclose(file);
        return bike_array;
    }

    FILE* file = safe_fopen(BICICLETAS_BIN, "rb");
    BIKE* bike_array = (BIKE*)safe_allocation(MAX_CAPACITY * sizeof(BIKE));

    unsigned int count = 0;
    fread(&count, sizeof(unsigned int), 1, file);
    if (count > MAX_CAPACITY) {
        count = MAX_CAPACITY;
    }

    fread(bike_array, sizeof(BIKE), count, file);
    // Clear stale fee pointers read from disk (rebuilt afterwards by link_bike_fees)
    for (unsigned int i = 0; i < count; i++) {
        bike_array[i].fee = NULL;
    }

    *bike_count = count;
    fclose(file);
    return bike_array;
}

/**
  @brief Loads tariff data from either the text installation file or the saved binary session file.
  @param btt_fee Pointer to the FEE struct for BTT bikes.
  @param estrada_fee Pointer to the FEE struct for ESTRADA bikes.
  @param infantil_fee Pointer to the FEE struct for INFANTIL bikes.
  @param eletrica_fee Pointer to the FEE struct for ELETRICA bikes.
  @param mode Loading mode (INSTALL for initial setup, GET_DATA for saved binary data).
*/
void install_fees(
    FEE* btt_fee, FEE* estrada_fee,
    FEE* infantil_fee, FEE* eletrica_fee, int mode
) {
    // Load from initial text file on first run, or from binary file on subsequent runs
    if (mode == INSTALL) {
        FILE* file = safe_fopen(TARIFARIO_INSTALATION_TXT, "r");
        create_fees(file, btt_fee, estrada_fee, infantil_fee, eletrica_fee);
        fclose(file);
        return;
    }

    FILE* file = safe_fopen(TARIFARIO_BIN, "rb");
    fread(btt_fee, sizeof(FEE), 1, file);
    fread(estrada_fee, sizeof(FEE), 1, file);
    fread(infantil_fee, sizeof(FEE), 1, file);
    fread(eletrica_fee, sizeof(FEE), 1, file);
    fclose(file);
}

/**
  @brief Reads bike data from a file and creates a dynamically allocated array of BIKE structs.
  @param instalation_file Pointer to the bike file opened in read mode.
  @param bike_count Pointer where the total number of successfully read bikes will be stored.
  @return BIKE* Pointer to the dynamically allocated array of BIKE structs.
*/
BIKE* create_bike_array(FILE* instalation_file, unsigned int* bike_count) {
    // Allocate space for the array of BIKE structs
    BIKE* arr = (BIKE*)safe_allocation(MAX_CAPACITY * sizeof(BIKE));
    
    char line[256] = {0};
    unsigned int current = 1;
    unsigned int count = 0;   // Array index

    while (fgets(line, sizeof(line), instalation_file) != NULL) {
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

        arr[count].fee = NULL;
        count++;
        current++;
    }

    *bike_count = count;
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
void create_fees(
    FILE* instalation_file,
    FEE* btt_fee, FEE* estrada_fee,
    FEE* infantil_fee, FEE* eletrica_fee
) {

    char line[256] = {0};
    char type[MAX_TYPE_LEN] = {0};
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

/**
  @brief Prompts for a bike ID and maintenance reason, marking an available bike for maintenance.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
*/
void bike_to_maintenence(BIKE* bike_array, unsigned int bike_count) {
    int bike_id = read_id();
    BIKE* target = find_bike_by_id(bike_array, bike_count, bike_id);

    if (target == NULL) {
        printf("Bicicleta #%d nao encontrada\n", bike_id);
        return;
    }

    if (target->state == 'M') {
        printf("A bicicleta #%d ja se encontra em manutencao\n", bike_id);
        return;
    }

    if (target->state == 'A') {
        printf("A bicicleta #%d esta alugada e nao pode ir para manutencao\n", bike_id);
        return;
    }

    char reason[100] = "";
    printf("Introduza o motivo da manutencao: ");
    scanf(" %99[^\n]", reason);

    target->state = 'M';
    printf("Bicicleta #%d marcada para manutencao com sucesso (%s)\n", bike_id, reason);
}

/**
  @brief Prompts for a bike ID and reverts a bike from maintenance ('M') back to available ('D').
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
*/
void revert_bike_to_maintenence(BIKE* bike_array, unsigned int bike_count) {
    int bike_id = read_id();
    BIKE* target = find_bike_by_id(bike_array, bike_count, bike_id);

    if (target == NULL) {
        printf("Bicicleta #%d nao encontrada\n", bike_id);
        return;
    }

    if (target->state == 'D') {
        printf("A bicicleta #%d ja se encontra fora de manutencao\n", bike_id);
        return;
    }

    if (target->state == 'A') {
        printf("A bicicleta #%d está alugada\n", bike_id);
        return;
    }

    target->state = 'D';
    printf("Bicicleta #%d disponivel para aluguer de novo\n", bike_id);
}

/**
  @brief Links each bike in bike_array to the FEE struct matching its type.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
  @param btt_fee Pointer to the FEE struct for BTT bikes.
  @param estrada_fee Pointer to the FEE struct for ESTRADA bikes.
  @param infantil_fee Pointer to the FEE struct for INFANTIL bikes.
  @param eletrica_fee Pointer to the FEE struct for ELETRICA bikes.
*/
void link_bike_fees(
    BIKE* bike_array, unsigned int bike_count,
    FEE* btt_fee, FEE* estrada_fee,
    FEE* infantil_fee, FEE* eletrica_fee
) {
                
    for (unsigned int i = 0; i < bike_count; i++) {
        if (strcmp(bike_array[i].type, "BTT") == 0)  bike_array[i].fee = btt_fee;
        else if (strcmp(bike_array[i].type, "ESTRADA") == 0) bike_array[i].fee = estrada_fee;
        else if (strcmp(bike_array[i].type, "INFANTIL") == 0) bike_array[i].fee = infantil_fee;
        else if (strcmp(bike_array[i].type, "ELETRICA") == 0) bike_array[i].fee = eletrica_fee;
        else bike_array[i].fee = NULL;
    }
}

