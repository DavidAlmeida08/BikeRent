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
            arr[count].date.mounth = BASE_MONTH;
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
    printf("Receipt:\n");
    print_rental_info(rentals_array, *rental_count, rentals_array[i].id);
}

/**
  @brief Finishes an active rental by recording its end time, closing it, and setting the bike back to available ('D').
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

    target->end_time = read_time();
    target->open = RENTAL_CLOSED;
    target->bike->state = 'D';

    printf("Aluguer concluido com sucesso.\n");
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

int count_days(DATE start, DATE end) {
    int total_days = 0;

    while (start.year != end.year || start.mounth != end.mounth || start.day != end.day){

        //initiates the counter
        start.day++;
        total_days++;

        //It passes for the next month if the current ends
        if (!is_valid_date(start.day, start.mounth, start.year)) {
            start.day = 1;
            start.mounth++;
        }

        //It passes for the next year
        if (start.mounth > 12){
            start.day = 1;
            start.year++;
        }
    }

    return total_days;
}

float pay_amount(FEE fee, RENTAL rental, DATE end_date) {
    //Need to calculate how many hours and minutes the rental has,
    //If the duration of the rental is, for example, 4:02 h, it is counted as 5 hours

    int start_min, end_min, total_min, start_date, total_days, hours, days;
    float amount;

    //Days of the rental of the function before this one (count_days)
    total_days = count_days(rental.date, end_date);

    //Making the hours int minutes for easy calculus
    start_min = (rental.start_time.hour * 60) + rental.start_time.minute;
    end_min = (rental.end_time.hour * 60) + rental.end_time.minute;

    //If the total days equals 0, it doesn't add nothing
    total_min = (end_min-start_min) + (1400 * total_days);

    if (total_min <= 0){
        printf("!!!ERRO!!!");
        return -1;
    }

    //Round up the hours, example (4:02 h equals to 5 hours)
    hours = (total_min + 59) / 60;

    //Applying the correct fees
    if (hours <8){
        amount = fee.hourly_price * hours;

        //Apply discount for a rental superior to 4 hours and inferior to 7 hours, 5% discount
        if (hours >= 4){
            amount = amount * 0,95;
        }
    }
    else{
        //round up to days after the 8th hour
        days = (hours + 23) / 24;
        amount = fee.dayly_price * days;
    }

    return amount;
}   