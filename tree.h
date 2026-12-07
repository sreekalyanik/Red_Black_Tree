#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1
#define NOELEMENT -2
#define DUPLICATE -3

#define RED 0
#define BLACK 1

typedef int data_t;

typedef struct node
{
    struct node *left;
    data_t data;
    int color;
    struct node *right;
    struct node *parent;
} tree_t;

int insert(tree_t **root, data_t item);
int delete(tree_t **root, data_t item);
int search(tree_t *root, data_t item);

int find_minimum(tree_t *root, data_t *min);
int find_maximum(tree_t *root, data_t *max);

int delete_minimum(tree_t **root);
int delete_maximum(tree_t **root);

void inorder(tree_t *root);

#endif