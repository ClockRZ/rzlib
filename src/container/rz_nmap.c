/*********************************************************************************************************
 *  ------------------------------------------------------------------------------------------------------
 *  file description
 *  ------------------------------------------------------------------------------------------------------
 *         @file  set.c
 *         @unit  set
 *        @brief  This is a general-purpose C language set module, with common data structure
 *       @author  Lamdonn
 *      @version  v1.0.0
 *      @license  GPL-2.0
 *    @copyright  Copyright (C) 2023 Lamdonn.
 ********************************************************************************************************/
#include <stdio.h>
#include <string.h>
#include "rz_nmap.h"
#include "rz_mem.h"

/* nmap node type define */
typedef struct node_t
{
    struct node_t *parent;                /**< parent node */
    struct node_t *left;                  /**< left child node */
    struct node_t *right;                 /**< right child node */
    int color;                          /**< node color */
    int key;                            /**< node key */
    char data[0];                       /**< data address. flexible array members in C99 */
} node_t;
//#define data(node) ((node)+1)           /**< data of node */

/* nmap type define */
struct rz_nmap_t
{
    node_t* root;                         /**< root node */
    node_t* nil;                          /**< nil node */
    node_t* iterator;                     /**< iterator of nmap */
    int orgin;                          /**< iterator orgin */
    int size;                           /**< nmap size */
    int dsize;                          /**< data size */
};

/* nmap node color */
#define BLACK                           (0)
#define RED                             (1)

rz_nmap_t *rz_nmap_create(int dsize)
{
    rz_nmap_t *nmap;

    /* Input value validity check */
    if (dsize <= 0) return NULL;

    /* Allocate memory for the nmap structure */
    nmap = (rz_nmap_t *)malloc(sizeof(rz_nmap_t));
    if (!nmap) return NULL;

    /* Allocate memory for the nil node */
    nmap->nil = (node_t*)malloc(sizeof(node_t) + dsize);
    if (!nmap->nil) 
    {
        free(nmap); 
        return NULL;
    }

    /* Initialize structural parameters */
    nmap->nil->color = BLACK;
    nmap->nil->parent = nmap->nil;
    nmap->nil->left = nmap->nil;
    nmap->nil->right = nmap->nil;
    nmap->iterator = nmap->nil;
    nmap->root = nmap->nil;
    nmap->dsize = dsize;
    nmap->size = 0;

    return nmap;
}

static void recursion_delete_node(rz_nmap_t *nmap, node_t* node)
{
    if (node == nmap->nil) return;
    recursion_delete_node(nmap, node->left);
    recursion_delete_node(nmap, node->right);
    free(node);
}

void rz_nmap_delete(rz_nmap_t *nmap)
{
    /* Input value validity check */
    if (!nmap) return;

    /* Clear nmap */
    rz_nmap_clear(nmap);

    /* Free allocated space */
    free(nmap->nil);
    free(nmap);
}

static node_t* find_node(rz_nmap_t *nmap, int key)
{
    node_t* node = nmap->root;

    /* Loop through the left and right branches until they match the key */
    while (node != nmap->nil)
    {
        if (key < node->key) node = node->left;
        else if (key > node->key) node = node->right;
        else return node;
    }

    return nmap->nil;
}

static void left_rotate(rz_nmap_t *nmap, node_t* x) 
{
    node_t* y = x->right; /* Get the right child of x */

    /* nmap x's right child to y's left child */
    x->right = y->left; 
    /* Update the parent of y's left child if it is not nil */
    if (y->left != nmap->nil) y->left->parent = x;

    /* nmap y's parent to x's parent */
    y->parent = x->parent;

    /* If x is the root, update the root to y */
    if (x->parent == nmap->nil) nmap->root = y;
    /* If x is the left child of its parent, update the left child of its parent to y */
    else if (x == x->parent->left) x->parent->left = y;
    /* update the right child of its parent to y */
    else x->parent->right = y;

    y->left = x;
    x->parent = y;
}


