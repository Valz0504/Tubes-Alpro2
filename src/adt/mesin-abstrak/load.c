#include <stdio.h>
// #include "config.h"
#include "adt/mesin-abstrak/config.h"

void loadPost() {
    Post_CSV_State state = POST_EXPECT_POST_ID;
    STARTWORD("post.csv");
    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EOP) {
        switch (state) {
            case POST_EXPECT_POST_ID:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int postID;
                    if (isPostID()) 
                    {
                        postID = parsePostID();
                    }
                    
                    // debug
                    printf("Post ID: %d\n", postID);
    
                    state = POST_EXPECT_SUBGRODDIT_ID;
                    break;
                }
            case POST_EXPECT_SUBGRODDIT_ID:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int subgrodditID;
                    if (isSubgrodditID())
                    {
                        subgrodditID = parseSubgrodditID();
                    }
    
                    // debug
                    printf("Subgroddit ID: %d\n", subgrodditID);
    
                    state = POST_EXPECT_AUTHOR_ID;
                    break;
                }
            case POST_EXPECT_AUTHOR_ID:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int authorID;
                    if (isUserID())
                    {
                        authorID = parseUserID();
                    }
    
                    // debug
                    printf("Author ID: %d\n", authorID);
    
                    state = POST_EXPECT_TITLE;
                    break;
                }
            case POST_EXPECT_TITLE:
                {
                    // title bisa jadi ada koma, handle proses isinya separate
                    // abaikan tanda petik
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
    
                    // proses isinya (algo ntaran)
                    Word title;
                    title.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        title.TabWord[i] = currentWord.TabWord[i];
                    }
    
                    // debug
                    printf("Title: ");
                    for (int i = 0; i < title.Length; i++) {
                        printf("%c", title.TabWord[i]);
                    }
                    printf("\n");
    
                    state = POST_EXPECT_CONTENT;
                    break;
                }
            case POST_EXPECT_CONTENT:
                {
                    // content bisa jadi ada koma, handle proses isinya separate
                    // abaikan tanda petik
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
    
                    // proses isinya (algo ntaran)
                    Word content;
                    content.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        content.TabWord[i] = currentWord.TabWord[i];
                    }
    
                    // debug
                    printf("Content: ");
                    for (int i = 0; i < content.Length; i++) {
                        printf("%c", content.TabWord[i]);
                    }
                    printf("\n");
    
                    state = POST_EXPECT_CREATED_AT;
                    break;
                }
            case POST_EXPECT_CREATED_AT:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    DateTime createdAt = parseCreatedAt();
    
                    // debug
                    printf("Date: %d/%d/%d\n", createdAt.day, createdAt.month, createdAt.year);
                    printf("Time: %d:%d:%d\n", createdAt.hour, createdAt.minute, createdAt.second);
    
                    state = POST_EXPECT_UPVOTES;
                    break;
                }
            case POST_EXPECT_UPVOTES:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int upVotes = parseInteger();
    
                    // debug
                    printf("Upvotes: %d\n", upVotes);
    
                    state = POST_EXPECT_DOWNVOTES;
                    break;
                }
            case POST_EXPECT_DOWNVOTES:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int downVotes = parseInteger();
    
                    // debug
                    printf("Downvotes: %d\n\n", downVotes);
    
                    state = POST_EXPECT_POST_ID;
                    break;
                }
        }
    }
}

