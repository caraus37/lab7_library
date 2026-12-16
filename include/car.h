#ifndef CAR_H
#define CAR_H

#include <stddef.h>
#include <stdio.h>

typedef struct {
    int id;
    char brand[50];
    char model[50];
    int year;
    int mileage;
    double price;
} car_t;

int read_line(FILE *file, char *text, size_t size);
int parse_int(const char *text, int *value);
int parse_double(const char *text, double *value);
int read_text(const char *prompt, char *text, size_t size);
int read_int(const char *prompt, int min, int max, int *value);
int read_price(const char *prompt, double *value);
int read_car(car_t *car);
int read_car_details(car_t *car);
void display_car(const car_t *car);

#endif
