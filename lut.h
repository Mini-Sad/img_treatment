#ifndef LUT_H
#define LUT_H

#include <stddef.h>
#include "pictures.h"



typedef struct {
    size_t size;
    byte* values;
} lut;

// lut management
lut* create_lut(size_t size);
void destroy_lut(lut* l);

// Applying
picture apply_lut(const picture* p, const lut* l);

// lut operations
picture inverse_picture(const picture* p);
picture normalize_dynamic_picture(const picture* p);
picture set_levels_picture(const picture* p, byte nb_levels);

#endif // LUT_H
