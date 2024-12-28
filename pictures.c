#include "pictures.h"
#include <stdio.h>
#include "lut.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>  
#include <time.h>  
// #include "filename.h"


// @requires width > 0, height > 0, channels == 1 or channels == 3
// @assigns p->data
// @ensures result.width == width and result.height == height and result.channels == channels
picture create_picture(unsigned int width, unsigned int height, unsigned int channels) {
    picture p = {width, height, channels, NULL};
    if (width == 0 || height == 0 || (channels != 1 && channels != 3)) {
        return p; 
    }
    p.data = (byte*)malloc(width * height * channels * sizeof(byte));
    if (!p.data) {
        p.width = p.height = p.channels = 0; 
    }
    return p;
}

// @requires p != NULL
// @assigns p->data
// @ensures p->data == NULL, p->width == p->height == p->channels == 0
void clean_picture(picture* p) {
    if (p && p->data) {
        free(p->data);
        p->data = NULL;
        p->width = p->height = p->channels = 0;
    }
}



// @requires src != NULL
// @assigns copy->data
// @ensures result.width == src->width , result.height == src->height , result.channels == src->channels
picture copy_picture(const picture* src) {
    if (!src || !src->data) {
        return create_picture(0, 0, 0); 
    }
    picture copy = create_picture(src->width, src->height, src->channels);
    if (copy.data) {
        memcpy(copy.data, src->data, src->width * src->height * src->channels * sizeof(byte));
    }
    return copy;
}

// @requires p != NULL
// @assigns \nothing
// @ensures result == (p == NULL || p->data == NULL)
int is_empty_picture(const picture* p) {
    return (p == NULL || p->data == NULL);
}

// @requires p != NULL
// @assigns 
// @ensures result == (p != NULL ,  p->channels == 1)
int is_gray_picture(const picture* p) {
    return (p && p->channels == 1);
}

// @requires p != NULL
// @assigns \nothing
// @ensures result == (p != NULL ,  p->channels == 3)
int is_color_picture(const picture* p) {
    return (p && p->channels == 3);
}

// @requires p != NULL
// @assigns nothing
// @ensures result == (p != NULL , p->width > 0 ,  p->height > 0 , p->channels > 0)
void info_picture(const picture* p) {
    if (p) {
        printf("Picture Info: (%u x %u x %u)\n", p->width, p->height, p->channels);
    } else {
        printf("Picture Info: NULL picture\n");
    }
}

// @requires filename != NULL
// @assigns file, img
// @ensures result == (is_empty_picture(&img)
picture read_picture(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return create_picture(0, 0, 0); 
    }

    char magic[3] = {0};
    unsigned int width = 0, height = 0, max_value = 0;

    // //
    if (fscanf(file, "%2s", magic) != 1 || (strcmp(magic, "P5") != 0 && strcmp(magic, "P6") != 0)) {
        fclose(file);
        return create_picture(0, 0, 0); 
    }
    int channels = (strcmp(magic, "P5") == 0) ? 1 : 3;

    int ch;
    while ((ch = fgetc(file)) == '#') { 
        while ((ch = fgetc(file)) != '\n' && ch != EOF);
    }
    ungetc(ch, file);

    if (fscanf(file, "%u %u %u", &width, &height, &max_value) != 3 || width == 0 || height == 0 || max_value == 0) {
        fclose(file);
        return create_picture(0, 0, 0);
    }
    fgetc(file);

    picture img = create_picture(width, height, channels);
    if (is_empty_picture(&img)) {
        fclose(file);
        return img;
    }

    size_t total_pixels = width * height * channels;
    size_t read_count = fread(img.data, sizeof(byte), total_pixels, file);
    fclose(file);

    if (read_count != total_pixels) {
        clean_picture(&img);
        return create_picture(0, 0, 0); 
    }

    if (max_value != MAX_BYTE) { 
        for (size_t i = 0; i < total_pixels; i++) {
            img.data[i] = (img.data[i] * MAX_BYTE) / max_value;
        }
    }

    return img;
}

