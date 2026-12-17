#include "menu.h"
#include "storage.h"
#include <limits.h>

static void display_menu(void) {
    puts("\n===== CAR DEALERSHIP =====\n"
         "1. Enter multiple cars\n"
         "2. Load cars from file (replaces current inventory)\n"
         "3. Display cars\n"
         "4. Save cars to file\n"
         "5. Sort by price\n"
         "6. Delete car\n"
         "7. Add car\n"
         "8. Modify car\n"
         "9. Filter by maximum price\n"
         "0. Exit");
}

static void add_from_keyboard(inventory_t *inventory) {
    car_t car = {0};
    if (read_car(&car)) {
        puts(add_car(inventory, car) ? "Car added." :
             "Cannot add car: duplicate ID or allocation failure.");
    }
}

void run_menu(inventory_t *inventory) {
    int choice, number, id;
    double max_price;
    char filename[256];
    while (1) {
        display_menu();
        if (!read_int("Choice: ", 0, 9, &choice)) return;
        switch (choice) {
            case 1:
                if (!read_int("Number of cars: ", 1, INT_MAX, &number)) return;
                for (int i = 0; i < number; i++) {
                    printf("\nCar %d:\n", i + 1);
                    add_from_keyboard(inventory);
                    if (feof(stdin) || ferror(stdin)) return;
                }
                break;
            case 2:
                if (!read_text("Filename: ", filename, sizeof filename)) return;
                puts(load_from_file(inventory, filename) ? "Cars loaded." :
                     "Load failed; previous inventory unchanged.");
                break;
            case 3:
                display_cars(inventory);
                break;
            case 4:
                if (!read_text("Filename: ", filename, sizeof filename)) return;
                puts(save_to_file(inventory, filename) ? "Cars saved." : "Save failed.");
                break;
            case 5:
                sort_cars(inventory);
                puts("Cars sorted by price (ascending).");
                break;
            case 6:
                if (!read_int("ID to delete: ", 1, INT_MAX, &id)) return;
                puts(delete_car(inventory, id) ? "Car deleted." : "ID not found.");
                break;
            case 7:
                add_from_keyboard(inventory);
                break;
            case 8: {
                if (!read_int("ID to modify: ", 1, INT_MAX, &id)) return;
                size_t index = find_car_by_id(inventory, id);
                if (index == inventory->count) {
                    puts("ID not found.");
                    break;
                }
                car_t car = inventory->cars[index];
                display_car(&car);
                if (!read_car_details(&car)) return;
                modify_car(inventory, car);
                puts("Car modified.");
                break;
            }
            case 9:
                if (!read_price("Maximum price (EUR): ", &max_price)) return;
                filter_cars(inventory, max_price);
                break;
            case 0:
                return;
        }
    }
}
