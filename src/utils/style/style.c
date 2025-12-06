#include "utils/style/style.h"
#include <stdio.h>

/*** Bagian warna text atau foreground ***/

void Style_setTextColor(Color color)
{
    printf("\033[%dm", color);
}
const char *Style_getTextColorCode(Color color)
{
    static char code[] = "\033[00m";
    code[2] = color / 10 + '0';
    code[3] = color % 10 + '0';
    return code;
}

void Style_setTextColorRGB(int r, int g, int b)
{
    printf("\033[38;2;%d;%d;%dm", r, g, b);
}
const char *Style_getTextColorRGBCode(int r, int g, int b)
{
    static char code[] = "\033[38;2;000;000;000m";
    code[7] = r / 100 + '0';
    code[8] = r / 10 % 10 + '0';
    code[9] = r % 10 + '0';
    code[11] = g / 100 + '0';
    code[12] = g / 10 % 10 + '0';
    code[13] = g % 10 + '0';
    code[15] = b / 100 + '0';
    code[16] = b / 10 % 10 + '0';
    code[17] = b % 10 + '0';
    return code;
}

void Style_resetTextColor()
{
    printf("\033[39m");
}
const char *Style_getResetTextColorCode()
{
    return "\033[39m";
}

/*** Bagian warna background ***/

void Style_setBGColor(Color color)
{
    printf("\033[%dm", color + 10);
}
const char *Style_getBGColorCode(Color color)
{
    static char code[] = "\033[000m";
    code[2] = (color + 10) / 100 + '0';
    code[3] = (color + 10) / 10 % 10 + '0';
    code[4] = (color + 10) % 10 + '0';
    return code;
}

void Style_setBGColorRGB(int r, int g, int b)
{
    printf("\033[48;2;%d;%d;%dm", r, g, b);
}
const char *Style_getBGColorRGBCode(int r, int g, int b)
{
    static char code[] = "\033[48;2;000;000;000m";
    code[7] = r / 100 + '0';
    code[8] = r / 10 % 10 + '0';
    code[9] = r % 10 + '0';
    code[11] = g / 100 + '0';
    code[12] = g / 10 % 10 + '0';
    code[13] = g % 10 + '0';
    code[15] = b / 100 + '0';
    code[16] = b / 10 % 10 + '0';
    code[17] = b % 10 + '0';
    return code;
}

void Style_resetBGColor()
{
    printf("\033[49m");
}
const char *Style_getResetBGColorCode()
{
    return "\033[49m";
}

/*** Bagian style lainnya ***/

void Style_setBold(boolean isBold)
{
    isBold ? printf("\033[1m") : printf("\033[22m");
}
const char *Style_getBoldCode(boolean isBold)
{
    return isBold ? "\033[1m" : "\033[22m";
}

void Style_setDim(boolean isDim)
{
    isDim ? printf("\033[2m") : printf("\033[22m");
}
const char *Style_getDimCode(boolean isDim)
{
    return isDim ? "\033[2m" : "\033[22m";
}

void Style_setItalic(boolean isItalic)
{
    isItalic ? printf("\033[3m") : printf("\033[23m");
}
const char *Style_getItalicCode(boolean isItalic)
{
    return isItalic ? "\033[3m" : "\033[23m";
}

void Style_setUnderline(boolean isUnderline)
{
    isUnderline ? printf("\033[4m") : printf("\033[24m");
}
const char *Style_getUnderlineCode(boolean isUnderline)
{
    return isUnderline ? "\033[4m" : "\033[24m";
}

void Style_setBlinking(boolean isBlinking)
{
    isBlinking ? printf("\033[5m") : printf("\033[25m");
}
const char *Style_getBlinkingCode(boolean isBlinking)
{
    return isBlinking ? "\033[5m" : "\033[25m";
}

void Style_setInverse(boolean isInverse)
{
    isInverse ? printf("\033[7m") : printf("\033[27m");
}
const char *Style_getInverseCode(boolean isInverse)
{
    return isInverse ? "\033[7m" : "\033[27m";
}

void Style_setHidden(boolean isHidden)
{
    isHidden ? printf("\033[8m") : printf("\033[28m");
}
const char *Style_getHiddenCode(boolean isHidden)
{
    return isHidden ? "\033[8m" : "\033[28m";
}

void Style_setStrikeThrough(boolean isStrikeThrough)
{
    isStrikeThrough ? printf("\033[9m") : printf("\033[29m");
}
const char *Style_getStrikeThroughCode(boolean isStrikeThrough)
{
    return isStrikeThrough ? "\033[9m" : "\033[29m";
}

void Style_resetStyle()
{
    printf("\033[0m");
}
const char *Style_getResetStyleCode()
{
    return "\033[0m";
}