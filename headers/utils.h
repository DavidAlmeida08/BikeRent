#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include "../headers/main.h"

void* safe_allocation(size_t size);
FILE* safe_fopen(const char* path, const char* mode);
void print_menu(void);
void print_bikes(void);

#endif // UTILS_H