// @requires filename != NULL
// @assigns file
// @ensures result == (file != NULL ,  fclose(file) == 0)
int write_picture(const picture* p, const char* filename) {
    if (!p || is_empty_picture(p) || !filename) {
        return -1; // Invalid input
    }

    FILE* file = fopen(filename, "wb");
    if (!file) {
        return -1; 
    }

    const char* magic = (p->channels == 1) ? "P5" : "P6";
    if (fprintf(file, "%s\n%u %u\n%u\n", magic, p->width, p->height, MAX_BYTE) < 0) {
        fclose(file);
        return -1;
    }

    size_t total_pixels = p->width * p->height * p->channels;
    if (fwrite(p->data, sizeof(byte), total_pixels, file) != total_pixels) {
        fclose(file);
        return -1; 
    }

    fclose(file);
    return 0; 
}

// @requires p != NULL
// @assigns \nothing
// @ensures result == (p != NULL ,  p->channels == 1)
picture convert_to_color_picture(const picture* p) {
    if (!p || is_empty_picture(p)) {
        return create_picture(0, 0, 0); 
    }
    if (is_color_picture(p)) {
        return copy_picture(p); 
    }

    picture color = create_picture(p->width, p->height, 3);
    if (!is_empty_picture(&color)) {
        for (unsigned int i = 0; i < p->width * p->height; i++) {
            byte gray = p->data[i];
            color.data[i * 3 + 0] = gray; // Red
            color.data[i * 3 + 1] = gray; // Green
            color.data[i * 3 + 2] = gray; // Blue
        }
    }
    return color;
}

// @requires p != NULL
// @assigns \nothing
// @ensures result == (p != NULL ,  p->channels == 3)
picture convert_to_gray_picture(const picture* p) {
    if (!p || is_empty_picture(p)) {
        return create_picture(0, 0, 0);
    }
    if (is_gray_picture(p)) {
        return copy_picture(p); 
    }

    picture gray = create_picture(p->width, p->height, 1);
    if (!is_empty_picture(&gray)) {
        for (unsigned int i = 0; i < p->width * p->height; i++) {
            byte r = p->data[i * 3 + 0];
            byte g = p->data[i * 3 + 1];
            byte b = p->data[i * 3 + 2];
            gray.data[i] = (byte)(0.299 * r + 0.587 * g + 0.114 * b);
        }
    }
    return gray;
}


// @requires p != NULL
// @assigns \nothing
// @ensures result == (p != NULL ,  p->channels == 3)
picture* split_picture(const picture* p) {
    if (!p || !is_color_picture(p)) {
        return NULL; 
    }

    picture* channels = (picture*)malloc(3 * sizeof(picture));
    if (!channels) {
        return NULL; 
    }

    for (int i = 0; i < 3; i++) {
        channels[i] = create_picture(p->width, p->height, 1);
        if (is_empty_picture(&channels[i])) {
            for (int j = 0; j < i; j++) clean_picture(&channels[j]);
            free(channels);
            return NULL;
        }
    }

    for (unsigned int i = 0; i < p->width * p->height; i++) {
        channels[0].data[i] = p->data[i * 3 + 0]; // Red
        channels[1].data[i] = p->data[i * 3 + 1]; // Green
        channels[2].data[i] = p->data[i * 3 + 2]; // Blue
    }
    return channels;
}

// @requires red != NULL ,  green != NULL ,  blue != NULL
// @assigns merged.data
// @ensures result.width == red->width ,result.height == red->height , result.channels == 3
picture merge_picture(const picture* red, const picture* green, const picture* blue) {
    if (!red || !green || !blue || is_empty_picture(red) || is_empty_picture(green) || is_empty_picture(blue) ||
        red->width != green->width || red->width != blue->width ||
        red->height != green->height || red->height != blue->height) {
        return create_picture(0, 0, 0); 
    }

    picture merged = create_picture(red->width, red->height, 3);
    if (!is_empty_picture(&merged)) {
        for (unsigned int i = 0; i < red->width * red->height; i++) {
            merged.data[i * 3 + 0] = red->data[i];
            merged.data[i * 3 + 1] = green->data[i];
            merged.data[i * 3 + 2] = blue->data[i];
        }
    }
    return merged;
}

