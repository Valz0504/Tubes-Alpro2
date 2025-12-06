#include "utils/string/string.h"
#include "adt/boolean.h"
#include <stdio.h>
#include <stdlib.h>

int strLength(const char *str)
{
    int i = 0;
    while (str[i] != '\0')
        i++;
    return i;
}

boolean strIsEmpty(const char *str)
{
    return str == NULL || str[0] == '\0';
}

int strCompare(const char *str1, const char *str2)
{
    int i = 0;
    char c1, c2;
    do {
        c1 = str1[i];
        c2 = str2[i];
        i++;
    } while (c1 == c2 && c1 != '\0' && c2 != '\0');
    return c1 - c2;
}

int strICompare(const char *str1, const char *str2)
{
    int i = 0;
    char c1, c2;
    do {
        c1 = str1[i] + ('a' - 'A') * ('A' <= str1[i] && str1[i] <= 'Z');
        c2 = str2[i] + ('a' - 'A') * ('A' <= str2[i] && str2[i] <= 'Z');
        i++;
    } while (c1 == c2 && c1 != '\0' && c2 != '\0');
    return c1 - c2;
}

void strNCopy(char *dest, const char *src, int maxCopied)
{
    int i = 0;
    while (i < maxCopied && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

char *strDuplicate(const char *str)
{
    int n = strLength(str);
    char *newStr = malloc(sizeof(char) * (n + 1));
    strNCopy(newStr, str, n);
    return newStr;
}

boolean strIsAlphaOnly(const char *str)
{
    int i = 0;
    while (str[i] != '\0') {
        if (('a' <= str[i] && str[i] <= 'z') || ('A' <= str[i] && str[i] <= 'Z')) {
            i++;
        }
        else {
            return false;
        }
    }
    return true;
}

boolean strIsNumberOnly(const char *str)
{
    int i = 0;
    while (str[i] != '\0') {
        if (('0' <= str[i] && str[i] <= '9') || str[i] == '.') {
            i++;
        }
        else {
            return false;
        }
    }
    return true;
}

void removeTrailingBlanks(char *str) {
    int n = strLength(str);
    int i = n - 1;
    while (i >= 0 && (str[i] == ' ' || str[i] == '\t' || str[i] == '\r' || str[i] == '\n')) {
        str[i--] = '\0';
    }
}
