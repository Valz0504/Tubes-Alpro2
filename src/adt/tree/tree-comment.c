#include "adt/tree/tree-comment.h"
#include "adt/boolean.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include <stdlib.h>

TreeComment TreeComment_new(Comment comment)
{
    TreeComment tree = {
        .value = comment,
        .parent = NULL,
        .children = NULL};

    return tree;
}

void TreeComment_freeChildren(TreeComment *tree)
{
    if (tree->children != NULL) {
        LinkedListTreeComment_free(tree->children);
        tree->children = NULL;
    }
}

boolean TreeComment_isRoot(TreeComment tree)
{
    return tree.parent == NULL;
}

Comment TreeComment_getValue(TreeComment tree)
{
    return tree.value;
}

void TreeComment_setValue(TreeComment *tree, Comment value)
{
    return tree->value = value;
}

TreeComment* TreeComment_findTreeById(TreeComment *tree, int id) {
    if (tree->value.comment_id == id) {
        return tree;
    }
    else {
        return LinkedListTreeComment_findTreeById(*tree->children, id);
    }
}