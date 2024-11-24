/**
 * @file split.h
 * @brief Header file for tree splitting methods.
 */

#ifndef SPLIT_H
#define SPLIT_H

#include "input.h"

/**
 * @struct TreeNode
 * @brief Represents a node in the hierarchical tree structure.
 */
typedef struct TreeNode {
    double value;              /**< The sum of values for this node. */   
    char *label;               /**< The label associated with the node (optional). */
    struct TreeNode **children;/**< Array of child nodes (if any). */ 
    int child_count;            /**< Number of children for this node. */
} TreeNode;

/**
 * @brief Creates a linear split of the data array into a hierarchical tree.
 * @param data The input data array.
 * @param size The number of elements in the data array.
 * @return Pointer to the root of the linear tree.
 */
TreeNode *split_linear(DataElement *data, int size);
