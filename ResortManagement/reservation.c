#include "reservation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Reservation* reservationhead = NULL;
static uint16_t nextReservationId = 1;

void addReservation(uint16_t guestId, uint16_t roomId, const char* date) {
    Reservation* newNode = (Reservation*)malloc(sizeof(Reservation));
    if(!newNode)
        return;

    newNode->reservationId = nextReservationId++;
    newNode->guestId = guestId;
    newNode->roomId = roomId;
    strncpy(newNode->date, date, sizeof(newNode->date)-1);
    newNode->date[sizeof(newNode->date)-1] = '\0';
    newNode->next = reservationhead;
    reservationhead = newNode;

    printf("Reservation added. ID: %u\n", newNode->reservationId);
}

void viewReservation(void) {
    Reservation* current = reservationhead;
    if (!current) {
        printf("No reservation found.\n");
        return;
    }

    printf("\n--- Reservation ---\n");
    while(current) {
        printf("Reservation ID: %u | Guest: %u | Room: %u | Date: %s\n",
            current->reservationId, current->guestId, current->roomId, current->date);
        current = current->next;
    }
}

void cancelReservation(uint16_t reservationId) {
    Reservation* current = reservationhead;
    Reservation* prev = NULL;

    while (current) {
        if (current->reservationId == reservationId) {
            if (prev) {
                prev->next = current->next;
            } else {
                reservationhead = current->next;
            }

            printf("Reservation %u cancelled successfully.\n", reservationId);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("Error: Reservation %u not found.\n", reservationId);
}

Reservation* findReservationById(uint16_t reservationId) {
    Reservation* current = reservationhead;
    while (current) {
        if (current->reservationId == reservationId) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Reservation* findReservationByRoom(uint16_t roomId) {
    Reservation* current = reservationhead;
    while (current) {
        if (current->roomId == roomId) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void freeReservations(void) {
    Reservation* current = reservationhead;
    while(current) {
        Reservation* temp = current;
        current = current->next;
        free(temp);
    }
    reservationhead = NULL;
}

Reservation** getReservationHead(void) {
    return &reservationhead;
}

uint16_t* getNextReservationId(void) {
    return &nextReservationId;
}
