#include <stdio.h>
#include "train.h"
#include "booking.h"
#include "storage.h"
#include "utils.h"

Train trains[MAX_TRAINS];
int   trainCount = 0;

int findTrain(int no) {
    for (int i = 0; i < trainCount; i++)
        if (trains[i].no == no) return i;
    return -1;
}

void addTrain(void) {
    Train t;
    if (trainCount >= MAX_TRAINS) { printf("Train list is full.\n"); return; }
    t.no = readInt("Train number: ");
    if (findTrain(t.no) != -1) { printf("Train already exists.\n"); return; }
    readLine("Train name: ", t.name, NAME_LEN);
    readLine("From: ", t.from, NAME_LEN);
    readLine("To: ", t.to, NAME_LEN);
    t.totalSeats = readInt("Total seats: ");
    t.fare = readFloat("Fare per seat: ");
    if (t.totalSeats <= 0 || t.fare < 0) { printf("Invalid seats or fare.\n"); return; }
    trains[trainCount++] = t;
    saveData();
    printf("Train added.\n");
}

void showTrains(void) {
    if (trainCount == 0) { printf("No trains available.\n"); return; }
    printf("\n%-7s %-20s %-12s %-12s %-6s %s\n",
           "No", "Name", "From", "To", "Free", "Fare(Rs)");
    for (int i = 0; i < trainCount; i++)
        printf("%-7d %-20s %-12s %-12s %-6d %.2f\n",
               trains[i].no, trains[i].name, trains[i].from, trains[i].to,
               seatsFree(i), trains[i].fare);
}
