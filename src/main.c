#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"
#include "../headers/utils.h"
#include "../headers/instalation.h"


int main(void) {
    // Run instalation
    unsigned int bike_count = 0;

    FILE* bike_instalation = safe_fopen(BICICLETAS_INSTALATION_TXT, "r");
    BIKE* arr = create_bike_array(bike_instalation, &bike_count);

    printf("Bikes registred: %d\n", bike_count);
    fclose(bike_instalation);

    // Cleanup
    free(arr);

    return 0;
}
