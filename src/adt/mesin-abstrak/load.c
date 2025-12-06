#include <stdio.h>
#include "adt/mesin-abstrak/config.h"
#include "utils/string/string.h"
#include "utils/encrypt/encrypt616.h"
#include "utils/style/style.h"

LinkedListUser globalListUser;
LinkedListTreeComment globalListTreeComment;
LinkedListPost globalListPost;
LinkedListSubgroddit globalListSubgroddit;
LinkedListVoting globalListVoting;
LinkedListSocial globalListSocial;
GraphSocial globalGraphSocial;
Trie globalUsernameDictionary;
Trie globalPostTitleDictionary;
Trie globalSubgrodditNameDictionary;
TrieAhoCorasick badwordDictionary;

int increasingUserID = 0;
int increasingPostID = 0;
int increasingSubgrodditID = 0;
int increasingCommentID = 0;
char activeUserId[MAX_ID];

boolean hashingEnabled = false;
boolean encryptionEnabled = false;

static void printLoadBanner()
{
    Style_setTextColor(Blue);
    Style_setBold(true);
    printf("  (`\\ .-') /`   ('-.                                  _   .-')       ('-.   \n");
    printf("   `.( OO ),' _(  OO)                                ( '.( OO )_   _(  OO)  \n");
    printf(",--./  .--.  (,------.,--.       .-----.  .-'),-----. ,--.   ,--.)(,------. \n");
    printf("|      |  |   |  .---'|  |.-')  '  .--./ ( OO'  .-.  '|   `.'   |  |  .---' \n");
    printf("|  |   |  |,  |  |    |  | OO ) |  |('-. /   |  | |  ||         |  |  |     \n");
    printf("|  |.'.|  |_)(|  '--. |  |`-' |/_) |OO  )\\_) |  |\\|  ||  |'.'|  | (|  '--.  \n");
    printf("|         |   |  .--'(|  '---.'||  |`-'|   \\ |  | |  ||  |   |  |  |  .--'  \n");
    printf("|   ,'.   |   |  `---.|      |(_'  '--'\\    `'  '-'  '|  |   |  |  |  `---. \n");
    printf("'--'   '--'   `------'`------'   `-----'      `-----' `--'   `--'  `------' \n");
    Style_resetStyle();
    Style_setTextColor(CyanBright);
    printf("\nSelamat datang di Groddit!\n");
    Style_resetStyle();
    Style_setTextColor(Magenta);
    printf("Gunakan perintah awal seperti LOAD untuk memuat data, atau langsung LOGIN/REGISTER jika siap.\n");
    printf("Ketik HELP untuk melihat daftar perintah lainnya. Jangan lupa akhiri setiap input dengan ';'.\n\n");
    Style_resetStyle();
}

