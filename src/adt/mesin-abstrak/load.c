#include <stdio.h>
#include "adt/mesin-abstrak/config.h"

void loadPost() {
    Post_CSV_State state = POST_EXPECT_POST_ID;
    STARTWORD("post.csv");
    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EOP) {
        switch (state) {
            case POST_EXPECT_POST_ID:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = POST_EXPECT_SUBGRODDIT_ID;
                break;
            case POST_EXPECT_SUBGRODDIT_ID:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = POST_EXPECT_AUTHOR_ID;
                break;
            case POST_EXPECT_AUTHOR_ID:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = POST_EXPECT_TITLE;
                break;
            case POST_EXPECT_TITLE:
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

                state = POST_EXPECT_CONTENT;
                break;
            case POST_EXPECT_CONTENT:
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

                state = POST_EXPECT_CREATED_AT;
                break;
            case POST_EXPECT_CREATED_AT:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = POST_EXPECT_UPVOTES;
                break;
            case POST_EXPECT_UPVOTES:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = POST_EXPECT_DOWNVOTES;
                break;
            case POST_EXPECT_DOWNVOTES:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = POST_EXPECT_POST_ID;
                break;
        }

        // debug
        for (int i = 0; i < currentWord.Length; i++) {
            printf("%c", currentWord.TabWord[i]);
        }
        printf("\n");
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
                // proses isinya (algo ntaran)

                state = USER_EXPECT_USERNAME;
                break;
            case USER_EXPECT_USERNAME:
                // proses isinya (algo ntaran)

                state = USER_EXPECT_PASSWORD;
                break;
            case USER_EXPECT_PASSWORD:
                // proses isinya (algo ntaran)

                state = USER_EXPECT_KARMA;
                break;
            case USER_EXPECT_KARMA:
                // proses isinya (algo ntaran)

                state = USER_EXPECT_CREATED_AT;
                break;
            case USER_EXPECT_CREATED_AT:
                // proses isinya (algo ntaran)

                state = USER_EXPECT_USER_ID;
                break;
        }

        // debug
        for (int i = 0; i < currentWord.Length; i++) {
            printf("%c", currentWord.TabWord[i]);
        }
        printf("\n");
    }
}

void loadVoting() {
    Voting_CSV_State state = VOTING_EXPECT_USER_ID;
    STARTWORD("voting.csv");
    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EOP) {
        ADVWORD();
        switch (state) 
        {
            case VOTING_EXPECT_USER_ID:
                // proses isinya (algo ntaran)

                state = VOTING_EXPECT_TARGET_TYPE;
                break;
            case VOTING_EXPECT_TARGET_TYPE:
                // proses isinya (algo ntaran)

                state = VOTING_EXPECT_TARGET_ID;
                break;
            case VOTING_EXPECT_TARGET_ID:
                // proses isinya (algo ntaran)

                state = VOTING_EXPECT_VOTE_TYPE;
                break;
            case VOTING_EXPECT_VOTE_TYPE:
                // proses isinya (algo ntaran)

                state = VOTING_EXPECT_USER_ID;
                break;
        }

        // debug
        for (int i = 0; i < currentWord.Length; i++) {
            printf("%c", currentWord.TabWord[i]);
        }
        printf("\n");
    }
}

void loadComment() {
    Comment_CSV_State state = COMMENT_EXPECT_COMMENT_ID;
    STARTWORD("comment.csv");    while (currentChar != NEWLINE) ADV();
    ADV();

    while (!EOP) {
        switch (state) {
            case COMMENT_EXPECT_COMMENT_ID:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = COMMENT_EXPECT_POST_ID;
                break;
            case COMMENT_EXPECT_POST_ID:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = COMMENT_EXPECT_AUTHOR_ID;
                break;
            case COMMENT_EXPECT_AUTHOR_ID:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = COMMENT_EXPECT_PARENT_COMMENT_ID;
                break;
            case COMMENT_EXPECT_PARENT_COMMENT_ID:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = COMMENT_EXPECT_CONTENT;
                break;
            case COMMENT_EXPECT_CONTENT:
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

                state = COMMENT_EXPECT_UPVOTES;
                break;
            case COMMENT_EXPECT_UPVOTES:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = COMMENT_EXPECT_DOWNVOTES;
                break;
            case COMMENT_EXPECT_DOWNVOTES:
                ADVWORD();
                // proses isinya (algo ntaran)

                state = COMMENT_EXPECT_COMMENT_ID;
                break;
        }

        // debug
        for (int i = 0; i < currentWord.Length; i++) {
            printf("%c", currentWord.TabWord[i]);
        }
        printf("\n");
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
                // proses isinya (algo ntaran)

                state = SUBGRODDIT_EXPECT_NAME;
                break;
            case SUBGRODDIT_EXPECT_NAME:
                // proses isinya (algo ntaran)

                state = SUBGRODDIT_EXPECT_SUBGRODDIT_ID;
                break;
        }

        // debug
        for (int i = 0; i < currentWord.Length; i++) {
            printf("%c", currentWord.TabWord[i]);
        }
        printf("\n");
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
                // proses isinya (algo ntaran)

                state = SOCIAL_EXPECT_FOLLOWING_ID;
                break;
            case SOCIAL_EXPECT_FOLLOWING_ID:
                // proses isinya (algo ntaran)

                state = SOCIAL_EXPECT_FOLLOWER_ID;
                break;
        }

        // debug
        for (int i = 0; i < currentWord.Length; i++) {
            printf("%c", currentWord.TabWord[i]);
        }
        printf("\n");
    }
}