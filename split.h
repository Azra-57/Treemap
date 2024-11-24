#ifndef SPLIT_H
#define SPLIT_H

#include "input.h"

typedef struct TreeNode {
    double value;   
    char *label;            
    struct TreeNode **children; 
    int child_count;     
} TreeNode;

TreeNode *split_linear(DataElement *data, int size);
