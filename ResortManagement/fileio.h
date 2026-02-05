#ifndef FILEIO_H
#define FILEIO_H

#include <stddef.h>
#include <stdint.h>
#include "room.h"
#include "guest.h"
#include "checkin.h"
#include "reservation.h"
#include "login.h"
#include "resort.h"
#include "checkout.h"
#include "billing.h"

/**
 * @brief Saves room data to a file.
 *
 * @param rooms Array of Room structures to save.
 * @param count Number of rooms in the array.
 * @param filename Name of the file to save the data to.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int saveRoomsToFile(Room* rooms, size_t count, const char* filename);

/**
 * @brief Loads room data from a file.
 *
 * @param rooms Array to populate with room data.
 * @param count Maximum number of rooms to load.
 * @param filename Name of the file to read the data from.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int loadRoomsFromFile(Room* rooms, size_t count, const char* filename);

/**
 * @brief Saves guest data to a file.
 *
 * @param guests Array of Guest structures to save.
 * @param count Number of guests in the array.
 * @param filename Name of the file to save the data to.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int saveGuestsToFile(Guest* guests, size_t count, const char* filename);

/**
 * @brief Loads guest data from a file.
 *
 * @param guests Array to populate with guest data.
 * @param count Maximum number of guests to load.
 * @param filename Name of the file to read the data from.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int loadGuestsFromFile(Guest* guests, size_t count, const char* filename);

/**
 * @brief Saves reservation linked list to a file.
 *
 * @param head Pointer to the head of the reservation linked list.
 * @param filename Name of the file to save the data to.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int saveReservationsToFile(Reservation* head, const char* filename);

/**
 * @brief Loads reservations from a file into a linked list.
 *
 * @param head Pointer to the head pointer of the reservation list.
 * @param nextId Pointer to store the next available reservation ID.
 * @param filename Name of the file to read the data from.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int loadReservationsToList(Reservation** head, uint16_t* nextId, const char* filename);

/**
 * @brief Saves check-in linked list to a file.
 *
 * @param head Pointer to the head of the check-in linked list.
 * @param filename Name of the file to save the data to.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int saveCheckinsToFile(Checkin* head, const char* filename);

/**
 * @brief Loads check-ins from a file into a linked list.
 *
 * @param head Pointer to the head pointer of the check-in list.
 * @param nextId Pointer to store the next available check-in ID.
 * @param filename Name of the file to read the data from.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int loadCheckinsToList(Checkin** head, uint16_t* nextId, const char* filename);

/**
 * @brief Saves checkout linked list to a file.
 *
 * @param head Pointer to the head of the checkout linked list.
 * @param filename Name of the file to save the data to.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int saveCheckoutsToFile(Checkout* head, const char* filename);

/**
 * @brief Loads checkouts from a file into a linked list.
 *
 * @param head Pointer to the head pointer of the checkout list.
 * @param nextId Pointer to store the next available checkout ID.
 * @param filename Name of the file to read the data from.
 * @return 0 on success, -1 on failure (errno will be set).
 */
int loadCheckoutsToList(Checkout** head, uint16_t* nextId, const char* filename);

#endif // FILEIO_H
