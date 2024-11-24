#include <stdio.h>   // For fprintf, stderr, and printf
#include <stdlib.h>  // For EXIT_SUCCESS, EXIT_FAILURE, malloc, free
#include <string.h>  // For strncmp, strtok
#include "input.h"   // For DataElement and input functions
#include "split.h"   // For TreeNode and split functions
#include "place.h"   // For place function
#include "paint.h"   // For paint functions

int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <input> <split> <place> <paint>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Input
    int size = 0;
    DataElement *data = NULL;
    if (strncmp(argv[1], "plain:", 6) == 0) {
        data = read_plain_file(argv[1] + 6, &size);
    } 
    else if (strncmp(argv[1], "text:", 5) == 0) {
        char *params = argv[1] + 5;
        char *filename = strtok(params, ":");
        char *colsep = strtok(NULL, ":");
        char *valcol = strtok(NULL, ":");
        char *labcol = strtok(NULL, ":");

        if (!filename || !colsep || !valcol) {
            fprintf(stderr, "Invalid text input format\n");
            return EXIT_FAILURE;
        }

        int val_col = atoi(valcol);
        int lab_col = labcol ? atoi(labcol) : -1;

        // Fix: Create a null-terminated string for colsep
        char colsep_str[2] = {colsep[0], '\0'};

        // Pass colsep_str instead of colsep[0]
        data = read_text_file(filename, colsep_str, val_col, lab_col, &size);
    } 
    else if (strncmp(argv[1], "sql:", 4) == 0) {
        char *params = argv[1] + 4;
        char *database = strtok(params, ":");
        char *table = strtok(NULL, ":");
        char *valname = strtok(NULL, ":");
        char *labname = strtok(NULL, ":");

        if (!database || !table || !valname) {
            fprintf(stderr, "Invalid SQL input format\n");
            return EXIT_FAILURE;
        }

        data = read_sql_database(database, table, valname, labname, &size);
    } 
    else {
        fprintf(stderr, "Unsupported input method: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Split
    TreeNode *root = NULL;
    if (strcmp(argv[2], "binary") == 0) {
        root = split_binary(data, 0, size - 1);
    } else if (strncmp(argv[2], "pathbased:", 10) == 0) {
        root = split_pathbased(data, size, argv[2] + 10);
    } else if (strncmp(argv[2], "balanced:", 9) == 0) {
        int branching = atoi(argv[2] + 9);
        if (branching < 2) {
            fprintf(stderr, "Branching must be at least 2\n");
            return EXIT_FAILURE;
        }
        root = split_balanced(data, size, branching);
    } else if (strcmp(argv[2], "linear") == 0) {
        root = split_linear(data, size); // New option for linear splitting
    } else {
        fprintf(stderr, "Unsupported split method: %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    // Place
    if (strncmp(argv[3], "place:", 6) == 0) {
        place(root, 0, 0, 1, 1, *(argv[3] + 6));
    } else {
        fprintf(stderr, "Unsupported placement method: %s\n", argv[3]);
        return EXIT_FAILURE;
    }

    // Paint
    if (strncmp(argv[4], "vector:", 7) == 0) {
        paint_vector(root, argv[4] + 7);
    } else if (strncmp(argv[4], "raster:", 7) == 0) {
        paint_raster(root, argv[4] + 7);
    } else {
        fprintf(stderr, "Unsupported paint method: %s\n", argv[4]);
        return EXIT_FAILURE;
    }

    free(data);
    return EXIT_SUCCESS;
}
