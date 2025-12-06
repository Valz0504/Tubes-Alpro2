#include "core/subgrodit/subgrodit.h"
#include "adt/mesin-abstrak/config.h"
#include "utils/string/string.h"
#include "utils/style/style.h"
#include "core/badword/badword.h"
#include <stdio.h>
#include <stdlib.h>

static void printSubgrodditBanner()
{
    Style_setTextColorRGB(255, 199, 95);
    Style_setBold(true);
    printf("  .-')               .-. .-')              _  .-')               _ .-') _  _ .-') _            .-') _    \n");
    printf(" ( OO ).             \\  ( OO )            ( \\( -O )             ( (  OO) )( (  OO) )          (  OO) )   \n");
    printf("(_)---\\_) ,--. ,--.   ;-----.\\   ,----.    ,------.  .-'),-----. \\     .'_ \\     .'_   ,-.-') /     '._  \n");
    printf("/    _ |  |  | |  |   | .-.  |  '  .-./-') |   /`. '( OO'  .-.  ',`'--..._),`'--..._)  |  |OO)|'--...__) \n");
    printf("\\  :` `.  |  | | .-') | '-' /_) |  |_( O- )|  /  | |/   |  | |  ||  |  \\  '|  |  \\  '  |  |  \\'--.  .--' \n");
    printf(" '..`''.) |  |_|( OO )| .-. `.  |  | .--, \\|  |_.' |\\_) |  |\\|  ||  |   ' ||  |   ' |  |  |(_/   |  |    \n");
    printf(".-._)   \\ |  | | `-' /| |  \\  |(|  | '. (_/|  .  '.'  \\ |  | |  ||  |   / :|  |   / : ,|  |_.'   |  |    \n");
    printf("\\       /('  '-'(_.-' | '--'  / |  '--'  | |  |\\  \\    `'  '-'  '|  '--'  /|  '--'  /(_|  |      |  |    \n");
    printf(" `-----'   `-----'    `------'   `------'  `--' '--'     `-----' `-------' `-------'   `--'      `--'    \n");
    Style_resetStyle();
    printf("\n");
}