static void printError(const char *msg)
{
    Style_setTextColor(RedBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printWarn(const char *msg)
{
    Style_setTextColor(YellowBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printSuccess(const char *msg)
{
    Style_setTextColor(GreenBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void freeExistingData()
{
    LinkedListUser_free(&globalListUser);

    LinkedListPostNode *postNode = globalListPost.front;
    while (postNode != NULL) {
        TreeComment_freeChildren(&postNode->value.comments);
        postNode = postNode->next;
    }
    LinkedListPost_free(&globalListPost);
    LinkedListSubgrodit_free(&globalListSubgroddit);
    LinkedListVoting_free(&globalListVoting);
    LinkedListTreeComment_free(&globalListTreeComment);
    LinkedListSocial_free(&globalListSocial);
    GraphSocial_free(&globalGraphSocial);

    Trie_free(&globalUsernameDictionary);
    Trie_free(&globalPostTitleDictionary);
    Trie_free(&globalSubgrodditNameDictionary);
    TrieAhoCorasick_free(&badwordDictionary);
}

static void resetGlobalState()
{
    globalListUser = LinkedListUser_create();
    globalListTreeComment = LinkedListTreeComment_create();
    globalListPost = LinkedListPost_create();
    globalListSubgroddit = LinkedListSubgrodit_create();
    globalListVoting = LinkedListVoting_create();
    globalListSocial = LinkedListSocial_create();
    globalGraphSocial = GraphSocial_create();

    globalUsernameDictionary = Trie_create();
    globalUsernameDictionary.caseSensitive = false;
    globalPostTitleDictionary = Trie_create();
    globalPostTitleDictionary.caseSensitive = false;
    globalSubgrodditNameDictionary = Trie_create();
    globalSubgrodditNameDictionary.caseSensitive = false;
    badwordDictionary = TrieAhoCorasick_create();

    increasingUserID = 0;
    increasingPostID = 0;
    increasingSubgrodditID = 0;
    increasingCommentID = 0;
    hashingEnabled = false;
    encryptionEnabled = false;
    strNCopy(activeUserId, "", MAX_ID);
}

void loadPost(const char *folder) {
    Post_CSV_State state = POST_EXPECT_POST_ID;
    char path[256];
    buildDataPath(path, folder, "post.csv");
    STARTWORD(path);
    if (EndWord) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListPost = LinkedListPost_create();
    Post post;

    while (!EndWord) {
        switch (state) {
            case POST_EXPECT_POST_ID:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
                    int postID;
                    if (isPostID()) 
                    {
                        postID = parsePostID();
                        increasingPostID = (increasingPostID > postID ? increasingPostID : postID);
                        sprintf(post.post_id, "%s", wordToString(currentWord));
                    }
                    state = POST_EXPECT_SUBGRODDIT_ID;
                    break;
                }
            case POST_EXPECT_SUBGRODDIT_ID:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
                    int subgrodditID;
                    if (isSubgrodditID())
                    {
                        subgrodditID = parseSubgrodditID();
                        increasingSubgrodditID = (increasingSubgrodditID > subgrodditID ? increasingSubgrodditID : subgrodditID);
                        sprintf(post.subgrodit_id, "%s", wordToString(currentWord));
                    }
                    state = POST_EXPECT_AUTHOR_ID;
                    break;
                }
            case POST_EXPECT_AUTHOR_ID:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    int authorID;
                    if (isUserID())
                    {
                        authorID = parseUserID();
                        increasingUserID = (increasingUserID > authorID ? increasingUserID : authorID);
                        sprintf(post.author_id, "%s", wordToString(currentWord));
                    }
                    state = POST_EXPECT_TITLE;
                    break;
                }
            case POST_EXPECT_TITLE:
                {   
                    if (currentChar == QUOTATION) 
                    {
                        ADV();
                        currentWord.Length = 0;
                        while (!EOP && currentChar != QUOTATION)
                        {
                            if (currentWord.Length < MAX_WORD)
                            { 
                                currentWord.TabWord[currentWord.Length++] = currentChar;
                                ADV();
                            }
                            else
                                break;
                        }
                        ADV(); ADV(); // ngeskip petik dan comma sekaligus
                    } else 
                    {
                        currentWord.Length = 0;
                        while (!EOP && currentChar != COMMA)
                        {
                            if (currentWord.Length < MAX_WORD)
                            {
                                currentWord.TabWord[currentWord.Length++] = currentChar;
                                ADV();
                            } else 
                                break;
                        }
                        ADV();
                    }
    
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
                    Word title;
                    title.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        title.TabWord[i] = currentWord.TabWord[i];
                    }
                    sprintf(post.title, "%s", wordToString(title));
    
                    state = POST_EXPECT_CONTENT;
                    break;
                }
            case POST_EXPECT_CONTENT:
                {
                    if (currentChar == QUOTATION) 
                    {
                        ADV();
                        currentWord.Length = 0;
                        while (!EOP && currentChar != QUOTATION)
                        {
                            if (currentWord.Length < MAX_WORD)
                            { 
                                currentWord.TabWord[currentWord.Length++] = currentChar;
                                ADV();
                            }
                            else
                                break;
                        }
                        ADV(); ADV(); // ngeskip petik dan comma sekaligus
                    } else 
                    {
                        currentWord.Length = 0;
                        while (!EOP && currentChar != COMMA)
                        {
                            if (currentWord.Length < MAX_WORD)
                            {
                                currentWord.TabWord[currentWord.Length++] = currentChar;
                                ADV();
                            } else 
                                break;
                        }
                        ADV();
                    }
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
                    Word content;
                    content.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        content.TabWord[i] = currentWord.TabWord[i];
                    }
                    sprintf(post.content, "%s", wordToString(content));
    
                    state = POST_EXPECT_CREATED_AT;
                    break;
                }
            case POST_EXPECT_CREATED_AT:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    DateTime createdAt = parseCreatedAt();
                    post.created_at = createdAt;
    
                    state = POST_EXPECT_UPVOTES;
                    break;
                }
            case POST_EXPECT_UPVOTES:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    int upVotes = parseInteger();
                    post.upvotes = upVotes;
    
                    state = POST_EXPECT_DOWNVOTES;
                    break;
                }
            case POST_EXPECT_DOWNVOTES:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    int downVotes = parseInteger();
                    post.downvotes = downVotes;

                    post.comments = TreeComment_create(createComment(-1, post.post_id, post.author_id, -1, "ROOT"));

                    LinkedListPost_pushBack(&globalListPost, post);
                    Trie_insert(&globalPostTitleDictionary, post.title);
    
                    state = POST_EXPECT_POST_ID;
                    break;
                }
        }
    }
}

