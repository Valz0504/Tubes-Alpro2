#include "core/perintah/perintah.h"
#include "core/subgrodit/subgrodit.h"
#include "core/users/users.h"
#include "core/vote/vote-manager.h"
#include "core/comment/comment-manager.h"
#include "core/post/post.h"
#include "core/social/social.h"
#include "core/search/search.h"
#include "core/feed/feed.h"

Command_State findState(Word perintah) {
    if (isWordEqual(perintah, "REGISTER")) return COMMAND_REGISTER;
    if (isWordEqual(perintah, "LOGIN")) return COMMAND_LOGIN;
    if (isWordEqual(perintah, "LOGOUT")) return COMMAND_LOGOUT;
    if (isWordEqual(perintah, "QUIT")) return COMMAND_QUIT;
    if (isWordEqual(perintah, "POST")) return COMMAND_POST;
    if (isWordEqual(perintah, "PROFILE")) return COMMAND_PROFILE;
    if (isWordEqual(perintah, "VIEW_POST")) return COMMAND_VIEWPOST;
    if (isWordEqual(perintah, "DELETE_POST")) return COMMAND_DELETE_POST;
    if (isWordEqual(perintah, "CREATE_SUBGRODDIT")) return COMMAND_CREATE_SUBGRODDIT;
    if (isWordEqual(perintah, "VIEW_SUBGRODDIT")) return COMMAND_VIEW_SUBGRODDIT;
    if (isWordEqual(perintah, "COMMENT")) return COMMAND_COMMENT;
    if (isWordEqual(perintah, "DELETE_COMMENT")) return COMMAND_DELETE_COMMENT;
    if (isWordEqual(perintah, "UPVOTE_POST")) return COMMAND_UPVOTE_POST;
    if (isWordEqual(perintah, "DOWNVOTE_POST")) return COMMAND_DOWNVOTE_POST;
    if (isWordEqual(perintah, "UNDO_VOTE_POST")) return COMMAND_UNDOVOTE_POST;
    if (isWordEqual(perintah, "UPVOTE_COMMENT")) return COMMAND_UPVOTE_COMMENT;
    if (isWordEqual(perintah, "DOWNVOTE_COMMENT")) return COMMAND_DOWNVOTE_COMMENT;
    if (isWordEqual(perintah, "UNDO_VOTE_COMMENT")) return COMMAND_UNDOVOTE_COMMENT;
    if (isWordEqual(perintah, "FOLLOW")) return COMMAND_FOLLOW;
    if (isWordEqual(perintah, "UNFOLLOW")) return COMMAND_UNFOLLOW;
    if (isWordEqual(perintah, "FOLLOWERS")) return COMMAND_FOLLOWERS;
    if (isWordEqual(perintah, "FOLLOWING")) return COMMAND_FOLLOWING;
    if (isWordEqual(perintah, "FRIEND_RECOMMENDATION")) return COMMAND_FRIEND_RECOMMENDATION;
    if (isWordEqual(perintah, "SHOW_FEED")) return COMMAND_SHOW_FEED;
    if (isWordEqual(perintah, "SEARCH_USER")) return COMMAND_SEARCH_USER;
    if (isWordEqual(perintah, "SEARCH_POST")) return COMMAND_SEARCH_POST;
    if (isWordEqual(perintah, "SEARCH_SUBGRODDIT")) return COMMAND_SEARCH_SUBGRODDIT;
    if (isWordEqual(perintah, "SAVE")) return COMMAND_SAVE;
    if (isWordEqual(perintah, "LOAD")) return COMMAND_LOAD;

    return COMMAND_INVALID;
}

