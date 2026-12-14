#ifndef BOOKING_H
#define BOOKING_H

#include "train.h"

#define MAX_TICKETS    500
#define REFUND_PERCENT 75
#ifndef ENABLE_WAITING
#define ENABLE_WAITING 0   /* 0 = reject when full (college rule), 1 = waiting list (extra) */
#endif

enum { CONFIRMED = 'C', WAITING = 'W', CANCELLED = 'X' };

typedef struct {
    int   pnr;
    int   trainNo;
    char  name[NAME_LEN];
    int   age;
    char  gender;             /* M / F / O */
    char  date[12];           /* journey date DD-MM-YYYY */
    int   seat;               /* 0 while waiting or cancelled */
    char  status;             /* C, W or X */
    float paid;
} Ticket;

extern Ticket tickets[MAX_TICKETS];
extern int    ticketCount;
extern int    nextPnr;

int  seatsFree(int trainIdx);
int  countWaiting(int trainNo);
void bookTicket(void);
void cancelTicket(void);
void checkPnr(void);
void checkAvailability(void);
void showAllBookings(void);

#endif
