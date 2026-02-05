#include "billing.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

void generateBill(uint16_t guestId, uint16_t roomId, uint32_t pricePerDay, uint8_t days, const char *date)
{
    if (days == 0)
    {
        fprintf(stderr, "generateBill: days is zero; nothing to bill\n");
        return;
    }

    Bill bill = {0};
    bill.guestId = guestId;
    bill.roomId = roomId;
    bill.amount = (uint32_t)pricePerDay * (uint32_t)days;

    if (date)
    {
        strncpy(bill.date, date, sizeof(bill.date) - 1);
        bill.date[sizeof(bill.date) - 1] = '\0';
    }
    else
    {
        bill.date[0] = '\0';
    }

    printf("\n--- Bill ---\nGuest ID: %" PRIu16 "\nRoom ID: %" PRIu16 "\nDate: %s\nAmount: $%" PRIu32 "\n",
           bill.guestId, bill.roomId, bill.date, bill.amount);
}