static void printError(const char *msg)
{
    Style_setTextColor(RedBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printWarn(const char *msg)
{
    Style_setTextColor(YellowBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printInfo(const char *msg)
{
    Style_setTextColor(CyanBright);
    printf("%s", msg);
    Style_resetStyle();
}

static void printSuccess(const char *msg)
{
    Style_setTextColor(GreenBright);
    printf("%s", msg);
    Style_resetStyle();
}

Subgrodit createSubgrodit(const char *subgrodit_id, const char *nama) {
    Subgrodit sg;
    strNCopy(SubgroditId(sg), subgrodit_id, MAX_ID);
    strNCopy(NamaSubgrodit(sg), nama, MAX_LENGTH);
    return sg;
}

int findSubgrodditIndex(Word wName) {
    int len = LinkedListSubgrodit_length(globalListSubgroddit);
    char *searchName = wordToString(wName);

    for (int i = 0; i < len; i++) {
        Subgrodit current = LinkedListSubgrodit_getElement(globalListSubgroddit, i);
        if (strCompare(searchName, NamaSubgrodit(current)) == 0) {
            free(searchName);
            return i;
        }
    }
    free(searchName);
    return -1;
}

long long dateTimeToLong(DateTime dt) {
    return (long long)dt.year * 31536000 + 
           (long long)dt.month * 2592000 + 
           (long long)dt.day * 86400 + 
           (long long)dt.hour * 3600 + 
           (long long)dt.minute * 60 + 
           (long long)dt.second;
}

void runCreateSubgrodit(Word wName) {
    printSubgrodditBanner();
    char *nameString = wordToString(wName);

    if (findSubgrodditIndex(wName) != -1) {
        printError("Subgroddit ");
        Style_setTextColor(CyanBright);
        printf("%s", nameString);
        Style_setTextColor(RedBright);
        printf(" sudah ada! Gunakan nama lain.\n");
        Style_resetStyle();
        free(nameString);
        return;
    }

    // Cek apakah ada badword dalam judul
    LinkedListStr detectedBadword = detectBadword(nameString + 2);
    if (!LinkedListStr_isEmpty(detectedBadword)) {
        printError("Subgroddit tidak dapat ditambahkan karena nama mengandung kata kasar: ");
        while (!LinkedListStr_isEmpty(detectedBadword)) {
            const char* badword = LinkedListStr_front(detectedBadword);
            Style_setTextColor(RedBright);
            printf("\"");
            Style_setTextColor(MagentaBright);
            printf("%s", badword);
            Style_setTextColor(RedBright);
            printf("\"");
            LinkedListStr_popFront(&detectedBadword);
            if (!LinkedListStr_isEmpty(detectedBadword)) {
                printf(", ");
            }
        }
        printf("\n");
        Style_resetStyle();
        LinkedListStr_free(&detectedBadword);
        return;
    }
    else {
        LinkedListStr_free(&detectedBadword);
    }

    increasingSubgrodditID++; 
    char idString[MAX_ID];
    sprintf(idString, "S%03d", increasingSubgrodditID); 

    Subgrodit newSg = createSubgrodit(idString, nameString);
    LinkedListSubgrodit_pushBack(&globalListSubgroddit, newSg);
    Trie_insert(&globalSubgrodditNameDictionary, newSg.nama);

    printSuccess("Subgroddit ");
    Style_setTextColor(CyanBright);
    printf("%s", nameString);
    Style_setTextColor(GreenBright);
    printf(" berhasil dibuat!\n");
    Style_resetStyle();
    free(nameString);
}

void runViewSubgrodit(Word wName, Word wMode, Word wOrder) {
    printSubgrodditBanner();
    char *subName = wordToString(wName);
    char *mode = wordToString(wMode);
    char *order = wordToString(wOrder);

    int idx = findSubgrodditIndex(wName);
    if (idx == -1) {
        printError("Subgroddit ");
        Style_setTextColor(CyanBright);
        printf("%s", subName);
        Style_setTextColor(RedBright);
        printf(" belum ditemukan!\n");
        Style_resetStyle();
        printWarn("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n");
        free(subName); free(mode); free(order);
        return;
    }
    
    Subgrodit sg = LinkedListSubgrodit_getElement(globalListSubgroddit, idx);

    LinkedListPost tempList = LinkedListPost_create();
    int totalPost = LinkedListPost_length(globalListPost); 

    for (int p = 0; p < totalPost; p++) {
        Post currentPost = LinkedListPost_getElement(globalListPost, p);

        if (currentPost.subgrodit_id[0] != '\0' && 
            strCompare(currentPost.subgrodit_id, sg.subgrodit_id) == 0) {
            int insertPos = 0;
            int tempLen = LinkedListPost_length(tempList);
            boolean foundPos = false;

            while (insertPos < tempLen && !foundPos) {
                Post comparedPost = LinkedListPost_getElement(tempList, insertPos);
                boolean shouldInsert = false;

                if (strCompare(mode, "HOT") == 0) {
                    if (strCompare(order, "DECR") == 0) {
                        if (currentPost.upvotes > comparedPost.upvotes) shouldInsert = true;
                    } else { 
                        if (currentPost.upvotes < comparedPost.upvotes) shouldInsert = true;
                    }
                } else {
                    long long time1 = dateTimeToLong(currentPost.created_at);
                    long long time2 = dateTimeToLong(comparedPost.created_at);
                    
                    if (strCompare(order, "DECR") == 0) {
                        if (time1 > time2) shouldInsert = true;
                    } else { 
                        if (time1 < time2) shouldInsert = true;
                    }
                }

                if (shouldInsert) foundPos = true;
                else insertPos++;
            }
            // Masukkan ke posisi yang ditemukan
            LinkedListPost_insert(&tempList, insertPos, currentPost);
        }
    }

    if (LinkedListPost_isEmpty(tempList)) {
        printWarn("Subgroddit ");
        Style_setTextColor(CyanBright);
        printf("%s", subName);
        Style_setTextColor(YellowBright);
        printf(" masih kosong. Jadilah yang pertama memposting!\n");
        Style_resetStyle();
    } else {
        Style_setTextColor(YellowBright);
        printf("Subgroddit: ");
        Style_setTextColor(CyanBright);
        printf("%s ", subName);
        Style_setTextColor(MagentaBright);
        printf("(sorted by %s %s)\n\n", mode, order);
        Style_resetStyle();
        
        int count = LinkedListPost_length(tempList);
        for (int j = 0; j < count; j++) {
            Post p = LinkedListPost_getElement(tempList, j);
            User *u = LinkedListUser_findPointerById(globalListUser, p.author_id);
            Style_setTextColor(GreenBright);
            printf("%d. ", j+1);
            Style_setTextColor(CyanBright);
            printf("[%s] %s ", p.post_id, p.title);
            Style_setTextColor(YellowBright);
            printf("(%d/%d) ", p.upvotes, p.downvotes);
            Style_setTextColor(MagentaBright);
            printf("- oleh %s\n", u->username);
            Style_resetStyle();
        }
        printf("\n");
        printInfo("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
    }

    LinkedListPost_free(&tempList);
    free(subName); free(mode); free(order);
}

void runViewAllSubgroddit() {
    printSubgrodditBanner();

    int banyakSubgroddit = LinkedListSubgrodit_length(globalListSubgroddit);
    if (banyakSubgroddit == 0) {
        printWarn("Belum ada subgroddit yang tersedia.\n");
        printInfo("Gunakan perintah CREATE_SUBGRODDIT untuk menambahkannya.\n");
        return;
    }

    Style_setTextColor(YellowBright);
    printf("Daftar Subgroddit:\n");
    Style_resetStyle();

    for (int i = 0; i < banyakSubgroddit; i++) {
        Subgrodit sg = LinkedListSubgrodit_getElement(globalListSubgroddit, i);
        
        Style_setTextColor(GreenBright);
        printf("%d. ", i + 1);
        Style_setTextColor(CyanBright);
        printf("%s\n", sg.nama);
        Style_resetStyle();
    }

    printf("\n");
}
