#ifndef CONFIG_H
#define CONFIG_H

/**
 * @file config.h
 * @brief Contains global configuration constants for the hotel/resort management system.
 */

/** @name Maximum Capacities
 *  @{
 */
#define MAX_ROOMS 1000              /**< Maximum number of rooms supported. */
#define MAX_GUESTS 1200             /**< Maximum number of guests supported. */
#define MAX_SERVICES 10             /**< Maximum number of services offered by the resort. */
#define MAX_STAFF 50                /**< Maximum number of staff members. */
#define MAX_USERS 50                /**< Maximum number of system users (login accounts). */
/** @} */

/** @name Default Values
 *  @{
 */
#define INVALID_ROOM_NUMBER 0xFFFFFFFF  /**< Value representing an invalid room number. */
#define DEFAULT_ROOM_PRICE 100          /**< Default price per day for a room. */
/** @} */

/** @name String Length Limits
 *  @{
 */
#define MAX_NAME_LENGTH 64             /**< Maximum length for a person's name. */
#define MAX_CONTACT_LENGTH 32          /**< Maximum length for contact information. */
#define MAX_USERNAME_LENGTH 32         /**< Maximum length for a username. */
#define MAX_PASSWORD_LENGTH 32         /**< Maximum length for a password. */
#define MAX_SERVICE_NAME_LENGTH 64     /**< Maximum length for a service name. */
#define MAX_RESORT_NAME_LENGTH 64      /**< Maximum length for the resort name. */
#define MAX_LOCATION_LENGTH 64         /**< Maximum length for a resort location. */
/** @} */

/** @name Default Login Credentials
 *  @note These are for testing purposes only and should be secured in real applications.
 *  @{
 */
#define MANAGER_DEFAULT_USERNAME "admin"         /**< Default username for manager login. */
#define MANAGER_DEFAULT_PASSWORD "admin123"      /**< Default password for manager login. */
#define RECEPTIONIST_DEFAULT_USERNAME "reception" /**< Default username for receptionist login. */
#define RECEPTIONIST_DEFAULT_PASSWORD "guest123"  /**< Default password for receptionist login. */
/** @} */

/** @name File Paths
 *  @brief Use project-relative `data/` directory for portability.
 *  @{
 */
#define ROOMS_FILE_PATH         "data/rooms.bin"
#define GUESTS_FILE_PATH        "data/guests.bin"
#define RESERVATIONS_FILE_PATH  "data/reservations.bin"
#define CHECKINS_FILE_PATH      "data/checkins.bin"
#define CHECKOUTS_FILE_PATH     "data/checkouts.bin"
#define BILLING_FILE_PATH       "data/billing.bin"
#define USERS_FILE_PATH         "data/users.bin"
#define RESORT_INFO_FILE_PATH   "data/resort.bin"
/** @} */

#endif // CONFIG_H
