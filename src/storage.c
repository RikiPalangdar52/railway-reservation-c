#include <stdio.h>
#include "train.h"
#include "booking.h"
#include "storage.h"

/* Write to a temporary file first, then replace the real file.
   A crash while writing can then never destroy the old data. */
static int writeFile(const char *path, const void *data, size_t size, size_t n) {
    char tmp[128];
    FILE *fp;
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    fp = fopen(tmp, "wb");
    if (fp == NULL) return 0;
    if (fwrite(&n, sizeof n, 1, fp) != 1 || (n > 0 && fwrite(data, size, n, fp) != n)) {
        fclose(fp); remove(tmp); return 0;
    }
    fclose(fp);
    remove(path);                     /* needed on Windows */
    return rename(tmp, path) == 0;
}

static void readFile(const char *path, void *data, size_t size, size_t max, int *count) {
    size_t n = 0;
    FILE *fp = fopen(path, "rb");
    *count = 0;
    if (fp == NULL) return;           /* first run: no file yet */
    if (fread(&n, sizeof n, 1, fp) == 1 && n <= max)
        *count = (int)fread(data, size, n, fp);
    fclose(fp);
}

void loadData(void) {
    readFile(TRAIN_FILE, trains, sizeof(Train), MAX_TRAINS, &trainCount);
    readFile(TICKET_FILE, tickets, sizeof(Ticket), MAX_TICKETS, &ticketCount);
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].pnr >= nextPnr) nextPnr = tickets[i].pnr + 1;
}

void saveData(void) {
    if (!writeFile(TRAIN_FILE, trains, sizeof(Train), (size_t)trainCount) ||
        !writeFile(TICKET_FILE, tickets, sizeof(Ticket), (size_t)ticketCount))
        printf("Warning: could not save data (does the data/ folder exist?).\n");
}
