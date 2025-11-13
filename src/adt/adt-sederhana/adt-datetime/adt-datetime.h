#include <stdio.h>
#include <time.h>

typedef struct
{
    int year;
    int month;
    int day;
    int hour;
    int minute;
}dateTime;

#define Year(dt)    (dt).year
#define Month(dt)   (dt).month
#define Day(dt)     (dt).day
#define Hour(dt)    (dt).hour
#define Minute(dt)  (dt).minute

dateTime createDateTime(int year, int month, int day, int hour, int minute);