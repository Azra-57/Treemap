#include <stdlib.h>
#include <stdio.h>
#include "split.h"

// Recursive function for linear splitting
TreeNode *linear_split_recursive(DataElement *data, int size) {
    if (size == 0) return NULL;

    // Create root node
    TreeNode *root = malloc(sizeof(TreeNode));
    if (!root) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    root->value = 0;
    root->label = NULL;
    root->children = malloc(1 * sizeof(TreeNode *));
    root->child_count = 1;

    if (size == 1) {
        // Leaf node
        root->value = data[0].value;
        root->label = data[0].label;
        root->child_count = 0;
        free(root->children); // No children needed for a leaf
        root->children = NULL;
        return root;
    }

    // First element as its own group
    TreeNode *first_child = malloc(sizeof(TreeNode));
    if (!first_child) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    first_child->value = data[0].value;
    first_child->label = data[0].label;
    first_child->children = NULL;
    first_child->child_count = 0;

    root->children[0] = first_child;
    root->value = data[0].value;

    // Recursively split the remainder group
    root->children = realloc(root->children, 2 * sizeof(TreeNode *));
    root->children[1] = linear_split_recursive(&data[1], size - 1);
    root->value += root->children[1]->value;
    root->child_count = 2;

    return root;
}

// Main function for linear splitting
TreeNode *split_linear(DataElement *data, int size) {
    return linear_split_recursive(data, size);
}