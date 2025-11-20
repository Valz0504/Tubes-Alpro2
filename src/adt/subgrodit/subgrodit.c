#include "adt/subgrodit/subgrodit.h"
#include "main.h"

Subgrodit createSubgrodit(const char *subgrodit_id, const char *nama) {
  Subgrodit sg;
  snprintf(SubgroditId(sg), MAX_ID, "%s", subgrodit_id);
  snprintf(NamaSubgrodit(sg), MAX_LENGTH, "%s", nama);

  return sg;
}

void runCreateSubgrodit(Word wName) {
  char nameString[MAX_LENGTH];
  int i;
  for (i = 0; i < wName.Length; i++) {
    nameString[i] = wName.TabWord[i];
  }
  nameString[i] = '\0';

    if (findSubgrodditIndex(wName) != -1) {
        printf("Subgroddit %s sudah ada! Gunakan nama lain.\n", wName.TabWord);
        return;
    }

    char idString[MAX_ID];
    snprintf(idString, MAX_ID, "S%d", currentMaxSubgroditID + 1); 

    currentMaxSubgroditID++;

    Subgrodit newSg = createSubgrodit(idString, nameString);
    LinkedListSubgrodit_pushBack(&listSubgrodit, newSg);

    printf("Subgroddit %s berhasil dibuat!\n", nameString);
 }

int findSubgrodditIndex(Word wName) {
  int i;
  int len = LinkedListSubgrodit_length(listSubgrodit);

  for (i = 0; i < len; i++) {
    Subgrodit current = LinkedListSubgrodit_getElement(listSubgrodit, i);

    if (isWordEqual(wName, NamaSubgrodit(current))) {
      return i;
    }
  }
  return -1;
}
