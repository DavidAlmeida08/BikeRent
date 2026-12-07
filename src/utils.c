#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"

/**
  @brief Dynamically allocates memory and exits the program if allocation fails.
  @param size Number of bytes to allocate.
  @return void* Pointer to the allocated memory block.
*/
void* safe_allocation(long long size) {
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
FILE* safe_fopen(char* path, char* mode) {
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
    printf("\n-----BIKE RENT MENU-----\n\n");
    printf("------ALUGUER------\n");
    printf("[1]- Realizar aluguer de bicicleta\n");
    printf("[2]- Alterar aluguer já feito\n");
    printf("[3]- Anular reserva\n");
    printf("----LISTAGENS----\n");
    printf("[4]- Consultar reservas\n");
    printf("[5]- Consultar frota total\n");
    printf("[6]- Reservas concluidas\n");
    printf("[7]- Reservas em curso\n");
    printf("[9]- Valor faturado entre datas\n");
    printf("---ESTATÍSTICA---\n");
    printf("[10]- Veículo em tendência numa determinada data\n");
    printf("[11]- Média-prazo de aluguer\n");
    printf("-----GUARDAR-----\n");
    printf("[12]- Listagem da frota com o seu respetivo estado\n");
    printf("[13]- Listagem das reservas concluidas do dia à sua escolha\n");
    printf("[14]- Listagem das reservas por concluir do dia à sua escolha\n");
    printf("-----FIM DO MENU-----\n");
    printf("[0]- Sair da BIKE RENT\n\n");
    printf("Opção: ");
}

/**
  @brief Prints the bike status summary headers to standard output.
*/
void print_bikes(void) {
    printf("Bicicletas Disponíveis: \n");
    printf("Bicicletas Alugadas: \n");
    printf("Bicicletas em Manutenção: \n");
}