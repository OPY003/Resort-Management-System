#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file types.h
 * @brief Common type definitions for the resort management system.
 */

/**
 * @brief Status enumeration for function return values.
 */
typedef enum
{
    SUCCESS,        /**< Operation completed successfully. */
    FAILURE,        /**< Operation failed. */
    INVALID_INPUT,  /**< Invalid input provided. */
    MEMORY_ERROR    /**< Memory allocation error. */
} Status;

/**
 * @brief Structure representing a date.
 */
typedef struct
{
    uint8_t day;    /**< Day of the month (1-31). */
    uint8_t month;  /**< Month of the year (1-12). */
    uint16_t year;  /**< Year (e.g., 2024). */
} __attribute__((packed)) Date;

#endif // TYPES_H
