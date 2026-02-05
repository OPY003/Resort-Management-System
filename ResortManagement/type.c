#include "types.h"
#include <string.h>
#include <time.h>
#include <stdio.h>

// Function to validate a date
bool is_valid_date(const Date *date)
{
    if (date == NULL)
        return false;

    // Basic range checks
    if (date->month < 1 || date->month > 12)
        return false;
    if (date->day < 1 || date->day > 31)
        return false;
    if (date->year < 1900 || date->year > 2100)
        return false;

    // Month-specific day checks
    switch (date->month)
    {
    case 4:
    case 6:
    case 9:
    case 11:
        if (date->day > 30)
            return false;
        break;
    case 2:
        // Leap year check for February
        if ((date->year % 400 == 0) ||
            (date->year % 100 != 0 && date->year % 4 == 0))
        {
            if (date->day > 29)
                return false;
        }
        else
        {
            if (date->day > 28)
                return false;
        }
        break;
    }

    return true;
}

// Function to get current date
Date get_current_date()
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    Date current_date = {
        .day = (uint8_t)tm.tm_mday,
        .month = (uint8_t)(tm.tm_mon + 1),
        .year = (uint16_t)(tm.tm_year + 1900)};

    return current_date;
}

// Function to compare two dates
// Returns -1 if date1 < date2, 0 if equal, 1 if date1 > date2
int compare_dates(const Date *date1, const Date *date2)
{
    if (date1->year != date2->year)
    {
        return (date1->year < date2->year) ? -1 : 1;
    }
    if (date1->month != date2->month)
    {
        return (date1->month < date2->month) ? -1 : 1;
    }
    if (date1->day != date2->day)
    {
        return (date1->day < date2->day) ? -1 : 1;
    }
    return 0;
}

// Function to calculate days between two dates
// Returns number of days (date2 - date1)
int date_difference(const Date *date1, const Date *date2)
{
    struct tm tm1 = {
        .tm_year = date1->year - 1900,
        .tm_mon = date1->month - 1,
        .tm_mday = date1->day,
        .tm_hour = 0,
        .tm_min = 0,
        .tm_sec = 0};

    struct tm tm2 = {
        .tm_year = date2->year - 1900,
        .tm_mon = date2->month - 1,
        .tm_mday = date2->day,
        .tm_hour = 0,
        .tm_min = 0,
        .tm_sec = 0};

    time_t time1 = mktime(&tm1);
    time_t time2 = mktime(&tm2);

    if (time1 == -1 || time2 == -1)
    {
        return 0;
    }

    double diff = difftime(time2, time1) / (60 * 60 * 24);
    return (int)diff;
}

// Function to add days to a date
Date add_days_to_date(const Date *date, int days)
{
    struct tm tm = {
        .tm_year = date->year - 1900,
        .tm_mon = date->month - 1,
        .tm_mday = date->day + days,
        .tm_hour = 0,
        .tm_min = 0,
        .tm_sec = 0};

    mktime(&tm); // Normalize the tm structure

    Date result = {
        .day = (uint8_t)tm.tm_mday,
        .month = (uint8_t)(tm.tm_mon + 1),
        .year = (uint16_t)(tm.tm_year + 1900)};

    return result;
}

// Function to format date as string (YYYY-MM-DD)
Status date_to_string(const Date *date, char *buffer, size_t buffer_size)
{
    if (buffer_size < 11)
    { // Need at least 10 chars + null terminator
        return FAILURE;
    }

    snprintf(buffer, buffer_size, "%04u-%02u-%02u",
             date->year, date->month, date->day);
    return SUCCESS;
}

// Function to parse date from string (YYYY-MM-DD)
Status string_to_date(const char *str, Date *date)
{
    if (str == NULL || date == NULL)
    {
        return INVALID_INPUT;
    }

    int year, month, day;
    if (sscanf(str, "%d-%d-%d", &year, &month, &day) != 3)
    {
        return INVALID_INPUT;
    }

    // Basic validation
    if (year < 1900 || year > 2100 ||
        month < 1 || month > 12 ||
        day < 1 || day > 31)
    {
        return INVALID_INPUT;
    }

    date->year = (uint16_t)year;
    date->month = (uint8_t)month;
    date->day = (uint8_t)day;

    if (!is_valid_date(date))
    {
        return INVALID_INPUT;
    }

    return SUCCESS;
}