void loadUser(const char *folder) {
    User_CSV_State state = USER_EXPECT_USER_ID;
    char path[256];
    buildDataPath(path, folder, "user.csv");
    STARTWORD(path);
    if (EndWord) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListUser = LinkedListUser_create();
    User user;

    while (!EndWord) {
        ADVWORD();
        if (encryptionEnabled) {
            currentWord = decryptWord(currentWord);
        }
        switch (state) {
            case USER_EXPECT_USER_ID:
                {
                    int userID;
                    if (isUserID()) 
                    {
                        userID = parseUserID();
                        increasingUserID = (increasingUserID > userID ? increasingUserID : userID);
                        sprintf(user.user_id, "%s", wordToString(currentWord));
                    }
                    
                    state = USER_EXPECT_USERNAME;
                    break;
                }
            case USER_EXPECT_USERNAME:
                {
                    Word username;
                    username.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        username.TabWord[i] = currentWord.TabWord[i];
                    }
                    sprintf(user.username, "%s", wordToString(username));

                    state = USER_EXPECT_PASSWORD;
                    break;
                }
            case USER_EXPECT_PASSWORD:
                {
                    // Word password;
                    // password.Length = currentWord.Length;
                    // for (int i = 0; i < currentWord.Length; i++) {
                    //     password.TabWord[i] = currentWord.TabWord[i];
                    // }
                    sprintf(user.password, "%s", wordToString(currentWord));

                    state = USER_EXPECT_KARMA;
                    break;
                }
            case USER_EXPECT_KARMA:
                {
                    int karma = parseInteger();
                    user.karma = karma;

                    state = USER_EXPECT_CREATED_AT;
                    break;
                }
            case USER_EXPECT_CREATED_AT:
                {
                    DateTime createdAt = parseCreatedAt();
                    user.created_at = createdAt;

                    LinkedListUser_pushBack(&globalListUser, user);
                    Trie_insert(&globalUsernameDictionary, user.username);

                    state = USER_EXPECT_USER_ID;
                    break;
                }
        }
    }
}

