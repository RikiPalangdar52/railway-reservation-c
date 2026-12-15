#ifndef RAILWAY_CORE_H
#define RAILWAY_CORE_H

/* Railway reservation rules as plain C functions.
   No printf, no scanf, no files: the same code can be tested in a terminal
   (with gcc) and run inside a web page (compiled to WebAssembly).

   Strings go in and out through 3 scratch buffers:
     rw_buf(0), rw_buf(1), rw_buf(2)
   The caller writes a text into a buffer, then calls the function.        */

#ifdef __wasm__
#define RW_EXPORT(n) __attribute__((used, export_name(n)))
#else
#define RW_EXPORT(n)
#endif

#define MAX_TRAINS     20
#define MAX_TICKETS    500
#define NAME_LEN       40
#define DATE_LEN       12
#define BUF_SIZE       64
#define REFUND_PERCENT 75        /* same rule as the terminal program */
#define FIRST_PNR      1000001
#define CONFIRMED      'C'
#define CANCELLED      'X'
#define ADMIN_PASS     "admin123" /* demo only */

/* Result codes. A negative number always means "something was rejected". */
enum {
    RW_OK                = 0,
    RW_E_NO_TRAIN        = -1,   /* train number not found            */
    RW_E_FULL            = -2,   /* no free seat: booking rejected    */
    RW_E_NAME            = -3,   /* empty name                        */
    RW_E_AGE             = -4,   /* age not 1..120                    */
    RW_E_GENDER          = -5,   /* not M / F / O                     */
    RW_E_DATE            = -6,   /* not a valid DD-MM-YYYY            */
    RW_E_SYSTEM_FULL     = -7,   /* too many trains or tickets        */
    RW_E_DUPLICATE       = -8,   /* train number already exists       */
    RW_E_BAD_VALUE       = -9,   /* wrong number, seats or fare       */
    RW_E_NO_PNR          = -10,  /* PNR not found                     */
    RW_E_ALREADY_CANCELLED = -11
};

/* ---- setup and string buffers ---- */
RW_EXPORT("rw_reset")        void  rw_reset(void);
RW_EXPORT("rw_buf")          char *rw_buf(int i);

/* ---- trains ---- */
/* name = buf0, from = buf1, to = buf2. fare is in paise (Rs 1500 = 150000). */
RW_EXPORT("rw_add_train")    int   rw_add_train(int no, int seats, int farePaise);
RW_EXPORT("rw_train_count")  int   rw_train_count(void);
RW_EXPORT("rw_find_train")   int   rw_find_train(int no);
RW_EXPORT("rw_train_no")     int   rw_train_no(int idx);
RW_EXPORT("rw_train_seats")  int   rw_train_seats(int idx);
RW_EXPORT("rw_train_fare")   int   rw_train_fare(int idx);
RW_EXPORT("rw_train_name")   const char *rw_train_name(int idx);
RW_EXPORT("rw_train_from")   const char *rw_train_from(int idx);
RW_EXPORT("rw_train_to")     const char *rw_train_to(int idx);
RW_EXPORT("rw_seats_free")   int   rw_seats_free(int idx);

/* ---- tickets ---- */
/* passenger name = buf0, journey date "DD-MM-YYYY" = buf1.
   Returns the new PNR (a positive number) or a negative RW_E_* code. */
RW_EXPORT("rw_book")         int   rw_book(int trainNo, int age, int gender);
/* Returns the refund in paise, or a negative RW_E_* code. */
RW_EXPORT("rw_cancel")       int   rw_cancel(int pnr);
RW_EXPORT("rw_refund_preview") int rw_refund_preview(int pnr);
RW_EXPORT("rw_find_ticket")  int   rw_find_ticket(int pnr);
RW_EXPORT("rw_ticket_count") int   rw_ticket_count(void);
RW_EXPORT("rw_ticket_pnr")   int   rw_ticket_pnr(int idx);
RW_EXPORT("rw_ticket_train") int   rw_ticket_train(int idx);
RW_EXPORT("rw_ticket_age")   int   rw_ticket_age(int idx);
RW_EXPORT("rw_ticket_gender") int  rw_ticket_gender(int idx);
RW_EXPORT("rw_ticket_seat")  int   rw_ticket_seat(int idx);
RW_EXPORT("rw_ticket_status") int  rw_ticket_status(int idx);
RW_EXPORT("rw_ticket_paid")  int   rw_ticket_paid(int idx);
RW_EXPORT("rw_ticket_name")  const char *rw_ticket_name(int idx);
RW_EXPORT("rw_ticket_date")  const char *rw_ticket_date(int idx);

/* ---- admin and checks ---- */
RW_EXPORT("rw_check_admin")  int   rw_check_admin(void);   /* password in buf0 */
RW_EXPORT("rw_check_date")   int   rw_check_date(void);    /* date in buf0     */

/* ---- saving: the page keeps the data (like the .dat files in the terminal
        version) and puts it back at start-up with these functions ---- */
RW_EXPORT("rw_next_pnr")     int   rw_next_pnr(void);
RW_EXPORT("rw_set_next_pnr") void  rw_set_next_pnr(int pnr);
RW_EXPORT("rw_restore_train")  int rw_restore_train(int no, int seats, int farePaise);
RW_EXPORT("rw_restore_ticket") int rw_restore_ticket(int pnr, int trainNo, int age,
                                   int gender, int seat, int status, int paidPaise);

#endif
