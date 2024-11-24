#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "split.h"

// Helper function to create a TreeNode
static TreeNode *create_node(double value) {
    TreeNode *node = malloc(sizeof(TreeNode));
    if (!node) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    node->value = value;
    node->label = NULL;  // Initially, no label
    node->children = NULL;  // Initially, no children
    node->child_count = 0;
    return node;
}

// Helper function to compare two DataElements by value (for sorting)
int compare_data_elements(const void *a, const void *b) {
    const DataElement *elemA = (const DataElement *)a;
    const DataElement *elemB = (const DataElement *)b;
    return (elemB->value - elemA->value > 0) ? 1 : -1; // Descending order
}

// Recursive function to perform balanced splitting
TreeNode *balanced_split_recursive(DataElement *data, int size, int branching) {
    if (size == 0) return NULL;

    // Create root node
    TreeNode *root = create_node(0);

    if (size == 1) {
        // Leaf node
        root->value = data[0].value;
        root->label = data[0].label ? strdup(data[0].label) : NULL;
        return root;
    }

    // Create groups
    double *group_sums = calloc(branching, sizeof(double));
    DataElement **groups = malloc(branching * sizeof(DataElement *));
    int *group_sizes = calloc(branching, sizeof(int));

    for (int i = 0; i < branching; i++) {
        groups[i] = malloc(size * sizeof(DataElement));
    }

    // Distribute values into groups
    for (int i = 0; i < size; i++) {
        int min_index = 0;
        for (int j = 1; j < branching; j++) {
            if (group_sums[j] < group_sums[min_index]) {
                min_index = j;
            }
        }
        groups[min_index][group_sizes[min_index]++] = data[i];
        group_sums[min_index] += data[i].value;
    }

    // Allocate memory for child nodes
    root->children = malloc(branching * sizeof(TreeNode *));
    root->child_count = branching;

    // Recursively split each group
    for (int i = 0; i < branching; i++) {
        root->children[i] = balanced_split_recursive(groups[i], group_sizes[i], branching);
    }

    // Update root value
    for (int i = 0; i < branching; i++) {
        root->value += group_sums[i];
        free(groups[i]);
    }

    free(groups);
    free(group_sums);
    free(group_sizes);

    return root;
}

// Main function for balanced splitting
TreeNode *split_balanced(DataElement *data, int size, int branching) {
    // Sort data by value in descending order
    qsort(data, size, sizeof(DataElement), compare_data_elements);
    return balanced_split_recursive(data, size, branching);
}
