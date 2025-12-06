#include <stdio.h>
#include <stdlib.h>
#include "adt/mesin-abstrak/mesinkata.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks()
{
    if (isFileMode) {
        while (currentChar == BLANK) {
            ADV();
        }
    } else {
        while (currentChar == BLANK || currentChar == NEWLINE || currentChar == '\r' || currentChar == '\t') {
            ADV();
        }
    }
}

void STARTWORD(char *filename)
{
    START(filename);
    IgnoreBlanks();
    if (currentChar == MARK || EOP) {
        EndWord = true;
    }
    else {
        EndWord = false;
        CopyWord();
        IgnoreBlanks();
    }
}

void ADVWORD()
{
    IgnoreBlanks();
    if (currentChar == MARK || EOP) {
        EndWord = true;
    }
    else {
        EndWord = false;
        CopyWord();
        IgnoreBlanks();
    }
    if (EOP && isFileMode) EndWord = true;
}

void RESETWORD()
{
    while (!EOP && currentChar != MARK) {
        ADV();
    }
    if (currentChar == MARK) {
        ADV();
    }
    EndWord = false;
    currentWord.Length = 0;
}

void CopyWord()
{
    currentWord.Length = 0;
    if (isFileMode) {
        while (!EOP && currentChar != COMMA && currentChar != NEWLINE && currentChar != '\r') {
            if (currentWord.Length < MAX_WORD) {
                currentWord.TabWord[currentWord.Length++] = currentChar;
                ADV();
            }
            else
            break;
        }
        if (currentChar == '\r') {
            ADV();
        }
        if (currentChar == COMMA || currentChar == NEWLINE) {
            ADV();
        }
    }
    else {
        while (!EOP && currentChar != BLANK && currentChar != MARK) {
            if (currentWord.Length < MAX_WORD) {
                currentWord.TabWord[currentWord.Length++] = currentChar;
                ADV();
            }
            else
                break;
        }
    }
}

boolean isWordEqual(Word w, char *str) {
    int i = 0;
    while (i < w.Length && str[i] != '\0') {
        if (w.TabWord[i] != str[i]) return false;
        i++;
    }
    return (i == w.Length && str[i] == '\0');
}

boolean isStringInteger(Word w) {
    for (int i = 0; i < w.Length; i++) {
        if (i == 0 && w.TabWord[i] == '-' && w.Length > 1) continue;
        if (w.TabWord[i] - '0' < 0 || w.TabWord[i] - '0' > 9) return false;
    }
    return true;
}

char* wordToString(Word w) {
    char *str = (char*) malloc((w.Length + 1) * sizeof(char));
    
    if (str == NULL) {
        return NULL;
    }

    for (int i = 0; i < w.Length; i++) {
        str[i] = w.TabWord[i];
    }

    str[w.Length] = '\0';

    return str;
}
