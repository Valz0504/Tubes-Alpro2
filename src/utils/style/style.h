#ifndef STYLE_H
#define STYLE_H

#include "adt/boolean.h"
#include <stdio.h>

typedef enum Color {
    Default = 39,
    Black = 30,
    Red = 31,
    Green = 32,
    Yellow = 33,
    Blue = 34,
    Magenta = 35,
    Cyan = 36,
    White = 37,
    BlackBright = 90,
    RedBright = 91,
    GreenBright = 92,
    YellowBright = 93,
    BlueBright = 94,
    MagentaBright = 95,
    CyanBright = 96,
    WhiteBright = 97
} Color;

/*** Bagian warna text atau foreground ***/

/**
 * Mengubah warna teks menjadi warna dari pilihan warna yang ada pada enum Color.
 * Pilihan:
 * - Default
 * - Black, Red, Green, Yellow, Blue, Magenta, Cyan, White
 * - BlackBright, RedBright, GreenBright, YellowBright, BlueBright, MagentaBright, CyanBright, WhiteBright
 */
void Style_setTextColor(Color color);
/**
 * Mengembalikan string yang bisa mengubah warna teks menjadi warna dari pilihan warna yang ada pada enum Color.
 * Pilihan:
 * - Default
 * - Black, Red, Green, Yellow, Blue, Magenta, Cyan, White
 * - BlackBright, RedBright, GreenBright, YellowBright, BlueBright, MagentaBright, CyanBright, WhiteBright
 */
const char *Style_getTextColorCode(Color color);
/**
 * Mengubah warna teks menjadi warna sesuai dengan nilai rgb.
 * Nilai rgb berupa interval [0..255]
 */
void Style_setTextColorRGB(int r, int g, int b);
/**
 * Mengembalikan string yang bisa mengubah warna teks menjadi warna sesuai dengan nilai rgb.
 * Nilai rgb berupa interval [0..255]
 */
const char *Style_getTextColorRGBCode(int r, int g, int b);
/**
 * Mereset warna menjadi warna default.
 * Sama dengan Style_setTextColor(Default)
 */
void Style_resetTextColor();
/**
 * Mengembalikan yang bisa mereset warna menjadi warna default.
 * Sama dengan Style_getTextColorCode(Default)
 */
const char *Style_getResetTextColorCode();

/*** Bagian warna background ***/

/**
 * Mengubah warna background menjadi warna dari pilihan warna yang ada pada enum Color.
 * Pilihan:
 * - Default
 * - Black, Red, Green, Yellow, Blue, Magenta, Cyan, White
 * - BlackBright, RedBright, GreenBright, YellowBright, BlueBright, MagentaBright, CyanBright, WhiteBright
 */
void Style_setBGColor(Color color);
/**
 * Mengembalikan string yang bisa mengubah warna background menjadi warna dari pilihan warna yang ada pada enum Color.
 * Pilihan:
 * - Default
 * - Black, Red, Green, Yellow, Blue, Magenta, Cyan, White
 * - BlackBright, RedBright, GreenBright, YellowBright, BlueBright, MagentaBright, CyanBright, WhiteBright
 */
const char *Style_getBGColorCode(Color color);

/**
 * Mengubah warna background menjadi warna sesuai dengan nilai rgb.
 * Nilai rgb berupa interval [0..255]
 */
void Style_setBGColorRGB(int r, int g, int b);
/**
 * Mengembalikan string yang bisa mengubah warna background menjadi warna sesuai dengan nilai rgb.
 * Nilai rgb berupa interval [0..255]
 */
const char *Style_getBGColorRGBCode(int r, int g, int b);

/**
 * Mereset warna menjadi warna default.
 * Sama dengan Style_setBGColor(Default)
 */
void Style_resetBGColor();
/**
 * Mengembalikan string yang bisa mereset warna menjadi warna default.
 * Sama dengan Style_getBGColorCode(Default)
 */
