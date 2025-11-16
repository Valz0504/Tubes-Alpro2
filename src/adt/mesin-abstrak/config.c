// #include "config.h"
#include "adt/mesin-abstrak/config.h"

boolean isUserID() {
    char pattern[4] = "USER";
    for (int i = 0; i < 4; i++) {
        if (currentWord.TabWord[i] != pattern[i]) return false;
    }
    return true;
}

boolean isPostID() {
    return (currentWord.TabWord[0] == 'P');
}

boolean isSubgrodditID() {
    return (currentWord.TabWord[0] == 'S');
}

boolean isTargetPost() {
    return (strncmp(currentWord.TabWord, "POST", 4) == 0);
}

boolean isUpVote() {
    return (strncmp(currentWord.TabWord, "UPVOTE", 6) == 0);
}

int parseUserID() {
    int result = 0;
    for (int i = 4; i < currentWord.Length; i++) {
        result *= 10;
        result += (currentWord.TabWord[i] - '0');
    }
    return result;
}

int parsePostID() {
    int result = 0;
    for (int i = 1; i < currentWord.Length; i++) {
        result *= 10;
        result += (currentWord.TabWord[i] - '0');
    }
    return result;
}

int parseSubgrodditID() {
    int result = 0;
    for (int i = 1; i < currentWord.Length; i++) {
        result *= 10;
        result += (currentWord.TabWord[i] - '0');
    }
    return result;
}

int parseInteger() {
    int result = 0;
    for (int i = 0; i < currentWord.Length; i++) {
        result *= 10;
        result += (currentWord.TabWord[i] - '0');
    }
    return result;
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