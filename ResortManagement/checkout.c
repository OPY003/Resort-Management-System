#include "checkout.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "config.h"
#include "billing.h"
#include <time.h>

static Checkout *head = NULL;
static uint16_t nextCheckoutId = 1;

/**
 * @brief Finds a room by its ID from the given array of rooms.
 *
 * @param rooms Array of rooms to search.
 * @param roomCount Number of rooms in the array.
 * @param roomId ID of the room to find.
 * @return Room* Pointer to the matching Room structure, or NULL if not found.
 */
Room *findRoomById(Room *rooms, size_t roomCount, uint16_t roomId)
{
    if (!rooms || roomCount == 0)
    {
        return NULL;
    }

    for (size_t i = 0; i < roomCount; i++)
    {
        if (rooms[i].number == roomId)
        {
            return &rooms[i];
        }
    }
    return NULL;
}

/**
 * @brief Validates the date string format (YYYY-MM-DD).
 *
 * @param date Date string to validate.
 * @return int Returns 1 if valid, 0 otherwise.
 */
static int isValidDateFormat(const char *date)
{
    if (!date || strlen(date) != 10)
    {
        return 0;
    }

    /* Check format: YYYY-MM-DD */
    if (date[4] != '-' || date[7] != '-')
    {
        return 0;
    }

    /* Check that all other characters are digits */
    for (int i = 0; i < 10; i++)
    {
        if (i != 4 && i != 7)
        {
            if (date[i] < '0' || date[i] > '9')
            {
                return 0;
            }
        }
    }

    return 1;
}

/**
 * @brief Adds a new checkout record to the system.
 *
 * Validates input parameters, checks room availability, updates room status,
 * and creates a new checkout record in the linked list.
 *
 * @param guestId ID of the guest checking out.
 * @param roomId Room number being vacated.
 * @param date Checkout date in YYYY-MM-DD format (can be NULL).
 * @param rooms Array of rooms for status update.
 * @param roomCount Number of rooms in the array.
 */
void addCheckout(uint16_t guestId, uint16_t roomId, const char *date, Room *rooms, size_t roomCount)
{
    /* Validate input parameters */
    if (!rooms || roomCount == 0)
    {
        fprintf(stderr, "Error: Invalid rooms array or count.\n");
        return;
    }

    /* Find the room */
    Room *room = findRoomById(rooms, roomCount, roomId);
    if (!room)
    {
        printf("Error: Room %u not found.\n", (unsigned)roomId);
        return;
    }

    /* Check if room is actually occupied */
    if (!room->status.occupied)
    {
        printf("Error: Room %u is not currently occupied.\n", (unsigned)roomId);
        return;
    }

    /* Validate date format if provided */
    if (date && !isValidDateFormat(date))
    {
        printf("Warning: Invalid date format. Expected YYYY-MM-DD. Proceeding without date.\n");
        date = NULL;
    }

    /* Allocate memory for new checkout record */
    Checkout *newNode = (Checkout *)malloc(sizeof(Checkout));
    if (!newNode)
    {
        fprintf(stderr, "Error: Memory allocation failed for checkout.\n");
        return;
    }

    /* Initialize checkout record */
    newNode->checkoutId = nextCheckoutId++;
    newNode->guestId = guestId;
    newNode->roomId = roomId;

    /* Copy date string safely */
    if (date)
    {
        strncpy(newNode->date, date, sizeof(newNode->date) - 1);
        newNode->date[sizeof(newNode->date) - 1] = '\0';
    }
    else
    {
        newNode->date[0] = '\0';
    }

    /* Add to linked list */
    newNode->next = head;
    head = newNode;

    /* Update room status */
    room->status.occupied = 0;
    room->status.dirty = 1;
    room->status.reserved = 0;

    printf("Checkout successful. ID: %u | Room %u marked as unoccupied and dirty.\n",
           (unsigned)newNode->checkoutId, (unsigned)roomId);
}

/* Helper: compute days between YYYY-MM-DD dates (inclusive of checkout day).
 * Returns 0 on parse error or if dates equal, otherwise number of days.
 */
static int days_between(const char *checkin, const char *checkout)
{
    if (!checkin || !checkout)
        return 0;
    struct tm tm1 = {0}, tm2 = {0};
    if (sscanf(checkin, "%4d-%2d-%2d", &tm1.tm_year, &tm1.tm_mon, &tm1.tm_mday) != 3)
        return 0;
    if (sscanf(checkout, "%4d-%2d-%2d", &tm2.tm_year, &tm2.tm_mon, &tm2.tm_mday) != 3)
        return 0;
    tm1.tm_year -= 1900;
    tm1.tm_mon -= 1;
    tm1.tm_hour = 12;
    tm2.tm_year -= 1900;
    tm2.tm_mon -= 1;
    tm2.tm_hour = 12;
    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);
    if (t1 == (time_t)-1 || t2 == (time_t)-1)
        return 0;
    double diff = difftime(t2, t1);
    int days = (int)(diff / (60 * 60 * 24));
    if (days < 0)
        return 0;
    return days > 0 ? days : 1;
}

void addCheckoutWithBilling(uint16_t guestId, uint16_t roomId, const char *checkinDate,
                            const char *checkoutDate, Room *rooms, size_t roomCount)
{
    /* Add checkout record */
    addCheckout(guestId, roomId, checkoutDate, rooms, roomCount);

    /* Find room price */
    Room *room = findRoomById(rooms, roomCount, roomId);
    uint32_t price = room ? room->price : DEFAULT_ROOM_PRICE;

    /* Compute days stayed */
    int days = days_between(checkinDate, checkoutDate);
    if (days <= 0)
        days = 1;

    /* Generate bill */
    generateBill(guestId, roomId, price, (uint8_t)days, checkoutDate ? checkoutDate : "");
}

/**
 * @brief Displays all recorded checkouts.
 *
 * Iterates through the checkout linked list and prints all checkout records.
 * If no checkouts exist, displays an appropriate message.
 */
void displayCheckouts(void)
{
    Checkout *current = head;
    if (!current)
    {
        printf("No checkouts found.\n");
        return;
    }

    printf("\n---- Checkout List ----\n");
    while (current)
    {
        printf("Checkout ID: %u | Guest: %u | Room: %u | Date: %s\n",
               (unsigned)current->checkoutId,
               (unsigned)current->guestId,
               (unsigned)current->roomId,
               current->date[0] ? current->date : "N/A");
        current = current->next;
    }
    printf("----------------------\n");
}

/**
 * @brief Frees memory allocated for all checkout records.
 *
 * Iterates through the checkout linked list and frees all allocated memory.
 * Resets the head pointer to NULL after cleanup.
 */
void freeCheckouts(void)
{
    Checkout *current = head;
    while (current)
    {
        Checkout *temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
    nextCheckoutId = 1; /* Reset ID counter for consistency */
}

Checkout **getCheckoutHead(void)
{
    return &head;
}

uint16_t *getNextCheckoutId(void)
{
    return &nextCheckoutId;
}