void inputCommand() {
    STARTWORD(NULL);

    Command_State commandState = findState(currentWord);

    switch (commandState)
    {
        case COMMAND_REGISTER:
            {
                if (currentChar == MARK) {
                    registerUser(&globalListUser);
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_LOGIN:
            {
                if (currentChar == MARK) {
                    loginUser(globalListUser);
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_LOGOUT:
            {
                if (currentChar == MARK) {
                    logoutUser();
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_QUIT:
            {
                if (currentChar == MARK) {
                    system("clear");
                    printf("\nTerima kasih telah menggunakan aplikasi kami!\n\n");
                    quit();
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_PROFILE:
            {   
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                // Word name = currentWord;
                validasiProfil(globalListUser, currentWord);
                
                break;
            }
        case COMMAND_POST:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur post
                    runPost();
                    // debug
                    printf("Masuk ke dalam post!\n\n");
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_VIEWPOST:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                // int postID = parsePostID();
                // masuk ke prosedur view post
                runViewPost(currentWord);

                // debug
                // printf("Masuk ke view post!\n\n");
                break;
            }
        case COMMAND_DELETE_POST:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                // int postID = parsePostID();
                // masuk ke prosedur delete post
                runDeletePost(currentWord);

                // debug
                printf("Masuk ke delete post!\n\n");
                break;
            }
        case COMMAND_CREATE_SUBGRODDIT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                Word subgrodditName = currentWord;
                if (subgrodditName.Length < 2) {
                    printf("Nama subgroddit tidak valid!\n\n");
                    break;
                } 
                if (subgrodditName.TabWord[0] != 'r' || subgrodditName.TabWord[1] != '/') {
                    printf("Nama subgroddit harus diawali dengan 'r/'!\n\n");
                    break;
                }

                // masuk ke prosedur create subgroddit
                runCreateSubgrodit(subgrodditName);

                // debug
                // printf("Masuk ke create subgroddit!\n\n");
                break;
            }
        case COMMAND_VIEW_SUBGRODDIT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n"); 
                    break; 
                }
                Word subName = currentWord;
                
                if (subName.Length < 2 || subName.TabWord[0] != 'r' || subName.TabWord[1] != '/') {
                    printf("Nama subgroddit harus diawali dengan 'r/'!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n"); 
                    break; 
                }
                Word mode = currentWord;
                
                if (!isWordEqual(mode, "NEW") && !isWordEqual(mode, "HOT")) {
                    printf("Masukan mode tidak valid! (Gunakan HOT atau NEW)\n\n");
                    break;
                }

                ADVWORD();
                Word order = currentWord;                

                if (!isWordEqual(order, "INCR") && !isWordEqual(order, "DECR")) {
                    printf("Masukan order tidak valid! (Gunakan INCR atau DECR)\n\n");
                    break;
                }

                runViewSubgrodit(subName, mode, order);
                
                break;
            }
        case COMMAND_COMMENT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printf("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }
                
                int commentID = parseInteger();

                int c;
                while ((c = getchar()) != '\n' && c != EOF) {}

                char commentContent[MAX_CONTENT_LENGTH];
                printf("Masukkan komentar: ");
                if (fgets(commentContent, MAX_CONTENT_LENGTH, stdin) == NULL) {
                    printf("Komentar gagal dibaca!\n\n");
                    break;
                }

                size_t len = strLength(commentContent);

                if (len > 0 && commentContent[len - 1] == '\n') {
                    commentContent[len - 1] = '\0';
                    len--;
                }

                while (len > 0 && commentContent[len - 1] == ';') {
                    commentContent[len - 1] = '\0';
                    len--;
                }

                commentOnPost(activeUserId, wordToString(postID),
                            commentContent, commentID, &globalListPost);

                printf("Masuk ke comment!\n\n");
                currentChar = ";";
                break;
            }

        case COMMAND_DELETE_COMMENT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printf("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();
                // masuk ke prosedur delete comment
                deleteComment(wordToString(postID), commentID, activeUserId, &globalListPost);
                // debug
                printf("Masuk ke delete comment!\n\n");
                break;
            }
        case COMMAND_UPVOTE_POST:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                // masuk ke prosedur upvote post
                upvotePost(&globalListVoting, changeStringUserToInteger(activeUserId), wordToString(currentWord), &globalListUser, &globalListPost);                

                // debug
                printf("Masuk ke upvote post!\n\n");
                break;
            }
        case COMMAND_DOWNVOTE_POST:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                // masuk ke prosedur downvote post
                downvotePost(&globalListVoting, changeStringUserToInteger(activeUserId), wordToString(currentWord), &globalListUser, &globalListPost);

                // debug
                printf("Masuk ke downvote post!\n\n");
                break;
            }
        case COMMAND_UNDOVOTE_POST:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                // masuk ke prosedur undovote post
                undovotePost(&globalListVoting, changeStringUserToInteger(activeUserId), wordToString(currentWord), &globalListUser, &globalListPost);

                // debug
                printf("Masuk ke undovote post!\n\n");
                break;
            }
        case COMMAND_UPVOTE_COMMENT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan id bukan sebuah integer!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printf("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();

                // masuk ke prosedur upvote comment
                upvoteComment(&globalListVoting, changeStringUserToInteger(activeUserId), commentID, wordToString(postID), &globalListUser, &globalListPost);

                // debug
                printf("Masuk ke upvote comment!\n\n");
                break;
            }
        case COMMAND_DOWNVOTE_COMMENT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printf("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();

                // masuk ke prosedur downvote comment
                downvoteComment(&globalListVoting, changeStringUserToInteger(activeUserId), commentID, wordToString(postID), &globalListUser, &globalListPost);

                // debug
                printf("Masuk ke downvote comment!\n\n");
                break;
            }
        case COMMAND_UNDOVOTE_COMMENT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                if (!isPostID()) {
                    printf("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printf("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();

                // masuk ke prosedur undovote comment
                undovoteComment(&globalListVoting, changeStringUserToInteger(activeUserId), commentID, wordToString(postID), &globalListUser, &globalListPost);

                // debug
                printf("Masuk ke undovote comment!\n\n");
                break;
            }
        case COMMAND_FOLLOW:
            {   
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                Word name = currentWord;
                follow(wordToString(name));

                break;
            }
        case COMMAND_UNFOLLOW:
            {   
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }
                
                Word name = currentWord;
                unfollow(wordToString(name));
                break;
            }
        case COMMAND_FOLLOWERS:
            {   
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                // Kalo belum login
                // if (strIsEmpty(activeUserId)) {
                //     printf("Anda belum login. Silakan login terlebih dahulu.\n");
                //     break;
                // }
                
                Word name = currentWord;
                followers(wordToString(name));
                break;
            }
        case COMMAND_FOLLOWING:
            {   
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                Word name = currentWord;
                following(wordToString(name));
                break;
            }
        case COMMAND_FRIEND_RECOMMENDATION:
            {
                if (currentChar == MARK) {
                    friendRecommendation();
                } else {
                    printf("Perintah tidak valid!\n\n");
                }
                break;
            }
        case COMMAND_SHOW_FEED:
            {   
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();

                Word order = currentWord;
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                int limit = atoi(wordToString(currentWord));

                showFeed(wordToString(order), limit);
                break;
            }
        case COMMAND_SEARCH_USER:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                Word name = currentWord;
                searchUser(wordToString(name));

                break;
            }
        case COMMAND_SEARCH_POST:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                Word name = currentWord;
                searchPost(wordToString(name));
                
                break;
            }
        case COMMAND_SEARCH_SUBGRODDIT:
            {
                if (currentChar == MARK) {
                    printf("Perintah tidak lengkap!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                Word name = currentWord;
                searchSubgroddit(wordToString(name));

                break;
            }
        case COMMAND_SAVE:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur save

                    // debug
                    printf("Masuk ke dalam save!\n\n");
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_LOAD:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur load
                    initLoad();

                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_INVALID:
            {
                printf("Perintah tidak valid sama sekali!\n\n");
                break;
            }
    }
    RESETWORD();
}