void loadUser() {
    User_CSV_State state = USER_EXPECT_USER_ID;
    STARTWORD("user.csv");
    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EOP) {
        ADVWORD();
        switch (state) {
            case USER_EXPECT_USER_ID:
                {
                    // proses isinya (algo ntaran)
                    int userID;
                    if (isUserID()) 
                    {
                        userID = parseUserID();
                    }
                    
                    // debug
                    printf("User ID: %d\n", userID);

                    state = USER_EXPECT_USERNAME;
                    break;
                }
            case USER_EXPECT_USERNAME:
                {
                    // proses isinya (algo ntaran)
                    Word username;
                    username.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        username.TabWord[i] = currentWord.TabWord[i];
                    }

                    // debug
                    printf("Username: ");
                    for (int i = 0; i < username.Length; i++) {
                        printf("%c", username.TabWord[i]);
                    }
                    printf("\n");
    
                    state = USER_EXPECT_PASSWORD;
                    break;
                }
            case USER_EXPECT_PASSWORD:
                {
                    // proses isinya (algo ntaran)
                    Word password;
                    password.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        password.TabWord[i] = currentWord.TabWord[i];
                    }

                    // debug
                    printf("Password: ");
                    for (int i = 0; i < password.Length; i++) {
                        printf("%c", password.TabWord[i]);
                    }
                    printf("\n");
    
                    state = USER_EXPECT_KARMA;
                    break;
                }
            case USER_EXPECT_KARMA:
                {
                    // proses isinya (algo ntaran)
                    int karma = parseInteger();

                    // debug
                    printf("Karma: %d\n", karma);
    
                    state = USER_EXPECT_CREATED_AT;
                    break;
                }
            case USER_EXPECT_CREATED_AT:
                {
                    // proses isinya (algo ntaran)
                    DateTime createdAt = parseCreatedAt();

                    // debug
                    printf("Date: %d/%d/%d\n", createdAt.day, createdAt.month, createdAt.year);
                    printf("Time: %d:%d:%d\n\n", createdAt.hour, createdAt.minute, createdAt.second);
    
                    state = USER_EXPECT_USER_ID;
                    break;
                }
        }
    }
}

void loadVoting() {
    Voting_CSV_State state = VOTING_EXPECT_USER_ID;
    STARTWORD("voting.csv");
    while (currentChar != NEWLINE) ADV();
    ADV();

    boolean type = true;
    while (!EOP) {
        ADVWORD();
        switch (state) 
        {
            case VOTING_EXPECT_USER_ID:
                {
                    // proses isinya (algo ntaran)
                    int userID;
                    if (isUserID())
                    {
                        userID = parseUserID();
                    }

                    // debug
                    printf("User ID: %d\n", userID);
    
                    state = VOTING_EXPECT_TARGET_TYPE;
                    break;
                }
            case VOTING_EXPECT_TARGET_TYPE:
                {
                    // proses isinya (algo ntaran)
                    boolean targetType = true;
                    if (!isTargetPost())
                    {
                        targetType = false;
                        type = false;
                    }

                    // debug
                    printf("Target type: ");
                    if (targetType) printf("POST\n");
                    else printf("COMMENT\n");
    
                    state = VOTING_EXPECT_TARGET_ID;
                    break;
                }
            case VOTING_EXPECT_TARGET_ID:
                {
                    // proses isinya (algo ntaran)
                    int targetID;

                    if (type) {
                        targetID = parsePostID();
                        // proses target id nya

                        // debug 
                        printf("Post ID: %d\n", targetID);
    
                    } else {
                        targetID = parseInteger();
                        // proses target id nya

                        // debug
                        printf("Comment ID: %d\n", targetID);
    
                    }
    
                    state = VOTING_EXPECT_VOTE_TYPE;
                    break;
                }
            case VOTING_EXPECT_VOTE_TYPE:
                {
                    // proses isinya (algo ntaran)
                    boolean voteType = true;
                    if (!isUpVote())
                    {
                        voteType = false;
                    }
    
                    // proses votenya


                    // debug
                    printf("Vote type: ");
                    if (voteType) printf("UPVOTE\n\n");
                    else printf("DOWNVOTE\n\n");
                    
    
                    state = VOTING_EXPECT_USER_ID;
                    type = true;
                    break;
                }
        }
    }
}

