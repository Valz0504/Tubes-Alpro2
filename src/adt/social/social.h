#ifndef SOCIAL_H
#define SOCIAL_H
#include "adt/user/user.h"
#include "utils/string/string.h"
#include <stdio.h>

typedef struct
{
    char follower_id[MAX_ID + 1];
    char following_id[MAX_ID + 1];
} Social;

#define FollowerId(s) (s).follower_id
#define FollowingId(s) (s).following_id

/***************** CONSTRUCTOR *****************/

/**
 * Create a Social (follow relationship) object.
 * Represents a directed edge in the social graph where
 * follower_id follows following_id.
 *
 * @param follower_id the ID of the user who is following
 * @param following_id the ID of the user being followed
 * @return a Social object representing the follow relationship
 */
Social createSocial(const char *follower_id, const char *following_id);

#endif