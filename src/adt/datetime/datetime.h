#include <stdio.h>

typedef struct
{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
}DateTime;

#define Year(dt)    (dt).year
#define Month(dt)   (dt).month
#define Day(dt)     (dt).day
#define Hour(dt)    (dt).hour
#define Minute(dt)  (dt).minute

DateTime createDateTime(int year, int month, int day, int hour, int minute);