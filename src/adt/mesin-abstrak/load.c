#include <stdio.h>
#include "adt/mesin-abstrak/config.h"
#include "utils/string/string.h"
#include "utils/encrypt/encrypt616.h"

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

int increasingUserID = 0;
int increasingPostID = 0;
int increasingSubgrodditID = 0;
int increasingCommentID = 0;
char activeUserId[MAX_ID];
char badwordDictionary[MAX_LENGTH][MAX_LENGTH];
int badwordCount = 0;

boolean hashingEnabled = false;
boolean encryptionEnabled = false;

void loadPost(const char *folder) {
    Post_CSV_State state = POST_EXPECT_POST_ID;
    char path[256];
    buildDataPath(path, folder, "post.csv");
    STARTWORD(path);
    if (EOP) return;
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListPost = LinkedListPost_create();
    Post post;

    while (!EOP) {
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
                    
                    // debug
                    printf("Post ID: %s\n", post.post_id);
    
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
    
                    // debug
                    printf("Subgroddit ID: %s\n", post.subgrodit_id);
    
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
    
                    // debug
                    printf("Author ID: %s\n", post.author_id);
    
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

                    // debug
                    printf("Title: %s\n", post.title);
    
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
    
                    // debug
                    printf("Post content: %s\n", post.content);
    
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
    
                    // debug
                    printf("Date: %d/%d/%d\n", post.created_at.day, post.created_at.month, post.created_at.year);
                    printf("Time: %d:%d:%d\n", post.created_at.hour, post.created_at.minute, post.created_at.second);
    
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
    
                    // debug
                    printf("Upvotes: %d\n", post.upvotes);
    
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

                    // debug
                    printf("Downvotes: %d\n\n", post.downvotes);

                    post.comments = TreeComment_create(createComment(-1, post.post_id, post.author_id, -1, "ROOT"));

                    LinkedListPost_pushBack(&globalListPost, post);
                    printf("POST: [%s]\n", post.post_id);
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
    if (EOP) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListUser = LinkedListUser_create();
    User user;

    while (!EOP) {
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
                    
                    // debug
                    printf("User ID: %s\n", user.user_id);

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

                    // debug
                    printf("Username: %s\n", user.username);
    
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

                    // debug
                    printf("Password: %s\n", user.password);
    
                    state = USER_EXPECT_KARMA;
                    break;
                }
            case USER_EXPECT_KARMA:
                {
                    int karma = parseInteger();
                    user.karma = karma;

                    // debug
                    printf("Karma: %d\n", user.karma);
    
                    state = USER_EXPECT_CREATED_AT;
                    break;
                }
            case USER_EXPECT_CREATED_AT:
                {
                    printf("DATETIME: ");
                    for (int i = 0; i < currentWord.Length; i++)
                    {
                        printf("%c", currentWord.TabWord[i]);
                    }
                    printf("\n");
                    
                    DateTime createdAt = parseCreatedAt();
                    user.created_at = createdAt;
                    
                    // debug
                    printf("Date: %d/%d/%d\n", user.created_at.day, user.created_at.month, user.created_at.year);
                    printf("Time: %d:%d:%d\n\n", user.created_at.hour, user.created_at.minute, user.created_at.second);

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
    if (EOP) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListVoting = LinkedListVoting_create();
    Voting vote;

    boolean type = true;
    while (!EOP) {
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

                    // debug
                    printf("User ID: %s\n", vote.user_id);
    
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

                    // debug
                    printf("Target Type: %s\n", vote.target_type);
    
                    state = VOTING_EXPECT_TARGET_ID;
                    break;
                }
            case VOTING_EXPECT_TARGET_ID:
                {
                    if (type) {
                        int targetID = parsePostID();
                        increasingPostID = (increasingPostID > targetID ? increasingPostID : targetID);
                        sprintf(vote.target_id.post_id, "%s", wordToString(currentWord));

                        // debug 
                        printf("Target Post ID: %s\n", vote.target_id.post_id);
    
                    } else {
                        int targetID = parseInteger();
                        increasingCommentID = (increasingCommentID > targetID ? increasingCommentID : targetID);
                        vote.target_id.comment_id = targetID;

                        // debug
                        printf("Target Comment ID: %d\n", vote.target_id.comment_id);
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

                    // debug
                    printf("Vote Type: %s\n\n", vote.vote_type);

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
    if (EOP) return;    
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListTreeComment = LinkedListTreeComment_create();
    Comment comment;

    while (!EOP) {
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
                    
                    // debug
                    printf("Comment ID: %d\n", comment.comment_id);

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

                    // debug
                    printf("Post ID: %s\n", comment.post_id);
    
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

                    // debug
                    printf("Author ID: %s\n", comment.author_id);
    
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

                    // debug
                    printf("Parent comment ID: %d\n", comment.parent_comment_id);
    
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

                    // debug
                    printf("Content: %s\n", comment.content);
    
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

                    // debug
                    printf("Upvotes: %d\n", comment.upvotes);
    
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

                    // debug
                    printf("Downvotes: %d\n\n", comment.downvotes);
                    Post* postPtr = LinkedListPost_findPointerById(globalListPost, comment.post_id);
                    for (LinkedListPostNode* node = globalListPost.front; node != NULL; node = node->next) {
                        printf("POST: [%s]\n", node->value.post_id);
                    }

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

                        LinkedListTreeComment_pushBack(postPtr->comments.children, *treeComment);
                    }
                    else
                    {
                        TreeComment *parent =
                            TreeComment_findTreeById(&postPtr->comments, comment.parent_comment_id);

                        if (parent == NULL)
                        {
                            printf("[WARN] Parent comment %d untuk post %s tidak ditemukan. Comment di-skip.\n",
                                comment.parent_comment_id,
                                comment.post_id);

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
    if (EOP) return;
    encryptionEnabled = isSecurityEncryption();
    while (currentChar != NEWLINE) ADV();
    ADV();

    globalListSubgroddit = LinkedListSubgrodit_create();
    Subgrodit subgroddit;

    while (!EOP) {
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
                    
                    // debug
                    printf("Subgroddit ID: %s\n", subgroddit.subgrodit_id);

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

                    // debug
                    printf("Name: %s\n\n", subgroddit.nama);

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
    if (EOP) return;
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
                    
                    // debug
                    printf("Follower ID: %s\n", social.follower_id);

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

                    // debug
                    printf("Following ID: %s\n", social.following_id);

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
    if (EOP) return;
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

void loadBadwords() {
    char path[] = "data/abusive.csv";
    STARTWORD(path);

    badwordCount = 0;
    for (int i = 0; i < 100; i++) {
        badwordDictionary[i][0] = '\0';
    }

    if (EOP || EndWord) {
        return;
    }

    ADVWORD();

    while (!EndWord && !EOP) {
        if (currentWord.Length == 0) {
            ADVWORD();
            continue;
        }

        if (badwordCount >= MAX_LENGTH) {
            printf("adword dictionary capacity reached, remaining entries skipped.\n");
            break;
        }

        int limit = currentWord.Length;
        if (limit > MAX_LENGTH - 1) {
            limit = MAX_LENGTH - 1;
        }

        strNCopy(badwordDictionary[badwordCount], wordToString(currentWord), limit);
        badwordDictionary[badwordCount][limit] = '\0';
        badwordCount++;

        ADVWORD();
    }
}

void initLoad()
{   
    printf("Masukkan nama folder yang hendak dimuat: ");

    STARTWORD(NULL);

    if (currentChar != MARK) {
        printf("Masukan hanya boleh satu kata, ulang kembali inputnya!\n\n");
        return;
    }

    char folderName[MAX_LENGTH + 1];
    int idx = 0, i = 0;
    while (i < currentWord.Length) {
        if (currentWord.TabWord[i] == NEWLINE) {
            i++; continue;
        }

        folderName[idx++] = currentWord.TabWord[i++];
    }

    if (!isFolderExists(folderName)) {
        printf("Folder '%s' tidak ditemukan di direktori data/\n", folderName);
        printf("Pastikan folder tersebut ada dan berisi file CSV yang diperlukan.\n\n");
        return;
    }

    printf("Loading data dari folder '%s'...\n\n", folderName);

    loadBadwords();
    loadSecurity(folderName);
    loadUser(folderName);
    loadSubgroddit(folderName);
    loadPost(folderName);
    loadComment(folderName);
    loadVoting(folderName);
    loadSocial(folderName);

    printf("\nData berhasil dimuat dari folder '%s'!\n\n", folderName);
}
