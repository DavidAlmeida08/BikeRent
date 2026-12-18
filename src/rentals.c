#include <stdio.h>
#include <stdlib.h>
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
