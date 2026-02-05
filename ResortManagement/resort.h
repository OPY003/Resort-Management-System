#ifndef RESORT_H
#define RESORT_H

#include <stdint.h>
#include "config.h"

/**
 * @brief Structure representing a resort with its basic details and services.
 */
typedef struct {
    char name[50];                        /**< Name of the resort (max 49 characters + null). */
    char location[100];                   /**< Location of the resort (max 99 characters + null). */
    char services[MAX_SERVICES][50];      /**< List of services offered by the resort. */

    uint8_t serviceCount : 4;             /**< Number of services added (max 15). */
    uint8_t reserved : 4;                 /**< Reserved bits for future use. */
} Resort;

/**
 * @brief Initializes a resort with the given name and location.
 *
 * @param resort Pointer to the Resort structure to initialize.
 * @param name Name of the resort.
 * @param location Location of the resort.
 */
void initializeResort(Resort* resort, const char* name, const char* location);

/**
 * @brief Adds a new service to the resort.
 *
 * @param resort Pointer to the Resort structure.
 * @param serviceName Name of the service to add.
 */
void addService(Resort* resort, const char* serviceName);

#endif // RESORT_H
