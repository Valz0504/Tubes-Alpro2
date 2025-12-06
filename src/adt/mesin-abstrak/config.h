#ifndef CONFIG_H
#define CONFIG_H

#include "adt/mesin-abstrak/mesinkata.h"
#include "utils/encrypt/encrypt616.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-subgrodit.h"
#include "adt/linked-list/linked-list-tree-comment.h"
#include "adt/linked-list/linked-list-voting.h"
#include "adt/linked-list/linked-list-str.h"
#include "adt/graph/graph-social.h"
#include "adt/trie/trie.h"
#include "adt/trie/trie-aho-corasick.h"

/* Extern global variable supaya bisa dipake di tempat lain */
extern LinkedListUser globalListUser;
extern LinkedListTreeComment globalListTreeComment;
extern LinkedListPost globalListPost;
extern LinkedListSubgroddit globalListSubgroddit;
extern LinkedListVoting globalListVoting;
extern GraphSocial globalGraphSocial;
extern Trie globalUsernameDictionary;
extern Trie globalPostTitleDictionary;
extern Trie globalSubgrodditNameDictionary;
extern TrieAhoCorasick badwordDictionary;

extern int increasingUserID;
extern int increasingPostID;
extern int increasingSubgrodditID;
extern int increasingCommentID;
extern char activeUserId[MAX_ID];

extern boolean hashingEnabled;
extern boolean encryptionEnabled;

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

typedef enum {
    SECURITY_EXPECT_NAME = 0,
    SECURITY_EXPECT_HASHING_ENABLED
} Security_CSV_State;

void loadPost(const char *folder);

void loadUser(const char *folder);

void loadVoting(const char *folder);

void loadComment(const char *folder);

void loadSubgroddit(const char *folder);

void loadSocial(const char *folder);

void loadSecurity(const char *folder);

void loadBadwords(const char *folder);

void initLoad();

void saveCommentRecursive(FILE *file, TreeComment *tree);

void savePost(const char *folder);

void saveUser(const char *folder);

void saveVoting(const char *folder);

void saveComment(const char *folder);

void saveSubgroddit(const char *folder);

void saveSocial(const char *folder);

void saveBadwords(const char *folder);

void hashAllPassword();

void initSave();

void buildDataPath(char *dest, const char *folder, const char *filename);

boolean isFolderExists(const char *folder);

boolean isUserID();

boolean isPostID();

boolean isSubgrodditID();

boolean isTargetPost();

boolean isUpVote();

boolean isSecurityHashing();

boolean isSecurityEncryption();

int parseUserID();

int parsePostID();

int parseSubgrodditID();

int parseInteger();

DateTime parseCreatedAt();

#endif
