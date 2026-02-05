#ifndef GUEST_H
#define GUEST_H

#include <stdint.h>
#include <stddef.h>
#include "config.h"

/**
 * @brief Structure representing a guest in the resort.
 */
typedef struct {
    char name[MAX_NAME_LENGTH];        /**< Guest's full name (max length defined in config). */
    char contact[MAX_CONTACT_LENGTH];  /**< Guest's contact details (e.g., phone or email). */
    uint32_t roomNumber;               /**< Room number assigned to the guest. */
    uint16_t id;                       /**< Unique identifier for the guest. */
} Guest;

/**
 * @brief Initializes a guest with the provided name, contact, and ID.
 *
 * @param guest Pointer to the Guest structure to initialize.
 * @param name Guest's full name.
 * @param contact Guest's contact information.
 * @param id Unique identifier to assign to the guest.
 */
void initializeGuest(Guest* guest, const char* name, const char* contact, uint16_t id);

/* Guest management helpers used by the menu */
uint16_t getNextGuestId(Guest* guests, size_t maxGuests);
void addGuest(Guest* guests, size_t maxGuests, const char* name, const char* contact, uint16_t id);
void removeGuest(Guest* guests, size_t maxGuests, uint16_t id);
void updateGuestContact(Guest* guests, size_t maxGuests, uint16_t id, const char* contact);
void displayAllGuests(Guest* guests, size_t maxGuests);
void searchGuestByName(Guest* guests, size_t maxGuests, const char* name);
void assignGuestToRoom(Guest* guests, size_t maxGuests, uint16_t guestId, uint32_t roomNumber);
void unassignGuestFromRoom(Guest* guests, size_t maxGuests, uint16_t guestId);

#endif // GUEST_H
