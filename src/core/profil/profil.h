#ifndef PROFIL_H
#define PROFIL_H

#include <stdio.h>
#include "adt/linked-list/linked-list-user.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-social.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "adt/boolean.h"
#include "adt/mesin-abstrak/config.h"

void showProfile(LinkedListUser users);
void showPost(Post post);
void showList(LinkedListStr list);
void validasiProfil(LinkedListUser listUser, Word username);

#endif