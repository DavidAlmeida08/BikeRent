#include <stdio.h>
#include <stdlib.h>
#include "../headers/main.h"

/**
  @brief Dynamically allocates memory and exits the program if allocation fails.
  @param size Number of bytes to allocate.
  @return void* Pointer to the allocated memory block.
*/
void* safe_allocation(size_t size) {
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
FILE* safe_fopen(const char* path, const char* mode) {
    FILE* f = fopen(path, mode);
    if (f == NULL) {
        printf("Error opening file: %s\n", path);
        exit(EXIT_FAILURE);
    }

    return f;
}

/**
  @brief Prints the main Bike Rent menu options to standard output.
*/
void print_menu(void) {
    printf(
        "------ ALUGUERES ------\n"
        "[1]  - Registar levantamento de bicicleta\n"
        "[2]  - Registar devolução de bicicleta\n"
        "[3]  - Consultar dados de um aluguer\n"
        "[4]  - Cancelar aluguer\n"
        "---- MANUTENÇÃO ----\n"
        "[5]  - Marcar bicicleta para manutenção\n"
        "[6]  - Reverter manutenção de bicicleta\n"
        "---- LISTAGENS ----\n"
        "[7]  - Listar todas as bicicletas\n"
        "[8]  - Listar alugueres realizados num dia\n"
        "[9]  - Listar alugueres em curso\n"
        "--- ESTATÍSTICAS ---\n"
        "[10] - Valor total faturado entre datas\n"
        "[11] - Tipo de bicicleta mais alugado entre datas\n"
        "[12] - Duração média dos alugueres terminados\n"
        "----- SISTEMA -----\n"
        "[13] - Guardar dados\n"
        "[0]  - Guardar e sair\n\n"
        "Opção: "
    );
}

/**
  @brief Finds a bike in the array by its sequential ID in O(1) time.
  @param bike_array Pointer to the array of BIKE structs.
  @param bike_count Number of valid bikes in bike_array.
  @param bike_id 1-based ID of the bike to find.
  @return BIKE* Pointer to the matching BIKE struct, or NULL if invalid/out of bounds.
*/
BIKE* find_bike_by_id(BIKE* bike_array, unsigned int bike_count, int bike_id) {
    if ((unsigned int)bike_id <= bike_count && bike_array[bike_id - 1].id == bike_id) {
        return &bike_array[bike_id - 1];
    }

    // Return NULL if not found
    return NULL;
}

/**
  @brief Finds a rental in the array by its ID.
  @param rental_array Pointer to the array of RENTAL structs.
  @param rental_count Number of valid rentals in rental_array.
  @param rental_id ID of the rental to find.
  @return RENTAL* Pointer to the matching RENTAL struct, or NULL if not found.
*/
RENTAL* find_rental_by_id(RENTAL* rental_array, unsigned int rental_count, int rental_id) {
    if ((unsigned int)rental_id <= rental_count && rental_array[rental_id - 1].id == rental_id) {
        return &rental_array[rental_id - 1];
    }

    // Return NULL if not found
    return NULL;
}

/**
  @brief Validates whether a given calendar date (day/month/year) is valid, including leap years.
  @param day Day of the month (1..31 depending on month/year).
  @param month Month of the year (1..12).
  @param year Calendar year.
  @return int 1 if the date is valid, 0 otherwise.
*/
int is_valid_date(int day, int month, int year) {
    // Reject months outside 1-12
    if (month < 1 || month > 12) {
        return 0;
    }

    int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    //Verify if it is a leap year
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
        days_in_month[1] = 29;
    }

    // Validate day against the allowed range for the given month
    if (day < 1 || day > days_in_month[month - 1]) {
        return 0;
    }

    return 1;
}

/**
  @brief Prompts the user for a date (DD/MM/AAAA) until a valid calendar date is entered.
  @return DATE Struct containing the validated day, month, and year.
*/
DATE read_date(void) {
    DATE date = {0};
    int valid_date = 0;

    // Repeat until the user enters a valid calendar date
    do {
        printf("Introduza a data (DD/MM/AAAA): ");
        scanf("%d/%d/%d", &date.day, &date.month, &date.year);

        valid_date = is_valid_date(date.day, date.month, date.year);
        if (!valid_date) {
            printf("Data invalida. Tente novamente.\n");
        }

    } while (!valid_date);

    return date;
}

