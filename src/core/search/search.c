#include "core/search/search.h"
#include "adt/linked-list/linked-list-post.h"
#include "adt/linked-list/linked-list-subgrodit.h"
#include "adt/linked-list/linked-list-user.h"
#include "adt/trie/trie.h"
#include "adt/mesin-abstrak/config.h"
#include "utils/style/style.h"

static void printSearchBanner()
{
    Style_setTextColorRGB(255, 199, 95);
    Style_setBold(true);
    printf("  .-')      ('-.   ('-.     _  .-')             ('-. .-. \n");
    printf(" ( OO ).  _(  OO) ( OO ).-.( \\( -O )           ( OO )  / \n");
    printf("(_)---\\_)(,------./ . --. / ,------.   .-----. ,--. ,--. \n");
    printf("/    _ |  |  .---'| \\\\-.  \\  |   /`. ' '  .--./ |  | |  | \n");
    printf("\\  :` `.  |  |  .-'-'  |  | |  /  | | |  |('-. |   .|  | \n");
    printf(" '..`''.)|  '--.\\| |_.'  | |  |_.' |/_) |OO  )|       | \n");
    printf(".-._)   \\ |  .--' |  .-.  | |  .  '.'||  |`-'| |  .-.  | \n");
    printf("\\       / |  `---.|  | |  | |  |\\  \\(_'  '--'\\ |  | |  | \n");
    printf(" `-----'  `------'`--' `--' `--' '--'  `-----' `--' `--' \n");
    Style_resetStyle();
    printf("\n");
}

static void printError(const char *msg)
{
    Style_setTextColor(RedBright);
    printf("%s", msg);
    Style_resetStyle();
}

void initializeDictionary(LinkedListUser listUser, LinkedListPost listPost, LinkedListSubgroddit listSubgroddit)
{
    static boolean hasBeenInitialized = false;

    // Initialize username dictionary
    if (hasBeenInitialized) Trie_free(&globalUsernameDictionary);
    globalUsernameDictionary = Trie_create();
    globalUsernameDictionary.caseSensitive = false;
    LinkedListUserNode *userNode = listUser.front;
    while (userNode != NULL) {
        Trie_insert(&globalUsernameDictionary, userNode->value.username);
        userNode = userNode->next;
    }

    // Initialize post title dictionary
    if (hasBeenInitialized) Trie_free(&globalPostTitleDictionary);
    globalPostTitleDictionary = Trie_create();
    globalPostTitleDictionary.caseSensitive = false;
    LinkedListPostNode *postNode = listPost.front;
    while (postNode != NULL) {
        Trie_insert(&globalPostTitleDictionary, postNode->value.title);
        postNode = postNode->next;
    }

    // Initialize subgroddit name dictionary
    if (hasBeenInitialized) Trie_free(&globalSubgrodditNameDictionary);
    globalSubgrodditNameDictionary = Trie_create();
    globalSubgrodditNameDictionary.caseSensitive = false;
    LinkedListSubgrodditNode *subgrodditNode = listSubgroddit.front;
    while (subgrodditNode != NULL) {
        Trie_insert(&globalSubgrodditNameDictionary, subgrodditNode->value.nama);
        subgrodditNode = subgrodditNode->next;
    }

    hasBeenInitialized = true;
}

int outputAllEntry(Trie *dictionary, int number)
{
    if (dictionary == NULL) return number;
    if (!strIsEmpty(dictionary->value)) {
        Style_setTextColor(GreenBright);
        printf("%d. ", number++);
        Style_setTextColor(CyanBright);
        printf("%s\n", dictionary->value);
        Style_resetStyle();
    }
    for (int i = 0; i < TRIE_CHAR; i++) {
        if (dictionary->next[i] != NULL) {
            number = outputAllEntry(dictionary->next[i], number);
        }
    }
    return number;
}

int outputAllPost(Trie *dictionary, int number)
{
    if (dictionary == NULL) return number;
    if (!strIsEmpty(dictionary->value)) {
        Post* post = LinkedListPost_findPointerByTitle(globalListPost, dictionary->value);
        if (post != NULL) {
            Subgrodit* subgrodit = LinkedListSubgrodit_findPointerById(globalListSubgroddit, post->subgrodit_id);
            Style_setTextColor(GreenBright);
            printf("%d. ", number++);
            Style_setTextColor(MagentaBright);
            printf("[%s] ", subgrodit->nama);
            Style_setTextColor(CyanBright);
            printf("%s", dictionary->value);
            Style_setTextColor(YellowBright);
            printf(" - oleh ");
            Style_setTextColor(MagentaBright);
            printf("%s\n", post->author_id);
            Style_resetStyle();
        }
    }
    for (int i = 0; i < TRIE_CHAR; i++) {
        if (dictionary->next[i] != NULL) {
            number = outputAllPost(dictionary->next[i], number);
        }
    }
    return number;
}

void searchUser(const char *username)
{
    printSearchBanner();
    Style_setTextColor(YellowBright);
    printf("Menampilkan hasil pencarian user dengan prefix \"");
    Style_setTextColor(CyanBright);
    printf("%s", username);
    Style_setTextColor(YellowBright);
    printf("\"...\n");
    Style_resetStyle();
    Trie *prefixDictionary = Trie_findTrie(&globalUsernameDictionary, username);
    if (prefixDictionary == NULL) {
        printError("Tidak ada user dengan prefix \"");
        Style_setTextColor(CyanBright);
        printf("%s", username);
        Style_setTextColor(RedBright);
        printf("\"\n");
        Style_resetStyle();
    }
    else {
        outputAllEntry(prefixDictionary, 1);
    }
    printf("\n");
}

void searchPost(const char *postTitle)
{
    printSearchBanner();
    Style_setTextColor(YellowBright);
    printf("Menampilkan hasil pencarian post dengan prefix \"");
    Style_setTextColor(CyanBright);
    printf("%s", postTitle);
    Style_setTextColor(YellowBright);
    printf("\"...\n");
    Style_resetStyle();
    Trie *prefixDictionary = Trie_findTrie(&globalPostTitleDictionary, postTitle);
    if (prefixDictionary == NULL) {
        printError("Tidak ada post dengan prefix \"");
        Style_setTextColor(CyanBright);
        printf("%s", postTitle);
        Style_setTextColor(RedBright);
        printf("\"\n");
        Style_resetStyle();
    }
    else {
        outputAllPost(prefixDictionary, 1);
    }
    printf("\n");
}

void searchSubgroddit(const char *subgrodditName)
{
    printSearchBanner();
    Style_setTextColor(YellowBright);
    printf("Menampilkan hasil pencarian subgroddit dengan prefix \"");
    Style_setTextColor(CyanBright);
    printf("%s", subgrodditName);
    Style_setTextColor(YellowBright);
    printf("\"...\n");
    Style_resetStyle();
    Trie *prefixDictionary = Trie_findTrie(&globalSubgrodditNameDictionary, subgrodditName);
    if (prefixDictionary == NULL) {
        printError("Tidak ada subgroddit dengan prefix \"");
        Style_setTextColor(CyanBright);
        printf("%s", subgrodditName);
        Style_setTextColor(RedBright);
        printf("\"\n");
        Style_resetStyle();
    }
    else {
        outputAllEntry(prefixDictionary, 1);
    }
    printf("\n");
}
