# Railway Reservation System (C)
By [Riki Palangdar](https://github.com/RikiPalangdar52)

A menu-driven railway reservation system written in C. It lets users view trains, check seat availability, book and cancel tickets, and look up bookings by PNR. All data is saved in files, so it is still there after the program is closed.

## Features
- View available trains (number, name, source, destination, free seats, fare)
- Check seat availability for a train
- Book a ticket: a unique PNR is generated and the passenger and journey details are stored
- Cancel a ticket by PNR: the seat becomes available again and a 75% refund is shown
- View booking details and status by PNR (C = confirmed, X = cancelled)
- Bookings beyond a train's seat capacity are rejected
- Admin menu (password protected) to add trains and view all bookings
- Input validation: wrong numbers, ages, genders and dates do not crash the program
- File handling: trains and tickets are saved in `data/trains.dat` and `data/tickets.dat`

## Build and run
Needs a C compiler (GCC or Clang). On macOS run `xcode-select --install` once.

```
make run
```

Without `make`:

```
mkdir -p data
gcc -Wall -Wextra -o railway src/main.c src/train.c src/booking.c src/storage.c src/utils.c
./railway
```

To start fresh with no saved data: `make clean`

Admin password (demo only): `admin123`

## How to use
1. Choose `6` (Admin), enter the password, then `1` to add a train.
2. Choose `3` to book a ticket and note the PNR.
3. Choose `4` to cancel with the PNR, or `5` to view a booking.

## Screenshots
Add a train (admin):

![Admin adds a train](screenshots/01-admin.png)

View trains:

![View trains](screenshots/02-trains.png)

Book a ticket with a unique PNR:

![Book a ticket](screenshots/03-book.png)

Booking rejected when the train is full:

![Full train rejected](screenshots/04-full.png)

Cancel a ticket and the seat is freed:

![Cancel and refund](screenshots/05-cancel.png)

Data is still there after restarting the program:

![Data saved after restart](screenshots/06-saved.png)

## Project structure
```
src/
  main.c      menu and program loop
  train.c     add and show trains
  booking.c   book, cancel, check PNR, availability
  storage.c   save and load data files
  utils.c     safe input reading
data/         saved data (trains.dat, tickets.dat)
screenshots/  program output pictures
Makefile
```

## How it works
- Trains and tickets are stored in arrays of structs while the program runs.
- Free seats are calculated from the confirmed tickets, never stored separately, so they cannot go out of sync.
- The PNR counter starts at 1000001 and increases with every booking. It is restored from the saved file at start-up.
- Data is saved to a temporary file first and then renamed, so a crash cannot destroy the old data.

## Known limit
Seats are counted per train, not per journey date.

## Note
Started from an AI-generated base, then studied, tested and extended.

## What I learned
- How a C project is split into several files (main, train, booking, storage, utils) and how header files connect them.
- How structs and arrays hold trains and tickets, and how a unique PNR is generated.
- How file handling works: saving with fwrite and loading with fread, so data survives after the program closes.
- How input validation stops wrong inputs (letters, negative age, bad dates) from crashing the program.
- How to build with a Makefile, run in VS Code on a Mac, and use Git and GitHub to commit and push my work.
- I changed the fare heading to "Fare(Rs)" myself and tested the refund rule while studying the code.
## Web version (C compiled to WebAssembly)
Live: https://rikipalangdar52.github.io/railway-reservation-c/wasm/
By TeamSR. The booking rules run as C code in your browser.