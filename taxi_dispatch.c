#include <stdio.h>
#include <string.h>

#define MAX_DRIVERS 100
#define MAX_TRIPS 1000
#define NAME_LENGTH 50
#define GRID_MIN 0
#define GRID_MAX 99
#define BASE_FARE 5.0
#define FARE_PER_GRID_UNIT 2.0
#define DISCOUNT_RATE 0.10

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int x;
    int y;
    int available;
} Driver;

typedef struct {
    int tripNumber;
    char passenger[NAME_LENGTH];
    int driverId;
    int startX;
    int startY;
    int endX;
    int endY;
    int distance;
    double fare;
    int discounted;
    int month;
    int year;
} Trip;

static Driver drivers[MAX_DRIVERS];
static Trip trips[MAX_TRIPS];
static int driverCount = 0;
static int tripCount = 0;

static int readInteger(const char *prompt, int minimum, int maximum) {
    int value;
    int result;
    int ch;

    for (;;) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        if (result == 1 && value >= minimum && value <= maximum) {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            return value;
        }
        printf("Enter a whole number from %d to %d.\n", minimum, maximum);
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

static void readName(const char *prompt, char *name, size_t size) {
    size_t length;
    int ch;

    for (;;) {
        printf("%s", prompt);
        if (fgets(name, (int)size, stdin) == NULL) {
            name[0] = '\0';
            return;
        }
        length = strlen(name);
        if (length > 0 && name[length - 1] == '\n') {
            name[length - 1] = '\0';
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        }
        if (name[0] != '\0') {
            return;
        }
        printf("Name cannot be empty.\n");
    }
}

static int manhattanDistance(int x1, int y1, int x2, int y2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx + dy;
}

static void addDriver(void) {
    Driver *driver;
    if (driverCount >= MAX_DRIVERS) {
        printf("Driver storage is full.\n");
        return;
    }

    driver = &drivers[driverCount];
    driver->id = driverCount + 1;
    readName("Driver name: ", driver->name, sizeof(driver->name));
    driver->x = readInteger("Starting grid X (0-99): ", GRID_MIN, GRID_MAX);
    driver->y = readInteger("Starting grid Y (0-99): ", GRID_MIN, GRID_MAX);
    driver->available = 1;
    driverCount++;
    printf("Added driver %s with ID %d at (%d, %d).\n",
           driver->name, driver->id, driver->x, driver->y);
}

static int countPassengerTrips(const char *passenger, int month, int year) {
    int i;
    int count = 0;
    for (i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].passenger, passenger) == 0 &&
            trips[i].month == month && trips[i].year == year) {
            count++;
        }
    }
    return count;
}

static void bookTrip(void) {
    char passenger[NAME_LENGTH];
    int pickupX, pickupY, destinationX, destinationY;
    int month, year, nearestIndex = -1, nearestDistance = 0, i;
    int tripDistance, priorMonthlyTrips;
    double fare;
    Trip *trip;

    if (driverCount == 0) {
        printf("Add at least one driver before booking a trip.\n");
        return;
    }
    if (tripCount >= MAX_TRIPS) {
        printf("Trip history is full.\n");
        return;
    }

    readName("Passenger name: ", passenger, sizeof(passenger));
    pickupX = readInteger("Pickup X (0-99): ", GRID_MIN, GRID_MAX);
    pickupY = readInteger("Pickup Y (0-99): ", GRID_MIN, GRID_MAX);
    destinationX = readInteger("Destination X (0-99): ", GRID_MIN, GRID_MAX);
    destinationY = readInteger("Destination Y (0-99): ", GRID_MIN, GRID_MAX);
    month = readInteger("Trip month (1-12): ", 1, 12);
    year = readInteger("Trip year (2000-2100): ", 2000, 2100);

    for (i = 0; i < driverCount; i++) {
        int distance;
        if (!drivers[i].available) continue;
        distance = manhattanDistance(drivers[i].x, drivers[i].y, pickupX, pickupY);
        if (nearestIndex == -1 || distance < nearestDistance) {
            nearestIndex = i;
            nearestDistance = distance;
        }
    }
    if (nearestIndex == -1) {
        printf("No free driver is currently available.\n");
        return;
    }

    tripDistance = manhattanDistance(pickupX, pickupY, destinationX, destinationY);
    priorMonthlyTrips = countPassengerTrips(passenger, month, year);
    fare = BASE_FARE + tripDistance * FARE_PER_GRID_UNIT;
    if (priorMonthlyTrips >= 5) {
        fare *= (1.0 - DISCOUNT_RATE);
    }

    trip = &trips[tripCount];
    trip->tripNumber = tripCount + 1;
    strcpy(trip->passenger, passenger);
    trip->driverId = drivers[nearestIndex].id;
    trip->startX = pickupX;
    trip->startY = pickupY;
    trip->endX = destinationX;
    trip->endY = destinationY;
    trip->distance = tripDistance;
    trip->fare = fare;
    trip->discounted = priorMonthlyTrips >= 5;
    trip->month = month;
    trip->year = year;
    tripCount++;

    drivers[nearestIndex].available = 0;
    drivers[nearestIndex].x = destinationX;
    drivers[nearestIndex].y = destinationY;
    printf("\nTrip booked successfully.\n");
    printf("Assigned driver: %s (ID %d), pickup distance %d grid units.\n",
           drivers[nearestIndex].name, drivers[nearestIndex].id, nearestDistance);
    printf("Trip distance: %d grid units. Fare: $%.2f%s\n",
           tripDistance, fare, trip->discounted ? " (10% monthly discount)" : "");
    drivers[nearestIndex].available = 1;
}

static void showDrivers(void) {
    int i;
    if (driverCount == 0) {
        printf("No drivers have been added.\n");
        return;
    }
    printf("\nDrivers\n");
    printf("ID  Name                                     Location  Status\n");
    for (i = 0; i < driverCount; i++) {
        printf("%-3d %-40s (%2d,%2d)   %s\n", drivers[i].id, drivers[i].name,
               drivers[i].x, drivers[i].y,
               drivers[i].available ? "Free" : "Busy");
    }
}

static void showTripHistory(void) {
    int i;
    if (tripCount == 0) {
        printf("No trips have been booked.\n");
        return;
    }
    printf("\nTrip history\n");
    for (i = 0; i < tripCount; i++) {
        printf("#%d | %04d-%02d | Passenger: %s | Driver ID: %d | ",
               trips[i].tripNumber, trips[i].year, trips[i].month,
               trips[i].passenger, trips[i].driverId);
        printf("(%d,%d) -> (%d,%d) | %d units | $%.2f%s\n",
               trips[i].startX, trips[i].startY, trips[i].endX, trips[i].endY,
               trips[i].distance, trips[i].fare,
               trips[i].discounted ? " (discount)" : "");
    }
}

int main(void) {
    int choice;
    printf("Grid Driver Dispatch System\n");
    printf("Fare: $%.2f base + $%.2f per grid unit; monthly discount: 10%% from trip 6.\n",
           BASE_FARE, FARE_PER_GRID_UNIT);

    do {
        printf("\n1. Add driver\n2. Book trip\n3. List drivers\n4. Show trip history\n0. Exit\n");
        choice = readInteger("Choose an option: ", 0, 4);
        switch (choice) {
            case 1: addDriver(); break;
            case 2: bookTrip(); break;
            case 3: showDrivers(); break;
            case 4: showTripHistory(); break;
            case 0: printf("Goodbye.\n"); break;
        }
    } while (choice != 0);
    return 0;
}
