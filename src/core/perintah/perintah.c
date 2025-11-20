#include "perintah.h"

Command_State findState(Word perintah) {
    if (isWordEqual(perintah, "REGISTER")) return COMMAND_REGISTER;
    if (isWordEqual(perintah, "LOGIN")) return COMMAND_LOGIN;
    if (isWordEqual(perintah, "LOGOUT")) return COMMAND_LOGOUT;
    if (isWordEqual(perintah, "QUIT")) return COMMAND_QUIT;
    if (isWordEqual(perintah, "POST")) return COMMAND_POST;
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
                    // masuk ke prosedur register

                    // debug
                    printf("Masuk ke dalam register!\n\n");
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_LOGIN:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur login

                    // debug
                    printf("Masuk ke dalam login!\n\n");
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_LOGOUT:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur logout

                    // debug
                    printf("Masuk ke dalam logout!\n\n");
                } else {
                    printf("Perintah tidak valid!\n\n");
                } 
                break;
            }
        case COMMAND_QUIT:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur quit

                    // debug
                    printf("Masuk ke dalam quit!\n\n");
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

                Word name = currentWord;
                // masuk ke prosedur profile

                // debug
                printf("Masuk ke profile!\n\n");
                break;
            }
        case COMMAND_POST:
            {
                if (currentChar == MARK) {
                    // masuk ke prosedur post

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

                int postID = parsePostID();
                // masuk ke prosedur view post

                // debug
                printf("Masuk ke view post!\n\n");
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

                int postID = parsePostID();
                // masuk ke prosedur delete post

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

                // debug
                printf("Masuk ke create subgroddit!\n\n");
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

                Word subgrodditName = currentWord;
                if (subgrodditName.Length < 2) {
                    printf("Nama subgroddit tidak valid!\n\n");
                    break;
                } 
                if (subgrodditName.TabWord[0] != 'r' || subgrodditName.TabWord[1] != '/') {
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
                    printf("Masukan mode tidak valid!\n\n");
                    break;
                }

                ADVWORD();
                if (currentChar != MARK) {
                    printf("Perintah tidak valid!\n\n");
                    break;
                }

                Word order = currentWord;
                if (!isWordEqual(order, "INCR") && !isWordEqual(order, "DECR")) {
                    printf("Masukan order tidak valid!\n\n");
                    break;
                }

                // masuk ke prosedur view subgroddit

                // debug
                printf("Masuk ke view subgroddit!\n\n");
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

                int postID = parsePostID();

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

                // masuk ke prosedur comment

                // debug
                printf("Masuk ke comment!\n\n");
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

                int postID = parsePostID();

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

                int postID = parsePostID();
                // masuk ke prosedur upvote post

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

                int postID = parsePostID();
                // masuk ke prosedur downvote post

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

                int postID = parsePostID();
                // masuk ke prosedur undovote post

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

                int postID = parsePostID();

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

                int postID = parsePostID();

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

                int postID = parsePostID();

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
                // masuk ke prosedur follow

                // debug
                printf("Masuk ke follow!\n\n");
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
                // masuk ke prosedur unfollow

                // debug
                printf("Masuk ke unfollow!\n\n");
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

                Word name = currentWord;
                // masuk ke prosedur followers

                // debug
                printf("Masuk ke followers!\n\n");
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
                // masuk ke prosedur following

                // debug
                printf("Masuk ke following!\n\n");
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

                    // debug
                    printf("Masuk ke dalam load!\n\n");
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
