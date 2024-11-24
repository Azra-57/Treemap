#include <stdio.h>
#include <stdlib.h>
#include "place.h"

void place(TreeNode *root, double x, double y, double w, double h, char direction) {
    if (!root) return;  // Ensure root is not NULL

    if (root->child_count >= 2 && root->children) {  // Ensure at least two children and non-NULL children pointer
        if (root->value == 0) {  // Prevent division by zero
            fprintf(stderr, "Error: Node with zero value encountered.\n");
            exit(EXIT_FAILURE);
        }

        double ratio = root->children[0]->value / root->value;

        if (direction % 2 == 0) {
            // Horizontal split
            place(root->children[0], x, y, ratio * w, h, direction + 1);
            place(root->children[1], x + ratio * w, y, (1 - ratio) * w, h, direction + 1);
        } else {
            // Vertical split
            place(root->children[0], x, y, w, ratio * h, direction + 1);
            place(root->children[1], x, y + ratio * h, w, (1 - ratio) * h, direction + 1);
        }
    }
    // No debug statements for leaf nodes.
}
