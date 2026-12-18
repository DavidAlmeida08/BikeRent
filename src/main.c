#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/main.h"
#include "../headers/utils.h"
#include "../headers/instalation.h"
#include "../headers/save.h"
#include "../headers/statistics.h"
#include "../headers/rentals.h"


int main(void) {
    BIKE* bike_array;
    RENTAL* rental_array;
    FEE btt_fee;
    FEE estrada_fee;
    FEE infantil_fee;
    FEE eletrica_fee; 
    unsigned int bike_count;
    unsigned int rentals_count;

    // Checking if it's the first time running the program
    char first_run[10];
    
    FILE* config_file = safe_fopen(CONFIG_TXT, "r");
    fscanf(config_file, "%9s", first_run);
    fclose(config_file);

    // Run instalation
    if (strcmp(first_run, "false") == 0) {
        bike_array = install_bikes(&bike_count, INSTALL); 
        install_fees(&btt_fee, &estrada_fee, &infantil_fee, &eletrica_fee, INSTALL);
        rental_array = get_rentals_from_instalation(bike_array, bike_count, &rentals_count);

    // Get data from previous sessions
    } else {
        bike_array = install_bikes(&bike_count, GET_DATA);
        install_fees(&btt_fee, &estrada_fee, &infantil_fee, &eletrica_fee, GET_DATA);
    }

    // Update the value in the config value
    config_file = safe_fopen(CONFIG_TXT, "w");
    fprintf(config_file, "true");
    fclose(config_file);

    // Main loop
    int option;
    do {
        print_bikes(bike_array, bike_count);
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
                // Number not on the list of options
                printf("Introduza uma opção válida.\n");
                break;
        }  
    } while (option != 0);
    printf("\nAté breve!!\n");

    // Save Data
    save_bikes(bike_array, bike_count);
    save_fees(&btt_fee, &estrada_fee, &infantil_fee, &eletrica_fee);
    save_rentals(rental_array, rentals_count);

    // Cleanup
    free(bike_array);
    free(rental_array);

    return 0;
}

