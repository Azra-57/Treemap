#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "split.h"

static TreeNode *create_node(double value, const char *label) {
    TreeNode *node = malloc(sizeof(TreeNode));
    if (!node) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    node->value = value;
    node->label = strdup(label);
    node->children = NULL;
    node->child_count = 0;
    return node;
}

TreeNode *split_pathbased(DataElement *data, int size, const char *separator) {
    TreeNode *root = create_node(0, "root");
    for (int i = 0; i < size; i++) {
        char *path = strdup(data[i].label);
        char *token = strtok(path, separator);
        TreeNode *current = root;

        while (token) {
            int found = 0;
            for (int j = 0; j < current->child_count; j++) {
                if (strcmp(current->children[j]->label, token) == 0) {
                    current = current->children[j];
                    found = 1;
                    break;
                }
            }

            if (!found) {
                current->children = realloc(current->children, (current->child_count + 1) * sizeof(TreeNode *));
                current->children[current->child_count] = create_node(0, token);
                current = current->children[current->child_count];
                current->child_count++;
            }

            token = strtok(NULL, separator);
        }

        current->value += data[i].value;
        free(path);
    }
    return root;
}
