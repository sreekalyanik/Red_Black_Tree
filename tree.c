#include "tree.h"

static tree_t *create_node(data_t item)
{
    tree_t *new;

    new = malloc(sizeof(tree_t));

    if (new == NULL)
        return NULL;

    new->data = item;
    new->color = RED;
    new->left = NULL;
    new->right = NULL;
    new->parent = NULL;

    return new;
}

static int get_color(tree_t *root)
{
    if (root == NULL)
        return BLACK;

    return root->color;
}

static void left_rotate(tree_t **root, tree_t *x)
{
    tree_t *y;

    if (x == NULL || x->right == NULL)
        return;

    y = x->right;

    x->right = y->left;

    if (y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL)
    {
        *root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

static void right_rotate(tree_t **root, tree_t *y)
{
    tree_t *x;

    if (y == NULL || y->left == NULL)
        return;

    x = y->left;

    y->left = x->right;

    if (x->right != NULL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NULL)
    {
        *root = x;
    }
    else if (y == y->parent->left)
    {
        y->parent->left = x;
    }
    else
    {
        y->parent->right = x;
    }

    x->right = y;
    y->parent = x;
}

static void insert_fixup(tree_t **root, tree_t *z)
{
    tree_t *y;

    while (z != *root && get_color(z->parent) == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            y = z->parent->parent->right;

            if (get_color(y) == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;

                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    left_rotate(root, z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;

                right_rotate(root, z->parent->parent);
            }
        }
        else
        {
            y = z->parent->parent->left;

            if (get_color(y) == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;

                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    right_rotate(root, z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;

                left_rotate(root, z->parent->parent);
            }
        }
    }

    if (*root != NULL)
        (*root)->color = BLACK;
}

int insert(tree_t **root, data_t item)
{
    tree_t *parent = NULL;
    tree_t *current = *root;
    tree_t *new;

    while (current != NULL)
    {
        parent = current;

        if (item < current->data)
        {
            current = current->left;
        }
        else if (item > current->data)
        {
            current = current->right;
        }
        else
        {
            return DUPLICATE;
        }
    }

    new = create_node(item);

    if (new == NULL)
        return FAILURE;

    new->parent = parent;

    /*
     * First node
     */
    if (parent == NULL)
    {
        *root = new;

        insert_fixup(root, new);

        return SUCCESS;
    }

    /*
     * Normal BST insertion
     */
    if (item < parent->data)
    {
        parent->left = new;
    }
    else
    {
        parent->right = new;
    }

    /*
     * Display before balancing
     */
    printf("\nBefore Balancing Red Black Tree is :\n");
    inorder(*root);
    printf("\n");

    /*
     * Balance the Red-Black Tree
     */
    insert_fixup(root, new);

    /*
     * Display after balancing
     */
    printf("Now Tree is balance\n");
    inorder(*root);
    printf("\n");

    return SUCCESS;
}

static tree_t *minimum_node(tree_t *root)
{
    if (root == NULL)
        return NULL;

    while (root->left != NULL)
        root = root->left;

    return root;
}

static tree_t *maximum_node(tree_t *root)
{
    if (root == NULL)
        return NULL;

    while (root->right != NULL)
        root = root->right;

    return root;
}

int find_minimum(tree_t *root, data_t *min)
{
    tree_t *temp;

    if (root == NULL)
        return NOELEMENT;

    temp = minimum_node(root);

    *min = temp->data;

    return SUCCESS;
}

int find_maximum(tree_t *root, data_t *max)
{
    tree_t *temp;

    if (root == NULL)
        return NOELEMENT;

    temp = maximum_node(root);

    *max = temp->data;

    return SUCCESS;
}

static tree_t *search_node(tree_t *root, data_t item)
{
    if (root == NULL)
        return NULL;

    if (item == root->data)
        return root;

    if (item < root->data)
        return search_node(root->left, item);

    return search_node(root->right, item);
}

int search(tree_t *root, data_t item)
{
    tree_t *temp;

    temp = search_node(root, item);

    if (temp == NULL)
        return NOELEMENT;

    printf("Node is found (%d)--(%s->%d)\n",
           temp->data,
           temp->color == RED ? "RED" : "BLACK",
           temp->color);

    return SUCCESS;
}

static void transplant(tree_t **root, tree_t *u, tree_t *v)
{
    if (u->parent == NULL)
    {
        *root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    if (v != NULL)
        v->parent = u->parent;
}

static void delete_fixup(tree_t **root, tree_t *x, tree_t *parent)
{
    tree_t *w;

    while (x != *root && get_color(x) == BLACK)
    {
        if (parent == NULL)
            break;

        if (x == parent->left)
        {
            w = parent->right;

            if (get_color(w) == RED)
            {
                w->color = BLACK;
                parent->color = RED;

                left_rotate(root, parent);

                w = parent->right;
            }

            if (w == NULL)
            {
                x = parent;
                parent = x->parent;
            }
            else if (get_color(w->left) == BLACK &&
                     get_color(w->right) == BLACK)
            {
                w->color = RED;

                x = parent;
                parent = x->parent;
            }
            else
            {
                if (get_color(w->right) == BLACK)
                {
                    if (w->left != NULL)
                        w->left->color = BLACK;

                    w->color = RED;

                    right_rotate(root, w);

                    w = parent->right;
                }

                w->color = parent->color;
                parent->color = BLACK;

                if (w->right != NULL)
                    w->right->color = BLACK;

                left_rotate(root, parent);

                x = *root;
                parent = NULL;
            }
        }
        else
        {
            w = parent->left;

            if (get_color(w) == RED)
            {
                w->color = BLACK;
                parent->color = RED;

                right_rotate(root, parent);

                w = parent->left;
            }

            if (w == NULL)
            {
                x = parent;
                parent = x->parent;
            }
            else if (get_color(w->right) == BLACK &&
                     get_color(w->left) == BLACK)
            {
                w->color = RED;

                x = parent;
                parent = x->parent;
            }
            else
            {
                if (get_color(w->left) == BLACK)
                {
                    if (w->right != NULL)
                        w->right->color = BLACK;

                    w->color = RED;

                    left_rotate(root, w);

                    w = parent->left;
                }

                w->color = parent->color;
                parent->color = BLACK;

                if (w->left != NULL)
                    w->left->color = BLACK;

                right_rotate(root, parent);

                x = *root;
                parent = NULL;
            }
        }
    }

    if (x != NULL)
        x->color = BLACK;
}

int delete(tree_t **root, data_t item)
{
    tree_t *z;
    tree_t *y;
    tree_t *x;
    tree_t *x_parent;
    int original_color;

    z = *root;

    while (z != NULL)
    {
        if (item == z->data)
            break;

        if (item < z->data)
            z = z->left;
        else
            z = z->right;
    }

    if (z == NULL)
        return NOELEMENT;

    y = z;
    original_color = y->color;

    if (z->left == NULL)
    {
        x = z->right;
        x_parent = z->parent;

        transplant(root, z, z->right);

        if (x != NULL)
            x_parent = x->parent;
    }
    else if (z->right == NULL)
    {
        x = z->left;
        x_parent = z->parent;

        transplant(root, z, z->left);

        if (x != NULL)
            x_parent = x->parent;
    }
    else
    {
        y = minimum_node(z->right);

        original_color = y->color;
        x = y->right;

        if (y->parent == z)
        {
            x_parent = y;

            if (x != NULL)
                x->parent = y;
        }
        else
        {
            x_parent = y->parent;

            transplant(root, y, y->right);

            y->right = z->right;
            y->right->parent = y;
        }

        transplant(root, z, y);

        y->left = z->left;
        y->left->parent = y;

        y->color = z->color;
    }

    free(z);

    if (original_color == BLACK)
        delete_fixup(root, x, x_parent);

    if (*root != NULL)
        (*root)->color = BLACK;

    return SUCCESS;
}

int delete_minimum(tree_t **root)
{
    tree_t *temp;

    if (*root == NULL)
        return NOELEMENT;

    temp = minimum_node(*root);

    return delete(root, temp->data);
}

int delete_maximum(tree_t **root)
{
    tree_t *temp;

    if (*root == NULL)
        return NOELEMENT;

    temp = maximum_node(*root);

    return delete(root, temp->data);
}

void inorder(tree_t *root)
{
    if (root == NULL)
        return;

    inorder(root->left);

    printf("(%d)--(%s->%d) ",
           root->data,
           root->color == RED ? "RED" : "BLACK",
           root->color);

    inorder(root->right);
}