static void right_rotate(rz_nmap_t *nmap, node_t* y) 
{
    node_t* x = y->left; /* Get the left child of y */

    /* nmap y's left child to x's right child */
    y->left = x->right;
    /* Update the parent of x's right child if it is not nil */
    if (x->right != nmap->nil) x->right->parent = y;

    /* nmap x's parent to y's parent */
    x->parent = y->parent;

    /* If y is the root, update the root to x */
    if (y->parent == nmap->nil) nmap->root = x;
    /* If y is the right child of its parent, update the right child of its parent to x */
    else if (y == y->parent->right) y->parent->right = x;
    /* update the left child of its parent to x */
    else y->parent->left = x;

    x->right = y;
    y->parent = x;
}

/**
 * @brief Performs fix-up operations after inserting a node into a red-black tree.
 *
 * @param[in] nmap The nmap structure containing the red-black tree.
 * @param[in] z The newly inserted node in the red-black tree.
 */
static void insert_fixup(rz_nmap_t *nmap, node_t* z) 
{
    node_t* y = NULL;

    while (z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            y = z->parent->parent->right;
            if (y->color == RED)
            {
                // Case 1: z's uncle y is RED
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    // Case 2: z's uncle y is BLACK and z is a right child
                    z = z->parent;
                    left_rotate(nmap, z);
                }
                // Case 3: z's uncle y is BLACK and z is a left child
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(nmap, z->parent->parent);
            }
        }
        else
        {
            y = z->parent->parent->left;
            if (y->color == RED)
            {
                // Case 1: z's uncle y is RED
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    // Case 2: z's uncle y is BLACK and z is a left child
                    z = z->parent;
                    right_rotate(nmap, z);
                }
                // Case 3: z's uncle y is BLACK and z is a right child
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(nmap, z->parent->parent);
            }
        }
    }
    nmap->root->color = BLACK;
}

/**
 * @brief Inserts a node into a red-black tree and performs fix-up operations to maintain the red-black tree properties.
 *
 * @param[in] nmap The nmap structure containing the red-black tree.
 * @param[in] z The node to be inserted into the red-black tree.
 * @return 1 if the node was successfully inserted, 0 if a node with the same key already exists.
 */
static int insert_node(rz_nmap_t *nmap, node_t* z)
{
    node_t* y = nmap->nil;  // Initialize y as the sentinel node
    node_t* x = nmap->root; // Start at the root of the red-black tree

    while (x != nmap->nil)
    {
        y = x;
        if (z->key < x->key)
        {
            x = x->left; // Move to the left child if z's key is less than the current node's key
        }
        else if (z->key > x->key)
        {
            x = x->right; // Move to the right child if z's key is greater than the current node's key
        }
        else
        {
            return 0; // Return 0 if a node with the same key already exists
        }
    }

    z->parent = y; // nmap z's parent to y

    // Insert z as a child of y based on the comparison of their indices
    if (y == nmap->nil)
    {
        nmap->root = z; // If y is the sentinel node, nmap z as the root of the red-black tree
    }
    else if (z->key < y->key)
    {
        y->left = z; // nmap z as the left child of y
    }
    else
    {
        y->right = z; // nmap z as the right child of y
    }

    z->left = nmap->nil;  // nmap z's left child to the sentinel node
    z->right = nmap->nil; // nmap z's right child to the sentinel node
    z->color = RED;     // nmap z's color to red (since it is inserted as a leaf node)

    insert_fixup(nmap, z); // Perform fix-up operations to maintain the red-black tree properties

    return 1; // Return 1 to indicate successful insertion
}

void* rz_nmap_insert(rz_nmap_t *nmap, int key, void* data)
{
    node_t* node;

    /* Input value validity check */
    if (!nmap) return NULL;

    /* Allocate memory for the node */
    node = (node_t*)malloc(sizeof(node_t) + nmap->dsize);
    if (!node) return NULL;

    /* Record key */
    node->key = key;

    /* Assign values to data */
    if (data) memcpy(node->data, data, nmap->dsize);

    /* Insert node into tree */
    if (!insert_node(nmap, node)) 
    { 
        free(node); 
        return NULL; 
    }

    /* Update nmap status */
    nmap->size++;

    /* Return node data */
    return node->data;
}

/**
 * @brief Performs fix-up operations after deleting a node from a red-black tree.
 *
 * @param[in] nmap The nmap structure containing the red-black tree.
 * @param[in] x The replacement node in the red-black tree.
 */
