#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"

/**
  @brief Dynamically allocates memory and exits the program if allocation fails.
  @param size Number of bytes to allocate.
  @return void* Pointer to the allocated memory block.
*/
void* safe_allocation(long long size) {
    void* pointer = malloc(size);
    if (pointer == NULL) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }

    return pointer;
}

/**
  @brief Opens a file and exits the program if an error occurs.
  @param path Path to the file to open.
  @param mode File open mode (e.g., "r", "w").
  @return FILE* Pointer to the opened file.
*/
FILE* safe_fopen(char* path, char* mode) {
    FILE* f = fopen(path, mode);
    if (f == NULL) {
        printf("Error opening file: %s\n", path);
        exit(EXIT_FAILURE);
    }

    return f;
}

