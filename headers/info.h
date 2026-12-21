#pragma once

#include "../headers/main.h"

#define BIKES_PER_PAGE 10

void print_bikes(BIKE* array, unsigned int bike_count);
void print_rental_info(RENTAL* rental_array, unsigned int rental_count, int rental_id);
void list_bikes(BIKE* bike_array, unsigned int bike_count);
void list_ongoing_rentals(RENTAL* rental_array, unsigned int rental_count);
void list_rentals_made_day(RENTAL* rental_array, unsigned int rental_count, DATE* date);
void total_revenue_between_dates(RENTAL* rental_array, unsigned int rental_count, DATE* start_date, DATE* end_date);
void most_rented_bike_between_dates(RENTAL* rental_array, unsigned int rental_count, DATE* start_date, DATE* end_date);
void average_duration(RENTAL* rental_array, unsigned int rental_count);