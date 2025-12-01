#ifndef DATETIME_H
#define DATETIME_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
#define Second(dt)  (dt).second

DateTime createDateTime(int year, int month, int day, int hour, int minute, int second);

DateTime getCurrentDateTime();

char* dateTimeToString(DateTime dt);

int compareDateTime(DateTime dt1, DateTime dt2);

#endif
