#include "inventory.h"
#include "menu.h"

int main(void) {
    inventory_t inventory;
    init_inventory(&inventory);
    run_menu(&inventory);
    free_inventory(&inventory);
    return 0;
}
