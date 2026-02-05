#include <stdio.h>
#include <string.h>
#include "guest.h"

void initializeGuest(Guest *guest, const char *name, const char *contact, uint16_t id)
{
    if (!guest)
        return;

    strncpy(guest->name, name, MAX_NAME_LENGTH - 1);
    guest->name[MAX_NAME_LENGTH - 1] = '\0';

    strncpy(guest->contact, contact, MAX_CONTACT_LENGTH - 1);
    guest->contact[MAX_CONTACT_LENGTH - 1] = '\0';

    guest->roomNumber = INVALID_ROOM_NUMBER;
    guest->id = id;
}

uint16_t getNextGuestId(Guest *guests, size_t maxGuests)
{
    uint16_t max = 0;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id > max)
            max = guests[i].id;
    }
    return (uint16_t)(max + 1);
}

void addGuest(Guest *guests, size_t maxGuests, const char *name, const char *contact, uint16_t id)
{
    if (!guests)
        return;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id == 0)
        {
            initializeGuest(&guests[i], name, contact, id);
            printf("Guest added. ID: %u\n", (unsigned)id);
            return;
        }
    }
    printf("Error: Guest list full.\n");
}

void removeGuest(Guest *guests, size_t maxGuests, uint16_t id)
{
    if (!guests)
        return;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id == id)
        {
            memset(&guests[i], 0, sizeof(Guest));
            printf("Guest %u removed.\n", (unsigned)id);
            return;
        }
    }
    printf("Guest %u not found.\n", (unsigned)id);
}

void updateGuestContact(Guest *guests, size_t maxGuests, uint16_t id, const char *contact)
{
    if (!guests)
        return;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id == id)
        {
            strncpy(guests[i].contact, contact, MAX_CONTACT_LENGTH - 1);
            guests[i].contact[MAX_CONTACT_LENGTH - 1] = '\0';
            printf("Guest %u contact updated.\n", (unsigned)id);
            return;
        }
    }
    printf("Guest %u not found.\n", (unsigned)id);
}

void displayAllGuests(Guest *guests, size_t maxGuests)
{
    if (!guests)
        return;
    printf("\n--- Guest List ---\n");
    size_t count = 0;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id != 0)
        {
            printf("ID: %u | Name: %s | Contact: %s | Room: %u\n",
                   (unsigned)guests[i].id, guests[i].name, guests[i].contact, (unsigned)guests[i].roomNumber);
            ++count;
        }
    }
    if (count == 0)
        printf("No guests found.\n");
}

void searchGuestByName(Guest *guests, size_t maxGuests, const char *name)
{
    if (!guests || !name)
        return;
    size_t found = 0;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id != 0 && strstr(guests[i].name, name))
        {
            printf("ID: %u | Name: %s | Contact: %s | Room: %u\n",
                   (unsigned)guests[i].id, guests[i].name, guests[i].contact, (unsigned)guests[i].roomNumber);
            ++found;
        }
    }
    if (found == 0)
        printf("No matching guests found.\n");
}

void assignGuestToRoom(Guest *guests, size_t maxGuests, uint16_t guestId, uint32_t roomNumber)
{
    if (!guests)
        return;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id == guestId)
        {
            guests[i].roomNumber = roomNumber;
            printf("Guest %u assigned to room %u.\n", (unsigned)guestId, (unsigned)roomNumber);
            return;
        }
    }
    printf("Guest %u not found.\n", (unsigned)guestId);
}

void unassignGuestFromRoom(Guest *guests, size_t maxGuests, uint16_t guestId)
{
    if (!guests)
        return;
    for (size_t i = 0; i < maxGuests; ++i)
    {
        if (guests[i].id == guestId)
        {
            guests[i].roomNumber = INVALID_ROOM_NUMBER;
            printf("Guest %u unassigned from room.\n", (unsigned)guestId);
            return;
        }
    }
    printf("Guest %u not found.\n", (unsigned)guestId);
}
