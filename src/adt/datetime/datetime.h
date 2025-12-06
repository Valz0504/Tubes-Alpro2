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

/***************** CONSTRUCTOR *****************/

/**
 * Create a DateTime object with specified values.
 * Initializes a DateTime structure with the provided date and time components.
 *
 * @param year the year value
 * @param month the month value (1-12)
 * @param day the day value (1-31)
 * @param hour the hour value (0-23)
 * @param minute the minute value (0-59)
 * @param second the second value (0-59)
 * @return a DateTime object with the specified values
 */
DateTime createDateTime(int year, int month, int day, int hour, int minute, int second);

/**
 * Get the current system date and time.
 * Retrieves the current date and time from the system clock
 * and returns it as a DateTime object.
 *
 * @return a DateTime object representing the current date and time
 */
DateTime getCurrentDateTime();

/***************** CONVERSION *****************/

/**
 * Convert a DateTime object to a formatted string.
 * Formats the DateTime as a human-readable string in the format:
 * "YYYY-MM-DD HH:MM:SS" or similar format.
 *
 * @param dt the DateTime object to convert
 * @return a pointer to a string representation of the DateTime
 */
char* dateTimeToString(DateTime dt);

/***************** COMPARISON *****************/

/**
 * Compare two DateTime objects.
 * Determines the chronological order of two DateTime objects.
 *
 * @param dt1 the first DateTime object
 * @param dt2 the second DateTime object
 * @return negative value if dt1 < dt2, 0 if dt1 == dt2, positive value if dt1 > dt2
 */
int compareDateTime(DateTime dt1, DateTime dt2);

#endif
