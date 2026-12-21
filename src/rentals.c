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
  @return RENTAL* Pointer to the dynamically allocated array of RENTAL structs.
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

            // Set end date to 0 and end time to 99:99 to mark the rental as still ongoing
            arr[count].end_date.day = 0;
            arr[count].end_date.month = 0;
            arr[count].end_date.year = 0;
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
        if (sscanf(line, "%d %d %d %d %d %d:%d %d %d %d %d:%d %d",
                &arr[count].id,
                &bike_id,
                &arr[count].date.day,
                &arr[count].date.month,
                &arr[count].date.year,
                &arr[count].start_time.hour,
                &arr[count].start_time.minute,
                &arr[count].end_date.day,
                &arr[count].end_date.month,
                &arr[count].end_date.year,
                &arr[count].end_time.hour,
                &arr[count].end_time.minute,
                &arr[count].open) != 13) {
            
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
  @brief Registers a new bike rental by prompting for bike type, start date, and start time, then prints the rental details.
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

    // Mark end date as unset, end time as open (99:99), and rental as active
    rentals_array[i].end_date.day = 0;
    rentals_array[i].end_date.month = 0;
    rentals_array[i].end_date.year = 0;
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
  @brief Finishes an active rental by recording its end date/time, closing it, freeing the bike, and printing the final receipt.
  @param rentals_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rentals_array.
  @param rental_id ID of the rental to finish.
*/
void finish_rental(RENTAL* rentals_array, unsigned int rental_count, int rental_id) {
    RENTAL* target = find_rental_by_id(rentals_array, rental_count, rental_id);

    if (target == NULL) {
        printf("Aluguer nao encontrado.\n");
        return;
    }

    if (target->open == RENTAL_CLOSED) {
        printf("Esse aluguer ja foi concluido.\n");
        return;
    }

    if (target->open == RENTAL_CANCELLED) {
        printf("Esse aluguer foi cancelado e nao pode ser concluido.\n");
        return;
    }

    DATE end_date = {0};
    TIME end_time = {-1, -1};
    int valid_end = 0;

    // Prompt for end date and time until the return moment is after the start moment
    do {
        printf("Data de devolucao:\n");
        end_date = read_date();
        printf("Hora de devolucao:\n");
        end_time = read_time();

        int days = count_days(&target->date, &end_date);
        int start_minutes = target->start_time.hour * 60 + target->start_time.minute;
        int end_minutes = end_time.hour * 60 + end_time.minute;
        int total_minutes = (days * 24 * 60) + (end_minutes - start_minutes);

        if (days < 0 || total_minutes <= 0) {
            printf("A data/hora de devolucao deve ser posterior ao inicio (%02d/%02d/%04d %02d:%02d).\n",
                target->date.day, target->date.month, target->date.year,
                target->start_time.hour, target->start_time.minute);
        } else {
            valid_end = 1;
        }
    } while (!valid_end);

    target->end_date = end_date;
    target->end_time = end_time;
    target->open = RENTAL_CLOSED;
    target->bike->state = 'D';

    float total_price = pay_amount(target);

    // Show final receipt with rental details and amount to pay
    printf("\n--- Talao Final ---\n");
    print_rental_info(rentals_array, rental_count, target->id);
    printf("Valor a pagar: %.2f EUR\n\n", total_price);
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
  @brief Calculates the total amount to pay for a completed rental, using the bike's linked FEE and pricing rules.
  @param rental Pointer to the RENTAL struct to evaluate.
  @return float Total amount to pay, or 0.0f if invalid or the rental is not closed.
*/
float pay_amount(RENTAL* rental) {
    if (rental == NULL || rental->bike == NULL || rental->bike->fee == NULL || rental->open != RENTAL_CLOSED) {
        return 0.0f;
    }

    int days = count_days(&rental->date, &rental->end_date);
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
        amount = rental->bike->fee->hourly_price * (float)hours;

        // Apply long-term discount
        if (hours >= DISCOUNT_MIN_HOURS) {
            amount -= amount * ((float)LONG_TERM_DISCOUNT / 100.0f);
        }

    } else {
        // Calculate billed days (rounded up)
        int billed_days = (hours + 24 - 1) / 24;
        amount = rental->bike->fee->dayly_price * (float)billed_days;
    }

    return amount;
}