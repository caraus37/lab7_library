#include "inventory.h"
#include <stdint.h>
#include <stdlib.h>

void init_inventory(inventory_t *inventory) {
    inventory->cars = NULL;
    inventory->count = 0;
    inventory->capacity = 0;
}

void free_inventory(inventory_t *inventory) {
    free(inventory->cars);
    init_inventory(inventory);
}

// Return count if the ID does not exist.
size_t find_car_by_id(const inventory_t *inventory, int id) {
    for (size_t i = 0; i < inventory->count; i++) {
        if (inventory->cars[i].id == id) return i;
    }
    return inventory->count;
}

int add_car(inventory_t *inventory, car_t car) {
    if (find_car_by_id(inventory, car.id) != inventory->count) return 0;

    if (inventory->count == inventory->capacity) {
        if (inventory->capacity > SIZE_MAX / 2 / sizeof(car_t)) return 0;
        size_t capacity = inventory->capacity ? inventory->capacity * 2 : 4;
        car_t *temp = realloc(inventory->cars, capacity * sizeof(car_t));
        if (!temp) return 0;
        inventory->cars = temp;
        inventory->capacity = capacity;
    }
    inventory->cars[inventory->count++] = car;
    return 1;
}

int delete_car(inventory_t *inventory, int id) {
    size_t index = find_car_by_id(inventory, id);
    if (index == inventory->count) return 0;
    for (size_t i = index; i + 1 < inventory->count; i++)
        inventory->cars[i] = inventory->cars[i + 1];
    inventory->count--;
    return 1;
}

int modify_car(inventory_t *inventory, car_t car) {
    size_t index = find_car_by_id(inventory, car.id);
    if (index == inventory->count) return 0;
    inventory->cars[index] = car;
    return 1;
}

void display_cars(const inventory_t *inventory) {
    if (!inventory->count) puts("Inventory is empty.");
    for (size_t i = 0; i < inventory->count; i++)
        display_car(&inventory->cars[i]);
}

// Bubble sort by price, ascending.
void sort_cars(inventory_t *inventory) {
    for (size_t n = inventory->count; n > 1; n--) {
        for (size_t j = 0; j + 1 < n; j++) {
            if (inventory->cars[j].price > inventory->cars[j + 1].price) {
                car_t temp = inventory->cars[j];
                inventory->cars[j] = inventory->cars[j + 1];
                inventory->cars[j + 1] = temp;
            }
        }
    }
}

void filter_cars(const inventory_t *inventory, double max_price) {
    int found = 0;
    for (size_t i = 0; i < inventory->count; i++) {
        if (inventory->cars[i].price <= max_price) {
            display_car(&inventory->cars[i]);
            found = 1;
        }
    }
    if (!found) puts("No matching cars.");
}
