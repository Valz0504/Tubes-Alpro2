#include "adt/post/post.h"
#include "main.h"

Post createPost(const char *post_id, const char *subgrodit_id,
                const char *author_id, const char *title, const char *content,
                DateTime created_at) {
  Post p;
  snprintf(PostId(p), MAX_ID, "%s", post_id);
  snprintf(SubgroditIdPost(p), MAX_ID, "%s", subgrodit_id);
  snprintf(AuthorId(p), MAX_ID, "%s", author_id);
  snprintf(Title(p), MAX_LENGTH, "%s", title);
  snprintf(Content(p), MAX_CONTENT_LENGTH, "%s", content);
  CreatedAtPost(p) = created_at;
  Upvotes(p) = 0;
  Downvotes(p) = 0;
  return p;
}

void inputContent(char *outputBuffer) {
  STARTWORD(NULL);

  int bufIdx = 0;
  outputBuffer[0] = '\0';

  if (EndWord)
    return;

  while (!EndWord) {
    boolean isLastWord = false;
    int wordLen = currentWord.Length;

    if (currentWord.TabWord[wordLen - 1] == ';') {
      isLastWord = true;
      wordLen--;
    }

    if (bufIdx > 0) {
      outputBuffer[bufIdx++] = ' ';
    }

    for (int i = 0; i < wordLen; i++) {
      outputBuffer[bufIdx++] = currentWord.TabWord[i];
    }

    if (isLastWord)
      break;
    ADVWORD();
  }
  outputBuffer[bufIdx] = '\0';
}

void runPost() {
  printf("Masukkan nama Subgrodit: \n>> ");
  STARTWORD(NULL);

  if (EndWord)
    return;

  char subgroditName[MAX_LENGTH];
  int i;
  for (i = 0; i < currentWord.Length; i++) {
    subgroditName[i] = currentWord.TabWord[i];
  }
  subgroditName[i] = '\0';

  int subIdx = findSubgrodditIndex(currentWord);
  if (subIdx == -1) {
    printf("Subgroddit %s belum ditemukan!\n", currentWord.TabWord);
    printf("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk "
           "membuatnya.\n");
    return;
  }

  Subgrodit targetSub = LinkedListSubgrodit_getElement(listSubgrodit, subIdx);

  printf("Masukkan judul post:\n>> ");
  char title[MAX_LENGTH];
  inputContent(title);

  /* 4. Input Konten Post */
  printf("Masukkan konten post:\n>> ");
  char content[MAX_CONTENT_LENGTH];
  inputContent(content);

  char idString[MAX_ID];
  snprintf(idString, MAX_ID, "P%d", currentMaxPostID + 1);
  currentMaxPostID++;

  DateTime current = getCurrentDateTime();

  // Placeholder
  char *authorId = "USER001";

  // FIX: PERBAIKIN PLACEHOLDER KALAU UDAH JALAN

  Post newPost = createPost(idString, SubgroditId(targetSub), authorId, title,
                            content, current);

  LinkedListPost_pushBack(&listPost, newPost);

  /* 7. Output Sukses */
  printf("\nPost berhasil dibuat dengan ID: %s di Subgroddit %s!\n", idString,
         subgroditName);
}
