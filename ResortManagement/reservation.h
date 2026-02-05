#ifndef RESERVATION_H
#define RESERVATION_H

#include <stdint.h>

/**
 * @brief Structure representing a room reservation.
 */
typedef struct Reservation {
    uint16_t reservationId;         /**< Unique identifier for the reservation. */
    uint16_t guestId;               /**< ID of the guest making the reservation. */
    uint16_t roomId;                /**< Room number reserved. */
    char date[11];                  /**< Reservation date in YYYY-MM-DD format. */
    struct Reservation* next;       /**< Pointer to the next reservation record. */
} Reservation;

/**
 * @brief Adds a new reservation to the system.
 *
 * @param guestId ID of the guest making the reservation.
 * @param roomId Room number being reserved.
 * @param date Reservation date in YYYY-MM-DD format.
 */
void addReservation(uint16_t guestId, uint16_t roomId, const char* date);

/**
 * @brief Displays all existing reservations.
 */
void viewReservation(void);

/**
 * @brief Frees memory allocated for all reservation records.
 */
void freeReservations(void);

/**
 * @brief Cancel a reservation by reservation ID.
 */
void cancelReservation(uint16_t reservationId);

/* For persistence helpers: return pointer-to-head and pointer-to-next-id */
Reservation** getReservationHead(void);
uint16_t* getNextReservationId(void);

#endif // RESERVATION_H
