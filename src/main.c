#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"
#include "../headers/utils.h"
#include "../headers/instalation.h"


int main(void) {
    BIKE* bike_array;
    FEE btt_fee;
    FEE estrada_fee;
    FEE infantil_fee;
    FEE eletrica_fee; 

    // Run instalation
    unsigned int bike_count = 0;

    FILE* bike_instalation = safe_fopen(BICICLETAS_INSTALATION_TXT, "r");
    bike_array = create_bike_array(bike_instalation, &bike_count);
    printf("Bikes registred: %d\n", bike_count);
    fclose(bike_instalation);

    FILE* fees_instalation = safe_fopen(TARIFARIO_INSTALATION_TXT, "r");
    create_fees(fees_instalation, &btt_fee, &estrada_fee, &infantil_fee, &eletrica_fee);

    // Cleanup
    free(bike_array);

    return 0;
}