static void erase_fixup(rz_nmap_t *nmap, node_t* x) 
{
    node_t* w = NULL;

    while ((x != nmap->root) && (x->color == BLACK))
    {
        if (x == x->parent->left)
        {
            w = x->parent->right;

            if (w->color == RED)
            {
                // Case 1: x's sibling w is RED
                w->color = BLACK;
                x->parent->color = RED;
                left_rotate(nmap, x->parent);
                w = x->parent->right;
            }

            if ((w->left->color == BLACK) && (w->right->color == BLACK))
            {
                // Case 2: x's sibling w is BLACK and both w's children are BLACK
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->right->color == BLACK)
                {
                    // Case 3: x's sibling w is BLACK, w's left child is RED, and w's right child is BLACK
                    w->left->color = BLACK;
                    w->color = RED;
                    right_rotate(nmap, w);
                    w = x->parent->right;
                }
                // Case 4: x's sibling w is BLACK and w's right child is RED
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                left_rotate(nmap, x->parent);
                x = nmap->root;
            }
        }
        else
        {
            w = x->parent->left;
            if (w->color == RED)
            {
                // Case 1: x's sibling w is RED
                w->color = BLACK;
                x->parent->color = RED;
                right_rotate(nmap, x->parent);
                w = x->parent->left;
            }

            if ((w->left->color == BLACK) && (w->right->color == BLACK))
            {
                // Case 2: x's sibling w is BLACK and both w's children are BLACK
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->left->color == BLACK)
                {
                    // Case 3: x's sibling w is BLACK, w's right child is RED, and w's left child is BLACK
                    w->right->color = BLACK;
                    w->color = RED;
                    left_rotate(nmap, w);
                    w = x->parent->left;
                }
                // Case 4: x's sibling w is BLACK and w's left child is RED
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                right_rotate(nmap, x->parent);
                x = nmap->root;
            }
        }
    }
    x->color = BLACK;
}

static node_t* node_min(rz_nmap_t *nmap, node_t* x)
{
    if (x == nmap->nil) return x;
    while (x->left != nmap->nil) x = x->left;
    return x;
}

static node_t* node_max(rz_nmap_t *nmap, node_t* x)
{
    if (x == nmap->nil) return x;
    while (x->right != nmap->nil) x = x->right;
    return x;
}

/**
 * @brief Finds the successor of a node in a red-black tree.
 *
 * @param[in] nmap The nmap structure containing the red-black tree.
 * @param[in] x The node for which to find the successor.
 * @return A pointer to the successor node, or the sentinel node if the successor does not exist.
 */
static node_t* successor(rz_nmap_t *nmap, node_t* x) 
{
    node_t* y = x->parent; // Initialize y as x's parent

    // If x has a right child, the successor is the minimum node in x's right subtree
    if (x->right != nmap->nil)
    {
        return node_min(nmap, x->right);
    }

    // If x does not have a right child, find the closest ancestor y such that x is in y's left subtree
    while ((y != nmap->nil) && (x == y->right))
    {
        x = y;
        y = y->parent;
    }

    return y; // Return the successor node (or the sentinel node if the successor does not exist)
}

/**
 * @brief Removes a node from a red-black tree and performs fix-up operations to maintain the red-black tree properties.
 *
 * @param[in] nmap The nmap structure containing the red-black tree.
 * @param[in] z The node to be erased from the red-black tree.
 * @return The removed node.
 */
static node_t* erase_node(rz_nmap_t *nmap, node_t* z) 
{
    node_t* y = nmap->nil; // Initialize y as the sentinel node
    node_t* x = nmap->nil; // Initialize x as the sentinel node

    // Determine the node to be removed (y) based on the number of children of z
    if ((z->left == nmap->nil) || (z->right == nmap->nil))
    {
        y = z;
    }
    else
    {
        y = successor(nmap, z);
    }

    // Determine the child of y (x) based on whether y has a left child or a right child
    if (y->left != nmap->nil)
    {
        x = y->left;
    }
    else if (y->right != nmap->nil)
    {
        x = y->right;
    }

    x->parent = y->parent; // nmap x's parent to y's parent

    // Update y's parent's child pointer to x
    if (y->parent == nmap->nil)
    {
        nmap->root = x; // If y is the root of the red-black tree, nmap x as the new root
    }
    else if (y == y->parent->left)
    {
        y->parent->left = x; // If y is the left child of its parent, nmap x as the new left child
    }
    else
    {
        y->parent->right = x; // If y is the right child of its parent, nmap x as the new right child
    }

    // Replace z's data with y's data if the removed node is not z
    if (y != z)
    {
        z->key = y->key;
        memcpy(z->data, y->data, nmap->dsize);
    }

    if (y->color == BLACK)
    {
        erase_fixup(nmap, x); // Perform fix-up operations to maintain the red-black tree properties
    }

    return y; // Return the removed node
}

