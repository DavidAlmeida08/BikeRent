#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/main.h"
#include "../headers/utils.h"
#include "../headers/manager.h"
#include "../headers/save.h"
#include "../headers/info.h"
#include "../headers/rentals.h"


/**
  @brief Program entry point: loads fleet/tariff/rental data, runs the main menu loop, and saves data on exit.
  @return int Exit status code (0 on normal termination).
*/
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

    // Link each bike to its corresponding tariff struct
    link_bike_fees(bike_array, bike_count, &btt_fee, &estrada_fee, &infantil_fee, &eletrica_fee);

    // Update the value in the config value
    config_file = safe_fopen(CONFIG_TXT, "w");
    fprintf(config_file, "true");
    fclose(config_file);

    // Main loop
    int option = -1;  // Default option value
    int rental_id = 0;
    int bike_id = 0;
    do {
        printf("\n----- BIKE RENT MENU -----\n\n");
        print_bikes(bike_array, bike_count);
        print_menu();
        scanf("%d", &option);

        switch (option) {
            // Save and exit
            case 0:
                break;

            // Register bike pickup (new rental)
            case 1:
                create_rental(bike_array, bike_count, rental_array, &rentals_count);
                break;

            // Register bike return (finish rental)
            case 2:
                rental_id = 0;
                printf("Introduza o ID do aluguer: ");
                scanf("%d", &rental_id);
                finish_rental(rental_array, rentals_count, rental_id);
                break;

            // View rental details
            case 3:
                rental_id = 0;
                printf("Introduza o ID do aluguer: ");
                scanf("%d", &rental_id);
                print_rental_info(rental_array, rentals_count, rental_id);
                break;

            // Cancel rental
            case 4:
                rental_id = 0;
                printf("Introduza o ID do aluguer: ");
                scanf("%d", &rental_id);
                cancel_rental(rental_array, rentals_count, rental_id);
                break;

            // Mark bike for maintenance
            case 5:
                bike_id = 0;
                printf("Introduza o ID da bicicleta: ");
                scanf("%d", &bike_id);
                bike_to_maintenence(bike_array, bike_count, bike_id);
                break;

            // Revert bike maintenance
            case 6:
                bike_id = 0;
                printf("Introduza o ID da bicicleta: ");
                scanf("%d", &bike_id);
                revert_bike_to_maintenence(bike_array, bike_count, bike_id);
                break;

            // List all bikes (paginated)
            case 7:
                list_bikes(bike_array, bike_count);
                break;

            // List rentals made on a specific day
            case 8: 
                list_rentals_made_day(rental_array, rentals_count);
                break;

            // List ongoing rentals
            case 9:
                list_ongoing_rentals(rental_array, rentals_count);
                break;

            // Total revenue between two dates
            case 10:
                total_revenue_between_dates(rental_array, rentals_count);
                break;

            // Most rented bike type between two dates
            case 11:
                most_rented_type_between_dates(rental_array, rentals_count);
                break;

            // Average duration of completed rentals
            case 12:
                break;

            // Save data manually
            case 13:
                save_bikes(bike_array, bike_count);
                save_fees(&btt_fee, &estrada_fee, &infantil_fee, &eletrica_fee);
                save_rentals(rental_array, rentals_count);
                printf("Dados salvos com sucesso.\n");
                break;

            default:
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

