/*
* File : red_black_tree.c
*/

#include "red_black_tree.h"

//Inserts a value using BST rules, then restores Red Black Tree properties
int insert(T **root, int data)
{
    T *new;
    T *parent;
    T *temp;

    new = malloc(sizeof(T));

    if (new == NULL)
    {
        return 0;
    }

    new->data = data;
    new->color = RED;
    new->lc = NULL;
    new->rc = NULL;
    new->parent = NULL;

    if (*root == NULL)
    {
        *root = new;
        new->color = BLACK;

        return 1;
    }

    temp = *root;

    while (temp != NULL)
    {
        parent = temp;

        if (data < temp->data)
        {
            temp = temp->lc;
        }
        else if (data > temp->data)
        {
            temp = temp->rc;
        }
        else
        {
            free(new);
            return -1;
        }
    }

    new->parent = parent;

    if (data < parent->data)
    {
        parent->lc = new;
    }
    else
    {
        parent->rc = new;
    }

    printf("\nBefore Balancing Red Black Tree is:\n");
    display(*root);

    insert_fix(root, new);

    printf("\nNow Tree is balance:\n");
    display(*root);
    printf("\n");

    return 1;
}

//Performs a left rotation at x while preserving BST ordering
void left_rotate(T **root, T *x)
{
    T *y;

    y = x->rc;

    x->rc = y->lc;

    if (y->lc != NULL)
    {
        y->lc->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == NULL)
    {
        *root = y;
    }
    else if (x == x->parent->lc)
    {
        x->parent->lc = y;
    }
    else
    {
        x->parent->rc = y;
    }

    y->lc = x;
    x->parent = y;
}

//Performs a right rotation at x while preserving BST ordering
void right_rotate(T **root, T *x)
{
    T *y;

    y = x->lc;

    x->lc = y->rc;

    if (y->rc != NULL)
    {
        y->rc->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == NULL)
    {
        *root = y;
    }
    else if (x == x->parent->rc)
    {
        x->parent->rc = y;
    }
    else
    {
        x->parent->lc = y;
    }

    y->rc = x;
    x->parent = y;
}

//TO fix RED-RED violations after insertion using recoloring and rotations
void insert_fix(T **root, T *z)
{
    T *parent;
    T *grandparent;
    T *uncle;

    while (z != *root && z->parent->color == RED)
    {
        parent = z->parent;
        grandparent = parent->parent;

        if (parent == grandparent->lc)
        {
            uncle = grandparent->rc;

            // Case 1: Uncle is RED 
            if (uncle != NULL && uncle->color == RED)
            {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;

                z = grandparent;
            }
            else
            {
                // Case 2: Left-Right 
                if (z == parent->rc)
                {
                    z = parent;
                    left_rotate(root, z);

                    parent = z->parent;
                    grandparent = parent->parent;
                }

                // Case 3: Left-Left 
                parent->color = BLACK;
                grandparent->color = RED;

                right_rotate(root, grandparent);
            }
        }
        else
        {
            uncle = grandparent->lc;

            // Case 1: Uncle is RED 
            if (uncle != NULL && uncle->color == RED)
            {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;

                z = grandparent;
            }
            else
            {
                // Case 2: Right-Left
                if (z == parent->lc)
                {
                    z = parent;
                    right_rotate(root, z);

                    parent = z->parent;
                    grandparent = parent->parent;
                }

                // Case 3: Right-Right 
                parent->color = BLACK;
                grandparent->color = RED;

                left_rotate(root, grandparent);
            }
        }
    }

    (*root)->color = BLACK;
}

//Returns the node containing data, or NULL if it is not found
T *search_node(T *root, int data)
{
    while (root != NULL)
    {
        if (data < root->data)
        {
            root = root->lc;
        }
        else if (data > root->data)
        {
            root = root->rc;
        }
        else
        {
            return root;
        }
    }

    return NULL;
}

//Returns the leftmost (minimum-value) node in the given subtree
T *minimum_node(T *root)
{
    while (root->lc != NULL)
    {
        root = root->lc;
    }

    return root;
}

//Replaces subtree u with subtree v and updates parent links
void transplant(T **root, T *u, T *v)
{
    if (u->parent == NULL)
    {
        *root = v;
    }
    else if (u == u->parent->lc)
    {
        u->parent->lc = v;
    }
    else
    {
        u->parent->rc = v;
    }

    if (v != NULL)
    {
        v->parent = u->parent;
    }
}

//Deletes a node and calls delete_fix when removing a BLACK node needs balancing
int delete(T **root, int data)
{
    T *z;
    T *y;
    T *x;
    T *x_parent;

    int original_color;
    int has_successor;
    int successor_data;

    z = search_node(*root, data);

    if (z == NULL)
    {
        return -1;
    }

    y = z;
    x = NULL;
    x_parent = NULL;

    original_color = y->color;
    has_successor = 0;
    successor_data = 0;

    if (z->lc == NULL)
    {
        x = z->rc;
        x_parent = z->parent;

        transplant(root, z, z->rc);

        if (x != NULL)
        {
            x_parent = x->parent;
        }
    }
    else if (z->rc == NULL)
    {
        x = z->lc;
        x_parent = z->parent;

        transplant(root, z, z->lc);

        if (x != NULL)
        {
            x_parent = x->parent;
        }
    }
    else
    {
        y = minimum_node(z->rc);

        original_color = y->color;

        x = y->rc;

        has_successor = 1;
        successor_data = y->data;

        if (y->parent == z)
        {
            x_parent = y;

            if (x != NULL)
            {
                x->parent = y;
            }
        }
        else
        {
            x_parent = y->parent;

            transplant(root, y, y->rc);

            y->rc = z->rc;
            y->rc->parent = y;
        }

        transplant(root, z, y);

        y->lc = z->lc;
        y->lc->parent = y;

        y->color = z->color;
    }

    free(z);

    if (has_successor)
    {
        printf("Successor data : %d\n", successor_data);
    }

    if (original_color == BLACK)
    {
        delete_fix(root, x, x_parent);
    }

    return 1;
}

