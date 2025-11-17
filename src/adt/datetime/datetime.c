#include "adt/datetime/datetime.h"
// #include "datetime.h"


DateTime createDateTime(int year, int month, int day, int hour, int minute, int second)
{
    DateTime dt;
    Year(dt) = year;
    Month(dt) = month;
    Day(dt) = day;
    Hour(dt) = hour;
    Minute(dt) = minute;
    Second(dt) = second;
    return dt;
}