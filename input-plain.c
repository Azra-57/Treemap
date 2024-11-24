#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

DataElement *read_plain_file(const char *filename, int *size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    int capacity = 10;
    *size = 0;
    DataElement *data = malloc(capacity * sizeof(DataElement));
    if (!data) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if (*size == capacity) {
            capacity *= 2;
            data = realloc(data, capacity * sizeof(DataElement));
            if (!data) {
                perror("Memory allocation failed");
                exit(EXIT_FAILURE);
            }
        }

        data[*size].label = malloc(50 * sizeof(char));  // Allocate space for the label
        if (!data[*size].label) {
            perror("Memory allocation failed");
            exit(EXIT_FAILURE);
        }

        int result = fscanf(file, "%lf %49[^\n]", &data[*size].value, data[*size].label);
        if (result == EOF) {
            free(data[*size].label);  // Free unused memory for the last element
            break;
        }
        if (result != 2) {
            fprintf(stderr, "Invalid data format in file\n");
            exit(EXIT_FAILURE);
        }
        (*size)++;
    }

    fclose(file);
    return data;
}
