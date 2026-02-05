#ifndef BILLING_H
#define BILLING_H

#include <stdint.h>

/**
 * @brief Structure representing a billing record.
 */
typedef struct {
    uint16_t guestId;     /**< ID of the guest being billed. */
    uint16_t roomId;      /**< Room number associated with the bill. */
    uint32_t amount;      /**< Total billing amount. */
    char date[11];        /**< Billing date in YYYY-MM-DD format. */
} Bill;

/**
 * @brief Generates and stores a billing record.
 *
 * @param guestId ID of the guest being billed.
 * @param roomId Room number used by the guest.
 * @param pricePerDay Price per day for the room.
 * @param days Number of days stayed.
 * @param date Billing date in YYYY-MM-DD format.
 */
void generateBill(uint16_t guestId, uint16_t roomId, uint32_t pricePerDay, uint8_t days, const char* date);

#endif // BILLING_H
