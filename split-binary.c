#include <stdio.h>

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


