// #include "config.h"
#include "adt/mesin-abstrak/config.h"

boolean isUserID() {
    if (currentWord.Length < 4) return false;
    char pattern[4] = "USER";
    for (int i = 0; i < 4; i++) {
        if (currentWord.TabWord[i] != pattern[i]) return false;
    }
    for (int i = 4; i < currentWord.Length; i++) {
        if (currentWord.TabWord[i] - '0' < 0 || currentWord.TabWord[i] - '0' > 9) return false;
    } 
    return true;
}

boolean isPostID() {
    boolean firstLetter = (currentWord.TabWord[0] == 'P');
    if (firstLetter) {
        for (int i = 1; i < currentWord.Length; i++) {
            if (currentWord.TabWord[i] - '0' < 0 || currentWord.TabWord[i] - '0' > 9) return false;
        }
        return true;
    } else return false;
}

boolean isSubgrodditID() {
    boolean firstLetter = (currentWord.TabWord[0] == 'S');
    if (firstLetter) {
        for (int i = 1; i < currentWord.Length; i++) {
            if (currentWord.TabWord[i] - '0' < 0 || currentWord.TabWord[i] - '0' > 9) return false;
        }
        return true;
    } else return false;
}

boolean isTargetPost() {
    return (isWordEqual(currentWord, "POST"));
}

boolean isUpVote() {
    return (isWordEqual(currentWord, "UPVOTE"));
}

int parseUserID() {
    int result = 0;
    for (int i = 4; i < currentWord.Length; i++) {
        if (currentWord.TabWord[i] == '\r') continue;
        result *= 10;
        result += (currentWord.TabWord[i] - '0');
    }
    return result;
}

int parsePostID() {
    int result = 0;
    for (int i = 1; i < currentWord.Length; i++) {
        if (currentWord.TabWord[i] == '\r') continue;
        result *= 10;
        result += (currentWord.TabWord[i] - '0');
    }
    return result;
}

int parseSubgrodditID() {
    int result = 0;
    for (int i = 1; i < currentWord.Length; i++) {
        if (currentWord.TabWord[i] == '\r') continue;
        result *= 10;
        result += (currentWord.TabWord[i] - '0');
    }
    return result;
}

int parseInteger() {
    int result = 0;
    if (currentWord.TabWord[0] == '-') {
        for (int i = 1; i < currentWord.Length; i++) {
            if (currentWord.TabWord[i] == '\r') continue;
            result *= 10;
            result += (currentWord.TabWord[i] - '0');
        }
        return result * -1;
    } else 
    {
        for (int i = 0; i < currentWord.Length; i++) {
            if (currentWord.TabWord[i] == '\r') continue;
            result *= 10;
            result += (currentWord.TabWord[i] - '0');
        }
        return result;
    }
}

DateTime parseCreatedAt() {
    typedef enum 
    {
        CREATED_AT_EXPECT_YEAR = 0,
        CREATED_AT_EXPECT_MONTH,
        CREATED_AT_EXPECT_DATE,
        CREATED_AT_EXPECT_HOUR,
        CREATED_AT_EXPECT_MINUTE,
        CREATED_AT_EXPECT_SECOND
    } Create_At_State;
    
    DateTime result;
    Create_At_State state = CREATED_AT_EXPECT_YEAR;
    int temp = 0;
    for (int i = 0; i < currentWord.Length; i++) {
        if (currentWord.TabWord[i] == '\r') continue;
        if (currentWord.TabWord[i] == DASH || currentWord.TabWord[i] == COLON || currentWord.TabWord[i] == BLANK) 
        {
            switch (state)
            {
                case CREATED_AT_EXPECT_YEAR:
                    result.year = temp;
                    state = CREATED_AT_EXPECT_MONTH;
                    break;
                case CREATED_AT_EXPECT_MONTH:
                    result.month = temp;
                    state = CREATED_AT_EXPECT_DATE;
                    break;
                case CREATED_AT_EXPECT_DATE:
                    result.day = temp;
                    state = CREATED_AT_EXPECT_HOUR;
                    break;
                case CREATED_AT_EXPECT_HOUR:
                    result.hour = temp;
                    state = CREATED_AT_EXPECT_MINUTE;
                    break;
                case CREATED_AT_EXPECT_MINUTE:
                    result.minute = temp;
                    state = CREATED_AT_EXPECT_SECOND;
                    break;
                case CREATED_AT_EXPECT_SECOND:
                    break;
            }
            temp = 0;
        } else 
        {
            temp *= 10;
            temp += (currentWord.TabWord[i] - '0');
        }
    }

    if (state == CREATED_AT_EXPECT_SECOND)
    {
        result.second = temp;
    }

    return result;
}

void buildDataPath(char *dest, const char *filename) {
    int i = 0;
    const char *prefix = "data/";
    
    // Copy "data/"
    while (prefix[i] != '\0') {
        dest[i] = prefix[i];
        i++;
    }
    
    // Copy filename
    int j = 0;
    while (filename[j] != '\0') {
        dest[i] = filename[j];
        i++;
        j++;
    }
    
    dest[i] = '\0';
}