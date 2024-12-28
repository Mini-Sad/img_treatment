#include "lut.h"
#include <math.h>
#include <stdlib.h>
#include "pictures.h"

// @requires size > 0
//@assigns \nothing
//@ensures result == (l == NULL || l->size != 256)
lut* create_lut(size_t size) {
    lut* l = (lut*)malloc(sizeof(lut));
    if (!l) {
        return NULL; 
    }
    l->size = size;
    l->values = (byte*)malloc(size * sizeof(byte));
    if (!l->values) {
        free(l);
        return NULL;
    }
    return l;
}

// @requires l != NULL
// @assigns l->values
// @ensures l->values == NULL
void clean_lut(lut* l) {
    if (l) {
        free(l->values);
        free(l);
    }
}

// @requires p != NUL , l != NUL, l->size == 256
// @assigns result.data
// @ensures result.width == p->width ,result.height == p->height,, result.channels == p->channels
picture apply_lut(const picture* p, const lut* l) {
    if (!p || is_empty_picture(p) || !l || l->size != 256) {
        return create_picture(0, 0, 0);
    }

    picture result = create_picture(p->width, p->height, p->channels);
    if (is_empty_picture(&result)) {
        return result; 
    }

    size_t total_pixels = p->width * p->height * p->channels;
    for (size_t i = 0; i < total_pixels; i++) {
        result.data[i] = l->values[p->data[i]];
    }
    return result;
}

// @requires p != NULL
// @assigns \nothing
// @ensures result.width == p->width ,result.height == p->height  ,result.channels == p->channels
picture inverse_picture(const picture* p) {
    lut* inversion_lut = create_lut(256);
    if (!inversion_lut) {
        return create_picture(0, 0, 0);
    }

    for (size_t i = 0; i < 256; i++) {
        inversion_lut->values[i] = MAX_BYTE - i;
    }

    picture result = apply_lut(p, inversion_lut);
    clean_lut(inversion_lut);
    return result;
}

// @requires p != NULL
// @assigns \nothing
// @ensures result.width == p->width  , result.height == p->heigh ,;  result.channels == p->channels
picture normalize_dynamic_picture(const picture* p) {
    if (!p || is_empty_picture(p)) {
        return create_picture(0, 0, 0); 
    }

    // Find min and max pixel values
    byte min = MAX_BYTE, max = 0;
    size_t total_pixels = p->width * p->height * p->channels;
    for (size_t i = 0; i < total_pixels; i++) {
        if (p->data[i] < min) min = p->data[i];
        if (p->data[i] > max) max = p->data[i];
    }

    //
    if (min == max) {
        return copy_picture(p);
    }

    // Create normalization LUT
    lut* normalization_lut = create_lut(256);
    if (!normalization_lut) {
        return create_picture(0, 0, 0);
    }

    for (size_t i = 0; i < 256; i++) {
        normalization_lut->values[i] = (byte)((i - min) * MAX_BYTE / (max - min));
    }

    picture result = apply_lut(p, normalization_lut);
    clean_lut(normalization_lut);
    return result;
}

// @requires p != NULL ,nb_levels >= 2
// @assigns \nothing
// @ensures result.width == p->width   , result.height == p->heigh ,  result.channels == p->channels
picture set_levels_picture(const picture* p, byte nb_levels) {
    if (!p || is_empty_picture(p) || nb_levels < 2) {
        return create_picture(0, 0, 0); // Invalid input
    }

    // Create LUT for level reduction
    lut* levels_lut = create_lut(256);
    if (!levels_lut) {
        return create_picture(0, 0, 0);
    }

    for (size_t i = 0; i < 256; i++) {
        levels_lut->values[i] = (byte)((i * (nb_levels - 1)) / MAX_BYTE) * (MAX_BYTE / (nb_levels - 1));
    }

    picture result = apply_lut(p, levels_lut);
    clean_lut(levels_lut);
    return result;
}
