/*
* File : red_black_tree.h
*/

// DECLARATIONS
#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define BLACK 1

typedef struct node
{
    int data;
    int color;

    struct node *lc;
    struct node *rc;
    struct node *parent;

} T;

int insert(T **root, int data);
int delete(T **root, int data);

T *search_node(T *root, int data);
T *minimum_node(T *root);

void transplant(T **root, T *u, T *v);

void left_rotate(T **root, T *x);
void right_rotate(T **root, T *x);

void insert_fix(T **root, T *z);
void delete_fix(T **root, T *x, T *parent);

int search(T *root, int data);

int find_minimum(T **root, int *min);
int find_maximum(T **root, int *max);
int delete_minimum(T **root);
int delete_maximum(T **root);

void display(T *root);

#endif