const char *Style_getResetBGColorCode();

/*** Bagian style lainnya ***/

/**
 * Jika isBold == true, maka text menjadi tebal/terang
 * Selain itu, maka text kembali menjadi tidak tebal/terang
 */
void Style_setBold(boolean isBold);
/**
 * Mengembalikan string yang bisa:
 * Jika isBold == true, maka text menjadi tebal/terang
 * Selain itu, maka text kembali menjadi tidak tebal/terang
 */
const char *Style_getBoldCode(boolean isBold);

/**
 * Jika isDim == true, maka text menjadi tipis/gelap
 * Selain itu, maka text kembali menjadi tidak tipis/gelap
 */
void Style_setDim(boolean isDim);
/**
 * Mengembalikan string yang bisa:
 * Jika isDim == true, maka text menjadi tipis/gelap
 * Selain itu, maka text kembali menjadi tidak tipis/gelap
 */
const char *Style_getDimCode(boolean isDim);

/**
 * Jika isItalic == true, maka text menjadi miring
 * Selain itu, maka text kembali menjadi tidak miring
 */
void Style_setItalic(boolean isItalic);
/**
 * Mengembalikan string yang bisa:
 * Jika isItalic == true, maka text menjadi miring
 * Selain itu, maka text kembali menjadi tidak miring
 */
const char *Style_getItalicCode(boolean isItalic);

/**
 * Jika isUnderline == true, maka text menjadi digarisbawahi
 * Selain itu, maka text kembali menjadi tidak digarisbawahi
 */
void Style_setUnderline(boolean isUnderline);
/**
 * Mengembalikan string yang bisa:
 * Jika isUnderline == true, maka text menjadi digarisbawahi
 * Selain itu, maka text kembali menjadi tidak digarisbawahi
 */
const char *Style_getUnderlineCode(boolean isUnderline);

/**
 * Jika isBlinking == true, maka text menjadi kelap-kelip
 * Selain itu, maka text kembali menjadi tidak kelap-kelip
 */
void Style_setBlinking(boolean isBlinking);
/**
 * Mengembalikan string yang bisa:
 * Jika isBlinking == true, maka text menjadi kelap-kelip
 * Selain itu, maka text kembali menjadi tidak kelap-kelip
 */
const char *Style_getBlinkingCode(boolean isBlinking);

/**
 * Jika isInverse == true, maka warna text dengan background ditukar
 * Selain itu, maka warna text dengan background kembali tidak ditukar
 */
void Style_setInverse(boolean isInverse);
/**
 * Mengembalikan string yang bisa:
 * Jika isInverse == true, maka warna text dengan background ditukar
 * Selain itu, maka warna text dengan background kembali tidak ditukar
 */
const char *Style_getInverseCode(boolean isInverse);

/**
 * Jika isHidden == true, maka text menjadi menghilang
 * Selain itu, maka teks kembali menjadi muncul
 */
void Style_setHidden(boolean isHidden);
/**
 * Mengembalikan string yang bisa:
 * Jika isHidden == true, maka text menjadi menghilang
 * Selain itu, maka teks kembali menjadi muncul
 */
const char *Style_getHiddenCode(boolean isHidden);

/**
 * Jika isStrikeThrough == true, maka text menjadi dicoret
 * Selain itu, maka teks kembali menjadi tidak dicoret
 */
void Style_setStrikeThrough(boolean isStrikeThrough);
/**
 * Mengembalikan string yang bisa:
 * Jika isStrikeThrough == true, maka text menjadi dicoret
 * Selain itu, maka teks kembali menjadi tidak dicoret
 */
const char *Style_getStrikeThroughCode(boolean isStrikeThrough);

/**
 * Mereset semua style dan color
 */
void Style_resetStyle();
/**
 * Mengembalikan string yang bisa mereset semua style dan color
 */
const char *Style_getResetStyleCode();

#endif