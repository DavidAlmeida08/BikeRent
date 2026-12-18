#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"
#include "../headers/utils.h"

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

    // Iterate through all loaded bikes to find those currently rented ('A')
    for (unsigned int i = 0; i < bike_count; i++) {
       
        if (count >= MAX_RENTAL_CAPACITY) {
            break;
        }

        // Create an open rental entry for each rented bike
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
