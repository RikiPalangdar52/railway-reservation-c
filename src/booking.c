#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "booking.h"
#include "storage.h"
#include "utils.h"

Ticket tickets[MAX_TICKETS];
int    ticketCount = 0;
int    nextPnr = 1000001;

static int seatTaken(int trainNo, int seat) {
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].trainNo == trainNo && tickets[i].status == CONFIRMED
            && tickets[i].seat == seat) return 1;
    return 0;
}

static int firstFreeSeat(int trainIdx) {
    for (int s = 1; s <= trains[trainIdx].totalSeats; s++)
        if (!seatTaken(trains[trainIdx].no, s)) return s;
    return 0;                                   /* none free */
}

int seatsFree(int trainIdx) {
    int used = 0;
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].trainNo == trains[trainIdx].no && tickets[i].status == CONFIRMED)
            used++;
    return trains[trainIdx].totalSeats - used;
}

int countWaiting(int trainNo) {
    int n = 0;
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].trainNo == trainNo && tickets[i].status == WAITING) n++;
    return n;
}

static int validDate(const char *s) {
    int d, m, y;
    if (strlen(s) != 10 || sscanf(s, "%2d-%2d-%4d", &d, &m, &y) != 3) return 0;
    return d >= 1 && d <= 31 && m >= 1 && m <= 12 && y >= 2024 && y <= 2100;
}

static int findPnr(int pnr) {
    for (int i = 0; i < ticketCount; i++)
        if (tickets[i].pnr == pnr) return i;
    return -1;
}

/* Only used when ENABLE_WAITING is 1: earliest waiting passenger gets the freed seat */
static void promoteWaiting(int trainIdx) {
    int seat = firstFreeSeat(trainIdx);
    if (seat == 0) return;
    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].trainNo == trains[trainIdx].no && tickets[i].status == WAITING) {
            tickets[i].status = CONFIRMED;
            tickets[i].seat = seat;
            printf("Waiting ticket PNR %d (%s) is now CONFIRMED, seat %d.\n",
                   tickets[i].pnr, tickets[i].name, seat);
            return;
        }
    }
}

void bookTicket(void) {
    Ticket t;
    int ti;
    if (ticketCount >= MAX_TICKETS) { printf("Booking system is full.\n"); return; }
    showTrains();
    ti = findTrain(readInt("Train number: "));
    if (ti == -1) { printf("Train not found.\n"); return; }
    if (seatsFree(ti) == 0 && !ENABLE_WAITING) {
        printf("Sorry, no seats available on this train. Booking rejected.\n");
        return;
    }

    readLine("Passenger name: ", t.name, NAME_LEN);
    if (t.name[0] == '\0') { printf("Name cannot be empty.\n"); return; }
    t.age = readInt("Age: ");
    if (t.age <= 0 || t.age > 120) { printf("Invalid age.\n"); return; }
    {
        char g[8];
        readLine("Gender (M/F/O): ", g, sizeof g);
        t.gender = (char)toupper((unsigned char)g[0]);
        if (t.gender != 'M' && t.gender != 'F' && t.gender != 'O') {
            printf("Invalid gender.\n"); return;
        }
    }
    readLine("Journey date (DD-MM-YYYY): ", t.date, sizeof t.date);
    if (!validDate(t.date)) { printf("Invalid date.\n"); return; }

    t.pnr = nextPnr++;
    t.trainNo = trains[ti].no;
    t.seat = firstFreeSeat(ti);
    t.paid = trains[ti].fare;
    t.status = (t.seat > 0) ? CONFIRMED : WAITING;
    tickets[ticketCount++] = t;
    saveData();
    if (t.status == CONFIRMED)
        printf("Booked! PNR %d | Train %d | Date %s | Seat %d | Fare %.2f\n",
               t.pnr, t.trainNo, t.date, t.seat, t.paid);
    else
        printf("Train full. You are on the WAITING list. PNR %d (position %d)\n",
               t.pnr, countWaiting(t.trainNo));
}

void cancelTicket(void) {
    int idx = findPnr(readInt("PNR to cancel: "));
    int ti, wasConfirmed;
    if (idx == -1) { printf("PNR not found.\n"); return; }
    if (tickets[idx].status == CANCELLED) { printf("Already cancelled.\n"); return; }
    ti = findTrain(tickets[idx].trainNo);
    printf("Refund: %.2f (%d%% of fare)\n",
           tickets[idx].paid * REFUND_PERCENT / 100.0f, REFUND_PERCENT);
    wasConfirmed = (tickets[idx].status == CONFIRMED);
    tickets[idx].status = CANCELLED;
    tickets[idx].seat = 0;
    if (ENABLE_WAITING && wasConfirmed && ti != -1) promoteWaiting(ti);
    saveData();
    printf("Ticket cancelled. Seat is available again.\n");
}

void checkPnr(void) {
    int idx = findPnr(readInt("Enter PNR: "));
    if (idx == -1) { printf("PNR not found.\n"); return; }
    printf("PNR %d | %s | age %d | train %d | date %s | status %c | seat %d\n",
           tickets[idx].pnr, tickets[idx].name, tickets[idx].age,
           tickets[idx].trainNo, tickets[idx].date, tickets[idx].status, tickets[idx].seat);
}

void checkAvailability(void) {
    int ti = findTrain(readInt("Train number: "));
    if (ti == -1) { printf("Train not found.\n"); return; }
    printf("Train %d (%s -> %s): total %d | booked %d | available %d\n",
           trains[ti].no, trains[ti].from, trains[ti].to, trains[ti].totalSeats,
           trains[ti].totalSeats - seatsFree(ti), seatsFree(ti));
}

void showAllBookings(void) {
    if (ticketCount == 0) { printf("No bookings.\n"); return; }
    printf("\n%-9s %-7s %-20s %-4s %-11s %-6s %s\n",
           "PNR", "Train", "Passenger", "Age", "Date", "Status", "Seat");
    for (int i = 0; i < ticketCount; i++)
        printf("%-9d %-7d %-20s %-4d %-11s %-6c %d\n", tickets[i].pnr, tickets[i].trainNo,
               tickets[i].name, tickets[i].age, tickets[i].date,
               tickets[i].status, tickets[i].seat);
}
