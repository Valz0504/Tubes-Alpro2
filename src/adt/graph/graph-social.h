#ifndef GRAPHSOCIAL_H
#define GRAPHSOCIAL_H

#include "adt/boolean.h"
#include "adt/linked-list/linked-list-social.h"
#include "adt/trie/trie-list-str.h"
#include <stdlib.h>

typedef struct GraphSocial {
    LinkedListSocial socialList;
    TrieListStr followerList;
    TrieListStr followingList;
} GraphSocial;

/**
 * Create an empty graph
 * @return empty graph
 */
GraphSocial GraphSocial_create();

/**
 * Emptying the graph
 */
void GraphSocial_free(GraphSocial *graph);

/**
 * Add an edge to the graph
 */
void GraphSocial_addEdge(GraphSocial *graph, Social edge);

/**
 * Remove an edge in the graph
 */
void GraphSocial_removeEdge(GraphSocial *graph, Social edge);

/**
 * Return true if there's a corresponding node
 */
boolean GraphSocial_hasNode(GraphSocial *graph, const char *userId);

/**
 * Return true if there's a corresponding egde
 */
boolean GraphSocial_hasEdge(GraphSocial *graph, Social edge);

/**
 * Return a list of followers of user with userId
 */
LinkedListStr *GraphSocial_getFollowers(GraphSocial *graph, const char *userId);

/**
 * Return a list of user which is followed by user with userId
 */
LinkedListStr *GraphSocial_getFollowings(GraphSocial *graph, const char *userId);

#endif