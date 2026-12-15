/* test_core.c - checks every rule of the core in a normal terminal.
   Build and run:   gcc -Wall -Wextra -o test_core test_core.c railway_core.c && ./test_core */

#include <stdio.h>
#include <string.h>
#include "railway_core.h"

static int passed = 0, failed = 0;

#define CHECK(cond, text) do { \
    if (cond) { passed++; printf("  ok    %s\n", text); } \
    else      { failed++; printf("  FAIL  %s\n", text); } } while (0)

static void put(int i, const char *s) { strcpy(rw_buf(i), s); }

static int addTrain(int no, const char *n, const char *f, const char *t, int seats, int fare) {
    put(0, n); put(1, f); put(2, t);
    return rw_add_train(no, seats, fare);
}

static int book(int train, const char *name, int age, int g, const char *date) {
    put(0, name); put(1, date);
    return rw_book(train, age, g);
}

int main(void) {
    int p1, p2, p3, idx, r;

    printf("Trains\n");
    rw_reset();
    CHECK(addTrain(12301, "Capital Express", "Delhi", "Mumbai", 3, 150000) == RW_OK, "add a train");
    CHECK(rw_train_count() == 1, "train count is 1");
    CHECK(addTrain(12301, "Again", "A", "B", 3, 100) == RW_E_DUPLICATE, "duplicate train number rejected");
    CHECK(addTrain(12411, "Coastal Mail", "Mumbai", "Goa", 0, 100) == RW_E_BAD_VALUE, "zero seats rejected");
    CHECK(addTrain(12411, "Coastal Mail", "Mumbai", "Goa", 2, -5) == RW_E_BAD_VALUE, "negative fare rejected");
    CHECK(addTrain(0, "X", "A", "B", 2, 100) == RW_E_BAD_VALUE, "train number 0 rejected");
    CHECK(addTrain(12411, "", "Mumbai", "Goa", 2, 100) == RW_E_NAME, "empty train name rejected");
    CHECK(addTrain(12411, "Coastal Mail", "Mumbai", "Goa", 2, 80000) == RW_OK, "add a second train");
    idx = rw_find_train(12301);
    CHECK(idx == 0 && rw_find_train(99999) == -1, "find train by number");
    CHECK(strcmp(rw_train_name(idx), "Capital Express") == 0, "train name is kept");
    CHECK(rw_seats_free(idx) == 3, "3 seats free at the start");

    printf("Booking\n");
    p1 = book(12301, "Ritam Roy", 20, 'M', "20-12-2026");
    p2 = book(12301, "Riya Mondal", 17, 'f', "18-12-2026");
    p3 = book(12301, "Rohit Sharma", 36, 'M', "19-12-2026");
    CHECK(p1 == 1000001, "first PNR is 1000001");
    CHECK(p2 == 1000002 && p3 == 1000003, "PNR goes up by one each time and is unique");
    CHECK(rw_seats_free(idx) == 0, "no free seat after 3 bookings");
    CHECK(rw_ticket_seat(rw_find_ticket(p1)) == 1 && rw_ticket_seat(rw_find_ticket(p3)) == 3, "seats given 1, 2, 3");
    CHECK(rw_ticket_gender(rw_find_ticket(p2)) == 'F', "lower-case gender is turned into F");
    CHECK(book(12301, "Late Person", 30, 'M', "21-12-2026") == RW_E_FULL, "4th booking on a full train is rejected");
    CHECK(rw_ticket_count() == 3, "rejected booking is not stored");
    CHECK(rw_next_pnr() == 1000004, "PNR counter did not move on a rejected booking");

    printf("Wrong input\n");
    CHECK(book(55555, "Test", 30, 'M', "20-12-2026") == RW_E_NO_TRAIN, "unknown train rejected");
    CHECK(book(12411, "", 30, 'M', "20-12-2026") == RW_E_NAME, "empty name rejected");
    CHECK(book(12411, "Test", -5, 'M', "20-12-2026") == RW_E_AGE, "negative age rejected");
    CHECK(book(12411, "Test", 121, 'M', "20-12-2026") == RW_E_AGE, "age 121 rejected");
    CHECK(book(12411, "Test", 30, 'X', "20-12-2026") == RW_E_GENDER, "gender X rejected");
    CHECK(book(12411, "Test", 30, 'M', "5-12-2026") == RW_E_DATE, "date 5-12-2026 rejected");
    CHECK(book(12411, "Test", 30, 'M', "32-12-2026") == RW_E_DATE, "day 32 rejected");
    CHECK(book(12411, "Test", 30, 'M', "20-13-2026") == RW_E_DATE, "month 13 rejected");
    CHECK(book(12411, "Test", 30, 'M', "20-12-1999") == RW_E_DATE, "year 1999 rejected");
    CHECK(book(12411, "Test", 30, 'M', "ab-cd-efgh") == RW_E_DATE, "letters in date rejected");
    CHECK(rw_ticket_count() == 3, "no wrong input created a ticket");

    printf("Cancel\n");
    CHECK(rw_refund_preview(p1) == 112500, "refund preview is 75% of 1500.00");
    r = rw_cancel(p1);
    CHECK(r == 112500, "cancel returns refund 1125.00");
    CHECK(rw_ticket_status(rw_find_ticket(p1)) == 'X' && rw_ticket_seat(rw_find_ticket(p1)) == 0, "status X and seat 0");
    CHECK(rw_seats_free(idx) == 1, "seat is free again");
    CHECK(rw_cancel(p1) == RW_E_ALREADY_CANCELLED, "cancelling twice is rejected");
    CHECK(rw_cancel(9999999) == RW_E_NO_PNR, "unknown PNR rejected");
    CHECK(book(12301, "New Person", 25, 'M', "22-12-2026") == 1000004, "booking works again after cancel");
    CHECK(rw_ticket_seat(rw_find_ticket(1000004)) == 1, "the freed seat 1 is reused");

    printf("Saving and restoring\n");
    {
        int n = rw_ticket_count(), pnrs[10], tr[10], ages[10], gs[10], seats[10], sts[10], paid[10];
        char names[10][40], dates[10][12];
        int next = rw_next_pnr();
        for (int i = 0; i < n; i++) {
            pnrs[i] = rw_ticket_pnr(i); tr[i] = rw_ticket_train(i); ages[i] = rw_ticket_age(i);
            gs[i] = rw_ticket_gender(i); seats[i] = rw_ticket_seat(i); sts[i] = rw_ticket_status(i);
            paid[i] = rw_ticket_paid(i);
            strcpy(names[i], rw_ticket_name(i)); strcpy(dates[i], rw_ticket_date(i));
        }
        rw_reset();
        CHECK(rw_ticket_count() == 0 && rw_train_count() == 0, "reset clears everything");
        addTrain(12301, "Capital Express", "Delhi", "Mumbai", 3, 150000);
        for (int i = 0; i < n; i++) { put(0, names[i]); put(1, dates[i]);
            rw_restore_ticket(pnrs[i], tr[i], ages[i], gs[i], seats[i], sts[i], paid[i]); }
        CHECK(rw_ticket_count() == n, "all tickets restored");
        CHECK(rw_next_pnr() == next, "PNR counter restored, no PNR is used twice");
        CHECK(rw_seats_free(0) == 0, "free seats are the same after restore");
        CHECK(strcmp(rw_ticket_name(rw_find_ticket(1000002)), "Riya Mondal") == 0, "names restored");
    }

    printf("Admin and date check\n");
    put(0, "admin123"); CHECK(rw_check_admin() == 1, "right admin password accepted");
    put(0, "admin124"); CHECK(rw_check_admin() == 0, "wrong admin password rejected");
    put(0, "01-01-2030"); CHECK(rw_check_date() == 1, "good date accepted");

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}
