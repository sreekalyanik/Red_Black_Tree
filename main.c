#include "tree.h"

int main()
{
    tree_t *root = NULL;

    int choice;
    int data;
    int min;
    int max;
    char option;

    while (1)
    {
        printf("\n1.Create a tree\n");
        printf("2.Display\n");
        printf("3.Search a node\n");
        printf("4.Find Maximum node in Tree\n");
        printf("5.Find Minimum node in Tree\n");
        printf("6.Deletion\n");
        printf("7.Delete Minimum node\n");
        printf("8.Delete Maximum Node\n");
        printf("9.Exit\n");

        printf("Enter the choice : ");
        scanf("%d", &choice);
        switch (choice)
        {
            case 1:
                do
                {
                    printf("Enter the element : ");
                    scanf("%d", &data);

                    if (insert(&root, data) == DUPLICATE)
                    {
                        printf("INFO : Duplicate element\n");
                    }
                    else if (root == NULL)
                    {
                        printf("INFO : Insertion failure\n");
                    }

                    printf("Do u want to continue(y/n) : ");
                    scanf(" %c", &option);

                } while (option == 'y' || option == 'Y');
                break;

            case 2:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    printf("Display ");
                    inorder(root);
                    printf("\n");
                }
                break;

            case 3:
                printf("Enter the element which you want to search from the red black tree : ");
                scanf("%d", &data);

                if (search(root, data) != SUCCESS)
                {
                    printf("Node not found\n");
                }
                break;

            case 4:
                if (find_maximum(root, &max) == SUCCESS)
                {
                    tree_t *temp = root;

                    while (temp->right != NULL)
                        temp = temp->right;

                    printf("Maximum node in the given Red Black Tree is : ");

                    printf("(%d)--(%s->%d)\n",
                           temp->data,
                           temp->color == RED ? "RED" : "BLACK",
                           temp->color);
                }
                else
                {
                    printf("Tree is empty\n");
                }
                break;

            case 5:
                if (find_minimum(root, &min) == SUCCESS)
                {
                    tree_t *temp = root;

                    while (temp->left != NULL)
                        temp = temp->left;

                    printf("Minimum node in the given Red Black Tree is : ");

                    printf("(%d)--(%s->%d)\n",
                           temp->data,
                           temp->color == RED ? "RED" : "BLACK",
                           temp->color);
                }
                else
                {
                    printf("Tree is empty\n");
                }
                break;

            case 6:
                printf("Enter the element which you want to delete : ");
                scanf("%d", &data);

                if (delete(&root, data) == SUCCESS)
                {
                    printf("Success\n");
                }
                else
                {
                    printf("Deletion failure\n");
                }
                break;

            case 7:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    printf("Tree Before deleting the minimum node:\n");
                    inorder(root);
                    printf("\n");

                    if (delete_minimum(&root) == SUCCESS)
                    {
                        printf("Tree After deleting the minimum node:\n");

                        if (root != NULL)
                            inorder(root);

                        printf("\n");
                    }
                }
                break;

            case 8:
                if (root == NULL)
                {
                    printf("Tree is empty\n");
                }
                else
                {
                    printf("Tree Before deleting the maximum node:\n");
                    inorder(root);
                    printf("\n");
                    if (delete_maximum(&root) == SUCCESS)
                    {
                        printf("Tree After deleting the maximum node:\n");

                        if (root != NULL)
                            inorder(root);

                        printf("\n");
                    }
                }
                break;

            case 9:
                return SUCCESS;

            default:

                printf("Invalid choice\n");
        }
    }
    return SUCCESS;
}