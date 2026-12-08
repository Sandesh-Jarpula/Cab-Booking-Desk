Grid Driver Dispatch System (C-048)

Build (from this folder):
    gcc -std=c99 -Wall -Wextra -pedantic taxi_dispatch.c -o taxi_dispatch

Run:
    taxi_dispatch.exe       (Windows)
    ./taxi_dispatch          (Linux/macOS)

Features:
- Stores each driver's current grid position and free/busy status.
- Assigns the available driver with the shortest Manhattan distance to pickup.
- Computes trip distance using Manhattan distance.
- Keeps trip history for the current program session.
- Gives a 10% fare discount starting with a passenger's sixth trip in a month.

Assumptions made because the brief did not specify pricing or grid details:
- Grid coordinates are integers from 0 through 99.
- Distance is Manhattan distance (horizontal plus vertical grid steps).
- Fare is $5 base plus $2 per trip-distance unit.
- The monthly discount is 10% from trip six onward for the same passenger and month/year.
- A booked trip completes immediately; the driver moves to the destination and is then free.
- Data is held in memory and resets when the program exits.
