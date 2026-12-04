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

    // Checking if it's the first time running the program
    FILE* config_file = safe_fopen(CONFIG_TXT, "w");
    
    char first_run[10], line[10];
    fgets(line, sizeof(line), config_file);
    sscanf(line, "%s", &first_run);
    printf("Line read from config file: %s\n", first_run);
    fclose(config_file);
    
    // Run instalation
    unsigned int bike_count = 0;

    FILE* bike_instalation = safe_fopen(BICICLETAS_INSTALATION_TXT, "r");
    bike_array = create_bike_array(bike_instalation, &bike_count);
    fclose(bike_instalation);

    FILE* fees_instalation = safe_fopen(TARIFARIO_INSTALATION_TXT, "r");
    create_fees(fees_instalation, &btt_fee, &estrada_fee, &infantil_fee, &eletrica_fee);
    fclose(fees_instalation);

    // Main loop
    int option = DEFAULT_VALUE;
    while (option != 0) {
        print_menu();
        scanf("%d", &option);

        switch (option) {
            case 0:
                // Exit program
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 9:
                break;
            case 10:
                break;
            case 11:
                break;
            case 12:
                break;
            case 13:
                break;
            case 14:
                break;
            default:
                printf("Introduza uma opção válida.\n");
                break;
        }
    }
    printf("\nAté breve!!\n");

    // Save Data

    // Cleanup
    free(bike_array);

    return 0;
}