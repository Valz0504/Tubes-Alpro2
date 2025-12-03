#include "core/users/users.h"
#include "core/vote/vote-manager.h"
#include "adt/datetime/datetime.h"

// Define global variables
Word username;
Word password;

void registerUser(LinkedListUser* listUser) {
    if (!strIsEmpty(activeUserId)) {
        printf("Logout terlebih dahulu sebelum mendaftar user baru\n");
        return;
    }
    User user;
    char usernameStr[MAX_LENGTH + 1];
    char passwordStr[MAX_PASSWORD + 1];
    
    printf("======== REGISTER ========\n");
    printf("Masukan username: ");
    STARTWORD(NULL);
    
    if (currentChar == MARK) {
        char *tempUsername = wordToString(currentWord);
        removeTrailingBlanks(tempUsername);
        
        if (LinkedListUser_findIndexByUsername(*listUser, tempUsername) != -1) {
            printf("Username sudah digunakan\n");
            return;
        }
        
        strNCopy(usernameStr, tempUsername, MAX_LENGTH);
    } else {
        printf("Input username tidak valid\n");
        return;
    }
    
    printf("Masukan password: ");
    RESETWORD();
    
    while (1) {
        STARTWORD(NULL);
        if (currentChar == MARK) {
            if (currentWord.Length < 8 || currentWord.Length > 20) {
                printf("Panjang password harus diantara 8-20 karakter\n");
                RESETWORD();
            } else {
                char *tempPassword = wordToString(currentWord);
                removeTrailingBlanks(tempPassword);
                if (hashingEnabled) {
                    strNCopy(passwordStr, calculateHash(tempPassword).hex, MAX_PASSWORD);
                }
                else {
                    strNCopy(passwordStr, tempPassword, MAX_PASSWORD);
                }
                break;
            }
        } else {
            printf("Input password tidak valid\n");
            RESETWORD();
        }
    }
    
    if (!strIsEmpty(usernameStr) && !strIsEmpty(passwordStr)) {
        char *userId = changeIntUserToString(increasingUserID+1);
        increasingUserID++;
        DateTime current = getCurrentDateTime();
        
        user = createUser(userId, usernameStr, passwordStr, 0, current);
        LinkedListUser_pushBack(listUser, user);
        Trie_insert(&globalUsernameDictionary, user.username);
        printf("User berhasil didaftarkan\n");
    } else {
        printf("Registrasi gagal\n");
    }
}

void loginUser(LinkedListUser listUser) {
    if (!strIsEmpty(activeUserId)) {
        printf("Logout terlebih dahulu sebelum login dengan user lain\n");
        return;
    }
    User *user;
    int idx;
    char usernameStr[MAX_LENGTH + 1];
    
    printf("======== LOGIN ========\n");
    printf("Masukan username: ");
    STARTWORD(NULL);
    
    if (currentChar == MARK) {
        char *tempUsername = wordToString(currentWord);
        strNCopy(usernameStr, tempUsername, MAX_LENGTH);
        
        idx = LinkedListUser_findIndexByUsername(listUser, usernameStr);
        
        if (idx == -1) {
            printf("Username tidak ada\n");
            return;
        } else {
            user = LinkedListUser_getElementPointer(listUser, idx);
        }
    } else {
        printf("Input username tidak valid\n");
        return;
    }

    printf("Masukan password: ");
    RESETWORD();
    STARTWORD(NULL);
    
    if (currentChar == MARK) {
        char *tempPassword = wordToString(currentWord);
        boolean passwordCorrect;
        if (hashingEnabled) {
            passwordCorrect = strCompare(calculateHash(tempPassword).hex, user->password) == 0;
        }
        else {
           passwordCorrect = strCompare(tempPassword, user->password) == 0;
        }
        if (passwordCorrect) {
            printf("Login berhasil!\n");
            strNCopy(activeUserId, user->user_id, MAX_ID);
            printf("Selamat datang, %s!\n", user->username);
            
        } else {
            printf("Password salah\n");
        }
    } else {
        printf("Input password tidak valid\n");
    }
}

void logoutUser() {
    if (strIsEmpty(activeUserId)) {
        printf("Tidak ada user yang sedang login\n");
    } else {
        strNCopy(activeUserId, "", MAX_ID);
        printf("Logout berhasil\n");
    }
}

void quit(){
    exit(0);
}