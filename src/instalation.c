#include <stdio.h>
#include "../headers/main.h"
#include "../headers/instalation.h"
#include "../headers/utils.h"


/**
  @brief Reads bike data from the installation file and creates an array of BIKE structs.
  @param installation_file Pointer to the installation file opened in read mode.
  @param out_count Pointer where the total number of successfully read bikes will be stored.
  @return BIKE* Pointer to the dynamically allocated array, or NULL if any parameter is invalid.
*/
BIKE* create_bike_array(FILE* installation_file, unsigned int* out_count) {
    // Allocate space for the array of BIKE structs
    BIKE* arr = (BIKE*)safe_allocation(MAX_CAPACITY * sizeof(BIKE));
    
    char line[256];
    unsigned int current = 1;
    unsigned int count = 0;   // Array index

    while (fgets(line, sizeof(line), installation_file) != NULL) {
        if (current < INITIAL_LINE_BIKE) {
            current++;
            continue;
        }

        if (count >= MAX_CAPACITY) {
            printf("Max bike number exceeded\n");
            break;
        }

        // Scan elementes of the line(id, type, state) into the struct
        if (sscanf(line, "%d %s %c", &arr[count].id, arr[count].type, &arr[count].state) != 3) {
            current++;
            continue;
        }

        count++;
        current++;
    }

    // Set count variable with the number of bikes registred
    *out_count = count;
    return arr;
}
