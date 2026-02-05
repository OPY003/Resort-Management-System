#ifndef ROOM_H
#define ROOM_H

#include <stdint.h>
#include <stddef.h>

/**
 * @brief Enumeration of room types available in the resort.
 */
typedef enum {
    SINGLE = 0,       /**< Single room type. */
    DOUBLE = 1,       /**< Double room type. */
    SUITE = 2,        /**< Suite room type. */
    ROOM_TYPE_COUNT   /**< Total number of room types (used for bounds checking). */
} RoomType;

/**
 * @brief Bitfield representing the current status of a room.
 */
typedef struct {
    uint8_t occupied : 1;  /**< Whether the room is currently occupied. */
    uint8_t dirty : 1;     /**< Whether the room is marked as dirty. */
    uint8_t reserved : 1;  /**< Whether the room is currently reserved. */
} RoomStatus;

/**
 * @brief Structure representing a room in the resort.
 */
typedef struct {
    uint16_t number;       /**< Unique room number. */
    RoomType type;         /**< Type of the room (Single, Double, Suite). */
    uint32_t price;        /**< Price per night for the room. */
    RoomStatus status;     /**< Current status of the room. */
} Room;

/**
 * @brief Initializes a room with the given number, type, and price.
 *
 * @param room Pointer to the Room structure to initialize.
 * @param number Room number to assign.
 * @param type Type of the room (e.g., SINGLE, DOUBLE, SUITE).
 * @param price Price per night for the room.
 */
void initializeRoom(Room* room, uint16_t number, RoomType type, uint32_t price);

/**
 * @brief Returns the string representation of a RoomType.
 *
 * @param type Room type enum value.
 * @return const char* String name of the room type.
 */
const char* getRoomTypeName(RoomType type);

/* Management operations implemented in room.c */
void addRoom(Room* rooms, size_t maxRooms, uint16_t number, RoomType type, uint32_t price);
void removeRoom(Room* rooms, size_t maxRooms, uint16_t roomNumber);
void updateRoomPrice(Room* rooms, size_t maxRooms, uint16_t roomNumber, uint32_t newPrice);
void displayAllRooms(Room* rooms, size_t maxRooms);
Room* searchAvailableRooms(Room* rooms, size_t maxRooms, RoomType type, int* count);
void markRoomClean(Room* rooms, size_t maxRooms, uint16_t roomNumber);
Room* findRoomByNumber(Room* rooms, size_t maxRooms, uint16_t roomNumber);
void displayRoomStats(Room* rooms, size_t maxRooms);

#endif // ROOM_H
