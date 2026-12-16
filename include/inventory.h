#ifndef INVENTORY_H
#define INVENTORY_H

#include "car.h"

typedef struct {
    car_t *cars;
    size_t count;
    size_t capacity;
} inventory_t;

void init_inventory(inventory_t *inventory);
void free_inventory(inventory_t *inventory);
size_t find_car_by_id(const inventory_t *inventory, int id);
int add_car(inventory_t *inventory, car_t car);
int delete_car(inventory_t *inventory, int id);
int modify_car(inventory_t *inventory, car_t car);
void display_cars(const inventory_t *inventory);
void sort_cars(inventory_t *inventory);
void filter_cars(const inventory_t *inventory, double max_price);

#endif