int rz_nmap_erase(rz_nmap_t *nmap, int key)
{
    node_t* node = NULL;
    node_t* cur = NULL;

    /* Input value validity check */
    if (!nmap) return 0;

    /* Find the specified node */
    node = find_node(nmap, key);
    if (node == nmap->nil) return 0;

    /* Detach the node from the tree */
    cur = erase_node(nmap, node);

    /* Free the current node */
    free(cur);

    /* Update queue status */
    nmap->size--;

    return 1;
}

void rz_nmap_clear(rz_nmap_t *nmap)
{
    /* Input value validity check */
    if (!nmap) return;

    /* Recursively delete each node */
    recursion_delete_node(nmap, nmap->root);

    /* nmap root node to nil */
    nmap->root = nmap->nil;

    /* Update queue status */
    nmap->size = 0;
}

int rz_nmap_size(rz_nmap_t *nmap)
{
    /* Input value validity check */
    if (!nmap) return 0;

    /* Return size */
    return nmap->size;
}

int rz_nmap_dsize(rz_nmap_t *nmap)
{
    /* Input value validity check */
    if (!nmap) return 0;

    /* Return data size */
    return nmap->dsize;
}

int rz_nmap_find(rz_nmap_t *nmap, int key)
{
    /* Input value validity check */
    if (!nmap) return 0;

    /* Determine if the key can be found */
    return find_node(nmap, key) == nmap->nil ? 0 : 1;
}

void* rz_nmap_data(rz_nmap_t *nmap, int key)
{
    /* Input value validity check */
    if (!nmap) return NULL;

    /* Return data for node */
    return find_node(nmap, key)->data;
}

void* rz_nmap_error(rz_nmap_t *nmap)
{
    /* Input value validity check */
    if (!nmap) return NULL;

    /* Return data for nil node */
    return nmap->nil->data;
}

static void recursion_do_node(rz_nmap_t *nmap, node_t* node, rz_nmap_data_cb data_cb)
{
    if (node == nmap->nil) return;
    recursion_delete_node(nmap, node->left);
    recursion_delete_node(nmap, node->right);
    data_cb(node->data);
}

void rz_nmap_traverse_invoke(rz_nmap_t *nmap, rz_nmap_data_cb data_cb)
{
    if (!nmap) return;
    recursion_do_node(nmap, nmap->root, data_cb);
}

static node_t* node_next(rz_nmap_t *nmap, node_t* node)
{
    if (node->right != nmap->nil)
    {
        return node_min(nmap, node->right);
    }
    node_t *parent = node->parent;
    while (parent != NULL && node == parent->right)
    {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

static node_t* node_prev(rz_nmap_t *nmap, node_t* node)
{
    if (node->left != nmap->nil)
    {
        return node_max(nmap, node->left);
    }
    node_t *parent = node->parent;
    while (parent != NULL && node == parent->left)
    {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

void rz_nmap_it_init(rz_nmap_t *nmap, int orgin)
{
    /* Input value validity check */
    if (!nmap) return;

    /* Update origin */
    nmap->orgin = (orgin == RZ_NMAP_HEAD) ? RZ_NMAP_HEAD : RZ_NMAP_TAIL;

    /* Locate the maximum or minimum node based on the origin */
    nmap->iterator = (nmap->orgin == RZ_NMAP_HEAD) ? (node_t*)node_min(nmap, nmap->root) : (node_t*)node_max(nmap, nmap->root);
}

void* rz_nmap_it_get(rz_nmap_t *nmap, int *out_key)
{
    node_t *node;

    /* Input value validity check */
    if (!nmap) return NULL;

    /* Starting from the current iterator */
    node = nmap->iterator;

    /* Move iterator */
    nmap->iterator = (nmap->orgin == RZ_NMAP_HEAD) ? node_next(nmap, nmap->iterator) : node_prev(nmap, nmap->iterator);

    /* Output the current iterator key */
    if (out_key) *out_key = node->key;

    return node->data;
}
