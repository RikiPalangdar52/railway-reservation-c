#ifndef TRAIN_H
#define TRAIN_H

#define MAX_TRAINS 20
#define NAME_LEN   40

typedef struct {
    int   no;                 /* train number, e.g. 12301 */
    char  name[NAME_LEN];
    char  from[NAME_LEN];
    char  to[NAME_LEN];
    int   totalSeats;
    float fare;               /* fare per seat */
} Train;

extern Train trains[MAX_TRAINS];
extern int   trainCount;

int  findTrain(int no);       /* index or -1 */
void addTrain(void);
void showTrains(void);

#endif
