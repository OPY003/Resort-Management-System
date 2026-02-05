#include "menu.h"
#include "login.h"
#include "resort.h"
#include "room.h"
#include "guest.h"
#include "reservation.h"
#include "checkin.h"
#include "checkout.h"
#include "billing.h"
#include "config.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

extern UserNode* userListHead;
extern Room rooms[MAX_ROOMS];
extern Guest guests[MAX_GUESTS];
extern Resort resort;

void displayMainMenu(void) {
    printf("\n=== Resort Management System ===\n");
    printf("1. Login\n");
    printf("2. Exit\n");
    printf("Select option: ");
}

void handleLogin(void) {
    char username[32];
    char password[32];

    printf("\nEnter username: ");
    if (scanf("%31s", username) != 1) {
        while (getchar() != '\n');
        return;
    }
    printf("Enter password: ");
    if (scanf("%31s", password) != 1) {
        while (getchar() != '\n');
        return;
    }

    UserRole role = Access(userListHead, username, password);

    if (role == ROLE_MANAGER) {
        runAdminPanel();
    } else if (role == ROLE_RECEPTIONIST) {
        runReceptionistPanel();
    } else {
        printf("Access denied.\n");
    }
}

void handleRoomManagement(void) {
    int choice;
    do {
        printf("\n=== Room Management ===\n");
        printf("1. Add Room\n");
        printf("2. Remove Room\n");
        printf("3. Update Room Price\n");
        printf("4. Display All Rooms\n");
        printf("5. Search Available Rooms\n");
        printf("6. Mark Room Clean\n");
        printf("7. Room Statistics\n");
        printf("8. Back\n");
        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input.\n");
            continue;
        }

        switch (choice) {
            case 1: {
                uint16_t number;
                int type;
                uint32_t price;
                printf("Enter Room Number: ");
                if (scanf("%hu", &number) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                printf("Enter Room Type (0=Single, 1=Double, 2=Suite): ");
                if (scanf("%d", &type) != 1 || type < 0 || type >= ROOM_TYPE_COUNT) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                printf("Enter Price Per Night: ");
                if (scanf("%u", &price) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                addRoom(rooms, MAX_ROOMS, number, (RoomType)type, price);
                break;
            }
            case 2: {
                uint16_t number;
                printf("Enter Room Number to Remove: ");
                if (scanf("%hu", &number) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                removeRoom(rooms, MAX_ROOMS, number);
                break;
            }
            case 3: {
                uint16_t number;
                uint32_t price;
                printf("Enter Room Number: ");
                if (scanf("%hu", &number) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                printf("Enter New Price: ");
                if (scanf("%u", &price) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                updateRoomPrice(rooms, MAX_ROOMS, number, price);
                break;
            }
            case 4:
                displayAllRooms(rooms, MAX_ROOMS);
                break;
            case 5: {
                int type, count;
                printf("Enter Room Type (0=Single, 1=Double, 2=Suite): ");
                if (scanf("%d", &type) != 1 || type < 0 || type >= ROOM_TYPE_COUNT) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                searchAvailableRooms(rooms, MAX_ROOMS, (RoomType)type, &count);
                break;
            }
            case 6: {
                uint16_t number;
                printf("Enter Room Number to Mark Clean: ");
                if (scanf("%hu", &number) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                markRoomClean(rooms, MAX_ROOMS, number);
                break;
            }
            case 7:
                displayRoomStats(rooms, MAX_ROOMS);
                break;
            case 8:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 8);
}

void handleGuestManagement(void) {
    int choice;
    do {
        printf("\n=== Guest Management ===\n");
        printf("1. Add Guest\n");
        printf("2. Remove Guest\n");
        printf("3. Update Guest Contact\n");
        printf("4. Display All Guests\n");
        printf("5. Search Guest by Name\n");
        printf("6. Back\n");
        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input.\n");
            continue;
        }

        switch (choice) {
            case 1: {
                char name[MAX_NAME_LENGTH];
                char contact[MAX_CONTACT_LENGTH];
                uint16_t id = getNextGuestId(guests, MAX_GUESTS);

                while (getchar() != '\n'); // Clear buffer
                printf("Enter Guest Name: ");
                if (!fgets(name, sizeof(name), stdin)) {
                    printf("Invalid input.\n");
                    break;
                }
                name[strcspn(name, "\n")] = 0; // Remove newline

                printf("Enter Contact: ");
                if (!fgets(contact, sizeof(contact), stdin)) {
                    printf("Invalid input.\n");
                    break;
                }
                contact[strcspn(contact, "\n")] = 0;

                addGuest(guests, MAX_GUESTS, name, contact, id);
                break;
            }
            case 2: {
                uint16_t id;
                printf("Enter Guest ID to Remove: ");
                if (scanf("%hu", &id) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                removeGuest(guests, MAX_GUESTS, id);
                break;
            }
            case 3: {
                uint16_t id;
                char contact[MAX_CONTACT_LENGTH];
                printf("Enter Guest ID: ");
                if (scanf("%hu", &id) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                while (getchar() != '\n');
                printf("Enter New Contact: ");
                if (!fgets(contact, sizeof(contact), stdin)) {
                    printf("Invalid input.\n");
                    break;
                }
                contact[strcspn(contact, "\n")] = 0;
                updateGuestContact(guests, MAX_GUESTS, id, contact);
                break;
            }
            case 4:
                displayAllGuests(guests, MAX_GUESTS);
                break;
            case 5: {
                char name[MAX_NAME_LENGTH];
                while (getchar() != '\n');
                printf("Enter Name to Search: ");
                if (!fgets(name, sizeof(name), stdin)) {
                    printf("Invalid input.\n");
                    break;
                }
                name[strcspn(name, "\n")] = 0;
                searchGuestByName(guests, MAX_GUESTS, name);
                break;
            }
            case 6:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 6);
}

void runAdminPanel(void) {
    int choice;
    do {
        adminPanel();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                printf("\n--- Resort Information ---\n");
                printf("Name: %s\n", resort.name);
                printf("Location: %s\n", resort.location);
                printf("Services:\n");
                for (int i = 0; i < resort.serviceCount; i++) {
                    printf("- %s\n", resort.services[i]);
                }
                break;
            case 2:
                handleRoomManagement();
                break;
            case 3:
                handleGuestManagement();
                break;
            case 4:
                displayCheckins();
                break;
            case 5:
                displayCheckouts();
                break;
            case 6:
                viewReservation();
                break;
            case 7:
                displayRoomStats(rooms, MAX_ROOMS);
                break;
            case 8:
                printf("Logging out...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 8);
}

void runReceptionistPanel(void) {
    int choice;
    do {
        receptionistPanel();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                uint16_t guestId, roomId;
                char checkinDate[11], checkoutDate[11];

                printf("Enter Guest ID: ");
                if (scanf("%hu", &guestId) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                printf("Enter Room ID: ");
                if (scanf("%hu", &roomId) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                printf("Enter Check-in Date (YYYY-MM-DD): ");
                if (scanf("%10s", checkinDate) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                printf("Enter Check-out Date (YYYY-MM-DD): ");
                if (scanf("%10s", checkoutDate) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }

                addCheckin(guestId, roomId, checkinDate, checkoutDate, rooms, MAX_ROOMS);
                assignGuestToRoom(guests, MAX_GUESTS, guestId, roomId);
                break;
            }
            case 2: {
                uint16_t guestId, roomId;
                char checkoutDate[11];

                printf("Enter Guest ID: ");
                if (scanf("%hu", &guestId) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                printf("Enter Room ID: ");
                if (scanf("%hu", &roomId) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }

                // Find check-in to get check-in date
                Checkin* checkin = findCheckinByGuest(guestId);
                if (checkin && checkin->checkinDate[0]) {
                    printf("Enter Checkout Date (YYYY-MM-DD): ");
                    if (scanf("%10s", checkoutDate) != 1) {
                        while (getchar() != '\n');
                        printf("Invalid input.\n");
                        break;
                    }
                    addCheckoutWithBilling(guestId, roomId, checkin->checkinDate,
                                         checkoutDate, rooms, MAX_ROOMS);
                } else {
                    printf("Enter Checkout Date (YYYY-MM-DD): ");
                    if (scanf("%10s", checkoutDate) != 1) {
                        while (getchar() != '\n');
                        printf("Invalid input.\n");
                        break;
                    }
                    addCheckout(guestId, roomId, checkoutDate, rooms, MAX_ROOMS);
                }

                unassignGuestFromRoom(guests, MAX_GUESTS, guestId);
                break;
            }
            case 3: {
                int resChoice;
                printf("\n--- Reservation Menu ---\n");
                printf("1. Add Reservation\n");
                printf("2. View Reservations\n");
                printf("3. Cancel Reservation\n");
                printf("Select option: ");
                if (scanf("%d", &resChoice) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }

                if (resChoice == 1) {
                    uint16_t guestId, roomId;
                    char date[11];

                    printf("Enter Guest ID: ");
                    if (scanf("%hu", &guestId) != 1) {
                        while (getchar() != '\n');
                        printf("Invalid input.\n");
                        break;
                    }
                    printf("Enter Room ID: ");
                    if (scanf("%hu", &roomId) != 1) {
                        while (getchar() != '\n');
                        printf("Invalid input.\n");
                        break;
                    }
                    printf("Enter Reservation Date (YYYY-MM-DD): ");
                    if (scanf("%10s", date) != 1) {
                        while (getchar() != '\n');
                        printf("Invalid input.\n");
                        break;
                    }

                    addReservation(guestId, roomId, date);
                } else if (resChoice == 2) {
                    viewReservation();
                } else if (resChoice == 3) {
                    uint16_t resId;
                    printf("Enter Reservation ID to Cancel: ");
                    if (scanf("%hu", &resId) != 1) {
                        while (getchar() != '\n');
                        printf("Invalid input.\n");
                        break;
                    }
                    cancelReservation(resId);
                } else {
                    printf("Invalid reservation choice.\n");
                }
                break;
            }
            case 4:
                displayAllRooms(rooms, MAX_ROOMS);
                break;
            case 5:
                displayAllGuests(guests, MAX_GUESTS);
                break;
            case 6:
                printf("Logging out...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 6);
}
