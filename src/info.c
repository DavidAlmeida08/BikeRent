#include <stdio.h>
#include <string.h>
#include "../headers/info.h"
#include "../headers/utils.h"
#include "../headers/main.h"
#include "../headers/rentals.h"

/**
  @brief Counts and prints the number of bikes by state (available, rented, and maintenance).
  @param array Pointer to the array of BIKE structs.
  @param bike_count Number of bikes currently stored in the array.
*/
void print_bikes(BIKE* array, unsigned int bike_count) {
    unsigned int rented = 0, available = 0, maintenence = 0;

    for (unsigned int i = 0; i < bike_count; i++) {
        char c = array[i].state;
        if (c == 'D') available++;
        if (c == 'M') maintenence++;
        if (c == 'A') rented++;
    }
    
    printf(
        "Bicicletas Disponíveis: %u\n"
        "Bicicletas Alugadas: %u\n"
        "Bicicletas em Manutenção: %u\n\n",
        available, rented, maintenence
    );
}

/**
  @brief Prints detailed information for a specific rental by its ID.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
  @param rental_id ID of the rental to display.
*/
void print_rental_info(RENTAL* rental_array, unsigned int rental_count, int rental_id) {
    RENTAL* target = find_rental_by_id(rental_array, rental_count, rental_id);

    if (target == NULL) {
        printf("Aluguer nao encontrado.\n");
        return;
    }

    printf(
        "Aluguer ID: %d\n"
        "Data: %02d/%02d/%04d\n"
        "Tipo de Bicicleta: %s\n"
        "Hora de Inicio: %02d:%02d\n",
        target->id,
        target->date.day, target->date.month, target->date.year,
        target->bike->type,
        target->start_time.hour, target->start_time.minute
    );

    // Display rental status, end date/time or cancellation status
    if (target->open == RENTAL_OPEN) printf("Hora de Fim: Em curso (--:--)\n\n");
    else if (target->open == RENTAL_CANCELLED) printf("Hora de fim: Aluguer Cancelado\n\n");
    else printf("Fim: %02d/%02d/%04d %02d:%02d\n\n",
        target->end_date.day, target->end_date.month, target->end_date.year,
        target->end_time.hour, target->end_time.minute);
}

/**
  @brief Lists all bikes and their current state with pagination.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
*/
void list_bikes(BIKE* bike_array, unsigned int bike_count) {
    unsigned int total_pages = (bike_count + BIKES_PER_PAGE - 1) / BIKES_PER_PAGE;
    unsigned int page = 0;
    char option = '\0';

    // Loop until the user chooses to exit pagination
    do {
        unsigned int start = page * BIKES_PER_PAGE;
        unsigned int end = start + BIKES_PER_PAGE;
        
        // If bikes registred are less than bikes per page
        if (end > bike_count) {
            end = bike_count;
        }

        printf("\n--- Bicicletas (Pagina %u/%u) ---\n", page + 1, total_pages);

        // Print bikes belonging to the current page
        for (unsigned int i = start; i < end; i++) {
            const char* state_text = "";
            if (bike_array[i].state == 'D') state_text = "Disponivel";
            else if (bike_array[i].state == 'A') state_text = "Alugada";
            else if (bike_array[i].state == 'M') state_text = "Manutencao";

            printf("ID: %d | %s | %s\n", bike_array[i].id, bike_array[i].type, state_text);
        }

        printf("\n[n] Proxima | [p] Anterior | [0] Sair: ");
        scanf(" %c", &option);

        // Navigate to next or previous page within valid bounds
        if ((option == 'n' || option == 'N') && page + 1 < total_pages) page++;
        else if ((option == 'p' || option == 'P') && page > 0) page--;

    } while (option != '0');
}

/**
  @brief Lists all rentals that are currently active (open).
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
*/
void list_ongoing_rentals(RENTAL* rental_array, unsigned int rental_count) {
    int found = 0;

    printf("Alugueres ainda em curso:\n");
    for (unsigned int i = 0; i < rental_count; i++) {
        if (rental_array[i].open == RENTAL_OPEN) {
            printf("Aluguer #%d | Bicicleta #%d (%s)\n",
                rental_array[i].id,
                rental_array[i].bike->id,
                rental_array[i].bike->type
            );
            found++;
        }
    }

    if (found == 0) printf("Nao existem alugueres em curso.\n");
    printf("\n");
}

/**
  @brief Prompts for a calendar date and lists all rentals started on that day.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
*/
void list_rentals_made_day(RENTAL* rental_array, unsigned int rental_count) {
    DATE date = read_date();
    int found = 0;

    printf("Alugueres no dia %02d/%02d/%04d:\n", date.day, date.month, date.year);
    for (unsigned int i = 0; i < rental_count; i++) {
        if (rental_array[i].date.day == date.day &&
            rental_array[i].date.month == date.month &&
            rental_array[i].date.year == date.year) {
            print_rental_info(rental_array, rental_count, rental_array[i].id);
            found++;
        }
    }

    if (found == 0) printf("Nao existem alugueres nesse dia.\n");
}

