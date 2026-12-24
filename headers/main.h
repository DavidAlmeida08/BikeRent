#pragma once

#define CONFIG_TXT "./config.txt"
#define BICICLETAS_BIN "./data/bicicletas.bin"
#define TARIFARIO_BIN "./data/tarifario.bin"
#define RENTALS_BIN "./data/rentals.bin"

#define MAX_CAPACITY 50   //30+(92%5)*10 -- NN=(35091+35092+35094)%100 = 92
#define DAILY_LIMIT 8   //6+(92%3) 
#define LONG_TERM_DISCOUNT 5   //5+(92%4)*5
#define DISCOUNT_MIN_HOURS 4   // Minimum billed hours to apply long-term discount

#define BASE_DAY 23
#define BASE_MONTH 12
#define BASE_YEAR 2026
#define BASE_HOUR 10
#define BASE_MINUTE 0

#define OPEN_RENTAL_TIME 99  // Number when rental is still open

#define MIN_HOUR 0
#define MAX_HOUR 23
#define MIN_MINUTE 0
#define MAX_MINUTE 59

#define MAX_TYPE_LEN 10
#define MAX_RENTAL_CAPACITY 500
#define MAX_NAME_SIZE 31
#define MAX_PATH_SIZE 46

#define INSTALL 0
#define GET_DATA 1

#define INITIAL_LINE_BIKE 3   // initial line for the Bike instalation 
#define INITIAL_LINE_FEE 2   // initial line for the Fees instalation 

typedef struct {
    float hourly_price;
    float dayly_price;
} FEE;

typedef struct{
    int id;
    char type[MAX_TYPE_LEN];  // use static string to avoid extra malloc and strcpy
    char state;  // 'A', 'D' or 'M'
    FEE* fee;
} BIKE;

typedef struct {
    int day;
    int month;
    int year;
} DATE;

typedef struct {
    int hour;
    int minute;
} TIME;

typedef struct {
    int id;
    BIKE* bike;
    DATE date;
    DATE end_date;
    TIME start_time;
    TIME end_time;
    int open;   // 1 = open, 0 = closed, -1 = cancelled
} RENTAL;
