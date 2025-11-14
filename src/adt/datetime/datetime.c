#include "adt/datetime/datetime.h"


dateTime createDateTime(int year, int month, int day, int hour, int minute)
{
    dateTime dt;
    Year(dt) = year;
    Month(dt) = month;
    Day(dt) = day;
    Hour(dt) = hour;
    Minute(dt) = minute;
    return dt;
}