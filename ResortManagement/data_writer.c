#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#if defined(_WIN32)
#include <direct.h>
#define MAKE_DIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#include <sys/types.h>
#define MAKE_DIR(p) mkdir((p), 0755)
#endif
#include "config.h"
#include "room.h"
#include "guest.h"

/* Provide an optional standalone entry point when building this helper
    separately. Define `STANDALONE_DATA_WRITER` to compile this as `main`.
    Otherwise the function is `data_writer_main()` so it can be linked
    into the main program without providing a second `main`. */
#ifdef STANDALONE_DATA_WRITER
int main(void)
#else
int data_writer_main(void)
#endif
{
    /* Create data directory if needed (portable) */
    if (MAKE_DIR("data") != 0)
    {
        if (errno != EEXIST)
        {
            perror("mkdir data");
            /* continue even if creation failed */
        }
    }

    /* Create zero-filled rooms file with MAX_ROOMS entries */
    Room *rooms = calloc(MAX_ROOMS, sizeof(Room));
    if (!rooms)
    {
        perror("calloc rooms");
        return 1;
    }

    /* Initialize a couple of sample rooms */
    rooms[0].number = 101;
    rooms[0].type = SINGLE;
    rooms[0].price = 100;
    rooms[0].status.occupied = 0;
    rooms[0].status.dirty = 0;
    rooms[0].status.reserved = 0;

    rooms[1].number = 102;
    rooms[1].type = DOUBLE;
    rooms[1].price = 150;

    FILE *rf = fopen(ROOMS_FILE_PATH, "wb");
    if (!rf)
    {
        perror("fopen rooms");
        free(rooms);
        return 1;
    }
    if (fwrite(rooms, sizeof(Room), MAX_ROOMS, rf) != MAX_ROOMS)
    {
        perror("fwrite rooms");
        fclose(rf);
        free(rooms);
        return 1;
    }
    fclose(rf);
    free(rooms);

    /* Create zero-filled guests file with MAX_GUESTS entries */
    Guest *guests = calloc(MAX_GUESTS, sizeof(Guest));
    if (!guests)
    {
        perror("calloc guests");
        return 1;
    }

    /* Sample guest */
    strncpy(guests[0].name, "John Doe", MAX_NAME_LENGTH - 1);
    strncpy(guests[0].contact, "john@example.com", MAX_CONTACT_LENGTH - 1);
    guests[0].roomNumber = 101;
    guests[0].id = 1;

    FILE *gf = fopen(GUESTS_FILE_PATH, "wb");
    if (!gf)
    {
        perror("fopen guests");
        free(guests);
        return 1;
    }
    if (fwrite(guests, sizeof(Guest), MAX_GUESTS, gf) != MAX_GUESTS)
    {
        perror("fwrite guests");
        fclose(gf);
        free(guests);
        return 1;
    }
    fclose(gf);
    free(guests);
    /* Create empty list files expected by the loader (write size_t 0) */
    {
        size_t zero = 0;
        FILE *rf = fopen(RESERVATIONS_FILE_PATH, "wb");
        if (rf)
        {
            fwrite(&zero, sizeof(size_t), 1, rf);
            fclose(rf);
        }
        FILE *cf = fopen(CHECKINS_FILE_PATH, "wb");
        if (cf)
        {
            fwrite(&zero, sizeof(size_t), 1, cf);
            fclose(cf);
        }
        FILE *cof = fopen(CHECKOUTS_FILE_PATH, "wb");
        if (cof)
        {
            fwrite(&zero, sizeof(size_t), 1, cof);
            fclose(cof);
        }
    }

    printf("Wrote sample data to %s, %s and created empty reservation/checkin/checkout files\n", ROOMS_FILE_PATH, GUESTS_FILE_PATH);
    return 0;
}
