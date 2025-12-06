#include "core/users/users.h"
#include "core/vote/vote-manager.h"
#include "adt/datetime/datetime.h"
#include "utils/style/style.h"

// Define global variables
Word username;
Word password;

static void printLoginBanner()
{
    Style_setTextColor(Blue);
    Style_setBold(true);
    printf("                                                .-') _  \n");
    printf("                                               ( OO ) ) \n");
    printf(" ,--.      .-'),-----.   ,----.     ,-.-') ,--./ ,--,'  \n");
    printf(" |  |.-') ( OO'  .-.  ' '  .-./-')  |  |OO)|   \\ |  |\\  \n");
    printf(" |  | OO )/   |  | |  | |  |_( O- ) |  |  \\|    \\|  | ) \n");
    printf(" |  |`-' |\\_) |  |\\|  | |  | .--, \\ |  |(_/|  .     |/  \n");
    printf("(|  '---.'  \\ |  | |  |(|  | '. (_/,|  |_.'|  |\\    |   \n");
    printf(" |      |    `'  '-'  ' |  '--'  |(_|  |   |  | \\   |   \n");
    printf(" `------'      `-----'   `------'   `--'   `--'  `--'   \n");
    Style_resetStyle();
    printf("\n");
}

static void printRegisterBanner()
{
    Style_setTextColor(Blue);
    Style_setBold(true);
    printf(" _  .-')     ('-.                       .-')    .-') _     ('-.  _  .-')   \n");
    printf("( \\( -O )  _(  OO)                     ( OO ). (  OO) )  _(  OO)( \\( -O )  \n");
    printf(" ,------. (,------. ,----.     ,-.-') (_)---\\_)/     '._(,------.,------.  \n");
    printf(" |   /`. ' |  .---''  .-./-')  |  |OO)/    _ | |'--...__)|  .---'|   /`. ' \n");
    printf(" |  /  | | |  |    |  |_( O- ) |  |  \\\\  :` `. '--.  .--'|  |    |  /  | | \n");
    printf(" |  |_.' |(|  '--. |  | .--, \\ |  |(_/ '..`''.)   |  |  (|  '--. |  |_.' | \n");
    printf(" |  .  '.' |  .--'(|  | '. (_/,|  |_.'.-._)   \\   |  |   |  .--' |  .  '.' \n");
    printf(" |  |\\  \\  |  `---.|  '--'  |(_|  |   \\       /   |  |   |  `---.|  |\\  \\  \n");
    printf(" `--' '--' `------' `------'   `--'    `-----'    `--'   `------'`--' '--' \n");
    Style_resetStyle();
    printf("\n");
}

void registerUser(LinkedListUser* listUser) {
    if (!strIsEmpty(activeUserId)) {
        Style_setTextColor(RedBright);
        printf("Logout terlebih dahulu sebelum mendaftar user baru\n");
        Style_resetStyle();
        return;
    }
    User user;
    char usernameStr[MAX_LENGTH + 1];
    char *passwordStr = "";
    
    printRegisterBanner();

    Style_setTextColor(YellowBright);
    printf("Masukkan username: ");
    Style_resetStyle();
    STARTWORD(NULL);
    
    if (currentChar == MARK) {
        char *tempUsername = wordToString(currentWord);
        removeTrailingBlanks(tempUsername);
        
        if (LinkedListUser_findIndexByUsername(*listUser, tempUsername) != -1) {
            Style_setTextColor(RedBright);
            printf("Username sudah digunakan\n");
            Style_resetStyle();
            return;
        }
        
        strNCopy(usernameStr, tempUsername, MAX_LENGTH);
    } else {
        Style_setTextColor(RedBright);
        printf("Input username tidak valid\n");
        Style_resetStyle();
        return;
    }
    
    Style_setTextColor(YellowBright);
    printf("Masukkan password: ");
    Style_resetStyle();
    RESETWORD();
    
    STARTWORD(NULL);
    if (currentChar == MARK) {
        if (currentWord.Length < 8 || currentWord.Length > 20) {
            Style_setTextColor(RedBright);
            printf("Panjang password harus diantara 8-20 karakter\n");
            Style_resetStyle();
        } else {
            char *tempPassword = wordToString(currentWord);
            removeTrailingBlanks(tempPassword);
            if (hashingEnabled) {
                passwordStr = strDuplicate(calculateHash(tempPassword).hex);
            }
            else {
                char temp[MAX_LENGTH + 1];
                strNCopy(temp, tempPassword, MAX_PASSWORD);
                passwordStr = strDuplicate(temp);
            }
        }
    } else {
        Style_setTextColor(RedBright);
        printf("Input password tidak valid\n");
        Style_resetStyle();
    }

    if (!strIsEmpty(usernameStr) && !strIsEmpty(passwordStr)) {
        char *userId = changeIntUserToString(increasingUserID+1);
        increasingUserID++;
        DateTime current = getCurrentDateTime();
        
        user = createUser(userId, usernameStr, passwordStr, 0, current);
        LinkedListUser_pushBack(listUser, user);
        Trie_insert(&globalUsernameDictionary, user.username);
        Style_setTextColor(GreenBright);
        printf("User berhasil didaftarkan\n");
        Style_resetStyle();
    } else {
        Style_setTextColor(RedBright);
        printf("Registrasi gagal\n");
        Style_resetStyle();
    }
}