/**
  @brief Prompts the user for a time (HH:MM) until a valid time (00:00 to 23:59) is entered.
  @return TIME Struct containing the validated hour and minute.
*/
TIME read_time(void) {
    TIME time = {-1, -1};
    int valid_time = 0;

    // Repeat until the user enters a valid hour (0-23) and minute (0-59)
    do {
        printf("Introduza a hora (HH:MM): ");
        scanf("%d:%d", &time.hour, &time.minute);

        valid_time = (time.hour >= MIN_HOUR && time.hour <= MAX_HOUR &&
                      time.minute >= MIN_MINUTE && time.minute <= MAX_MINUTE);
        if (!valid_time) {
            printf("Hora invalida. Tente novamente (00:00 a 23:59).\n");
        }

    } while (!valid_time);

    return time;
}

/**
  @brief Prompts the user for a positive integer ID (>= 1) until a valid value is entered.
  @return int Valid positive ID entered by the user.
*/
int read_id(void) {
    int id = 0;

    // Repeat until the user enters a positive ID (>= 1)
    do {
        printf("Introduza o ID: ");
        scanf("%d", &id);

        if (id < 1) {
            printf("ID invalido. Deve ser maior ou igual a 1.\n");
        }
    } while (id < 1);

    return id;
}

/**
  @brief Prompts the user for a filename (max 30 chars) and builds the export path "./exports/<name>.txt".
  @param path Output buffer where the resulting file path will be stored.
  @param path_size Size of the output buffer in bytes.
*/
void read_path(char* path, size_t path_size) {
    char name[MAX_NAME_SIZE] = {0};

    printf("Introduza um nome para o ficheiro (max 30 caracteres): ");
    scanf("%30s", name);  // Only read up to 30 chars

    // Build path inside the exports directory
    snprintf(path, path_size, "./exports/%s.txt", name);
}

/**
  @brief Counts the number of calendar days between two dates without modifying the input structs.
  @param start Pointer to the start DATE struct.
  @param end Pointer to the end DATE struct.
  @return int Number of days between start and end, or -1 if inputs are invalid or end precedes start.
*/
int count_days(DATE* start, DATE* end) {
    // Validate input pointers
    if (start == NULL || end == NULL) {
        return -1;
    }

    // Prevent an infinite loop if the end date is earlier than the start date
    if (end->year < start->year ||
        (end->year == start->year && end->month < start->month) ||
        (end->year == start->year && end->month == start->month && end->day < start->day)) {
        return -1;
    }

    DATE current = *start;
    int total_days = 0;

    // Advance day by day until reaching the end date
    while (current.year != end->year || current.month != end->month || current.day != end->day) {
        current.day++;
        total_days++;

        // Move to the next month if the day exceeds the current month's length
        if (!is_valid_date(current.day, current.month, current.year)) {
            current.day = 1;
            current.month++;
        }

        // Move to the next year after December
        if (current.month > 12) {
            current.month = 1;
            current.year++;
        }
    }

    return total_days;
}

/**
  @brief Calculates the total usage duration of a rental in minutes.
  @param rental Pointer to the RENTAL struct with start and end date/time.
  @return int Total duration in minutes, or -1 if the rental pointer or date range is invalid.
*/
int rental_duration_minutes(RENTAL* rental) {
    int days = count_days(&rental->date, &rental->end_date);
    if (days < 0) {
        return -1;
    }

    // Convert start and end times to minutes and compute total rental duration
    int start_minutes = rental->start_time.hour * 60 + rental->start_time.minute;
    int end_minutes = rental->end_time.hour * 60 + rental->end_time.minute;

    return (days * 24 * 60) + (end_minutes - start_minutes);
}

/**
  @brief Compares two calendar dates chronologically.
  @param start_date First DATE struct to compare.
  @param end_date Second DATE struct to compare.
  @return int -1 if start_date < end_date, 0 if equal, 1 if start_date > end_date.
*/
int compare_dates(DATE start_date, DATE end_date) {
    if (start_date.year != end_date.year) return (start_date.year < end_date.year) ? -1 : 1;
    if (start_date.month != end_date.month) return (start_date.month < end_date.month) ? -1 : 1;
    if (start_date.day != end_date.day) return (start_date.day < end_date.day) ? -1 : 1;
    return 0;
}
