#pragma once

#include <stdio.h>
#include "../headers/main.h"

void* safe_allocation(size_t size);
FILE* safe_fopen(const char* path, const char* mode);
void print_menu(void);
BIKE* find_bike_by_id(BIKE* bike_array, unsigned int bike_count, int bike_id);
RENTAL* find_rental_by_id(RENTAL* rental_array, unsigned int rental_count, int rental_id);
const char* get_bike_type_by_rental_id(
    RENTAL* rental_array, unsigned int rental_count,
    int rental_id
);
int is_valid_date(int day, int month, int year);
DATE read_date(void);
TIME read_time(void);
int read_id(void);
void read_path(char* path, size_t path_size);
int count_days(DATE* start, DATE* end);
int rental_duration_minutes(RENTAL* rental);
int compare_dates(DATE start_date, DATE end_date);