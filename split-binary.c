#include <stdlib.h>
#include <stdio.h> // For perror
#include <string.h> // For strdup
#include "split.h"

// Helper function to create a TreeNode
static TreeNode *create_node(double value) {
    TreeNode *node = malloc(sizeof(TreeNode));
    if (!node) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    node->value = value;
    node->label = NULL;
    node->children = NULL; // Initially, no children
    node->child_count = 0;
    return node;
}

// Function to split data into a binary tree
TreeNode *split_binary(DataElement *data, int start, int end) {
    if (start > end) return NULL;

    // Create the root node
    TreeNode *root = create_node(0);

    if (start == end) {
        // Leaf node
        root->value = data[start].value;
        root->label = data[start].label ? strdup(data[start].label) : NULL;
        return root;
    }

    int mid = (start + end) / 2;

    // Allocate memory for two children
    root->children = malloc(2 * sizeof(TreeNode *));
    if (!root->children) {
        perror("Memory allocation failed for children");
        exit(EXIT_FAILURE);
    }
    root->child_count = 2;

    // Recursively split data for left and right children
    root->children[0] = split_binary(data, start, mid);     // Left child
    root->children[1] = split_binary(data, mid + 1, end);   // Right child

    // Update the value of the root node as the sum of its children's values
    root->value = (root->children[0] ? root->children[0]->value : 0) +
                  (root->children[1] ? root->children[1]->value : 0);

    return root;
}