void loadComment() {
    Comment_CSV_State state = COMMENT_EXPECT_COMMENT_ID;
    STARTWORD("comment.csv");    
    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EOP) {
        switch (state) {
            case COMMENT_EXPECT_COMMENT_ID:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int commentID = parseInteger();
                    
                    // debug
                    printf("Comment ID: %d\n", commentID);

                    state = COMMENT_EXPECT_POST_ID;
                    break;
                }
            case COMMENT_EXPECT_POST_ID:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int postID;
                    if (isPostID()) 
                    {
                        postID = parsePostID();
                    }

                    // debug
                    printf("Post ID: %d\n", postID);
    
                    state = COMMENT_EXPECT_AUTHOR_ID;
                    break;
                }
            case COMMENT_EXPECT_AUTHOR_ID:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int authorID;
                    if (isUserID())
                    {
                        authorID = parseUserID();
                    }

                    // debug
                    printf("Author ID: %d\n", authorID);
    
                    state = COMMENT_EXPECT_PARENT_COMMENT_ID;
                    break;
                }
            case COMMENT_EXPECT_PARENT_COMMENT_ID:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int parentCommentID = parseInteger();

                    // debug
                    printf("Parrent Comment ID: %d\n", parentCommentID);
    
                    state = COMMENT_EXPECT_CONTENT;
                    break;
                }
            case COMMENT_EXPECT_CONTENT:
                {
                    // content bisa jadi ada koma, handle proses isinya separate
                    // abaikan tanda petik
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
    
                    Word content;
                    content.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        content.TabWord[i] = currentWord.TabWord[i];
                    }
    
                    // proses isinya (algo ntaran)

                    // debug
                    printf("Content: ");
                    for (int i = 0; i < content.Length; i++) {
                        printf("%c", content.TabWord[i]);
                    }
                    printf("\n");
    
                    state = COMMENT_EXPECT_UPVOTES;
                    break;
                }
            case COMMENT_EXPECT_UPVOTES:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int upVotes = parseInteger();

                    // debug
                    printf("Upvotes: %d\n", upVotes);
    
                    state = COMMENT_EXPECT_DOWNVOTES;
                    break;
                }
            case COMMENT_EXPECT_DOWNVOTES:
                {
                    ADVWORD();
    
                    // proses isinya (algo ntaran)
                    int downVotes = parseInteger();

                    // debug
                    printf("Downvotes: %d\n\n", downVotes);
    
                    state = COMMENT_EXPECT_COMMENT_ID;
                    break;
                }
        }
    }
}

void loadSubgroddit() {
    Subgroddit_CSV_State state = SUBGRODDIT_EXPECT_SUBGRODDIT_ID;
    STARTWORD("subgroddit.csv");
    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EOP) {
        ADVWORD();
        switch (state) 
        {
            case SUBGRODDIT_EXPECT_SUBGRODDIT_ID:
                {
                    // proses isinya (algo ntaran)
                    int subgrodditID;
                    if (isSubgrodditID())
                    {
                        subgrodditID = parseSubgrodditID();
                    }
                    
                    // debug
                    printf("Subgroddit ID: %d\n", subgrodditID);

                    state = SUBGRODDIT_EXPECT_NAME;
                    break;
                }
            case SUBGRODDIT_EXPECT_NAME:
                {
                    // proses isinya (algo ntaran)
                    Word name;
                    name.Length = currentWord.Length;
                    for (int i = 0; i < currentWord.Length; i++) {
                        name.TabWord[i] = currentWord.TabWord[i];
                    }

                    // debug
                    printf("Subgroddit name: ");
                    for (int i = 0; i < name.Length; i++) {
                        printf("%c", name.TabWord[i]);
                    }
                    printf("\n\n");
    
                    state = SUBGRODDIT_EXPECT_SUBGRODDIT_ID;
                    break;
                }
        }
    }
}

void loadSocial() {
    Social_CSV_State state = SOCIAL_EXPECT_FOLLOWER_ID;
    STARTWORD("social.csv");
    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EndWord) {
        ADVWORD();
        switch (state)
        {
            case SOCIAL_EXPECT_FOLLOWER_ID:
                {
                    // proses isinya (algo ntaran)
                    int followerID;
                    if (isUserID()) 
                    {
                        followerID = parseUserID();
                    }
                    
                    // debug
                    printf("Follower ID: %d\n", followerID);

                    state = SOCIAL_EXPECT_FOLLOWING_ID;
                    break;
                }
            case SOCIAL_EXPECT_FOLLOWING_ID:
                {
                    // proses isinya (algo ntaran)
                    int followingID;
                    if (isUserID())
                    {
                        followingID = parseUserID();
                    }

                    // debug
                    printf("Following ID: %d\n\n", followingID);
    
                    state = SOCIAL_EXPECT_FOLLOWER_ID;
                    break;
                }
        }
    }
}
