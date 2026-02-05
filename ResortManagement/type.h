#ifndef TYPE_H
#define TYPE_H

#include "types.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @file type.h
 * @brief Header file for date utility functions.
 */

/**
 * @brief Validates a date structure.
 *
 * @param date Pointer to the Date structure to validate.
 * @return true if the date is valid, false otherwise.
 */
bool is_valid_date(const Date *date);

/**
 * @brief Gets the current system date.
 *
 * @return Date structure containing the current date.
 */
Date get_current_date();

/**
 * @brief Compares two dates.
 *
 * @param date1 Pointer to the first date.
 * @param date2 Pointer to the second date.
 * @return -1 if date1 < date2, 0 if equal, 1 if date1 > date2.
 */
int compare_dates(const Date *date1, const Date *date2);

/**
 * @brief Calculates the difference in days between two dates.
 *
 * @param date1 Pointer to the first date.
 * @param date2 Pointer to the second date.
 * @return Number of days (date2 - date1).
 */
int date_difference(const Date *date1, const Date *date2);

/**
 * @brief Adds a specified number of days to a date.
 *
 * @param date Pointer to the base date.
 * @param days Number of days to add.
 * @return Date structure with the added days.
 */
Date add_days_to_date(const Date *date, int days);

/**
 * @brief Converts a Date structure to a string.
 *
 * @param date Pointer to the Date structure to convert.
 * @param buffer Buffer to store the string representation.
 * @param buffer_size Size of the buffer.
 * @return SUCCESS on success, FAILURE on failure.
 */
Status date_to_string(const Date *date, char *buffer, size_t buffer_size);

/**
 * @brief Parses a date string into a Date structure.
 *
 * @param str String in YYYY-MM-DD format.
 * @param date Pointer to the Date structure to populate.
 * @return SUCCESS on success, INVALID_INPUT on failure.
 */
Status string_to_date(const char *str, Date *date);

#endif // TYPE_H

