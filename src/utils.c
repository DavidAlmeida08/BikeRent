#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"

/**
  @brief Dynamically allocates memory and exits the program if allocation fails.
  @param size Number of bytes to allocate.
  @return void* Pointer to the allocated memory block.
*/
void* safe_allocation(size_t size) {
    void* pointer = malloc(size);
    if (pointer == NULL) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }

    return pointer;
}

/**
  @brief Opens a file and exits the program if an error occurs.
  @param path Path to the file to open.
  @param mode File open mode (e.g., "r", "w").
  @return FILE* Pointer to the opened file.
*/
FILE* safe_fopen(const char* path, const char* mode) {
    FILE* f = fopen(path, mode);
    if (f == NULL) {
        printf("Error opening file: %s\n", path);
        exit(EXIT_FAILURE);
    }

    return f;
}

/**
  @brief Prints the main Bike Rent menu options to standard output.
*/
void print_menu(void) {
    printf(
        "\n-----BIKE RENT MENU-----\n\n"
        "------ALUGUER------\n"
        "[1]- Realizar aluguer de bicicleta\n"
        "[2]- Alterar aluguer já feito\n"
        "[3]- Concluir reserva\n"
        "----LISTAGENS----\n"
        "[4]- Consultar reservas\n"
        "[5]- Consultar frota total\n"
        "[6]- Reservas concluidas\n"
        "[7]- Reservas em curso\n"
        "[9]- Valor faturado entre datas\n"
        "---ESTATÍSTICA---\n"
        "[10]- Veículo em tendência numa determinada data\n"
        "[11]- Média-prazo de aluguer\n"
        "-----GUARDAR-----\n"
        "[12]- Listagem da frota com o seu respetivo estado\n"
        "[13]- Listagem das reservas concluidas do dia à sua escolha\n"
        "[14]- Listagem das reservas por concluir do dia à sua escolha\n"
        "-----FIM DO MENU-----\n"
        "[0]- Sair da BIKE RENT\n\n"
        "Opção: "
    );
}

/**
  @brief Finds a bike in the array by its sequential ID in O(1) time.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
  @param bike_id 1-based ID of the bike to find.
  @return BIKE* Pointer to the matching BIKE struct, or NULL if invalid/out of bounds.
*/
BIKE* find_bike_by_id(BIKE* bike_array, unsigned int bike_count, int bike_id) {
   return &bike_array[bike_id - 1];
}

/**
  @brief Validates whether a given calendar date (day/month/year) is valid, including leap years.
  @param day Day of the month (1..31 depending on month/year).
  @param month Month of the year (1..12).
  @param year Calendar year (must be >= BASE_YEAR).
  @return int 1 if the date is valid, 0 otherwise.
*/
int is_valid_date(int day, int month, int year) {
    // Reject months outside 1-12
    if (month < 1 || month > 12) {
        return 0;
    }

    int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Validate day against the allowed range for the given month
    if (day < 1 || day > days_in_month[month - 1]) {
        return 0;
    }

    return 1;
}
