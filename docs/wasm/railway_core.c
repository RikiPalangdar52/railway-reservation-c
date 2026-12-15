/* railway_core.c
   Same rules as the terminal program (src/booking.c, src/train.c), written as
   pure functions with no printf, scanf or files. Built for WebAssembly, so it
   uses no C library at all (that is why it has its own tiny string helpers). */

#include "railway_core.h"

typedef struct {
    int  no;
    char name[NAME_LEN];
    char from[NAME_LEN];
    char to[NAME_LEN];
    int  totalSeats;
    int  fare;                 /* paise */
} Train;

typedef struct {
    int   pnr;
    int   trainNo;
    char  name[NAME_LEN];
    int   age;
    char  gender;
    char  date[DATE_LEN];      /* DD-MM-YYYY */
    int   seat;
    char  status;              /* 'C' confirmed, 'X' cancelled */
    int   paid;                /* paise */
} Ticket;

static Train  trains[MAX_TRAINS];
static int    trainCount = 0;
static Ticket tickets[MAX_TICKETS];
static int    ticketCount = 0;
static int    nextPnr = FIRST_PNR;
static char   bufs[3][BUF_SIZE];

/* ---------- tiny string helpers (no C library) ---------- */
static int slen(const char *s) { int n = 0; while (s[n]) n++; return n; }

static void copyN(char *dst, const char *src, int max) {
    int i = 0;
    while (i < max - 1 && src[i]) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

static int same(const char *a, const char *b) {
    int i = 0;
    while (a[i] && a[i] == b[i]) i++;
    return a[i] == b[i];
}

static int isDigit(char c) { return c >= '0' && c <= '9'; }

/* ---------- validation ---------- */
static int validDate(const char *s) {
    int d, m, y;
    if (slen(s) != 10) return 0;
    if (s[2] != '-' || s[5] != '-') return 0;
    if (!isDigit(s[0]) || !isDigit(s[1]) || !isDigit(s[3]) || !isDigit(s[4])) return 0;
    if (!isDigit(s[6]) || !isDigit(s[7]) || !isDigit(s[8]) || !isDigit(s[9])) return 0;
    d = (s[0] - '0') * 10 + (s[1] - '0');
    m = (s[3] - '0') * 10 + (s[4] - '0');
    y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    return d >= 1 && d <= 31 && m >= 1 && m <= 12 && y >= 2024 && y <= 2100;
}

/* ---------- lookups ---------- */
static int findTrain(int no) {
    for (int i = 0; i < trainCount; i++)
        if (trains[i].no == no) return i;
    return -1;
}

static int findPnr(int pnr) {
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].pnr == pnr) return i;
    return -1;
}

static int seatTaken(int trainNo, int seat) {
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].trainNo == trainNo && tickets[i].status == CONFIRMED
            && tickets[i].seat == seat) return 1;
    return 0;
}

/* lowest free seat number, or 0 if the train is full */
static int firstFreeSeat(int trainIdx) {
    for (int s = 1; s <= trains[trainIdx].totalSeats; s++)
        if (!seatTaken(trains[trainIdx].no, s)) return s;
    return 0;
}

/* free seats are calculated, never stored, so they cannot get out of sync */
static int seatsFree(int trainIdx) {
    int used = 0;
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].trainNo == trains[trainIdx].no && tickets[i].status == CONFIRMED)
            used++;
    return trains[trainIdx].totalSeats - used;
}

static int refundFor(int paidPaise) {
    return (int)((long long)paidPaise * REFUND_PERCENT / 100);
}

/* ================= exported functions ================= */

void rw_reset(void) {
    trainCount = 0;
    ticketCount = 0;
    nextPnr = FIRST_PNR;
}

char *rw_buf(int i) {
    if (i < 0 || i > 2) i = 0;
    return bufs[i];
}

int rw_add_train(int no, int seats, int farePaise) {
    Train *t;
    if (trainCount >= MAX_TRAINS) return RW_E_SYSTEM_FULL;
    if (no <= 0) return RW_E_BAD_VALUE;
    if (findTrain(no) != -1) return RW_E_DUPLICATE;
    if (bufs[0][0] == '\0' || bufs[1][0] == '\0' || bufs[2][0] == '\0') return RW_E_NAME;
    if (seats <= 0 || seats > 1000 || farePaise < 0 || farePaise > 100000000) return RW_E_BAD_VALUE;
    t = &trains[trainCount];
    t->no = no;
    copyN(t->name, bufs[0], NAME_LEN);
    copyN(t->from, bufs[1], NAME_LEN);
    copyN(t->to,   bufs[2], NAME_LEN);
    t->totalSeats = seats;
    t->fare = farePaise;
    trainCount++;
    return RW_OK;
}

