#include "car.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 1 = line read, 0 = end/error, -1 = line too long.
int read_line(FILE *file, char *text, size_t size) {
    if (!fgets(text, (int)size, file)) return 0;
    char *newline = strchr(text, '\n');
    if (newline) {
        *newline = '\0';
    } else {
        int ch = fgetc(file);
        if (ch != '\n' && ch != EOF) {
            while ((ch = fgetc(file)) != '\n' && ch != EOF) {}
            return -1;
        }
    }
    size_t len = strlen(text);
    if (len && text[len - 1] == '\r') text[len - 1] = '\0';
    return 1;
}

int parse_int(const char *text, int *value) {
    char *end;
    errno = 0;
    long number = strtol(text, &end, 10);
    if (end == text || errno || number < INT_MIN || number > INT_MAX)
        return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end) return 0;
    *value = (int)number;
    return 1;
}

int parse_double(const char *text, double *value) {
    char *end;
    errno = 0;
    double number = strtod(text, &end);
    if (end == text || errno || !isfinite(number)) return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end) return 0;
    *value = number;
    return 1;
}

int read_text(const char *prompt, char *text, size_t size) {
    while (1) {
        printf("%s", prompt);
        int result = read_line(stdin, text, size);
        if (result == 0) return 0;
        if (result == 1 && text[0] != '\0' && !strchr(text, '|'))
            return 1;
        puts("Invalid input: enter nonempty text without |.");
    }
}

int read_int(const char *prompt, int min, int max, int *value) {
    char text[128];
    while (read_text(prompt, text, sizeof text)) {
        if (parse_int(text, value) && *value >= min && *value <= max)
            return 1;
        printf("Enter an integer between %d and %d.\n", min, max);
    }
    return 0;
}

int read_price(const char *prompt, double *value) {
    char text[128];
    while (read_text(prompt, text, sizeof text)) {
        if (parse_double(text, value) && *value >= 0) return 1;
        puts("Enter a nonnegative price.");
    }
    return 0;
}

int read_car_details(car_t *car) {
    time_t now = time(NULL);                 // Get current time in seconds
    struct tm *local = localtime(&now);      // Convert to local time structure

    int current_year = local->tm_year + 1900; // tm_year stores years since 1900

    return read_text("Brand: ", car->brand, sizeof car->brand) &&
           read_text("Model: ", car->model, sizeof car->model) &&
           read_int("Year: ", 1886, current_year, &car->year) &&
           read_int("Mileage (km): ", 0, INT_MAX, &car->mileage) &&
           read_price("Price (EUR): ", &car->price);
}

int read_car(car_t *car) {
    return read_int("ID: ", 1, INT_MAX, &car->id) && read_car_details(car);
}

void display_car(const car_t *car) {
    printf("%5d | %-15s | %-20s | %4d | %9d km | %12.2f EUR\n",
           car->id, car->brand, car->model, car->year,
           car->mileage, car->price);
}
