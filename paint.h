/**
 * @file paint.h
 * @brief Header file for painting methods.
 */

#ifndef PAINT_H
#define PAINT_H

#include "split.h"

/**
 * @brief Paints the tree structure into a vector image format.
 * @param root The root of the tree.
 * @param params Parameters for the vector format (width:height).
 */
void paint_vector(TreeNode *root, const char *params);

/**
 * @brief Paints the tree structure into a raster (PGM) format.
 * @param root The root of the tree.
 * @param params Parameters for the raster format (width:height).
 */
void paint_raster(TreeNode *root, const char *params);

#endif // PAINT_H
