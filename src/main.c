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
    BIKE* bike_array = NULL;
    RENTAL* rental_array = NULL;
    FEE btt_fee = {0};
    FEE estrada_fee = {0};
    FEE infantil_fee = {0};
    FEE eletrica_fee = {0};
    unsigned int bike_count = 0;
    unsigned int rentals_count = 0;

    // Checking if it's the first time running the program
    char first_run[10] = {0};
    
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
        rental_array = get_rentals_from_data(bike_array, bike_count, &rentals_count);
    }

    // Update the value in the config value
    config_file = safe_fopen(CONFIG_TXT, "w");
    fprintf(config_file, "true");
    fclose(config_file);

    // Main loop
    int option = -1;  // Deafault option value
    do {
        print_bikes(bike_array, bike_count);
        print_menu();
        scanf("%d", &option);

        switch (option) {
            // Exit program
            case 0:
                break;
                
            // Create rental
            case 1:
                create_rental(bike_array, bike_count, rental_array, &rentals_count);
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

