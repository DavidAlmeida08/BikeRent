#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/main.h"
#include "../headers/utils.h"
#include "../headers/rentals.h"

/**
  @brief Creates and populates the initial array of active rentals from bikes marked as rented ('A').
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
  @param rental_count Pointer where the total number of created rentals will be stored.
  @return RENTAL* Pointer to the dynamically allocated array of RENTAL structs, or NULL on invalid input.
*/
RENTAL* get_rentals_from_instalation(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count) {
    RENTAL* arr = (RENTAL*)safe_allocation(MAX_RENTAL_CAPACITY * sizeof(RENTAL));
    unsigned int count = 0;

    for (unsigned int i = 0; i < bike_count; i++) {
       
        if (count >= MAX_RENTAL_CAPACITY) {
            break;
        }

        if (bike_array[i].state == 'A') {
            arr[count].id = (int)(count + 1);
            arr[count].bike = &bike_array[i];

            // Initialize the rental date with the base date
            arr[count].date.day = BASE_DAY;
            arr[count].date.mounth = BASE_MONTH;
            arr[count].date.year = BASE_YEAR;

            // Initialize start time with base time constants
            arr[count].start_time.hour = BASE_HOUR;
            arr[count].start_time.minute = BASE_MINUTE;

            // Set end time to 99:99 to mark the rental as still ongoing
            arr[count].end_time.hour = OPEN_RENTAL_TIME;
            arr[count].end_time.minute = OPEN_RENTAL_TIME;
            arr[count].open = 1;   // rental currently active/open
            count++;
        }
    }

    *rental_count = count;
    return arr;
}

/**
  @brief Reads rental data from the saved rentals file and rebuilds the array of RENTAL structs.
  @param bike_array Pointer to the array of BIKE structs used to link each rental to its bike.
  @param bike_count Number of valid bikes in bike_array.
  @param rental_count Pointer where the total number of loaded rentals will be stored.
  @return RENTAL* Pointer to the dynamically allocated array of RENTAL structs.
*/
RENTAL* get_rentals_from_data(BIKE* bike_array, unsigned int bike_count, unsigned int* rental_count) {
    RENTAL* arr = (RENTAL*)safe_allocation(MAX_RENTAL_CAPACITY * sizeof(RENTAL));
    FILE* rentals_file = safe_fopen(RENTALS_TXT, "r");

    char line[256] = {0};
    unsigned int current = 1;
    unsigned int count = 0;   // Array index

    // Read each line of the saved rentals file
    while (fgets(line, sizeof(line), rentals_file) != NULL) {
        if (current < INITIAL_LINE_RENTALS) {
            current++;
            continue;
        }

        if (count >= MAX_RENTAL_CAPACITY) {
            break;
        }

        // Variable to store de id of a bike read from he file (not used for any oprations)
        int bike_id = 0;

        // Scan elements of the line into the struct
        if (sscanf(line, "%d %d %d %d %d %d:%d %d:%d %d",
                &arr[count].id,
                &bike_id,
                &arr[count].date.day,
                &arr[count].date.mounth,
                &arr[count].date.year,
                &arr[count].start_time.hour,
                &arr[count].start_time.minute,
                &arr[count].end_time.hour,
                &arr[count].end_time.minute,
                &arr[count].open) != 10) {
            
            current++;
            continue;
        }

        // Link the rental to the corresponding BIKE struct in bike_array
        arr[count].bike = find_bike_by_id(bike_array, bike_count, bike_id);

        count++;
        current++;
    }

    *rental_count = count;
    fclose(rentals_file);
    return arr;
}

/**
  @brief Registers a new bike rental by prompting for bike type and start time.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
  @param rentals_array Pointer to the array of RENTAL structs.
  @param rental_count Pointer to the current number of rentals (incremented on success).
*/
void create_rental(BIKE* bike_array, unsigned int bike_count, RENTAL* rentals_array, unsigned int* rental_count) {
    int choice = -1;
    char* selected_type = NULL;
    do {
        printf(
            "\nEscolha o tipo de bicicleta:\n"
            "[1] - BTT\n"
            "[2] - Estrada\n"
            "[3] - Eletrica\n"
            "[4] - Infantil\n"
            "[0] - Cancelar\n"
            "Opcao: "
        );

        scanf("%d", &choice);

        switch (choice) {
            case 0:
                printf("Operacao cancelada.\n");
                return;
            case 1:
                selected_type = "BTT";
                break;
            case 2:
                selected_type = "ESTRADA";
                break;
            case 3:
                selected_type = "ELETRICA";
                break;
            case 4:
                selected_type = "INFANTIL";
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (selected_type == NULL);

    // Search for the first available ('D') bike matching the chosen type
    BIKE* chosen_bike = NULL;
    for (unsigned int i = 0; i < bike_count; i++) {
        if (bike_array[i].state == 'D' && strcmp(bike_array[i].type, selected_type) == 0) {
            chosen_bike = &bike_array[i];
            break;
        }
    }

    if (chosen_bike == NULL) {
        printf("Nao existem bicicletas do tipo %s disponiveis de momento.\n", selected_type);
        return;
    }

    int start_day = 0;
    int start_month = 0;
    int start_year = 0;
    int valid_date = 0;

    // Get and validate start date (DD/MM/AAAA)
    do {
        printf("Introduza a data de inicio (DD/MM/AAAA): ");
        scanf("%d/%d/%d", &start_day, &start_month, &start_year);

        valid_date = is_valid_date(start_day, start_month, start_year);
        if (!valid_date) {
            printf("Data invalida. Tente novamente.\n");
        }
    } while (!valid_date);

    int start_hour = -1;
    int start_minute = -1;
    int valid_time = 0;

    // Get and validate start time (HH:MM)
    do {
        printf("Introduza a hora de inicio (HH:MM): ");
        scanf("%d:%d", &start_hour, &start_minute);

        valid_time = (start_hour >= MIN_HOUR && start_hour <= MAX_HOUR &&
                      start_minute >= MIN_MINUTE && start_minute <= MAX_MINUTE);
        if (!valid_time) {
            printf("Hora invalida. Tente novamente (00:00 a 23:59).\n");
        }
    } while (!valid_time);

    // Mark the selected bike as rented ('A')
    chosen_bike->state = 'A';

    // Append the new rental in rentals_array
    unsigned int i = *rental_count;
    rentals_array[i].id = (i > 0) ? (rentals_array[i - 1].id + 1) : 1;
    rentals_array[i].bike = chosen_bike;

    // Set user-provided start date
    rentals_array[i].date.day = start_day;
    rentals_array[i].date.mounth = start_month;
    rentals_array[i].date.year = start_year;

    // Set user-provided start time and mark
    rentals_array[i].start_time.hour = start_hour;
    rentals_array[i].start_time.minute = start_minute;
    rentals_array[i].end_time.hour = OPEN_RENTAL_TIME;
    rentals_array[i].end_time.minute = OPEN_RENTAL_TIME;
    rentals_array[i].open = 1;

    (*rental_count)++;
}
