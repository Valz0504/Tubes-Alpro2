#include "core/perintah/perintah.h"
#include "core/subgrodit/subgrodit.h"
#include "core/users/users.h"
#include "core/vote/vote-manager.h"
#include "core/comment/comment-manager.h"
#include "core/post/post.h"
#include "core/social/social.h"
#include "core/search/search.h"
#include "core/feed/feed.h"
#include "utils/style/style.h"

static void printError(const char *msg)
{
    Style_setTextColor(RedBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printUsageHint(const char *usage)
{
    Style_setTextColor(YellowBright);
    printf("Perintah tidak lengkap! Gunakan: %s;\n\n", usage);
    Style_resetStyle();
}

static void printInvalidFormat(const char *usage)
{
    Style_setTextColor(RedBright);
    printf("Perintah tidak valid! Gunakan: %s;\n", usage);
    Style_resetStyle();
    Style_setTextColor(CyanBright);
    printf("Ketik HELP; untuk lihat daftar perintah yang valid.\n\n");
    Style_resetStyle();
}

static void printUnknownCommand()
{
    Style_setTextColor(RedBright);
    printf("Perintah tidak valid! Ketik HELP; untuk lihat daftar perintah yang valid.\n\n");
    Style_resetStyle();
}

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
    if (isWordEqual(perintah, "VIEW_ALL_SUBGRODDIT")) return COMMAND_VIEW_ALL_SUBGRODDIT;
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
    if (isWordEqual(perintah, "HELP")) return COMMAND_HELP;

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
                    printInvalidFormat("REGISTER");
                } 
                break;
            }
        case COMMAND_LOGIN:
            {
                if (currentChar == MARK) {
                    loginUser(globalListUser);
                } else {
                    printInvalidFormat("LOGIN");
                } 
                break;
            }
        case COMMAND_LOGOUT:
            {
                if (currentChar == MARK) {
                    logoutUser();
                } else {
                    printInvalidFormat("LOGOUT");
                } 
                break;
            }
        case COMMAND_QUIT:
            {
                if (currentChar == MARK) {
                    system("clear");
                    Style_setTextColor(GreenBright);
                    printf("\nTerima kasih telah menggunakan aplikasi kami!\n\n");
                    Style_resetStyle();
                    quit();
                } else {
                    printInvalidFormat("QUIT");
                } 
                break;
            }
        case COMMAND_PROFILE:
            {   
                if (currentChar == MARK) {
                    printUsageHint("PROFILE <nama>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("PROFILE <nama>");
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
                    // printInfo("Masuk ke dalam post!\n\n");
                } else {
                    printInvalidFormat("POST");
                } 
                break;
            }
        case COMMAND_VIEWPOST:
            {
                if (currentChar == MARK) {
                    printUsageHint("VIEW_POST <post_id>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("VIEW_POST <post_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                // masuk ke prosedur view post
                runViewPost(currentWord);
                break;
            }
        case COMMAND_DELETE_POST:
            {
                if (currentChar == MARK) {
                    printUsageHint("DELETE_POST <post_id>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("DELETE_POST <post_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                runDeletePost(currentWord);
                break;
            }
        case COMMAND_CREATE_SUBGRODDIT:
            {
                if (currentChar == MARK) {
                    printUsageHint("CREATE_SUBGRODDIT <r/nama_subgroddit>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("CREATE_SUBGRODDIT <r/nama_subgroddit>");
                    break;
                }

                Word subgrodditName = currentWord;
                if (subgrodditName.Length <= 2) {
                    printError("Nama subgroddit tidak valid!\n\n");
                    break;
                } 
                if (subgrodditName.TabWord[0] != 'r' || subgrodditName.TabWord[1] != '/') {
                    printError("Nama subgroddit harus diawali dengan 'r/'!\n\n");
                    break;
                }

                // masuk ke prosedur create subgroddit
                runCreateSubgrodit(subgrodditName);
                break;
            }
        case COMMAND_VIEW_ALL_SUBGRODDIT:
            {
                if (currentChar == MARK) {
                    runViewAllSubgroddit();
                } else {    
                    printInvalidFormat("VIEW_ALL_SUBGRODDIT");
                }
                break;
            }
        case COMMAND_VIEW_SUBGRODDIT:
            {
                if (currentChar == MARK) {
                    printUsageHint("VIEW_SUBGRODDIT <r/nama_subgroddit> <HOT|NEW> <INCR|DECR>");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printUsageHint("VIEW_SUBGRODDIT <r/nama_subgroddit> <HOT|NEW> <INCR|DECR>"); 
                    break; 
                }
                Word subName = currentWord;
                
                if (subName.Length < 2 || subName.TabWord[0] != 'r' || subName.TabWord[1] != '/') {
                    printError("Nama subgroddit harus diawali dengan 'r/'!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printUsageHint("VIEW_SUBGRODDIT <r/nama_subgroddit> <HOT|NEW> <INCR|DECR>"); 
                    break; 
                }
                Word mode = currentWord;
                
                if (!isWordEqual(mode, "NEW") && !isWordEqual(mode, "HOT")) {
                    printError("Masukan mode tidak valid! (Gunakan HOT atau NEW)\n\n");
                    break;
                }

                ADVWORD();
                Word order = currentWord;                

                if (!isWordEqual(order, "INCR") && !isWordEqual(order, "DECR")) {
                    printError("Masukan order tidak valid! (Gunakan INCR atau DECR)\n\n");
                    break;
                }

                runViewSubgrodit(subName, mode, order);
                
                break;
            }
        case COMMAND_COMMENT:
            {
                if (currentChar == MARK) {
                    printUsageHint("COMMENT <post_id> <parent_comment_id/-1>");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printUsageHint("COMMENT <post_id> <parent_comment_id/-1>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("COMMENT <post_id> <parent_comment_id/-1>");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printError("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }
                
                int commentID = parseInteger();

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }

                commentOnPost(activeUserId, wordToString(postID),
                            "", commentID, &globalListPost);
                break;
            }

        case COMMAND_DELETE_COMMENT:
            {
                if (currentChar == MARK) {
                    printUsageHint("DELETE_COMMENT <post_id> <comment_id>");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printUsageHint("DELETE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("DELETE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printError("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }

                // masuk ke prosedur delete comment
                deleteComment(wordToString(postID), commentID, activeUserId, &globalListPost, &globalListUser, &globalListVoting);
                break;
            }
        case COMMAND_UPVOTE_POST:
            {
                if (currentChar == MARK) {
                    printUsageHint("UPVOTE_POST <post_id>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("UPVOTE_POST <post_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }
                
                // masuk ke prosedur upvote post
                upvotePost(&globalListVoting, changeStringUserToInteger(activeUserId), wordToString(currentWord), &globalListUser, &globalListPost);                
                break;
            }
        case COMMAND_DOWNVOTE_POST:
            {
                if (currentChar == MARK) {
                    printUsageHint("DOWNVOTE_POST <post_id>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("DOWNVOTE_POST <post_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }

                // masuk ke prosedur downvote post
                downvotePost(&globalListVoting, changeStringUserToInteger(activeUserId), wordToString(currentWord), &globalListUser, &globalListPost);
                break;
            }
        case COMMAND_UNDOVOTE_POST:
            {
                if (currentChar == MARK) {
                    printUsageHint("UNDO_VOTE_POST <post_id>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("UNDO_VOTE_POST <post_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }

                // masuk ke prosedur undovote post
                undovotePost(&globalListVoting, changeStringUserToInteger(activeUserId), wordToString(currentWord), &globalListUser, &globalListPost);
                break;
            }
        case COMMAND_UPVOTE_COMMENT:
            {
                if (currentChar == MARK) {
                    printUsageHint("UPVOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printUsageHint("UPVOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan id bukan sebuah integer!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("UPVOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printError("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }

                // masuk ke prosedur upvote comment
                upvoteComment(&globalListVoting, changeStringUserToInteger(activeUserId), commentID, wordToString(postID), &globalListUser, &globalListPost);
                break;
            }
        case COMMAND_DOWNVOTE_COMMENT:
            {
                if (currentChar == MARK) {
                    printUsageHint("DOWNVOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printUsageHint("DOWNVOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("DOWNVOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printError("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }

                // masuk ke prosedur downvote comment
                downvoteComment(&globalListVoting, changeStringUserToInteger(activeUserId), commentID, wordToString(postID), &globalListUser, &globalListPost);
                break;
            }
        case COMMAND_UNDOVOTE_COMMENT:
            {
                if (currentChar == MARK) {
                    printUsageHint("UNDO_VOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                ADVWORD();
                if (currentChar == MARK) {
                    printUsageHint("UNDO_VOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isPostID()) {
                    printError("Masukan post id tidak valid!\n\n");
                    break;
                }

                Word postID = currentWord;

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("UNDO_VOTE_COMMENT <post_id> <comment_id>");
                    break;
                }

                if (!isStringInteger(currentWord)) {
                    printError("Masukan comment id bukan sebuah integer!\n\n");
                    break;
                }

                int commentID = parseInteger();

                if (strIsEmpty(activeUserId)) {
                    Style_setTextColor(RedBright);
                    printf("Anda belum login. Silakan login terlebih dahulu.\n");
                    Style_resetStyle();
                    break;
                }

                // masuk ke prosedur undovote comment
                undovoteComment(&globalListVoting, changeStringUserToInteger(activeUserId), commentID, wordToString(postID), &globalListUser, &globalListPost);
                break;
            }
        case COMMAND_FOLLOW:
            {   
                if (currentChar == MARK) {
                    printUsageHint("FOLLOW <nama>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("FOLLOW <nama>");
                    break;
                }

                Word name = currentWord;
                follow(wordToString(name));

                break;
            }
        case COMMAND_UNFOLLOW:
            {   
                if (currentChar == MARK) {
                    printUsageHint("UNFOLLOW <nama>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("UNFOLLOW <nama>");
                    break;
                }
                
                Word name = currentWord;
                unfollow(wordToString(name));
                break;
            }
        case COMMAND_FOLLOWERS:
            {   
                if (currentChar == MARK) {
                    printUsageHint("FOLLOWERS <nama>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("FOLLOWERS <nama>");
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
                    printUsageHint("FOLLOWING <nama>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("FOLLOWING <nama>");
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
                    printInvalidFormat("FRIEND_RECOMMENDATION");
                }
                break;
            }
        case COMMAND_SHOW_FEED:
            {   
                if (currentChar == MARK) {
                    printUsageHint("SHOW_FEED <LATEST|NEWEST> <limit>");
                    break;
                }

                ADVWORD();

                Word order = currentWord;
                if (currentChar == MARK) {
                    printUsageHint("SHOW_FEED <LATEST|NEWEST> <limit>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("SHOW_FEED <LATEST|NEWEST> <limit>");
                    break;
                }

                int limit = atoi(wordToString(currentWord));

                showFeed(wordToString(order), limit);
                break;
            }
        case COMMAND_SEARCH_USER:
            {
                if (currentChar == MARK) {
                    printUsageHint("SEARCH_USER <keyword>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("SEARCH_USER <keyword>");
                    break;
                }

                Word name = currentWord;
                searchUser(wordToString(name));

                break;
            }
        case COMMAND_SEARCH_POST:
            {
                if (currentChar == MARK) {
                    printUsageHint("SEARCH_POST <keyword>");
                    break;
                }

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
                    IgnoreBlanks();
                    ADV();
                } 
                else {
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
                }

                Word name = currentWord;
                searchPost(wordToString(name));
                
                break;
            }
        case COMMAND_SEARCH_SUBGRODDIT:
            {
                if (currentChar == MARK) {
                    printUsageHint("SEARCH_SUBGRODDIT <keyword>");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printInvalidFormat("SEARCH_SUBGRODDIT <keyword>");
                    break;
                }

                Word name = currentWord;
                searchSubgroddit(wordToString(name));

                break;
            }
        case COMMAND_SAVE:
            {
                if (currentChar == MARK) {
                    initSave();

                } else {
                    printInvalidFormat("SAVE");
                } 
                break;
            }
        case COMMAND_LOAD:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur load
                    initLoad();

                } else {
                    printInvalidFormat("LOAD");
                } 
                break;
            }
        case COMMAND_HELP:
            {
                if (currentChar == MARK) {
                    help();
                } else {
                    printInvalidFormat("HELP");
                }
                break;
            }
        case COMMAND_INVALID:
            {
                printUnknownCommand();
                break;
            }
    }
    RESETWORD();
}
