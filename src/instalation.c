#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"
#include "../headers/instalation.h"
#include "../headers/utils.h"

BIKE* create_bike_array(FILE* installation_file) {
    BIKE* arr = (BIKE*)safe_allocation(MAX_CAPACITY * sizeof(BIKE));
    char line[256];
    unsigned int current = 1;
    unsigned int count = 0;   // índice real no array

    while (fgets(line, sizeof(line), installation_file) != NULL) {
        if (current < INITIAL_LINE) {
            current++;
            continue;
        }

        if (count >= MAX_CAPACITY) {
            printf("Erro: numero de bicicletas excede CAPACIDADE_MAX.\n");
            break;
        }

        // Remove o '\n' do fim da linha, se existir
        line[strcspn(line, "\n")] = '\0';

        // Divide a linha pelos espaços/tabs
        char* token = strtok(line, " \t");
        if (token == NULL) {
            current++;
            continue;   // salta linhas vazias
        }

        int id = atoi(token);

        token = strtok(NULL, " \t");
        if (token == NULL) {
            current++;
            continue;
        }
        // Aloca memória própria para o tipo (char* na struct)
        char* type = (char*)safe_allocation(strlen(token) + 1);
        strcpy(type, token);

        token = strtok(NULL, " \t");
        char state = (token != NULL) ? token[0] : '\0';

        arr[count].id = id;
        arr[count].type = type;
        arr[count].state = state;

        count++;
        current++;
    }

    return arr;
}
