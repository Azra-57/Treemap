#include <stdio.h>
#include <stdlib.h>
#include "paint.h"

// Function to traverse the tree and output only non-empty nodes
void traverse_and_output(TreeNode *root, double x, double y, double w, double h, int width, int height, int horizontal) {
    if (!root) return;

    // Only print if the current node has a label
    if (root->label) {
        // Scale coordinates to fit the specified width and height
        int scaled_x = (int)(x * width + 0.5); // Round to nearest integer
        int scaled_y = (int)(y * height + 0.5);
        int scaled_w = (int)(w * width + 0.5);
        int scaled_h = (int)(h * height + 0.5);

        // Output the box in the specified format
        printf("%d:%d:%d:%d:%s\n", scaled_x, scaled_y, scaled_w, scaled_h, root->label);
    }

    // Adjust child node dimensions to avoid rounding gaps
    double accumulated_offset = 0.0;

    for (int i = 0; i < root->child_count; i++) {
        double child_ratio = root->children[i]->value / root->value;

        if (horizontal) {
            // Horizontal division
            double child_h = h * child_ratio;
            double corrected_h = child_h + accumulated_offset;

            // Traverse the child node
            traverse_and_output(root->children[i], x, y, w, corrected_h, width, height, 0);

            accumulated_offset = corrected_h - child_h;
            y += corrected_h; // Move downward for the next child
        } else {
            // Vertical division
            double child_w = w * child_ratio;
            double corrected_w = child_w + accumulated_offset;

            // Traverse the child node
            traverse_and_output(root->children[i], x, y, corrected_w, h, width, height, 1);

            accumulated_offset = corrected_w - child_w;
            x += corrected_w; // Move rightward for the next child
        }
    }
}

void paint_vector(TreeNode *root, const char *params) {
    int width, height;
    sscanf(params, "%d:%d", &width, &height);

    if (!root) {
        fprintf(stderr, "Error: Empty tree passed to paint_vector.\n");
        return;
    }

    // Start traversal with initial box covering the whole area
    traverse_and_output(root, 0.0, 0.0, 1.0, 1.0, width, height, 1);
}