/**
  @brief Prompts for a date range and calculates the total revenue from completed rentals within those dates.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
*/
void total_revenue_between_dates(RENTAL* rental_array, unsigned int rental_count) {
    float total_revenue = 0;
    int found = 0;

    printf("Data de inicio: \n");
    DATE start_date = read_date();

    printf("Data de fim: \n");
    DATE end_date = read_date();

    if (compare_dates(start_date, end_date) > 0) {
        printf("Datas inválidas (data de inicio maior que a data de fim)\n");
        return;
    }

    // Sum revenue from completed rentals within the chosen date range
    for (unsigned int i = 0; i < rental_count; i++) {
        if (rental_array[i].open != RENTAL_CLOSED) continue;
        if (compare_dates(rental_array[i].date, start_date) < 0 ||
            compare_dates(rental_array[i].date, end_date) > 0) {
            continue;
        }

        total_revenue += pay_amount(&rental_array[i]);
        found++;
    }

    if (found == 0) {
        printf("Nao existem alugueres concluidos entre as datas selecionadas\n");
        return;
    }

    printf("Valor total faturado: %.2f EUR\n\n", total_revenue);
}

/**
  @brief Prompts for a date range and displays the most rented bike type within those dates.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
*/
void most_rented_type_between_dates(RENTAL* rental_array, unsigned int rental_count) {
    int found = 0;
    char* types[4] = {"BTT", "ESTRADA", "ELETRICA", "INFANTIL"};
    int counts[4] = {0};

    printf("Data de inicio: \n");
    DATE start_date = read_date();

    printf("Data de fim: \n");
    DATE end_date = read_date();

    // Ensure the start date is not after the end date
    if (compare_dates(start_date, end_date) > 0) {
        printf("Datas inválidas (data de inicio maior que a data de fim)\n");
        return;
    }

    // Count non-cancelled rentals per bike type in date range
    for (unsigned int i = 0; i < rental_count; i++) {
        if (rental_array[i].open == RENTAL_CANCELLED) continue;
        if (compare_dates(rental_array[i].date, start_date) < 0 ||
            compare_dates(rental_array[i].date, end_date) > 0) {
            continue;
        }

        for (int j = 0; j < 4; j++) {
            if (strcmp(rental_array[i].bike->type, types[j]) == 0) {
                counts[j]++;
                break;
            }
        }
        found++;
    }

    if (found == 0) {
        printf("Nao existem alugueres feitos entre as datas selecionadas\n");
        return;
    }

    // Find the highest rental count among all bike types
    int max_count = 0;
    for (int t = 0; t < 4; t++) {
        if (counts[t] > max_count) {
            max_count = counts[t];
        }
    }

    // Print the most rented bike type(s)
    printf("\nTipo de bicicleta mais alugado (%d alugueres):\n", max_count);
    for (int t = 0; t < 4; t++) {
        if (counts[t] == max_count) {
            printf("- %s\n", types[t]);
        }
    }
    printf("\n");
}

/**
  @brief Prompts for overall or bike-type filter and displays the average duration (in minutes) of completed rentals.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
*/
void average_duration(RENTAL* rental_array, unsigned int rental_count) {
    if (rental_count == 0) {
        printf("Nao existem alugueres.\n");
        return;
    }

    int choice = -1;
    const char* selected_type = NULL;
    int valid_choice = 0;

    do {
        printf(
            "\nDuracao media dos alugueres terminados:\n"
            "[1] - Geral\n"
            "[2] - BTT\n"
            "[3] - Estrada\n"
            "[4] - Eletrica\n"
            "[5] - Infantil\n"
            "[0] - Cancelar\n"
            "Opcao: "
        );
        scanf("%d", &choice);

        switch (choice) {
            case 0:
                printf("Operacao cancelada.\n");
                return;
            case 1:
                selected_type = NULL;  // Overall (all bike types)
                valid_choice = 1;
                break;
            case 2:
                selected_type = "BTT";
                valid_choice = 1;
                break;
            case 3:
                selected_type = "ESTRADA";
                valid_choice = 1;
                break;
            case 4:
                selected_type = "ELETRICA";
                valid_choice = 1;
                break;
            case 5:
                selected_type = "INFANTIL";
                valid_choice = 1;
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (!valid_choice);

    int total_minutes = 0;
    int count = 0;

    // Sum durations of completed rentals matching the selected filter
    for (unsigned int i = 0; i < rental_count; i++) {
        if (rental_array[i].open != RENTAL_CLOSED) continue;
        if (selected_type != NULL && strcmp(rental_array[i].bike->type, selected_type) != 0) continue;

        total_minutes += rental_duration_minutes(&rental_array[i]);
        count++;
    }

    if (count == 0) {
        printf("Nao existem alugueres concluidos para a opcao selecionada.\n");
        return;
    }

    float average_float = (float)total_minutes / (float)count;
    int average_minutes = total_minutes / count;
    int days = average_minutes / (24 * 60);
    int hours = (average_minutes % (24 * 60)) / 60;
    int minutes = average_minutes % 60;

    char* label = (selected_type != NULL) ? selected_type : "Geral";
    printf("Duracao media (%s): %.2f minutos (%d dias, %d horas e %d minutos)\n\n",
        label, average_float, days, hours, minutes);
}
