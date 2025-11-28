#include "core/users/users.h"

// Define global variables
Word username;
Word password;

void registerUser(LinkedListUser* listUser) {
    User user;
    char username[MAX_LENGTH + 1], password[MAX_PASSWORD + 1];
    DateTime dateTime;
    printf("======== REGISTER ========\n");
    printf("Masukan username:\n");
    STARTWORD(NULL);
    if (currentChar == MARK){
        if (LinkedListUser_findIndexByUsername(*listUser, currentWord.TabWord) == -1){
            strNCopy(username, currentWord.TabWord, MAX_LENGTH);
        }else{
            printf("Username sudah digunakan");
            return;
        }
    }
    printf("Masukan password:\n");
    RESETWORD();
    while (1 == 1){
        STARTWORD(NULL);
        if (currentChar == MARK){
            if (currentWord.Length < 8 || currentWord.Length > 20){
                printf("panjang password harus diantara 8-20 karakter\n");
            }else{
                strNCopy(password, currentWord.TabWord, MAX_PASSWORD);
                break;
            }
        }
        RESETWORD();
    }
    if (!strIsEmpty(username) && !strIsEmpty(password)){
        user = createUser(NULL, username, password, 0, dateTime);
        LinkedListUser_pushBack(listUser, user);
        printf("User berhasil didaftarka\n");
    }else{
        return;
    }
}

void loginUser(LinkedListUser listUser) {
    User user;
    int idx;
    printf("======== LOGIN ========\n");
    printf("Masukan username:\n");
    STARTWORD(NULL);
    if (currentChar == MARK){
        idx = LinkedListUser_findIndexByUsername(listUser, currentWord.TabWord);
        if ( idx == -1){
            printf("Username tidak ada");
            return;
        }else{
            user = LinkedListUser_getElement(listUser, idx);
        }
        
    }

    printf("Masukan password:\n");
    RESETWORD();
    STARTWORD(NULL);
    if (currentChar == MARK){
        if (isWordEqual(currentWord, user.password) == true){
            // bisa login
        }else{
            printf("password salah\n");
        }
    }
    RESETWORD();
}

void logoutUser() {
    
}

void quit(){
    
}