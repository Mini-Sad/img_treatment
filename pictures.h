#ifndef PICTURES_H
#define PICTURES_H
#define MAX_BYTE 255



typedef unsigned char byte;

typedef struct {
    unsigned int width;
    unsigned int height;
    unsigned int channels;
    byte* data;
} picture;


picture read_picture(const char* filename);
picture create_picture(unsigned int width, unsigned int height, unsigned int channels);
int write_picture(const picture* p, const char* filename);
void clean_picture(picture* p);
picture copy_picture(const picture* src);
int is_empty_picture(const picture* p);



int is_gray_picture(const picture* p);

int is_color_picture(const picture* p);

void info_picture(const picture* p);

picture convert_to_color_picture(const picture* p);

picture convert_to_gray_picture(const picture* p);

picture* split_picture(const picture* p);

picture merge_picture(const picture* red, const picture* green, const picture* blue);

picture brighten_picture(const picture* p, double factor);

picture melt_picture(const picture* p, int number);

/// Arithmetic operations

picture difference_picture(const picture* p1, const picture* p2);

picture multiply_picture(const picture* p1, const picture* p2);

/// Blending images

picture mix_picture(const picture* p1, const picture* p2, const picture* p3);

// Image resampling
picture resample_picture_nearest(const picture* image, unsigned int new_width, unsigned int new_height);

picture resample_picture_bilinear(const picture* image, unsigned int new_width, unsigned int new_height);


#endif // PICTURES_H 
