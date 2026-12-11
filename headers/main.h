#ifndef MAIN_H
#define MAIN_H

#define CONFIG_TXT "./config.txt"
#define BICICLETAS_TXT "./data/bicicletas.txt"
#define TARIFARIO_TXT "./data/tarifario.txt"
#define RENTS_TXT "./data/rents.txt"

#define MAX_CAPACITY 50   //30+(92%5)*10 -- NN=(35091+35092+35094)%100 = 92
#define DAILY_LIMIT 8   //6+(92%3) 
#define LONG_TERM_DISCOUNT 5   //5+(92%4)*5
#define MAX_TYPE_LEN 10
#define MAX_RENTAL_CAPACITY 500

#define BASE_DAY 23
#define BASE_MONTH 12
#define BASE_YEAR 2026

#define INSTALL 0
#define GET_DATA 1

typedef struct{
    int id;
    char type[MAX_TYPE_LEN];
    char state;
}BIKE;

typedef struct {
    float hourly_price;
    float dayly_price;
}FEE;

typedef struct {
    int day;
    int mounth;
    int year;
}DATE;

typedef struct {
    int id;
    BIKE* bike;
    DATE date;
    int start_time;
    int open;
}RENTAL;

#endif // MAIN_H
