#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "input.h"

DataElement *read_text_file(const char *filename, const char *colsep, int valcol, int labcol, int *size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    DataElement *data = malloc(1024 * sizeof(DataElement)); // Start with space for 1024 elements
    int capacity = 1024;
    *size = 0;

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        if (*size == capacity) {
            capacity *= 2;
            data = realloc(data, capacity * sizeof(DataElement));
        }

        char *fields[1024];
        int field_count = 0;
        char *token = strtok(line, colsep);
        while (token) {
            fields[field_count++] = token;
            token = strtok(NULL, colsep);
        }

        if (valcol > field_count || (labcol > 0 && labcol > field_count)) {
            fprintf(stderr, "Invalid column indices in input\n");
            exit(EXIT_FAILURE);
        }

        data[*size].value = atof(fields[valcol - 1]);
        data[*size].label = (labcol > 0) ? strdup(fields[labcol - 1]) : NULL;
        (*size)++;
    }

    fclose(file);
    return data;
}
