#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"
#include "../headers/utils.h"
#include "../headers/instalation.h"

int main() {
    // Run instalation  
    FILE* bike_instalation = safe_fopen(BICICLETAS_TXT, "r");   
    BIKE* arr = create_bike_array(bike_instalation);
  
    // Cleanup
    free(arr);
    
    return 0;
} 