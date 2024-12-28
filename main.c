#include "pictures.h"
#include "filename.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lut.h"

//  various effects applicaton on imgs
// @requires filename != NULL
// @assigns file, img
// @ensures \result == (is_empty_picture(&img) || write_picture(&img, filename) != 0)
int main(int argc, char* argv[]) {
    // Check for at least one image file argument
    if (argc < 2) {
        printf("Usage: %s <image1> [<image2> ...]\n", argv[0]);
        return 1;
    }

    // Process each image file provided
    for (int i = 1; i < argc; i++) {
        picture img = read_picture(argv[i]);
        if (is_empty_picture(&img)) {
            printf("Failed to load image: %s\n", argv[i]);
            continue;
        }

        // Extract base name and extension for output files
        char* dir = dir_from_path(argv[i]);
        char* name = name_from_path(argv[i]);
        char* ext = ext_from_path(argv[i]);

        //Convert grayscale to color and vice versa
        if (is_gray_picture(&img)) {
            picture color = convert_to_color_picture(&img);
            char* output_path = concat_parts(dir, name, "convert_color", "ppm");
            write_picture(&color, output_path);
            clean_picture(&color);
            free(output_path);
        } else if (is_color_picture(&img)) {
            picture gray = convert_to_gray_picture(&img);
            char* output_path = concat_parts(dir, name, "convert_gray", "pgm");
            write_picture(&gray, output_path);
            clean_picture(&gray);
            free(output_path);
        }

        //Extract RGB channels (if color image)
        if (is_color_picture(&img)) {
            picture* channels = split_picture(&img);
            if (channels) {
                char* output_path;

                output_path = concat_parts(dir, name, "red", "pgm");
                write_picture(&channels[0], output_path);
                free(output_path);

                output_path = concat_parts(dir, name, "green", "pgm");
                write_picture(&channels[1], output_path);
                free(output_path);

                output_path = concat_parts(dir, name, "blue", "pgm");
                write_picture(&channels[2], output_path);
                free(output_path);

                clean_picture(&channels[0]);
                clean_picture(&channels[1]);
                clean_picture(&channels[2]);
                free(channels);
            }
        }

        //  Brighten the image
        picture brightened = brighten_picture(&img, 1.5);
        char* brightened_path = concat_parts(dir, name, "brighten", ext);
        write_picture(&brightened, brightened_path);
        clean_picture(&brightened);
        free(brightened_path);

        // / Melt the image
        picture melted = melt_picture(&img, img.width * img.height * 5);
        char* melted_path = concat_parts(dir, name, "melted", ext);
        write_picture(&melted, melted_path);
        clean_picture(&melted);
        free(melted_path);

        //  Invert and normalize the image
        picture inverted = inverse_picture(&img);
        char* inverted_path = concat_parts(dir, name, "inverse", ext);
        write_picture(&inverted, inverted_path);
        clean_picture(&inverted);
        free(inverted_path);

        picture normalized = normalize_dynamic_picture(&img);
        char* normalized_path = concat_parts(dir, name, "dynamic", ext);
        write_picture(&normalized, normalized_path);
        clean_picture(&normalized);
        free(normalized_path);

        // Reduce levels
        picture reduced = set_levels_picture(&img, 8);
        char* reduced_path = concat_parts(dir, name, "levels", ext);
        write_picture(&reduced, reduced_path);
        clean_picture(&reduced);
        free(reduced_path);

        // Resample the image
        picture nearest = resample_picture_nearest(&img, img.width / 2, img.height / 2);
        char* nearest_path = concat_parts(dir, name, "smaller_nearest", ext);
        write_picture(&nearest, nearest_path);
        clean_picture(&nearest);
        free(nearest_path);

        picture bilinear = resample_picture_bilinear(&img, img.width / 2, img.height / 2);
        char* bilinear_path = concat_parts(dir, name, "smaller_bilinear", ext);
        write_picture(&bilinear, bilinear_path);
        clean_picture(&bilinear);
        free(bilinear_path);

        // Clean up resources for the current image
        clean_picture(&img);
        free(dir);
        free(name);
        free(ext);
    }
//
    if (argc < 3) {
        printf("Usage: %s <image1> [<image2> ...] <mask>\n", argv[0]);
        return 1;
    }

    // Load the mask image
    picture mask = read_picture(argv[argc - 1]);
    if (is_empty_picture(&mask)) {
        printf("Failed to load mask: %s\n", argv[argc - 1]);
        return 1;
    }

    // Process each image with mask-based operations
    for (int i = 1; i < argc - 1; i++) {
        picture img = read_picture(argv[i]);
        if (is_empty_picture(&img)) {
            printf("Failed to load image: %s\n", argv[i]);
            continue;
        }

        // Extract base name and extension for output files
        char* dir = dir_from_path(argv[i]);
        char* name = name_from_path(argv[i]);
        char* ext = ext_from_path(argv[i]);

        // 1. Enlarge the image using nearest and bilinear resampling
        picture larger_nearest = resample_picture_nearest(&img, img.width * 1.36, img.height * 1.36);
        char* larger_nearest_path = concat_parts(dir, name, "larger_nearest", ext);
        write_picture(&larger_nearest, larger_nearest_path);
        clean_picture(&larger_nearest);
        free(larger_nearest_path);

        picture larger_bilinear = resample_picture_bilinear(&img, img.width * 1.36, img.height * 1.36);
        char* larger_bilinear_path = concat_parts(dir, name, "larger_bilinear", ext);
        write_picture(&larger_bilinear, larger_bilinear_path);
        clean_picture(&larger_bilinear);
        free(larger_bilinear_path);

        // 2. Calculate the difference between enlarged images
        picture diff = difference_picture(&larger_nearest, &larger_bilinear);
        picture normalized_diff = normalize_dynamic_picture(&diff);
        char* diff_path = concat_parts(dir, name, "difference", ext);
        write_picture(&normalized_diff, diff_path);
        clean_picture(&normalized_diff);
        clean_picture(&diff);
        free(diff_path);

        // 3. Mask-based operations
        picture resized_mask = resample_picture_nearest(&mask, img.width, img.height);

        // Product with mask
        picture product = multiply_picture(&img, &resized_mask);
        char* product_path = concat_parts(dir, name, "product", ext);
        write_picture(&product, product_path);
        clean_picture(&product);
        free(product_path);

        // Mixture using mask
        picture inverted = inverse_picture(&img);
        picture mixture = mix_picture(&inverted, &img, &resized_mask);
        char* mixture_path = concat_parts(dir, name, "mixture", ext);
        write_picture(&mixture, mixture_path);
        clean_picture(&mixture);
        clean_picture(&inverted);
        free(mixture_path);

        // Clean up resources for the current image
        clean_picture(&img);
        clean_picture(&resized_mask);
        free(dir);
        free(name);
        free(ext);
    }

    clean_picture(&mask);
    return 0;
}
