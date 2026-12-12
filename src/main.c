#include <stdio.h>
#include <string.h>
#include "train.h"
#include "booking.h"
#include "storage.h"
#include "utils.h"

#define ADMIN_PASS "admin123"      /* demo only: real systems store a hash */

static void adminMenu(void) {
    char pass[40];
    int c;
    readLine("Admin password: ", pass, sizeof pass);
    if (strcmp(pass, ADMIN_PASS) != 0) { printf("Wrong password.\n"); return; }
    do {
        printf("\n--- ADMIN ---\n1. Add train\n2. All bookings\n0. Back\n");
        c = readInt("Choice: ");
        if (c == 1) addTrain();
        else if (c == 2) showAllBookings();
        else if (c != 0) printf("Invalid choice.\n");
    } while (c != 0);
}

int main(void) {
    int choice;
    loadData();
    do {
        printf("\n===== RAILWAY RESERVATION =====\n");
        printf("1. View trains\n2. Check seat availability\n3. Book ticket\n");
        printf("4. Cancel ticket\n5. View booking (PNR)\n6. Admin\n0. Exit\n");
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: showTrains();         break;
            case 2: checkAvailability();  break;
            case 3: bookTicket();         break;
            case 4: cancelTicket();       break;
            case 5: checkPnr();           break;
            case 6: adminMenu();          break;
            case 0: printf("Thank you!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
