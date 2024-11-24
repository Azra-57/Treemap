/**
 * @file place.h
 * @brief Header file for box placement methods.
 */

#ifndef PLACE_H
#define PLACE_H

#include "split.h"

/**
 * @brief Places tree nodes into rectangular boxes according to specified directions.
 * 
 * @param root The root of the tree to place.
 * @param x The x-coordinate of the top-left corner of the current box.
 * @param y The y-coordinate of the top-left corner of the current box.
 * @param w The width of the current box.
 * @param h The height of the current box.
 * @param direction A string of directions (W, N, E, S) used for recursive placement.
 */
void place(TreeNode *root, double x, double y, double w, double h, char direction);

#endif // PLACE_H