// @requires p != NULL
// @assigns brightened.data
// @ensures result.width == p->width , result.height == p->height , result.channels == p->channels
picture brighten_picture(const picture* p, double factor) {
    if (!p || is_empty_picture(p)) {
        return create_picture(0, 0, 0); 
    }

    picture brightened = create_picture(p->width, p->height, p->channels);
    if (is_empty_picture(&brightened)) {
        return brightened; 
    }

    for (unsigned int i = 0; i < p->width * p->height * p->channels; i++) {
        brightened.data[i] = (byte)fmin(p->data[i] * factor, MAX_BYTE);
    }

    return brightened;
}

// @requires p != NULL ,  number > 0
// @assigns melted.data
// @ensures result.width == p->width ,  result.height == p->height ,  result.channels == p->channels
picture melt_picture(const picture* p, int number) {
    if (!p || is_empty_picture(p) || number <= 0) {
        return create_picture(0, 0, 0); 
    }

    picture melted = copy_picture(p);
    if (is_empty_picture(&melted)) {
        return melted; 
    }

    srand((unsigned int)time(NULL)); 

    unsigned int width = p->width;
    unsigned int height = p->height;
    unsigned int channels = p->channels;

    for (int n = 0; n < number; n++) {
        unsigned int x = rand() % width;
        unsigned int y = rand() % height;

        // Only process if the pixel is not in the top row
        if (y > 0) {
            unsigned int current_index = (y * width + x) * channels;
            unsigned int above_index = ((y - 1) * width + x) * channels;

            for (unsigned int c = 0; c < channels; c++) {
                if (melted.data[above_index + c] < melted.data[current_index + c]) {
                    melted.data[current_index + c] = melted.data[above_index + c];
                }
            }
        }
    }

    return melted;
}

// @requires p1 != NULL ,  p2 != NULL
// @assigns result.data
// @ensures result.width == p1->width ,  result.height == p1->height ,  result.channels == p1->channels
picture difference_picture(const picture* p1, const picture* p2) {
    if (!p1 || !p2 || is_empty_picture(p1) || is_empty_picture(p2) || p1->width != p2->width || p1->height != p2->height || p1->channels != p2->channels) {
        return create_picture(0, 0, 0); 
    }

    picture result = create_picture(p1->width, p1->height, p1->channels);
    if (is_empty_picture(&result)) {
        return result; 
    }

    size_t total_pixels = p1->width * p1->height * p1->channels;
    for (size_t i = 0; i < total_pixels; i++) {
        result.data[i] = (byte)fabs((double)p1->data[i] - (double)p2->data[i]);
    }

    return result;
}


// @requires p1 != NULL ,  p2 != NULL
// @assigns result.data
// @ensures result.width == p1->width ,  result.height == p1->height ,  result.channels == p1->channels
picture multiply_picture(const picture* p1, const picture* p2) {
    if (!p1 || !p2 || is_empty_picture(p1) || is_empty_picture(p2) ||
        p1->width != p2->width || p1->height != p2->height || p1->channels != p2->channels) {
        return create_picture(0, 0, 0); // Invalid input
    }

    picture result = create_picture(p1->width, p1->height, p1->channels);
    if (is_empty_picture(&result)) {
        return result; 
    }

    size_t total_pixels = p1->width * p1->height * p1->channels;
    for (size_t i = 0; i < total_pixels; i++) {
        result.data[i] = (byte)fmin((double)p1->data[i] * (double)p2->data[i] / MAX_BYTE, MAX_BYTE);
    }

    return result;
}