void loadVoting(const char *folder) {
    Voting_CSV_State state = VOTING_EXPECT_USER_ID;
    char path[256];
    buildDataPath(path, folder, "voting.csv");
    STARTWORD(path);
    if (EndWord) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListVoting = LinkedListVoting_create();
    Voting vote;

    boolean type = true;
    while (!EndWord) {
        ADVWORD();
        if (encryptionEnabled) {
            currentWord = decryptWord(currentWord);
        }
        switch (state) 
        {
            case VOTING_EXPECT_USER_ID:
                {
                    int userID;
                    if (isUserID())
                    {
                        userID = parseUserID();
                        increasingUserID = (increasingUserID > userID ? increasingUserID : userID);
                        sprintf(vote.user_id, "%s", wordToString(currentWord));
                    }

                    state = VOTING_EXPECT_TARGET_TYPE;
                    break;
                }
            case VOTING_EXPECT_TARGET_TYPE:
                {
                    if (isTargetPost())
                    {
                        sprintf(vote.target_type, "POST");
                        type = true;
                    }
                    else
                    {
                        sprintf(vote.target_type, "COMMENT");
                        type = false;
                    }

                    state = VOTING_EXPECT_TARGET_ID;
                    break;
                }
            case VOTING_EXPECT_TARGET_ID:
                {
                    if (type) {
                        int targetID = parsePostID();
                        increasingPostID = (increasingPostID > targetID ? increasingPostID : targetID);
                        sprintf(vote.target_id.post_id, "%s", wordToString(currentWord));

                    } else {
                        int targetID = parseInteger();
                        increasingCommentID = (increasingCommentID > targetID ? increasingCommentID : targetID);
                        vote.target_id.comment_id = targetID;

                    }
    
                    state = VOTING_EXPECT_VOTE_TYPE;
                    break;
                }
            case VOTING_EXPECT_VOTE_TYPE:
                {
                    if (isUpVote())
                    {
                        sprintf(vote.vote_type, "UPVOTE");
                    }
                    else
                    {
                        sprintf(vote.vote_type, "DOWNVOTE");
                    }

                    LinkedListVoting_pushBack(&globalListVoting, vote);
    
                    state = VOTING_EXPECT_USER_ID;
                    type = true;
                    break;
                }
        }
    }
}

void loadComment(const char *folder) {
    Comment_CSV_State state = COMMENT_EXPECT_COMMENT_ID;
    char path[256];
    buildDataPath(path, folder, "comment.csv");
    STARTWORD(path);
    if (EndWord) return;    
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListTreeComment = LinkedListTreeComment_create();
    Comment comment;

    while (!EndWord) {
        switch (state) {
            case COMMENT_EXPECT_COMMENT_ID:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
                    
                    int commentID = parseInteger();
                    if (commentID >= increasingCommentID) increasingCommentID = commentID + 1;
                    comment.comment_id = commentID;
                    
                    state = COMMENT_EXPECT_POST_ID;
                    break;
                }
            case COMMENT_EXPECT_POST_ID:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }

                    int postID;
                    if (isPostID()) 
                    {
                        postID = parsePostID();
                        increasingPostID = (increasingPostID > postID ? increasingPostID : postID);
                        sprintf(comment.post_id, "%s", wordToString(currentWord));
                    }

                    state = COMMENT_EXPECT_AUTHOR_ID;
                    break;
                }
            case COMMENT_EXPECT_AUTHOR_ID:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    int authorID;
                    if (isUserID())
                    {
                        authorID = parseUserID();
                        increasingUserID = (increasingUserID > authorID ? increasingUserID : authorID);
                        sprintf(comment.author_id, "%s", wordToString(currentWord));
                    }
    
                    state = COMMENT_EXPECT_PARENT_COMMENT_ID;
                    break;
                }
            case COMMENT_EXPECT_PARENT_COMMENT_ID:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    int parentCommentID = parseInteger();
                    comment.parent_comment_id = parentCommentID;
                    increasingCommentID = (increasingCommentID > parentCommentID ? increasingCommentID : parentCommentID);
    
                    state = COMMENT_EXPECT_CONTENT;
                    break;
                }
            case COMMENT_EXPECT_CONTENT:
                {
                    ADV();
                    currentWord.Length = 0;
                    while (!EOP && currentChar != QUOTATION)
                    {
                        if (currentWord.Length < MAX_CONTENT_LENGTH)
                        { 
                            currentWord.TabWord[currentWord.Length++] = currentChar;
                            ADV();
                        }
                        else
                            break;
                    }
                    ADV(); ADV(); // ngeskip petik dan comma sekaligus
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
                    Word content;
                    content.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        content.TabWord[i] = currentWord.TabWord[i];
                    }
                    sprintf(comment.content, "%s", wordToString(content));
    
                    state = COMMENT_EXPECT_UPVOTES;
                    break;
                }
            case COMMENT_EXPECT_UPVOTES:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    int upVotes = parseInteger();
                    comment.upvotes = upVotes;
    
                    state = COMMENT_EXPECT_DOWNVOTES;
                    break;
                }
            case COMMENT_EXPECT_DOWNVOTES:
                {
                    ADVWORD();
                    if (encryptionEnabled) {
                        currentWord = decryptWord(currentWord);
                    }
    
                    int downVotes = parseInteger();
                    comment.downvotes = downVotes;
                    Post* postPtr = LinkedListPost_findPointerById(globalListPost, comment.post_id);

                    if (postPtr == NULL) {
                        printf("[WARN] Post %s tidak ditemukan untuk comment %d\n",
                            comment.post_id,
                            comment.comment_id);
                        continue;
                    }

                    TreeComment *treeComment = malloc(sizeof(TreeComment));
                    *treeComment = TreeComment_create(comment);

                    if (comment.parent_comment_id == -1)
                    {
                        if (postPtr->comments.children == NULL)
                        {
                            postPtr->comments.children = malloc(sizeof(LinkedListTreeComment));
                            *postPtr->comments.children = LinkedListTreeComment_create();
                        }
                        treeComment->parent = &postPtr->comments;

                        LinkedListTreeComment_pushBack(postPtr->comments.children, *treeComment);
                        free(treeComment);
                    }
                    else
                    {
                        TreeComment *parent =
                            TreeComment_findTreeById(&postPtr->comments, comment.parent_comment_id);

                        if (parent == NULL)
                        {
                            Style_setTextColor(YellowBright);
                            printf("[WARN] Parent comment %d untuk post %s tidak ditemukan. Comment di-skip.\n",
                                comment.parent_comment_id,
                                comment.post_id);
                            Style_resetStyle();
                            free(treeComment);
                            continue;
                        }

                        TreeComment_addChildTree(parent, *treeComment);
                    }

                    state = COMMENT_EXPECT_COMMENT_ID;
                    break;
                }
        }
    }
}

