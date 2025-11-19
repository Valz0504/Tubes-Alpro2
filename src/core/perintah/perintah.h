/* File: perintah.h */

#ifndef __PERINTAH_H__
#define __PERINTAH_H__

// #include "../../adt/mesin-abstrak/config.h"
#include "adt/mesin-abstrak/config.h"
#include "core/users/users.h"
#include "core/profil/profil.h"

typedef enum {
    COMMAND_REGISTER,
    COMMAND_LOGIN,
    COMMAND_LOGOUT,
    COMMAND_QUIT,
    COMMAND_PROFILE,
    COMMAND_POST,
    COMMAND_VIEWPOST,
    COMMAND_DELETE_POST,
    COMMAND_CREATE_SUBGRODDIT,
    COMMAND_VIEW_SUBGRODDIT,
    COMMAND_COMMENT,
    COMMAND_DELETE_COMMENT,
    COMMAND_UPVOTE_POST,
    COMMAND_DOWNVOTE_POST,
    COMMAND_UNDOVOTE_POST,
    COMMAND_UPVOTE_COMMENT,
    COMMAND_DOWNVOTE_COMMENT,
    COMMAND_UNDOVOTE_COMMENT,
    COMMAND_FOLLOW,
    COMMAND_UNFOLLOW,
    COMMAND_FOLLOWERS,
    COMMAND_FOLLOWING,
    COMMAND_SAVE,
    COMMAND_LOAD,
    COMMAND_INVALID
} Command_State;

LinkedListUser listUserGlobal;

Command_State findState(Word perintah);

void inputCommand();

#endif