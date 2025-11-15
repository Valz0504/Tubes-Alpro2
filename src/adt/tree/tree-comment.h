#ifndef TREECOMMENT_H
#define TREECOMMENT_H

#include "adt/boolean.h"
#include "adt/comment/comment.h"
#include <stdlib.h>

struct LinkedListTreeComment;

typedef struct TreeComment {
    Comment comment;
    struct TreeComment *parent;
    struct LinkedListTreeComment *children;
} TreeComment;

/***************** CONSTRUCTOR *****************/

/**
 * Return a tree with a value
 *
 * @return new tree
 */
TreeComment TreeComment_create(Comment comment);

/**
 * Deallocating every child node.
 */
void TreeComment_freeChildren(TreeComment *tree);

/***************** PREDICATE *****************/

/**
 * Check if tree is the root.
 *
 * @return list.parent == NULL
 */
boolean TreeComment_isRoot(TreeComment tree);

/***************** GETTER/SETTER *****************/

/**
 * Return the value of the tree
 *
 * @return tree.value
 */
Comment TreeComment_getValue(TreeComment tree);

/**
 * Change the value of the tree
 */
void TreeComment_setValue(TreeComment *tree, Comment value);

/***************** BASIC OPERATION *****************/

/**
 * Add a new value as the direct child of the tree
 */
void TreeComment_addChildValue(TreeComment *tree, Comment value);

/**
 * Add a tree as the direct child of the tree
 */
void TreeComment_addChildTree(TreeComment *tree, TreeComment childTree);

/**
 * Remove the tree with correspoding id
 */
void TreeComment_removeChildTree(TreeComment *tree, int id);

/***************** OTHER OPERATION *****************/

/**
 * Find the pointer to the tree with correspoding id
 * from itself and its children
 *
 * @return the pointer to the tree with correspoding id or NULL if not found
 */
TreeComment *TreeComment_findTreeById(TreeComment *tree, int id);

#endif