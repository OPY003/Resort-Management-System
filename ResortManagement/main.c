#include "fileio.h"
#include "menu.h"
#include "login.h"
#include "guest.h"
#include "room.h"
#include "reservation.h"
#include "checkin.h"
#include "checkout.h"
#include "billing.h"
#include "resort.h"
#include "config.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#if defined(_WIN32)
#include <direct.h>
#define MAKE_DIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#include <sys/types.h>
#define MAKE_DIR(p) mkdir((p), 0755)
#endif

Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];
UserNode *userListHead = NULL;
Resort resort;

/**
 * @brief Creates the data directory if it doesn't exist.
 * @return 0 on success, -1 on failure.
 */
static int ensureDataDirectory(void)
{
    if (MAKE_DIR("data") != 0)
    {
        if (errno != EEXIST)
        {
            perror("Error creating data directory");
            return -1;
        }
    }
    return 0;
}

/**
 * @brief Loads all data from files.
 */
static void loadAllData(void)
{
    // Load rooms
    if (loadRoomsFromFile(rooms, MAX_ROOMS, ROOMS_FILE_PATH) != 0)
    {
        printf("Creating default room data file...\n");
        memset(rooms, 0, sizeof(rooms));

        // Add default rooms
        rooms[0].number = 101;
        rooms[0].type = SINGLE;
        rooms[0].price = DEFAULT_ROOM_PRICE;
        rooms[0].status.occupied = 0;
        rooms[0].status.dirty = 0;
        rooms[0].status.reserved = 0;

        rooms[1].number = 102;
        rooms[1].type = DOUBLE;
        rooms[1].price = 150;
        rooms[1].status.occupied = 0;
        rooms[1].status.dirty = 0;
        rooms[1].status.reserved = 0;

        if (saveRoomsToFile(rooms, MAX_ROOMS, ROOMS_FILE_PATH) != 0)
        {
            perror("Error creating default rooms file");
        }
        else
        {
            printf("Default room data file created successfully.\n");
        }
    }

    // Load guests
    if (loadGuestsFromFile(guests, MAX_GUESTS, GUESTS_FILE_PATH) != 0)
    {
        printf("Creating default guest data file...\n");
        memset(guests, 0, sizeof(guests));

        if (saveGuestsToFile(guests, MAX_GUESTS, GUESTS_FILE_PATH) != 0)
        {
            perror("Error creating default guests file");
        }
        else
        {
            printf("Default guest data file created successfully.\n");
        }
    }

    // Load reservations
    if (loadReservationsToList(getReservationHead(), getNextReservationId(), RESERVATIONS_FILE_PATH) != 0)
    {
        printf("No reservation file found or error loading. Starting fresh.\n");
    }
    else
    {
        printf("Reservations loaded successfully.\n");
    }

    // Load check-ins
    if (loadCheckinsToList(getCheckinHead(), getNextCheckinId(), CHECKINS_FILE_PATH) != 0)
    {
        printf("No check-in file found or error loading. Starting fresh.\n");
    }
    else
    {
        printf("Check-ins loaded successfully.\n");
    }

    // Load checkouts
    if (loadCheckoutsToList(getCheckoutHead(), getNextCheckoutId(), CHECKOUTS_FILE_PATH) != 0)
    {
        printf("No checkout file found or error loading. Starting fresh.\n");
    }
    else
    {
        printf("Checkouts loaded successfully.\n");
    }
}

/**
 * @brief Saves all data to files.
 */
static void saveAllData(void)
{
    printf("Saving all data...\n");

    if (saveRoomsToFile(rooms, MAX_ROOMS, ROOMS_FILE_PATH) != 0)
    {
        perror("Error saving room data");
    }
    else
    {
        printf("Room data saved.\n");
    }

    if (saveGuestsToFile(guests, MAX_GUESTS, GUESTS_FILE_PATH) != 0)
    {
        perror("Error saving guest data");
    }
    else
    {
        printf("Guest data saved.\n");
    }

    if (saveReservationsToFile(*getReservationHead(), RESERVATIONS_FILE_PATH) != 0)
    {
        perror("Error saving reservation data");
    }
    else
    {
        printf("Reservation data saved.\n");
    }

    if (saveCheckinsToFile(*getCheckinHead(), CHECKINS_FILE_PATH) != 0)
    {
        perror("Error saving check-in data");
    }
    else
    {
        printf("Check-in data saved.\n");
    }

    if (saveCheckoutsToFile(*getCheckoutHead(), CHECKOUTS_FILE_PATH) != 0)
    {
        perror("Error saving checkout data");
    }
    else
    {
        printf("Checkout data saved.\n");
    }
}

int main()
{
    // Initialize default users
    addUser(&userListHead, MANAGER_DEFAULT_USERNAME, MANAGER_DEFAULT_PASSWORD, ROLE_MANAGER, 1);
    addUser(&userListHead, RECEPTIONIST_DEFAULT_USERNAME, RECEPTIONIST_DEFAULT_PASSWORD, ROLE_RECEPTIONIST, 1);

    // Initialize resort with default values
    initializeResort(&resort, "Paradise Resort", "Tropical Island");

    // Ensure data directory exists
    if (ensureDataDirectory() != 0)
    {
        printf("Warning: Could not ensure data directory exists.\n");
    }

    // Load all data
    loadAllData();

    // Display loaded rooms count
    printf("\n--- System Ready ---\n");
    size_t roomCount = 0;
    for (size_t i = 0; i < MAX_ROOMS; ++i)
    {
        if (rooms[i].number == 0)
            break;
        roomCount++;
    }
    printf("Rooms loaded: %zu\n", roomCount);

    size_t guestCount = 0;
    for (size_t i = 0; i < MAX_GUESTS; ++i)
    {
        if (guests[i].id == 0)
            break;
        guestCount++;
    }
    printf("Guests loaded: %zu\n", guestCount);

    int option;
    while (1)
    {
        displayMainMenu();
        if (scanf("%d", &option) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n')
                ; // flush
            continue;
        }

        switch (option)
        {
        case 1:
            handleLogin();
            break;

        case 2:
            saveAllData();
            freeUserList(userListHead);
            freeReservations();
            freeCheckins();
            freeCheckouts();
            printf("Exiting system. Goodbye!\n");
            return 0;

        default:
            printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}
