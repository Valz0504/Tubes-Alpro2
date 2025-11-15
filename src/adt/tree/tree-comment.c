#include "adt/tree/tree-comment.h"
#include "adt/boolean.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include <stdlib.h>

TreeComment TreeComment_create(Comment comment)
{
    TreeComment tree = {
        .comment = comment,
        .parent = NULL,
        .children = malloc(sizeof(LinkedListTreeComment))};
    *tree.children = LinkedListTreeComment_create();

    return tree;
}

void TreeComment_freeChildren(TreeComment *tree)
{
    if (tree->children != NULL) {
        LinkedListTreeComment_free(tree->children);
        free(tree->children);
        tree->children = NULL;
    }
}

boolean TreeComment_isRoot(TreeComment tree)
{
    return tree.parent == NULL;
}

Comment TreeComment_getValue(TreeComment tree)
{
    return tree.comment;
}

void TreeComment_setValue(TreeComment *tree, Comment value)
{
    tree->comment = value;
}

void TreeComment_addChildValue(TreeComment *tree, Comment value)
{
    TreeComment_addChildTree(tree, TreeComment_create(value));
}

void TreeComment_addChildTree(TreeComment *tree, TreeComment childTree)
{
    if (tree->children == NULL) {
        tree->children = malloc(sizeof(LinkedListTreeComment));
        *tree->children = LinkedListTreeComment_create();
    }

    childTree.parent = tree;
    childTree.comment.parent_comment_id = tree->comment.comment_id;
    LinkedListTreeComment_pushBack(tree->children, childTree);
}

void TreeComment_removeChildTree(TreeComment *tree, int id)
{
    TreeComment *removedTree = TreeComment_findTreeById(tree, id);
    if (removedTree == tree) return;

    TreeComment *parentTree = removedTree->parent;
    LinkedListTreeComment_remove(parentTree->children, LinkedListTreeComment_findIndexById(*parentTree->children, id));
}

TreeComment *TreeComment_findTreeById(TreeComment *tree, int id)
{
    if (tree->comment.comment_id == id) {
        return tree;
    }
    else {
        if (tree->children == NULL) {
            return NULL;
        }
        else {
            return LinkedListTreeComment_findTreeById(*tree->children, id);
        }
    }
}