void loadSubgroddit(const char *folder) {
    Subgroddit_CSV_State state = SUBGRODDIT_EXPECT_SUBGRODDIT_ID;
    char path[256];
    buildDataPath(path, folder, "subgroddit.csv");
    STARTWORD(path);
    if (EndWord) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListSubgroddit = LinkedListSubgrodit_create();
    Subgrodit subgroddit;

    while (!EndWord) {
        ADVWORD();
        if (encryptionEnabled) {
            currentWord = decryptWord(currentWord);
        }
        switch (state) 
        {
            case SUBGRODDIT_EXPECT_SUBGRODDIT_ID:
                {
                    int subgrodditID;
                    if (isSubgrodditID())
                    {
                        subgrodditID = parseSubgrodditID();
                        increasingSubgrodditID = (increasingSubgrodditID > subgrodditID ? increasingSubgrodditID : subgrodditID);
                        sprintf(subgroddit.subgrodit_id, "%s", wordToString(currentWord));
                    }

                    state = SUBGRODDIT_EXPECT_NAME;
                    break;
                }
            case SUBGRODDIT_EXPECT_NAME:
                {
                    Word name;
                    name.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        name.TabWord[i] = currentWord.TabWord[i];
                    }
                    sprintf(subgroddit.nama, "%s", wordToString(name));

                    LinkedListSubgrodit_pushBack(&globalListSubgroddit, subgroddit);
                    Trie_insert(&globalSubgrodditNameDictionary, subgroddit.nama);
    
                    state = SUBGRODDIT_EXPECT_SUBGRODDIT_ID;
                    break;
                }
        }
    }
}

void loadSocial(const char *folder) {
    Social_CSV_State state = SOCIAL_EXPECT_FOLLOWER_ID;
    char path[256];
    buildDataPath(path, folder, "social.csv");
    STARTWORD(path);
    if (EndWord) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalGraphSocial = GraphSocial_create();
    Social social;

    while (!EndWord) {
        ADVWORD();
        if (encryptionEnabled) {
            currentWord = decryptWord(currentWord);
        }
        switch (state)
        {
            case SOCIAL_EXPECT_FOLLOWER_ID:
                {
                    int followerID;
                    if (isUserID()) 
                    {
                        followerID = parseUserID();
                        increasingUserID = (increasingUserID > followerID ? increasingUserID : followerID);
                        sprintf(social.follower_id, "%s", wordToString(currentWord));
                    }

                    state = SOCIAL_EXPECT_FOLLOWING_ID;
                    break;
                }
            case SOCIAL_EXPECT_FOLLOWING_ID:
                {
                    int followingID;
                    if (isUserID())
                    {
                        followingID = parseUserID();
                        increasingUserID = (increasingUserID > followingID ? increasingUserID : followingID);
                        sprintf(social.following_id, "%s", wordToString(currentWord));
                        GraphSocial_addEdge(&globalGraphSocial, social);
                    }

                    state = SOCIAL_EXPECT_FOLLOWER_ID;
                    break;
                }
        }
    }
}

