#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "login.h"
#include "config.h"

void addUser(UserNode** head, const char* username, const char* password, UserRole role, uint8_t isActive) {
    UserNode* newUser = (UserNode*)malloc(sizeof(UserNode));
    if (!newUser) {
        printf("Memory allocation failed!\n");
        return;
    }

    strncpy(newUser->username, username, sizeof(newUser->username) - 1);
    newUser->username[sizeof(newUser->username) - 1] = '\0';

    strncpy(newUser->password, password, sizeof(newUser->password) - 1);
    newUser->password[sizeof(newUser->password) - 1] = '\0';

    newUser->flags.role = role;
    newUser->flags.isActive = isActive;
    newUser->next = *head;
    *head = newUser;
}

UserRole Access(UserNode* head, const char* username, const char* password)
{
    while (head) {
        if (strcmp(head->username, username) == 0 &&
            strcmp(head->password, password) == 0 &&
            head->flags.isActive) {
            return head->flags.role;
        }
        head = head->next;
    }
    return ROLE_NONE;
}

void freeUserList(UserNode* head) {
    while (head) {
        UserNode* temp = head;
        head = head->next;
        free(temp);
    }
}

void adminPanel() {
    printf("\n=== Admin Panel ===\n");
    printf("1. View Resort Information\n");
    printf("2. Manage Rooms\n");
    printf("3. Manage Guests\n");
    printf("4. View Check-ins\n");
    printf("5. View Check-outs\n");
    printf("6. View Reservations\n");
    printf("7. View Statistics\n");
    printf("8. Logout\n");
}

void receptionistPanel() {
    printf("\n=== Receptionist Panel ===\n");
    printf("1. Check-in Guest\n");
    printf("2. Check-out Guest\n");
    printf("3. Manage Reservations\n");
    printf("4. View Rooms\n");
    printf("5. View Guests\n");
    printf("6. Logout\n");
}
