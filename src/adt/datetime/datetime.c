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

DateTime getCurrentDateTime() {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    
    return createDateTime(
        tm.tm_year + 1900, 
        tm.tm_mon + 1, 
        tm.tm_mday, 
        tm.tm_hour, 
        tm.tm_min, 
        tm.tm_sec
    );
}

char* dateTimeToString(DateTime dt) {
    char* buffer = (char*)malloc(20 * sizeof(char)); 
    sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d", 
            Year(dt), Month(dt), Day(dt), 
            Hour(dt), Minute(dt), Second(dt));
    return buffer;
}

int compareDateTime(DateTime dt1, DateTime dt2) {
    if (dt1.year != dt2.year) {
        return dt1.year - dt2.year;
    }
    if (dt1.month != dt2.month) {
        return dt1.month - dt2.month;
    }
    if (dt1.day != dt2.day) {
        return dt1.day - dt2.day;
    }
    if (dt1.hour != dt2.hour) {
        return dt1.hour - dt2.hour;
    }
    if (dt1.minute != dt2.minute) {
        return dt1.minute - dt2.minute;
    }
    if (dt1.second != dt2.second) {
        return dt1.second - dt2.second;
    }
    return 0;
}