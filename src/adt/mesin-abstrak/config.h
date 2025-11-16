#include <string.h>
// #include "mesinkata.h"
#include "adt/mesin-abstrak/mesinkata.h"
// #include "../datetime/datetime.h"
#include "adt/datetime/datetime.h"

/* State masing-masing CSV agar memudahkan melacak sedang membaca apa */

typedef enum {
    POST_EXPECT_POST_ID = 0,
    POST_EXPECT_SUBGRODDIT_ID,
    POST_EXPECT_AUTHOR_ID,
    POST_EXPECT_TITLE,
    POST_EXPECT_CONTENT,
    POST_EXPECT_CREATED_AT,
    POST_EXPECT_UPVOTES,
    POST_EXPECT_DOWNVOTES
} Post_CSV_State;

typedef enum {
    USER_EXPECT_USER_ID = 0,
    USER_EXPECT_USERNAME,
    USER_EXPECT_PASSWORD,
    USER_EXPECT_KARMA,
    USER_EXPECT_CREATED_AT
} User_CSV_State;

typedef enum {
    VOTING_EXPECT_USER_ID = 0,
    VOTING_EXPECT_TARGET_TYPE,
    VOTING_EXPECT_TARGET_ID,
    VOTING_EXPECT_VOTE_TYPE
} Voting_CSV_State;

typedef enum {
    COMMENT_EXPECT_COMMENT_ID = 0,
    COMMENT_EXPECT_POST_ID,
    COMMENT_EXPECT_AUTHOR_ID,
    COMMENT_EXPECT_PARENT_COMMENT_ID,
    COMMENT_EXPECT_CONTENT,
    COMMENT_EXPECT_UPVOTES,
    COMMENT_EXPECT_DOWNVOTES
} Comment_CSV_State;

typedef enum {
    SUBGRODDIT_EXPECT_SUBGRODDIT_ID = 0,
    SUBGRODDIT_EXPECT_NAME
} Subgroddit_CSV_State;

typedef enum {
    SOCIAL_EXPECT_FOLLOWER_ID = 0,
    SOCIAL_EXPECT_FOLLOWING_ID
} Social_CSV_State;

void loadPost();

void loadUser();

void loadVoting();

void loadComment();

void loadSubgroddit();

void loadSocial();

boolean isUserID();

boolean isPostID();

boolean isSubgrodditID();

boolean isTargetPost();

boolean isUpVote();

int parseUserID();

int parsePostID();

int parseSubgrodditID();

int parseInteger();

DateTime parseCreatedAt();