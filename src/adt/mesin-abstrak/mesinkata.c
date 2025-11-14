#include <stdio.h>
// #include "mesinkata.h"
#include "adt/mesin-abstrak/mesinkata.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks()
{
    while (currentChar == BLANK)
    {
        ADV();
    }
}

void STARTWORD(char *filename)
{
    START(filename);
    IgnoreBlanks();
    if (currentChar == MARK || EOP)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD()
{
    IgnoreBlanks();
    if (currentChar == MARK || EOP)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
        IgnoreBlanks();
    }
    if (EOP && isFileMode) EndWord = true;
}

void CopyWord()
{
    currentWord.Length = 0;
    if (isFileMode) {
        while (!EOP && currentChar != COMMA && currentChar != NEWLINE)
        {
            if (currentWord.Length < NMax)
            { 
                currentWord.TabWord[currentWord.Length++] = currentChar;
                ADV();
            }
            else
                break;
        }
    } else {
        while (!EOP && currentChar != BLANK && currentChar != MARK)
        {
            if (currentWord.Length < NMax)
            {
                currentWord.TabWord[currentWord.Length++] = currentChar;
                ADV();
            }
            else
                break;
        }
    }
    if (currentChar == COMMA || currentChar == NEWLINE) {
        ADV();
    }
}