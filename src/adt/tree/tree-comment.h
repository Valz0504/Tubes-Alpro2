#ifndef TREECOMMENT_H
#define TREECOMMENT_H

#include "adt/boolean.h"
#include "adt/comment/comment.h"
#include <stdlib.h>

struct LinkedListTreeComment;

typedef struct TreeComment {
    Comment value;
    TreeComment *parent;
    LinkedListTreeComment *children;
} TreeComment;

/***************** CONSTRUCTOR *****************/

/**
 * Return a tree with a value
 *
 * @return new tree
 */
TreeComment TreeComment_new(Comment comment);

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

Comment TreeComment_getValue(TreeComment tree);

void TreeComment_setValue(TreeComment *tree, Comment value);

/***************** OPERATION *****************/

TreeComment* TreeComment_findTreeById(TreeComment *tree, int id);

#endif