int rw_train_count(void)            { return trainCount; }
int rw_find_train(int no)           { return findTrain(no); }
int rw_train_no(int i)              { return (i >= 0 && i < trainCount) ? trains[i].no : 0; }
int rw_train_seats(int i)           { return (i >= 0 && i < trainCount) ? trains[i].totalSeats : 0; }
int rw_train_fare(int i)            { return (i >= 0 && i < trainCount) ? trains[i].fare : 0; }
const char *rw_train_name(int i)    { return (i >= 0 && i < trainCount) ? trains[i].name : ""; }
const char *rw_train_from(int i)    { return (i >= 0 && i < trainCount) ? trains[i].from : ""; }
const char *rw_train_to(int i)      { return (i >= 0 && i < trainCount) ? trains[i].to : ""; }
int rw_seats_free(int i)            { return (i >= 0 && i < trainCount) ? seatsFree(i) : 0; }

int rw_book(int trainNo, int age, int gender) {
    Ticket *t;
    int ti, g;
    if (ticketCount >= MAX_TICKETS) return RW_E_SYSTEM_FULL;
    ti = findTrain(trainNo);
    if (ti == -1) return RW_E_NO_TRAIN;
    if (seatsFree(ti) == 0) return RW_E_FULL;            /* prevent booking beyond capacity */
    if (bufs[0][0] == '\0') return RW_E_NAME;
    if (age <= 0 || age > 120) return RW_E_AGE;
    g = gender;
    if (g >= 'a' && g <= 'z') g = g - 'a' + 'A';
    if (g != 'M' && g != 'F' && g != 'O') return RW_E_GENDER;
    if (!validDate(bufs[1])) return RW_E_DATE;

    t = &tickets[ticketCount];
    t->pnr = nextPnr++;                                   /* unique PNR */
    t->trainNo = trains[ti].no;
    copyN(t->name, bufs[0], NAME_LEN);
    t->age = age;
    t->gender = (char)g;
    copyN(t->date, bufs[1], DATE_LEN);
    t->seat = firstFreeSeat(ti);
    t->status = CONFIRMED;
    t->paid = trains[ti].fare;
    ticketCount++;
    return t->pnr;
}

int rw_refund_preview(int pnr) {
    int idx = findPnr(pnr);
    if (idx == -1) return RW_E_NO_PNR;
    if (tickets[idx].status == CANCELLED) return RW_E_ALREADY_CANCELLED;
    return refundFor(tickets[idx].paid);
}

int rw_cancel(int pnr) {
    int idx = findPnr(pnr), refund;
    if (idx == -1) return RW_E_NO_PNR;
    if (tickets[idx].status == CANCELLED) return RW_E_ALREADY_CANCELLED;
    refund = refundFor(tickets[idx].paid);
    tickets[idx].status = CANCELLED;                      /* seat becomes free again */
    tickets[idx].seat = 0;
    return refund;
}

int rw_find_ticket(int pnr)         { return findPnr(pnr); }
int rw_ticket_count(void)           { return ticketCount; }
int rw_ticket_pnr(int i)            { return (i >= 0 && i < ticketCount) ? tickets[i].pnr : 0; }
int rw_ticket_train(int i)          { return (i >= 0 && i < ticketCount) ? tickets[i].trainNo : 0; }
int rw_ticket_age(int i)            { return (i >= 0 && i < ticketCount) ? tickets[i].age : 0; }
int rw_ticket_gender(int i)         { return (i >= 0 && i < ticketCount) ? tickets[i].gender : 0; }
int rw_ticket_seat(int i)           { return (i >= 0 && i < ticketCount) ? tickets[i].seat : 0; }
int rw_ticket_status(int i)         { return (i >= 0 && i < ticketCount) ? tickets[i].status : 0; }
int rw_ticket_paid(int i)           { return (i >= 0 && i < ticketCount) ? tickets[i].paid : 0; }
const char *rw_ticket_name(int i)   { return (i >= 0 && i < ticketCount) ? tickets[i].name : ""; }
const char *rw_ticket_date(int i)   { return (i >= 0 && i < ticketCount) ? tickets[i].date : ""; }

int rw_check_admin(void)            { return same(bufs[0], ADMIN_PASS); }
int rw_check_date(void)             { return validDate(bufs[0]); }

/* ---------- saving support ---------- */
int  rw_next_pnr(void)              { return nextPnr; }
void rw_set_next_pnr(int pnr)       { if (pnr >= FIRST_PNR) nextPnr = pnr; }

int rw_restore_train(int no, int seats, int farePaise) {
    return rw_add_train(no, seats, farePaise);
}

int rw_restore_ticket(int pnr, int trainNo, int age, int gender, int seat,
                      int status, int paidPaise) {
    Ticket *t;
    if (ticketCount >= MAX_TICKETS) return RW_E_SYSTEM_FULL;
    if (status != CONFIRMED && status != CANCELLED) return RW_E_BAD_VALUE;
    t = &tickets[ticketCount];
    t->pnr = pnr;
    t->trainNo = trainNo;
    copyN(t->name, bufs[0], NAME_LEN);
    t->age = age;
    t->gender = (char)gender;
    copyN(t->date, bufs[1], DATE_LEN);
    t->seat = seat;
    t->status = (char)status;
    t->paid = paidPaise;
    ticketCount++;
    if (pnr >= nextPnr) nextPnr = pnr + 1;
    return RW_OK;
}
