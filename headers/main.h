#ifndef BIKERENT_H
#define BIKERENT_H

#define BICICLETAS_INSTALATION_TXT "./instalation_files/Bicicletas_instalacao.txt"
#define TARIFARIO_INSTALATION_TXT "./instalation_files/Tarifario_instalacao.txt"
#define CONFIG_TXT "./confing.txt"

#define MAX_CAPACITY 50   //30+(92%5)*10 -- NN=(35091+35092+35094)%100= 92
#define DAILY_LIMIT 8   //6+(92%3) 
#define LONG_TERM_DISCOUNT 5   //5+(92%4)*5
#define MAX_TYPE_LEN 10
#define DEFAULT_VALUE 100000   // Default value to init option variable

typedef struct{
    int id;
    char type[MAX_TYPE_LEN];
    char state;
} BIKE;

typedef struct {
    float hourly_price;
    float dayly_price;
} FEE;


#endif // BIKERENT_H