void loginUser(LinkedListUser listUser) {
    if (!strIsEmpty(activeUserId)) {
        Style_setTextColor(RedBright);
        printf("Logout terlebih dahulu sebelum login dengan user lain\n");
        Style_resetStyle();
        return;
    }
    User *user;
    int idx;
    char usernameStr[MAX_LENGTH + 1];
    
    printLoginBanner();

    Style_setTextColor(YellowBright);
    printf("Masukkan username: ");
    Style_resetStyle();
    STARTWORD(NULL);
    
    if (currentChar == MARK) {
        char *tempUsername = wordToString(currentWord);
        strNCopy(usernameStr, tempUsername, MAX_LENGTH);
        
        idx = LinkedListUser_findIndexByUsername(listUser, usernameStr);
        
        if (idx == -1) {
            Style_setTextColor(RedBright);
            printf("Username tidak ada\n");
            Style_resetStyle();
            return;
        } else {
            user = LinkedListUser_getElementPointer(listUser, idx);
        }
    } else {
        Style_setTextColor(RedBright);
        printf("Input username tidak valid\n");
        Style_resetStyle();
        return;
    }

    Style_setTextColor(YellowBright);
    printf("Masukkan password: ");
    Style_resetStyle();
    RESETWORD();
    STARTWORD(NULL);
    
    if (currentChar == MARK) {
        char *tempPassword = wordToString(currentWord);
        removeTrailingBlanks(tempPassword);
        boolean passwordCorrect;
        if (hashingEnabled) {
            passwordCorrect = (strCompare(calculateHash(tempPassword).hex, user->password) == 0);
        }
        else {
            passwordCorrect = strCompare(tempPassword, user->password) == 0;
        }
        if (passwordCorrect) {
            Style_setTextColor(GreenBright);
            printf("Login berhasil!\n");
            Style_resetStyle();
            strNCopy(activeUserId, user->user_id, MAX_ID);
            Style_setTextColor(CyanBright);
            printf("Selamat datang, %s!\n", user->username);
            Style_resetStyle();
            
        } else {
            Style_setTextColor(RedBright);
            printf("Password salah\n");
            Style_resetStyle();
        }
    } else {
        Style_setTextColor(RedBright);
        printf("Input password tidak valid\n");
        Style_resetStyle();
    }
}

void logoutUser() {
    if (strIsEmpty(activeUserId)) {
        Style_setTextColor(YellowBright);
        printf("Tidak ada user yang sedang login\n");
        Style_resetStyle();
    } else {
        strNCopy(activeUserId, "", MAX_ID);
        Style_setTextColor(GreenBright);
        printf("Logout berhasil\n");
        Style_resetStyle();
    }
}

void quit(){
    exit(0);
}