// @requires p1 != NULL ,  p2 != NULL ,  p3 != NULL
// @assigns result.data
// @ensures result.width == p1->width ,  result.height == p1->height ,  result.channels == p1->channels
picture mix_picture(const picture* p1, const picture* p2, const picture* p3) {
    if (!p1 || !p2 || !p3 || 
        is_empty_picture(p1) || is_empty_picture(p2) || is_empty_picture(p3) ||
        p1->width != p2->width || p1->width != p3->width ||
        p1->height != p2->height || p1->height != p3->height ||
        p1->channels != p2->channels || p1->channels != p3->channels) {
        return create_picture(0, 0, 0); 
    }

    picture result = create_picture(p1->width, p1->height, p1->channels);
    if (is_empty_picture(&result)) {
        return result; 
    }

    size_t total_pixels = p1->width * p1->height * p1->channels;
    for (size_t i = 0; i < total_pixels; i++) {
        double alpha = (double)p3->data[i] / MAX_BYTE; 
        result.data[i] = (byte)fmin((1 - alpha) * p1->data[i] + alpha * p2->data[i], MAX_BYTE);
    }

    return result;
}

// @requires image != NULL ,  new_width > 0 ,  new_height > 0
// @assigns result.data
// @ensures result.width == new_width ,  result.height == new_height ,  result.channels == image->channels
picture resample_picture_nearest(const picture* image, unsigned int new_width, unsigned int new_height) {
    if (!image || is_empty_picture(image) || new_width == 0 || new_height == 0) {
        return create_picture(0, 0, 0); // Invalid input
    }

    picture result = create_picture(new_width, new_height, image->channels);
    if (is_empty_picture(&result)) {
        return result; 
    }

    double scale_x = (double)image->width / new_width;
    double scale_y = (double)image->height / new_height;

    for (unsigned int y = 0; y < new_height; y++) {
        for (unsigned int x = 0; x < new_width; x++) {
            unsigned int src_x = (unsigned int)(x * scale_x);
            unsigned int src_y = (unsigned int)(y * scale_y);

            for (unsigned int c = 0; c < image->channels; c++) {
                result.data[(y * new_width + x) * image->channels + c] =
                    image->data[(src_y * image->width + src_x) * image->channels + c];
            }
        }
    }

    return result;
}

// @requires image != NULL ,  new_width > 0 ,  new_height > 0
// @assigns result.data
// @ensures result.width == new_width ,  result.height == new_height ,  result.channels == image->channels
picture resample_picture_bilinear(const picture* image, unsigned int new_width, unsigned int new_height) {
    if (!image || is_empty_picture(image) || new_width == 0 || new_height == 0) {
        return create_picture(0, 0, 0); 
    }

    picture result = create_picture(new_width, new_height, image->channels);
    if (is_empty_picture(&result)) {
        return result; 
    }

    double scale_x = (double)image->width / new_width;
    double scale_y = (double)image->height / new_height;

    for (unsigned int y = 0; y < new_height; y++) {
        for (unsigned int x = 0; x < new_width; x++) {
            double src_x = x * scale_x;
            double src_y = y * scale_y;

            unsigned int x1 = (unsigned int)floor(src_x);
            unsigned int y1 = (unsigned int)floor(src_y);
            unsigned int x2 = (unsigned int)ceil(src_x);
            unsigned int y2 = (unsigned int)ceil(src_y);

            if (x2 >= image->width) x2 = image->width - 1;
            if (y2 >= image->height) y2 = image->height - 1;

            for (unsigned int c = 0; c < image->channels; c++) {
                double q11 = image->data[(y1 * image->width + x1) * image->channels + c];
                double q12 = image->data[(y2 * image->width + x1) * image->channels + c];
                double q21 = image->data[(y1 * image->width + x2) * image->channels + c];
                double q22 = image->data[(y2 * image->width + x2) * image->channels + c];

                double weight_x = src_x - x1;
                double weight_y = src_y - y1;

                double interpolated =
                    (1 - weight_x) * (1 - weight_y) * q11 +
                    weight_x * (1 - weight_y) * q21 +
                    (1 - weight_x) * weight_y * q12 +
                    weight_x * weight_y * q22;

                result.data[(y * new_width + x) * image->channels + c] = (byte)fmin(fmax(interpolated, 0), MAX_BYTE);
            }
        }
    }

    return result;
}
