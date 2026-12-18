#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include "../headers/main.h"

void* safe_allocation(size_t size);
FILE* safe_fopen(const char* path, const char* mode);
void print_menu(void);
BIKE* find_bike_by_id(BIKE* bike_array, unsigned int bike_count, int bike_id);

#endif // UTILS_H