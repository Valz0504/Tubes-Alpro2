
#include "adt/graph/graph-social.h"
#include "adt/boolean.h"
#include "adt/linked-list/linked-list-social.h"
#include "adt/trie/trie-list-str.h"
#include <stdlib.h>

GraphSocial GraphSocial_create()
{
    GraphSocial graph;
    graph.socialList = LinkedListSocial_create();
    graph.followerList = TrieListStr_create();
    graph.followingList = TrieListStr_create();
    graph.followerList.caseSensitive = true;
    graph.followingList.caseSensitive = true;
    return graph;
}

void GraphSocial_free(GraphSocial *graph)
{
    LinkedListSocial_free(&graph->socialList);
    TrieListStr_free(&graph->followerList);
    TrieListStr_free(&graph->followingList);
}

void GraphSocial_addEdge(GraphSocial *graph, Social edge)
{
    LinkedListSocial_pushBack(&graph->socialList, edge);

    LinkedListStr *followerList = TrieListStr_findValue(&graph->followerList, edge.following_id);
    if (followerList == NULL) {
        TrieListStr_insert(&graph->followerList, edge.following_id);
        followerList = TrieListStr_findValue(&graph->followerList, edge.following_id);
    }

    LinkedListStr *followingList = TrieListStr_findValue(&graph->followingList, edge.follower_id);
    if (followingList == NULL) {
        TrieListStr_insert(&graph->followingList, edge.follower_id);
        followingList = TrieListStr_findValue(&graph->followingList, edge.follower_id);
    }
    LinkedListStr_pushBack(followerList, edge.follower_id);
    LinkedListStr_pushBack(followingList, edge.following_id);
}

void GraphSocial_removeEdge(GraphSocial *graph, Social edge)
{
    LinkedListSocial_remove(&graph->socialList, LinkedListSocial_findIndex(graph->socialList, edge));
    LinkedListStr *followerList = TrieListStr_findValue(&graph->followerList, edge.following_id);
    if (followerList != NULL) {
        LinkedListStr_remove(followerList, LinkedListStr_findIndex(*followerList, edge.follower_id));
    }
    LinkedListStr *followingList = TrieListStr_findValue(&graph->followingList, edge.follower_id);
    if (followingList != NULL) {
        LinkedListStr_remove(followingList, LinkedListStr_findIndex(*followingList, edge.follower_id));
    }
}

boolean GraphSocial_hasNode(GraphSocial *graph, const char *userId)
{
    return GraphSocial_getFollowers(graph, userId) != NULL && GraphSocial_getFollowings(graph, userId) != NULL;
}

boolean GraphSocial_hasEdge(GraphSocial *graph, Social edge)
{
    return LinkedListSocial_findIndex(graph->socialList, edge) != -1;
}

LinkedListStr *GraphSocial_getFollowers(GraphSocial *graph, const char *userId)
{
    return TrieListStr_findValue(&graph->followerList, userId);
}

LinkedListStr *GraphSocial_getFollowings(GraphSocial *graph, const char *userId)
{
    return TrieListStr_findValue(&graph->followingList, userId);
}