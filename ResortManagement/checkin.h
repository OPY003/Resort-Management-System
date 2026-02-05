#ifndef CHECKIN_H
#define CHECKIN_H

#include <stdint.h>
#include <stdlib.h>
#include "room.h"
#include "guest.h"

/**
 * @brief Structure representing a check-in record.
 */
typedef struct Checkin
{
    uint16_t checkinId;    /**< Unique identifier for the check-in. */
    uint16_t guestId;      /**< ID of the guest who checked in. */
    uint16_t roomId;       /**< Room number assigned to the guest. */
    char checkinDate[11];  /**< Check-in date in YYYY-MM-DD format. */
    char checkoutDate[11]; /**< Expected check-out date in YYYY-MM-DD format. */
    struct Checkin *next;  /**< Pointer to the next check-in record. */
} Checkin;

/**
 * @brief Adds a new check-in record to the system.
 *
 * @param guestId ID of the guest checking in.
 * @param roomId Room number assigned to the guest.
 * @param checkinDate Date of check-in (YYYY-MM-DD format).
 * @param checkoutDate Expected check-out date (YYYY-MM-DD format).
 * @param rooms Array of available rooms.
 * @param roomCount Number of rooms in the array.
 */
void addCheckin(uint16_t guestId, uint16_t roomId, const char *checkinDate, const char *checkoutDate, Room *rooms, size_t roomCount);

/**
 * @brief Displays all active check-in records.
 */
void displayCheckins(void);

/**
 * @brief Frees the memory allocated for check-in records.
 */
void freeCheckins(void);

/* Persistence helpers: access list head and next ID counter */
Checkin **getCheckinHead(void);
uint16_t *getNextCheckinId(void);

#endif // CHECKIN_H

/* Find a checkin record by guest ID */
Checkin *findCheckinByGuest(uint16_t guestId);
