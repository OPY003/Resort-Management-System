/* File: fileio.c
 * Implementations for simple binary persistence used by the demo.
 */

#include "fileio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

int saveRoomsToFile(Room *rooms, size_t count, const char *filename)
{
    if (!rooms || !filename)
        return -1;
    FILE *f = fopen(filename, "wb");
    if (!f)
        return -1;
    if (fwrite(rooms, sizeof(Room), count, f) != count)
    {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

int loadRoomsFromFile(Room *rooms, size_t count, const char *filename)
{
    if (!rooms || !filename)
        return -1;
    FILE *f = fopen(filename, "rb");
    if (!f)
        return -1;
    if (fread(rooms, sizeof(Room), count, f) != count)
    {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

int saveGuestsToFile(Guest *guests, size_t count, const char *filename)
{
    if (!guests || !filename)
        return -1;
    FILE *f = fopen(filename, "wb");
    if (!f)
        return -1;
    if (fwrite(guests, sizeof(Guest), count, f) != count)
    {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

int loadGuestsFromFile(Guest *guests, size_t count, const char *filename)
{
    if (!guests || !filename)
        return -1;
    FILE *f = fopen(filename, "rb");
    if (!f)
        return -1;
    if (fread(guests, sizeof(Guest), count, f) != count)
    {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

/* Helpers for linked-list serialization. We write the number of nodes
 * first (size_t), then for each node write all fields up to the final
 * `next` pointer. On load we rebuild the singly-linked list by prepending
 * nodes (order will be reversed but that's acceptable for this demo).
 */
static size_t reservation_count(const Reservation *head)
{
    size_t c = 0;
    for (const Reservation *r = head; r; r = r->next)
        c++;
    return c;
}

int saveReservationsToFile(Reservation *head, const char *filename)
{
    if (!filename)
        return -1;
    FILE *f = fopen(filename, "wb");
    if (!f)
        return -1;
    size_t cnt = reservation_count(head);
    if (fwrite(&cnt, sizeof(size_t), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    size_t to_write = offsetof(Reservation, next);
    for (Reservation *r = head; r; r = r->next)
    {
        if (fwrite(r, 1, to_write, f) != to_write)
        {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

int loadReservationsToList(Reservation **head, uint16_t *nextId, const char *filename)
{
    if (!head || !nextId || !filename)
        return -1;
    FILE *f = fopen(filename, "rb");
    if (!f)
        return -1;
    size_t cnt = 0;
    if (fread(&cnt, sizeof(size_t), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    Reservation *newHead = NULL;
    uint16_t maxId = 0;
    size_t read_sz = offsetof(Reservation, next);
    for (size_t i = 0; i < cnt; ++i)
    {
        Reservation *node = malloc(sizeof(Reservation));
        if (!node)
        {
            fclose(f);
            return -1;
        }
        memset(node, 0, sizeof(Reservation));
        if (fread(node, 1, read_sz, f) != read_sz)
        {
            free(node);
            fclose(f);
            return -1;
        }
        node->next = newHead;
        newHead = node;
        if (node->reservationId > maxId)
            maxId = node->reservationId;
    }
    *head = newHead;
    *nextId = (uint16_t)(maxId + 1);
    fclose(f);
    return 0;
}

/* Checkin */
static size_t checkin_count(const Checkin *head)
{
    size_t c = 0;
    for (const Checkin *r = head; r; r = r->next)
        c++;
    return c;
}

int saveCheckinsToFile(Checkin *head, const char *filename)
{
    if (!filename)
        return -1;
    FILE *f = fopen(filename, "wb");
    if (!f)
        return -1;
    size_t cnt = checkin_count(head);
    if (fwrite(&cnt, sizeof(size_t), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    size_t to_write = offsetof(Checkin, next);
    for (Checkin *r = head; r; r = r->next)
    {
        if (fwrite(r, 1, to_write, f) != to_write)
        {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

int loadCheckinsToList(Checkin **head, uint16_t *nextId, const char *filename)
{
    if (!head || !nextId || !filename)
        return -1;
    FILE *f = fopen(filename, "rb");
    if (!f)
        return -1;
    size_t cnt = 0;
    if (fread(&cnt, sizeof(size_t), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    Checkin *newHead = NULL;
    uint16_t maxId = 0;
    size_t read_sz = offsetof(Checkin, next);
    for (size_t i = 0; i < cnt; ++i)
    {
        Checkin *node = malloc(sizeof(Checkin));
        if (!node)
        {
            fclose(f);
            return -1;
        }
        memset(node, 0, sizeof(Checkin));
        if (fread(node, 1, read_sz, f) != read_sz)
        {
            free(node);
            fclose(f);
            return -1;
        }
        node->next = newHead;
        newHead = node;
        if (node->checkinId > maxId)
            maxId = node->checkinId;
    }
    *head = newHead;
    *nextId = (uint16_t)(maxId + 1);
    fclose(f);
    return 0;
}

/* Checkout */
static size_t checkout_count(const Checkout *head)
{
    size_t c = 0;
    for (const Checkout *r = head; r; r = r->next)
        c++;
    return c;
}

int saveCheckoutsToFile(Checkout *head, const char *filename)
{
    if (!filename)
        return -1;
    FILE *f = fopen(filename, "wb");
    if (!f)
        return -1;
    size_t cnt = checkout_count(head);
    if (fwrite(&cnt, sizeof(size_t), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    size_t to_write = offsetof(Checkout, next);
    for (Checkout *r = head; r; r = r->next)
    {
        if (fwrite(r, 1, to_write, f) != to_write)
        {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

int loadCheckoutsToList(Checkout **head, uint16_t *nextId, const char *filename)
{
    if (!head || !nextId || !filename)
        return -1;
    FILE *f = fopen(filename, "rb");
    if (!f)
        return -1;
    size_t cnt = 0;
    if (fread(&cnt, sizeof(size_t), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    Checkout *newHead = NULL;
    uint16_t maxId = 0;
    size_t read_sz = offsetof(Checkout, next);
    for (size_t i = 0; i < cnt; ++i)
    {
        Checkout *node = malloc(sizeof(Checkout));
        if (!node)
        {
            fclose(f);
            return -1;
        }
        memset(node, 0, sizeof(Checkout));
        if (fread(node, 1, read_sz, f) != read_sz)
        {
            free(node);
            fclose(f);
            return -1;
        }
        node->next = newHead;
        newHead = node;
        if (node->checkoutId > maxId)
            maxId = node->checkoutId;
    }
    *head = newHead;
    *nextId = (uint16_t)(maxId + 1);
    fclose(f);
    return 0;
}
