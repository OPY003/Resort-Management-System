#include "checkin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

static Checkin *head = NULL;
static uint16_t nextCheckinId = 1;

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
 * @brief Finds a room by its ID from the given array of rooms.
 *
 * @param rooms Array of rooms to search.
 * @param roomCount Number of rooms in the array.
 * @param roomId ID of the room to find.
 * @return Room* Pointer to the matching Room structure, or NULL if not found.
 */
static Room *findRoomById(Room *rooms, size_t roomCount, uint16_t roomId)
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
 * @brief Adds a new check-in record to the system.
 *
 * Validates input parameters, checks room availability, updates room status,
 * and creates a new check-in record in the linked list.
 *
 * @param guestId ID of the guest checking in.
 * @param roomId Room number assigned to the guest.
 * @param checkinDate Date of check-in (YYYY-MM-DD format).
 * @param checkoutDate Expected check-out date (YYYY-MM-DD format).
 * @param rooms Array of rooms for status update.
 * @param roomCount Number of rooms in the array.
 */
void addCheckin(uint16_t guestId, uint16_t roomId, const char *checkinDate, const char *checkoutDate, Room *rooms, size_t roomCount)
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

    /* Check if room is already occupied */
    if (room->status.occupied)
    {
        printf("Error: Room %u is already occupied.\n", (unsigned)roomId);
        return;
    }

    /* Validate date formats if provided */
    if (checkinDate && !isValidDateFormat(checkinDate))
    {
        printf("Warning: Invalid check-in date format. Expected YYYY-MM-DD. Proceeding without date.\n");
        checkinDate = NULL;
    }

    if (checkoutDate && !isValidDateFormat(checkoutDate))
    {
        printf("Warning: Invalid check-out date format. Expected YYYY-MM-DD. Proceeding without date.\n");
        checkoutDate = NULL;
    }

    /* Allocate memory for new check-in record */
    Checkin *newNode = (Checkin *)malloc(sizeof(Checkin));
    if (!newNode)
    {
        fprintf(stderr, "Error: Memory allocation failed for check-in.\n");
        return;
    }

    /* Initialize check-in record */
    newNode->checkinId = nextCheckinId++;
    newNode->guestId = guestId;
    newNode->roomId = roomId;

    /* Copy date strings safely */
    if (checkinDate)
    {
        strncpy(newNode->checkinDate, checkinDate, sizeof(newNode->checkinDate) - 1);
        newNode->checkinDate[sizeof(newNode->checkinDate) - 1] = '\0';
    }
    else
    {
        newNode->checkinDate[0] = '\0';
    }

    if (checkoutDate)
    {
        strncpy(newNode->checkoutDate, checkoutDate, sizeof(newNode->checkoutDate) - 1);
        newNode->checkoutDate[sizeof(newNode->checkoutDate) - 1] = '\0';
    }
    else
    {
        newNode->checkoutDate[0] = '\0';
    }

    /* Add to linked list */
    newNode->next = head;
    head = newNode;

    /* Update room status */
    room->status.occupied = 1;
    room->status.reserved = 0; /* Clear reservation when checking in */

    printf("Check-in successful. ID: %u | Guest: %u | Room %u marked as occupied.\n",
           (unsigned)newNode->checkinId, (unsigned)guestId, (unsigned)roomId);
}

/**
 * @brief Displays all active check-in records.
 *
 * Iterates through the check-in linked list and prints all check-in records.
 * If no check-ins exist, displays an appropriate message.
 */
void displayCheckins(void)
{
    Checkin *current = head;
    if (!current)
    {
        printf("No check-ins found.\n");
        return;
    }

    printf("\n---- Check-in List ----\n");
    while (current)
    {
        printf("Check-in ID: %u | Guest: %u | Room: %u | Check-in: %s | Check-out: %s\n",
               (unsigned)current->checkinId,
               (unsigned)current->guestId,
               (unsigned)current->roomId,
               current->checkinDate[0] ? current->checkinDate : "N/A",
               current->checkoutDate[0] ? current->checkoutDate : "N/A");
        current = current->next;
    }
    printf("----------------------\n");
}

/**
 * @brief Frees the memory allocated for check-in records.
 *
 * Iterates through the check-in linked list and frees all allocated memory.
 * Resets the head pointer to NULL after cleanup.
 */
void freeCheckins(void)
{
    Checkin *current = head;
    while (current)
    {
        Checkin *temp = current;
        current = current->next;
        free(temp);
    }
    head = NULL;
    nextCheckinId = 1; /* Reset ID counter for consistency */
}

/* Persistence helpers: return pointer-to-head and pointer-to-next-id */
Checkin **getCheckinHead(void)
{
    return &head;
}

uint16_t *getNextCheckinId(void)
{
    return &nextCheckinId;
}

Checkin *findCheckinByGuest(uint16_t guestId)
{
    Checkin *cur = head;
    while (cur)
    {
        if (cur->guestId == guestId)
            return cur;
        cur = cur->next;
    }
    return NULL;
}
