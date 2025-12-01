#ifndef PROFIL_H
#define PROFIL_H

#include <stdio.h>
#include "adt/linked-list/linked-list-user.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/mesin-abstrak/mesinkata.h"
#include "adt/boolean.h"
#include "adt/mesin-abstrak/config.h"

void showProfile(LinkedListUser users);
void showPost(Post post);
void validasiProfil(LinkedListUser listUser, Word username);

#endif