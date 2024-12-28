#include <stdio.h>
#include <stdlib.h>

// Function to invert the image
void invertImage(int width, int height, int max_val, unsigned char *image) {
    for (int i = 0; i < width * height; i++) {
        image[i] = max_val - image[i];
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_image.pgm> <output_image.pgm>\n", argv[0]);
        return 1;
    }

    const char *inputFileName = argv[1];
    const char *outputFileName = argv[2];

    FILE *inputFile = fopen(inputFileName, "rb");
    FILE *outputFile = fopen(outputFileName, "wb");

    if (!inputFile || !outputFile) {
        printf("Error opening files!\n");
        return 1;
    }

    // Read the header (P5 format)
    char format[3];
    fscanf(inputFile, "%2s\n", format);

    // Read image dimensions and max pixel value
    int width, height, max_val;
    fscanf(inputFile, "%d %d\n%d\n", &width, &height, &max_val);

    // Allocate memory for the image
    unsigned char *image = (unsigned char *)malloc(width * height * sizeof(unsigned char));

    // Read the image data
    fread(image, sizeof(unsigned char), width * height, inputFile);

    // Invert the image
    invertImage(width, height, max_val, image);

    // Write the header to the output file
    fprintf(outputFile, "%s\n%d %d\n%d\n", format, width, height, max_val);

    // Write the inverted image data to the output file
    fwrite(image, sizeof(unsigned char), width * height, outputFile);

    // Clean up
    fclose(inputFile);
    fclose(outputFile);
    free(image);

    printf("Image inversion complete!\n");
    return 0;
}
