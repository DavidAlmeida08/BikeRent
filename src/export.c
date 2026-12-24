#include <stdio.h>
#include <string.h>
#include "../headers/main.h"
#include "../headers/export.h"
#include "../headers/utils.h"
#include "../headers/rentals.h"

/**
  @brief Prompts the user to choose a bike or rental listing to export to a .txt file.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
*/
void export_data(
    BIKE* bike_array, unsigned int bike_count, 
    RENTAL* rental_array, unsigned int rental_count 
) {
    int choice = -1;
    int valid_choice = 0;

    do {
        printf(
            "\nExportar listagens:\n"
            "[1] - Todas as biciletas registadas\n"
            "[2] - Biciletas disponiveis\n"
            "[3] - Bicicletas alugadas\n"
            "[4] - Bicicletas em manutenção\n"
            "[5] - Todos os alugueres\n"
            "[6] - Alugueres em curso\n"
            "[7] - Alugueres concluidos\n"
            "[8] - Alugueres cancelados\n"
            "[0] - Cancelar\n"
            "Opcao: "
        );
        scanf("%d", &choice);

        switch (choice) {
            case 0:
                printf("Operacao cancelada.\n");
                return;
            case 1:
                export_bikes(bike_array, bike_count, ALL_BIKES);
                valid_choice = 1;
                break;
            case 2:
                export_bikes(bike_array, bike_count, AVAILABLE);
                valid_choice = 1;
                break;
            case 3:
                export_bikes(bike_array, bike_count, RENTED);
                valid_choice = 1;
                break;
            case 4:
                export_bikes(bike_array, bike_count, MAINTENECE);
                valid_choice = 1;
                break;
            case 5:
                export_rentals(rental_array, rental_count, ALL_RENTALS);
                valid_choice = 1;
                break;
            case 6:
                export_rentals(rental_array, rental_count, RENTAL_OPEN);
                valid_choice = 1;
                break;
            case 7:
                export_rentals(rental_array, rental_count, RENTAL_CLOSED);
                valid_choice = 1;
                break;
            case 8:
                export_rentals(rental_array, rental_count, RENTAL_CANCELLED);
                valid_choice = 1;
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (!valid_choice);
}

/**
  @brief Exports bikes (all or filtered by state) to a user-named .txt file inside ./exports/.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
  @param target State filter ('D', 'A', 'M') or ALL_BIKES ('*').
*/
void export_bikes(BIKE* bike_array, unsigned int bike_count, char target) {
    char path[MAX_PATH_SIZE] = {0};
    read_path(path, sizeof(path));

    FILE* file = safe_fopen(path, "w");
    
    // ALL bikes 
    if (target == ALL_BIKES) {
        for (unsigned int i = 0; i < bike_count; i++) {
            const char* state_text = "";
            if (bike_array[i].state == 'D') state_text = "Disponivel";
            else if (bike_array[i].state == 'A') state_text = "Alugada";
            else if (bike_array[i].state == 'M') state_text = "Manutencao";

            fprintf(file, "ID: %d | %s | %s\n", bike_array[i].id, bike_array[i].type, state_text);
        }
        fclose(file);
        printf("Exportado com sucesso para %s\n\n", path);
        return;
    }

    // Filtered bikes by state
    for (unsigned int i = 0; i < bike_count; i++) {
        if (bike_array[i].state != target) continue;
        fprintf(file, "ID: %d | %s \n", bike_array[i].id, bike_array[i].type);
    }

    fclose(file);
    printf("Exportado com sucesso para %s\n\n", path);
}

/**
  @brief Exports rentals (all or filtered by status) to a user-named .txt file inside ./exports/.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
  @param mode Status filter (RENTAL_OPEN, RENTAL_CLOSED, RENTAL_CANCELLED) or ALL_RENTALS.
*/
void export_rentals(RENTAL* rental_array, unsigned int rental_count, int mode) {
    char path[MAX_PATH_SIZE] = {0};
    read_path(path, sizeof(path));

    FILE* file = safe_fopen(path, "w");

    // Write matching rentals to the file
    for (unsigned int i = 0; i < rental_count; i++) {
        if (mode != ALL_RENTALS && rental_array[i].open != mode) continue;

        fprintf(file, "Aluguer #%d | Bicicleta #%d (%s) | Inicio: %02d/%02d/%04d %02d:%02d | ",
            rental_array[i].id,
            rental_array[i].bike->id,
            rental_array[i].bike->type,
            rental_array[i].date.day,
            rental_array[i].date.month,
            rental_array[i].date.year,
            rental_array[i].start_time.hour,
            rental_array[i].start_time.minute
        );

        if (rental_array[i].open == RENTAL_OPEN) {
            fprintf(file, "Fim: Em curso (--:--)\n");

        } else if (rental_array[i].open == RENTAL_CANCELLED) {
            fprintf(file, "Estado: Cancelado\n");
            
        } else {
            fprintf(file, "Fim: %02d/%02d/%04d %02d:%02d\n",
                rental_array[i].end_date.day,
                rental_array[i].end_date.month,
                rental_array[i].end_date.year,
                rental_array[i].end_time.hour,
                rental_array[i].end_time.minute
            );
        }
    }

    fclose(file);
    printf("Exportado com sucesso para %s\n\n", path);
}