#ifndef CHECKOUT_H
#define CHECKOUT_H

#include <stdint.h>
#include <stddef.h>
#include "room.h"

/**
 * @brief Structure representing a checkout record.
 */
typedef struct Checkout {
    uint16_t checkoutId;       /**< Unique identifier for the checkout. */
    uint16_t guestId;          /**< ID of the guest checking out. */
    uint16_t roomId;           /**< Room number being vacated. */
    char date[11];             /**< Checkout date in YYYY-MM-DD format. */
    struct Checkout* next;     /**< Pointer to the next checkout record. */
} Checkout;

/**
 * @brief Finds a room by its ID from the given array of rooms.
 *
 * @param rooms Array of rooms.
 * @param roomCount Number of rooms in the array.
 * @param roomId ID of the room to find.
 * @return Room* Pointer to the matching Room structure, or NULL if not found.
 */
Room* findRoomById(Room* rooms, size_t roomCount, uint16_t roomId);

/**
 * @brief Adds a new checkout record to the system.
 *
 * @param guestId ID of the guest checking out.
 * @param roomId Room number being vacated.
 * @param date Checkout date in YYYY-MM-DD format.
 * @param rooms Array of rooms for status update.
 * @param roomCount Number of rooms in the array.
 */
void addCheckout(uint16_t guestId, uint16_t roomId, const char* date, Room* rooms, size_t roomCount);

/**
 * @brief Performs checkout and automatically generates a bill.
 *
 * @param guestId ID of the guest checking out.
 * @param roomId Room number being vacated.
 * @param checkinDate Check-in date in YYYY-MM-DD format.
 * @param checkoutDate Checkout date in YYYY-MM-DD format.
 * @param rooms Array of rooms for status update.
 * @param roomCount Number of rooms in the array.
 */
void addCheckoutWithBilling(uint16_t guestId, uint16_t roomId, const char* checkinDate,
                            const char* checkoutDate, Room* rooms, size_t roomCount);

/**
 * @brief Displays all recorded checkouts.
 */
void displayCheckouts(void);

/**
 * @brief Finds a checkout record by its ID.
 *
 * @param checkoutId ID of the checkout to find.
 * @return Checkout* Pointer to the checkout record, or NULL if not found.
 */
Checkout* findCheckoutById(uint16_t checkoutId);

/**
 * @brief Frees memory allocated for all checkout records.
 */
void freeCheckouts(void);

/**
 * @brief Gets pointer to the checkout list head (for persistence).
 *
 * @return Checkout** Pointer to the head pointer.
 */
Checkout** getCheckoutHead(void);

/**
 * @brief Gets pointer to the next checkout ID counter (for persistence).
 *
 * @return uint16_t* Pointer to the next ID counter.
 */
uint16_t* getNextCheckoutId(void);

#endif // CHECKOUT_H
