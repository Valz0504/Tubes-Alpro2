#ifndef STRING_H
#define STRING_H

#include "adt/boolean.h"

/**
 * Return the length of a string
 */
int strLength(const char *str);

/**
 * Return true if the string is empty
 */
boolean strIsEmpty(const char *str);

/**
 * Compare two string case sensitive.
 * @return if str1 == str2 return 0. if str1 < str2 return < 0. if str1 > str2 return > 0
 */
int strCompare(const char *str1, const char *str2);

/**
 * Compare two string case insensitive.
 * @return if str1 == str2 return 0. if str1 < str2 return < 0. if str1 > str2 return > 0
 */
int strICompare(const char *str1, const char *str2);

/**
 * Copy a string from source to destination with max N character copied
 */
void strNCopy(char* dest, const char* src, int maxCopied);

/**
 * Duplicate a string as new allocated string
 */
char* strDuplicate(const char* str);

/**
 * Check if a string is alphabet only [ABC...Z or abc...z]
 */
boolean strIsAlphaOnly(const char *str);

/**
 * Check if a string is number only [0123456789]
 */
boolean strIsNumberOnly(const char *str);

/**
 * Remove trailing space, tab, and new line in a string
 */
void removeTrailingBlanks(char *str);

#endif