void loadSecurity(const char *folder) {
    Security_CSV_State state = SECURITY_EXPECT_NAME;
    char path[256];
    buildDataPath(path, folder, "security.csv");
    STARTWORD(path);
    if (EndWord) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    hashingEnabled = false;

    while (!EndWord) {
        ADVWORD();
        if (encryptionEnabled) {
            currentWord = decryptWord(currentWord);
        }
        switch (state)
        {
            case SECURITY_EXPECT_NAME:
                {
                    if (isSecurityHashing()) 
                    {
                        state = SECURITY_EXPECT_HASHING_ENABLED;
                    }
                    break;
                }
            case SECURITY_EXPECT_HASHING_ENABLED:
                {
                    hashingEnabled = parseInteger();
                    break;
                }
        }
    }
}

void loadBadwords(const char *folder) {
    char path[256];
    buildDataPath(path, folder, "abusive.csv");
    STARTWORD(path);
    if (EndWord) return;
    encryptionEnabled = isSecurityEncryption();
    if (encryptionEnabled) {
        while (currentChar != NEWLINE) ADV();
        ADV();
    }

    badwordDictionary = TrieAhoCorasick_create();

    while (!EOP) {
        currentWord.Length = 0;
        while (!EOP && currentChar != NEWLINE && currentChar != '\r')
        {
            if (currentWord.Length < MAX_WORD)
            {
                currentWord.TabWord[currentWord.Length++] = currentChar;
                ADV();
            } else 
                break;
        }
        while (!EOP && (currentChar == NEWLINE || currentChar == '\r')) ADV();
        
        TrieAhoCorasick_insert(&badwordDictionary, wordToString(currentWord));
    }
}

void initLoad()
{   
    printLoadBanner();
    
    boolean ok = false;
    
    char folderName[MAX_LENGTH + 1];
    while (!ok) {
        Style_setTextColor(YellowBright);
        printf("Masukkan nama folder yang hendak dimuat: ");
        Style_resetStyle();
        STARTWORD(NULL);
    
        if (currentChar != MARK) {
            printError("Masukan hanya boleh satu kata, ulang kembali inputnya!\n\n");
            return;
        }
    
        int idx = 0, i = 0;
        while (i < currentWord.Length) {
            if (currentWord.TabWord[i] == NEWLINE) {
                i++; continue;
            }
    
            folderName[idx++] = currentWord.TabWord[i++];
        }
        folderName[idx] = '\0';
    
        if (!isFolderExists(folderName)) {
            printError("Folder '");
            Style_setTextColor(CyanBright);
            printf("%s", folderName);
            Style_setTextColor(RedBright);
            printf("' tidak ditemukan di direktori data/\n");
            Style_resetStyle();
            printWarn("Pastikan folder tersebut ada dan berisi file CSV yang diperlukan.\n\n");
            continue;
        }
        ok = true;
        RESETWORD();
    }

    Style_setTextColor(YellowBright);
    printf("Loading data dari folder '");
    Style_setTextColor(CyanBright);
    printf("%s", folderName);
    Style_setTextColor(YellowBright);
    printf("'...\n\n");
    Style_resetStyle();

    freeExistingData();
    resetGlobalState();

    loadSecurity(folderName);
    loadUser(folderName);
    loadSubgroddit(folderName);
    loadPost(folderName);
    loadComment(folderName);
    loadVoting(folderName);
    loadSocial(folderName);
    loadBadwords(folderName);

    printSuccess("\nData berhasil dimuat dari folder '");
    Style_setTextColor(CyanBright);
    printf("%s", folderName);
    Style_setTextColor(GreenBright);
    printf("'!\n\n");
    Style_resetStyle();
}
