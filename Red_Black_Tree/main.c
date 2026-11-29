/*
* Name : Karppakamalar S
* File : main.c
*/

#include "red_black_tree.h"

int main(void)
{
    T *root = NULL;
    T *temp;

    int choice, data, result;
    char ch;

    do
    {
        printf("\n1. Create a tree\n");
        printf("2. Display\n");
        printf("3. Search a node\n");
        printf("4. Find Maximum node in Tree\n");
        printf("5. Find Minimum node in Tree\n");
        printf("6. Deletion\n");
        printf("7. Delete Minimum node\n");
        printf("8. Delete Maximum node\n");
        printf("9. Exit\n");

        printf("Enter the choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
            // Insert elements into the tree until the user stops
            case 1:
                do
                {
                    printf("Enter the element : ");
                    scanf("%d", &data);

                    result = insert(&root, data);

                    if (result == 1)
                        printf("Insertion successful\n");
                    else if (result == -1)
                        printf("Duplicate element\n");
                    else
                        printf("Insertion failed\n");

                    printf("\nDo u want to continue(y/n) : ");
                    scanf(" %c", &ch);

                } while (ch == 'y' || ch == 'Y');

                break;

            // Display the tree using inorder traversal
            case 2:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    printf("Display:\n");
                    display(root);
                    printf("\n");
                }

                break;

            // Search for a node and display its data and color
            case 3:
                printf("Enter the element which u want to search from the red black tree : ");
                scanf("%d", &data);

                temp = search_node(root, data);

                if (temp != NULL)
                {
                    printf("Node is found ");
                    printf("(%d)--(%s->%d)\n",
                           temp->data,
                           temp->color == RED ? "RED" : "BLACK",
                           temp->color);
                }
                else
                {
                    printf("Node is not found\n");
                }

                break;

            // Maximum node is the rightmost node in the tree
            case 4:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    temp = root;

                    while (temp->rc != NULL)
                    {
                        temp = temp->rc;
                    }

                    printf("Maximum node in the given Red Black Tree is : ");
                    printf("(%d)--(%s->%d)\n",
                           temp->data,
                           temp->color == RED ? "RED" : "BLACK",
                           temp->color);
                }

                break;

            // Find the minimum node using the minimum_node function
            case 5:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    temp = minimum_node(root);

                    printf("Minimum node in the given Red Black Tree is : ");
                    printf("(%d)--(%s->%d)\n",
                           temp->data,
                           temp->color == RED ? "RED" : "BLACK",
                           temp->color);
                }

                break;

            // Delete a specific element from the tree
            case 6:
                printf("Enter the node which u want to delete : ");
                scanf("%d", &data);

                result = delete(&root, data);

                if (result == 1)
                {
                    printf("Tree after deletion:\n");

                    if (root != NULL)
                        display(root);
                    else
                        printf("Tree is empty");

                    printf("\n");
                }
                else
                {
                    printf("Node not found\n");
                }

                break;

            // Delete the smallest element from the tree
            case 7:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    printf("Tree Before deleting the minimum node:\n");
                    display(root);

                    result = delete_minimum(&root);

                    if (result)
                    {
                        printf("\nTree After deleting the minimum node:\n");

                        if (root != NULL)
                            display(root);
                        else
                            printf("Tree is empty");

                        printf("\n");
                    }
                }

                break;

             // Delete the largest element from the tree
            case 8:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    printf("Tree Before deleting the maximum node:\n");
                    display(root);

                    result = delete_maximum(&root);

                    if (result)
                    {
                        printf("\nTree After deleting the maximum node:\n");

                        if (root != NULL)
                            display(root);
                        else
                            printf("Tree is empty");

                        printf("\n");
                    }
                }

                break;

            case 9:
                printf("Exiting...\nExcited Successfully\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }

    } while (1);

    return 0;
}
