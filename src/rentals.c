#include <stdio.h>
#include <string.h>
#include "../headers/main.h"
#include "../headers/utils.h"
#include "../headers/rentals.h"
#include "../headers/info.h"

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
            arr[count].date.month = BASE_MONTH;
            arr[count].date.year = BASE_YEAR;

            // Initialize start time with base time constants
            arr[count].start_time.hour = BASE_HOUR;
            arr[count].start_time.minute = BASE_MINUTE;

            // Set end time to 99:99 to mark the rental as still ongoing
            arr[count].end_time.hour = OPEN_RENTAL_TIME;
            arr[count].end_time.minute = OPEN_RENTAL_TIME;
            arr[count].open = RENTAL_OPEN;   // rental currently active/open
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
                &arr[count].date.month,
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

    // Mark the selected bike as rented ('A')
    chosen_bike->state = 'A';

    // Append the new rental in rentals_array
    unsigned int i = *rental_count;
    rentals_array[i].id = rentals_array[i - 1].id + 1;
    rentals_array[i].bike = chosen_bike;

    // Read and assign validated start date and start time
    rentals_array[i].date = read_date();
    rentals_array[i].start_time = read_time();

    // Mark end time as open (99:99) and rental as active
    rentals_array[i].end_time.hour = OPEN_RENTAL_TIME;
    rentals_array[i].end_time.minute = OPEN_RENTAL_TIME;
    rentals_array[i].open = RENTAL_OPEN;

    (*rental_count)++;

    // Show rental info
    printf("\nAluguer registado com sucesso!\n");
    printf("Dados do aluguer:\n");
    print_rental_info(rentals_array, *rental_count, rentals_array[i].id);
}

/**
  @brief Finishes an active rental by recording its end time, closing it, and setting the bike back to available ('D').
  @param rentals_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rentals_array.
  @param rental_id ID of the rental to finish.
  @return int 1 if the rental was successfully closed, 0 otherwise.
*/
void finish_rental(RENTAL* rentals_array, unsigned int rental_count, int rental_id) {
    RENTAL* target = find_rental_by_id(rentals_array, rental_count, rental_id);

    if (target == NULL) {
        printf("Aluguer nao encontrado.\n");
        return 0;
    }

    if (target->open == RENTAL_CLOSED) {
        printf("Esse aluguer ja foi concluido.\n");
        return 0;
    }

    if (target->open == RENTAL_CANCELLED) {
        printf("Esse aluguer foi cancelado e nao pode ser concluido.\n");
        return 0;
    }

    target->end_time = read_time();
    target->open = RENTAL_CLOSED;
    target->bike->state = 'D';


    printf("Aluguer concluido com sucesso.\n");
    return 1;
}

/**
  @brief Cancels an active rental registered by mistake and sets the bike back to available ('D').
  @param rentals_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rentals_array.
  @param rental_id ID of the rental to cancel.
*/
void cancel_rental(RENTAL* rentals_array, unsigned int rental_count, int rental_id) {
    RENTAL* target = find_rental_by_id(rentals_array, rental_count, rental_id);

    if (target == NULL) {
        printf("Aluguer nao encontrado.\n");
        return;
    }

    if (target->open == RENTAL_CLOSED) {
        printf("Esse aluguer ja foi concluido e nao pode ser cancelado.\n");
        return;
    }

    if (target->open == RENTAL_CANCELLED) {
        printf("Esse aluguer ja foi cancelado.\n");
        return;
    }

    target->open = RENTAL_CANCELLED;
    target->bike->state = 'D';
    printf("Aluguer cancelado com sucesso.\n");
}

/**
  @brief Calculates the total amount to pay for a completed rental, including daily rate and long-term discount rules.
  @param fee Pointer to the FEE struct matching the rented bike's type.
  @param rental Pointer to the RENTAL struct to evaluate.
  @param end_date Pointer to the return DATE struct.
  @return float Total amount to pay, or 0.0f if parameters are invalid or the rental is not closed.
*/
float pay_amount(FEE* fee, RENTAL* rental, DATE* end_date) {
    if (rental->open != RENTAL_CLOSED) return 0.0f;

    int days = count_days(&rental->date, end_date);
    if (days < 0) return 0.0f;

    // Convert start/end times to minutes and compute total rental duration in minutes
    int start_minutes = rental->start_time.hour * 60 + rental->start_time.minute;
    int end_minutes = rental->end_time.hour * 60 + rental->end_time.minute;
    
    int total_minutes = (days * 24 * 60) + (end_minutes - start_minutes);
    if (total_minutes <= 0) return 0.0f;

    // Round total usage hours up
    int hours = (total_minutes + 60 - 1) / 60;
    float amount = 0.0f;

    // Apply hourly rate or daily rate 
    if (hours < DAILY_LIMIT) {
        amount = fee->hourly_price * (float)hours;

        // Apply long-term discount
        if (hours >= DISCOUNT_MIN_HOURS) {
            amount -= amount * ((float)LONG_TERM_DISCOUNT / 100.0f);
        }

    } else {
        // Calculate billed days
        int billed_days = (hours + 24 - 1) / 24;
        amount = fee->dayly_price * (float)billed_days;
    }

    return amount;
}