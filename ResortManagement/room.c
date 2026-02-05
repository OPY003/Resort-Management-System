#include <string.h>
#include <stdio.h>
#include "room.h"
#include "config.h"

void initializeRoom(Room* room, uint16_t number, RoomType type, uint32_t price)
{
    if (!room) return;
    room->number = number;
    room->type = type;
    room->price = (price > 0) ? price : DEFAULT_ROOM_PRICE;
    room->status.occupied = 0;
    room->status.dirty = 0;
    room->status.reserved = 0;
}

const char* getRoomTypeName(RoomType type)
{
    static const char* names[] = {"Single", "Double", "Suite"};
    if (type < ROOM_TYPE_COUNT)
    {
        return names[type];
    }
    else
    {
        return "Unknown";
    }
}

void addRoom(Room* rooms, size_t maxRooms, uint16_t number, RoomType type, uint32_t price)
{
    if (!rooms) {
        fprintf(stderr, "Error: Invalid room array.\n");
        return;
    }

    // Check if room number already exists
    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number == number) {
            printf("Error: Room %u already exists.\n", (unsigned)number);
            return;
        }
    }

    // Find first empty slot
    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number == 0) {
            initializeRoom(&rooms[i], number, type, price);
            printf("Room %u added successfully.\n", (unsigned)number);
            return;
        }
    }

    printf("Error: No space available to add more rooms.\n");
}

void removeRoom(Room* rooms, size_t maxRooms, uint16_t roomNumber)
{
    if (!rooms) {
        fprintf(stderr, "Error: Invalid room array.\n");
        return;
    }

    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number == roomNumber) {
            if (rooms[i].status.occupied) {
                printf("Error: Cannot remove room %u - currently occupied.\n", (unsigned)roomNumber);
                return;
            }

            // Clear the room data
            memset(&rooms[i], 0, sizeof(Room));
            printf("Room %u removed successfully.\n", (unsigned)roomNumber);
            return;
        }
    }

    printf("Error: Room %u not found.\n", (unsigned)roomNumber);
}

void updateRoomPrice(Room* rooms, size_t maxRooms, uint16_t roomNumber, uint32_t newPrice)
{
    if (!rooms) {
        fprintf(stderr, "Error: Invalid room array.\n");
        return;
    }

    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number == roomNumber) {
            rooms[i].price = newPrice;
            printf("Room %u price updated to $%u.\n", (unsigned)roomNumber, (unsigned)newPrice);
            return;
        }
    }

    printf("Error: Room %u not found.\n", (unsigned)roomNumber);
}

void displayAllRooms(Room* rooms, size_t maxRooms)
{
    if (!rooms) {
        fprintf(stderr, "Error: Invalid room array.\n");
        return;
    }

    printf("\n========== ROOM LIST ==========\n");
    printf("%-8s %-10s %-10s %-10s %-8s %-10s\n",
           "Room#", "Type", "Price", "Occupied", "Dirty", "Reserved");
    printf("===============================================================\n");

    size_t count = 0;
    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number != 0) {
            printf("%-8u %-10s $%-9u %-10s %-8s %-10s\n",
                   (unsigned)rooms[i].number,
                   getRoomTypeName(rooms[i].type),
                   (unsigned)rooms[i].price,
                   rooms[i].status.occupied ? "Yes" : "No",
                   rooms[i].status.dirty ? "Yes" : "No",
                   rooms[i].status.reserved ? "Yes" : "No");
            count++;
        }
    }

    if (count == 0) {
        printf("No rooms in the system.\n");
    }
    printf("===============================================================\n");
    printf("Total rooms: %zu\n", count);
}

Room* searchAvailableRooms(Room* rooms, size_t maxRooms, RoomType type, int* count)
{
    if (!rooms || !count) {
        return NULL;
    }

    *count = 0;

    printf("\n========== AVAILABLE ROOMS (%s) ==========\n", getRoomTypeName(type));
    printf("%-8s %-10s %-10s\n", "Room#", "Type", "Price");
    printf("========================================\n");

    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number != 0 &&
            rooms[i].type == type &&
            !rooms[i].status.occupied &&
            !rooms[i].status.reserved) {

            printf("%-8u %-10s $%-9u\n",
                   (unsigned)rooms[i].number,
                   getRoomTypeName(rooms[i].type),
                   (unsigned)rooms[i].price);
            (*count)++;
        }
    }

    if (*count == 0) {
        printf("No available rooms of this type.\n");
    }
    printf("========================================\n");
    printf("Available rooms: %d\n", *count);

    return rooms; // Return pointer to original array
}

void markRoomClean(Room* rooms, size_t maxRooms, uint16_t roomNumber)
{
    if (!rooms) {
        fprintf(stderr, "Error: Invalid room array.\n");
        return;
    }

    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number == roomNumber) {
            if (!rooms[i].status.dirty) {
                printf("Room %u is already marked as clean.\n", (unsigned)roomNumber);
                return;
            }

            rooms[i].status.dirty = 0;
            printf("Room %u marked as clean.\n", (unsigned)roomNumber);
            return;
        }
    }

    printf("Error: Room %u not found.\n", (unsigned)roomNumber);
}

Room* findRoomByNumber(Room* rooms, size_t maxRooms, uint16_t roomNumber)
{
    if (!rooms) {
        return NULL;
    }

    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number == roomNumber) {
            return &rooms[i];
        }
    }

    return NULL;
}

void displayRoomStats(Room* rooms, size_t maxRooms)
{
    if (!rooms) {
        fprintf(stderr, "Error: Invalid room array.\n");
        return;
    }

    size_t total = 0, occupied = 0, available = 0, dirty = 0, reserved = 0;
    uint32_t totalRevenue = 0;

    for (size_t i = 0; i < maxRooms; i++) {
        if (rooms[i].number != 0) {
            total++;
            if (rooms[i].status.occupied) {
                occupied++;
                totalRevenue += rooms[i].price;
            }
            if (!rooms[i].status.occupied && !rooms[i].status.reserved) {
                available++;
            }
            if (rooms[i].status.dirty) {
                dirty++;
            }
            if (rooms[i].status.reserved) {
                reserved++;
            }
        }
    }

    printf("\n========== ROOM STATISTICS ==========\n");
    printf("Total Rooms:      %zu\n", total);
    printf("Occupied:         %zu (%.1f%%)\n", occupied, total > 0 ? (occupied * 100.0 / total) : 0);
    printf("Available:        %zu (%.1f%%)\n", available, total > 0 ? (available * 100.0 / total) : 0);
    printf("Reserved:         %zu\n", reserved);
    printf("Needs Cleaning:   %zu\n", dirty);
    printf("Daily Revenue:    $%u\n", (unsigned)totalRevenue);
    printf("=====================================\n");
}
