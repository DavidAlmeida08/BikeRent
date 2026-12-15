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

RENTAL make_rental(BIKE* bike, unsigned int fleet_size) {
    // ask for the type of bike that the client wants

    // Want to create the function that creates the rental, 
    //but it did not succeed, something is missing. 
    //The logical path in here is:
    //While the cient chooses the bike, we store that information in the struct,
    //In the file of instalation, search for the first that appears with the type choosen 
    //  and associate it with this rental, marking it as occupied
    //So that afterwards we can print the receipt and mark the byke available again
    int choice = 0;
    RENTAL r = {0};

    do {
        printf("Que tipo de bicicleta pretende alugar?\n"
            "[1]-INFANTIL\n[2]-BTT\n[3]-ESTRADA\n[4]-ELETRICA\nOpção: ");
        scanf("%d", &choice);

        if (choice < 1 || choice > 4)
            printf("ERRO-- Valor desconhecido!!\n TENTE OUTRA VEZ:\n");  
    } while (choice < 1 || choice > 4);
    
    for (unsigned int i = 0; i < bike_count; i++) {
        fprintf(bike_file, "%d %s %c\n", bike_array[i].id, bike_array[i].type, bike_array[i].state);
    return r;
    }
} 