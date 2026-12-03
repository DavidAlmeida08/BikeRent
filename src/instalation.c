#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"
#include "../headers/instalation.h"
#include "../headers/utils.h"

BIKE* create_bike_array(FILE* instalation_file) {
    BIKE* arr = (BIKE*)safe_allocation(MAX_CAPACITY * sizeof(BIKE));
    char line[256];
    unsigned int current = 1;
    
    // Get every line in the file
    while (fgets(line, sizeof(line), instalation_file) != NULL) {
        if (current < INITIAL_LINE) {
            current++;
            continue;
        }
        printf("%s", line);
        current++;
    }

    return arr;
}

