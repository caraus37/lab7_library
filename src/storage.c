#include "storage.h"
#include <string.h>

int save_to_file(const inventory_t *inventory, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) return 0;
    int success = 1;
    for (size_t i = 0; i < inventory->count; i++) {
        const car_t *car = &inventory->cars[i];
        if (fprintf(file, "%d|%s|%s|%d|%d|%.17g\n",
                    car->id, car->brand, car->model, car->year,
                    car->mileage, car->price) < 0) {
            success = 0;
            break;
        }
    }
    if (fclose(file) != 0) success = 0;
    return success;
}

// Split a record into exactly six fields and validate them.
static int parse_car(char *line, car_t *car) {
    char *fields[6];
    fields[0] = line;
    for (int i = 1; i < 6; i++) {
        char *separator = strchr(fields[i - 1], '|');
        if (!separator) return 0;
        *separator = '\0';
        fields[i] = separator + 1;
    }
    if (strchr(fields[5], '|')) return 0;
    if (!parse_int(fields[0], &car->id) || car->id < 1 ||
        !fields[1][0] || strlen(fields[1]) >= sizeof car->brand ||
        !fields[2][0] || strlen(fields[2]) >= sizeof car->model ||
        !parse_int(fields[3], &car->year) || car->year < 1886 || car->year > 9999 ||
        !parse_int(fields[4], &car->mileage) || car->mileage < 0 ||
        !parse_double(fields[5], &car->price) || car->price < 0) return 0;
    strcpy(car->brand, fields[1]);
    strcpy(car->model, fields[2]);
    return 1;
}

int load_from_file(inventory_t *inventory, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return 0;
    inventory_t loaded;
    init_inventory(&loaded);
    char line[512];
    int result, success = 1;
    while ((result = read_line(file, line, sizeof line)) != 0) {
        car_t car = {0};
        if (result != 1 || !parse_car(line, &car) || !add_car(&loaded, car)) {
            success = 0;
            break;
        }
    }
    if (ferror(file)) success = 0;
    fclose(file);
    if (!success) {
        free_inventory(&loaded);
        return 0;
    }
    // Replace the old inventory only after a successful import.
    free_inventory(inventory);
    *inventory = loaded;
    return 1;
}
