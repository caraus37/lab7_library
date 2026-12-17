#ifndef STORAGE_H
#define STORAGE_H

#include "inventory.h"

int save_to_file(const inventory_t *inventory, const char *filename);
int load_from_file(inventory_t *inventory, const char *filename);

#endif