//Returns 1 if data exists in the tree; otherwise returns 0
int search(T *root, int data)
{
    while (root != NULL)
    {
        if (data < root->data)
        {
            root = root->lc;
        }
        else if (data > root->data)
        {
            root = root->rc;
        }
        else
        {
            return 1;
        }
    }

    return 0;
}

//Finds the minimum value and stores it through min
int find_minimum(T **root, int *min)
{
    T *temp;

    if (*root == NULL)
    {
        return 0;
    }

    temp = *root;

    while (temp->lc != NULL)
    {
        temp = temp->lc;
    }

    *min = temp->data;

    return 1;
}

//Finds the maximum value and stores it through max
int find_maximum(T **root, int *max)
{
    T *temp;

    if (*root == NULL)
    {
        return 0;
    }

    temp = *root;

    while (temp->rc != NULL)
    {
        temp = temp->rc;
    }

    *max = temp->data;

    return 1;
}

//Finds and deletes the smallest value in the tree
int delete_minimum(T **root)
{
    T *temp;

    if (*root == NULL)
    {
        return 0;
    }

    temp = *root;

    while (temp->lc != NULL)
    {
        temp = temp->lc;
    }

    return delete(root, temp->data);
}

//Finds and deletes the largest value in the tree
int delete_maximum(T **root)
{
    T *temp;

    if (*root == NULL)
    {
        return 0;
    }

    temp = *root;

    while (temp->rc != NULL)
    {
        temp = temp->rc;
    }

    return delete(root, temp->data);
}

//Restores Red-Black Tree properties after deletion of a BLACK node
void delete_fix(T **root, T *x, T *parent)
{
    T *sibling;

    while (x != *root && (x == NULL || x->color == BLACK))
    {
        if (parent == NULL)
        {
            break;
        }

        if (x == parent->lc)
        {
            sibling = parent->rc;

            // Case 1: Sibling is RED 
            if (sibling != NULL && sibling->color == RED)
            {
                sibling->color = BLACK;
                parent->color = RED;

                left_rotate(root, parent);

                sibling = parent->rc;
            }

            // Case 2: Sibling is BLACK and both children are BLACK 
            if (sibling == NULL ||
                ((sibling->lc == NULL || sibling->lc->color == BLACK) &&
                 (sibling->rc == NULL || sibling->rc->color == BLACK)))
            {
                if (sibling != NULL)
                {
                    sibling->color = RED;
                }

                x = parent;
                parent = x->parent;
            }
            else
            {
                // Case 3: Far child is BLACK 
                if (sibling->rc == NULL || sibling->rc->color == BLACK)
                {
                    if (sibling->lc != NULL)
                    {
                        sibling->lc->color = BLACK;
                    }

                    sibling->color = RED;

                    right_rotate(root, sibling);

                    sibling = parent->rc;
                }

                // Case 4: Far child is RED 
                sibling->color = parent->color;
                parent->color = BLACK;

                if (sibling->rc != NULL)
                {
                    sibling->rc->color = BLACK;
                }

                left_rotate(root, parent);

                x = *root;
                parent = NULL;
            }
        }
        else
        {
            sibling = parent->lc;

            // Case 1: Sibling is RED 
            if (sibling != NULL && sibling->color == RED)
            {
                sibling->color = BLACK;
                parent->color = RED;

                right_rotate(root, parent);

                sibling = parent->lc;
            }

            //Case 2: Sibling is BLACK and both children are BLACK 
            if (sibling == NULL ||
                ((sibling->lc == NULL || sibling->lc->color == BLACK) &&
                 (sibling->rc == NULL || sibling->rc->color == BLACK)))
            {
                if (sibling != NULL)
                {
                    sibling->color = RED;
                }

                x = parent;
                parent = x->parent;
            }
            else
            {
                // Case 3: Far child is BLACK 
                if (sibling->lc == NULL || sibling->lc->color == BLACK)
                {
                    if (sibling->rc != NULL)
                    {
                        sibling->rc->color = BLACK;
                    }

                    sibling->color = RED;

                    left_rotate(root, sibling);

                    sibling = parent->lc;
                }

                // Case 4: Far child is RED 
                sibling->color = parent->color;
                parent->color = BLACK;

                if (sibling->lc != NULL)
                {
                    sibling->lc->color = BLACK;
                }

                right_rotate(root, parent);

                x = *root;
                parent = NULL;
            }
        }
    }

    if (x != NULL)
    {
        x->color = BLACK;
    }
}

//Displays nodes in inorder along with their colors
void display(T *root)
{
    if (root != NULL)
    {
        display(root->lc);

        printf("(%d)--(%s->%d) ",
               root->data,
               root->color == RED ? "RED" : "BLACK",
               root->color);

        display(root->rc);
    }
}
