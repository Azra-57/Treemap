#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "paint.h"

#define MAX_GRAY_LEVEL 255

// Function to fill a rectangular area in the raster with a specific gray level
void fill_rectangle(int **image, int width, int height, int x, int y, int w, int h, int gray_level) {
    for (int i = y; i < y + h && i < height; i++) {
        for (int j = x; j < x + w && j < width; j++) {
            image[i][j] = gray_level;
        }
    }
}

// Recursive function to traverse the tree and fill the raster image
void traverse_and_fill(TreeNode *root, int **image, double x, double y, double w, double h, int width, int height, int *gray_level, int horizontal) {
    if (!root) return;

    // If the node is a leaf
    if (root->child_count == 0) {
        // Calculate scaled coordinates with rounding
        int scaled_x = (int)(x * width + 0.5);
        int scaled_y = (int)(y * height + 0.5);
        int scaled_w = (int)(w * width + 0.5);
        int scaled_h = (int)(h * height + 0.5);

        // Fill the corresponding area in the raster with the current gray level
        fill_rectangle(image, width, height, scaled_x, scaled_y, scaled_w, scaled_h, *gray_level);

        // Increment gray level for the next leaf
        (*gray_level) = (*gray_level + 50) % MAX_GRAY_LEVEL; // Cycle through gray levels
    } else {
        // Traverse child nodes
        double accumulated_offset = 0.0;

        for (int i = 0; i < root->child_count; i++) {
            double child_ratio = root->children[i]->value / root->value;

            if (horizontal) {
                // Horizontal division
                double child_h = h * child_ratio;
                double corrected_h = child_h + accumulated_offset;

                // Recursively traverse the child node
                traverse_and_fill(root->children[i], image, x, y, w, corrected_h, width, height, gray_level, 0);

                accumulated_offset = corrected_h - child_h;
                y += corrected_h; // Move downward for the next child
            } else {
                // Vertical division
                double child_w = w * child_ratio;
                double corrected_w = child_w + accumulated_offset;

                // Recursively traverse the child node
                traverse_and_fill(root->children[i], image, x, y, corrected_w, h, width, height, gray_level, 1);

                accumulated_offset = corrected_w - child_w;
                x += corrected_w; // Move rightward for the next child
            }
        }
    }
}

void paint_raster(TreeNode *root, const char *params) {
    int width, height;

    // Parse width and height from parameters
    if (sscanf(params, "%d:%d", &width, &height) != 2) {
        fprintf(stderr, "Error: Invalid parameters for paint_raster. Expected format: <width>:<height>\n");
        return;
    }

    if (!root) {
        fprintf(stderr, "Error: Empty tree passed to paint_raster.\n");
        return;
    }

    // Allocate memory for the raster image
    int **image = (int **)malloc(height * sizeof(int *));
    for (int i = 0; i < height; i++) {
        image[i] = (int *)calloc(width, sizeof(int));
    }

    // Initialize gray level
    int gray_level = 50;

    // Traverse the tree and fill the raster image
    traverse_and_fill(root, image, 0.0, 0.0, 1.0, 1.0, width, height, &gray_level, 1);

    // Write the raster image to a PGM file
    FILE *output = fopen("output.pgm", "w");
    if (!output) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }

    fprintf(output, "P2\n%d %d\n255\n", width, height);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fprintf(output, "%d ", image[i][j]);
        }
        fprintf(output, "\n");
    }

    fclose(output);

    // Free allocated memory
    for (int i = 0; i < height; i++) {
        free(image[i]);
    }
    free(image);

    printf("Raster image written to output.pgm\n");
}

