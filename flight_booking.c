/*
 * Flight Ticket Booking System
 * Author  : V.S.D. Vaishnavi
 * Reg. No : 23225A0418  |  Cranes ID: CL20250306011026628
 * Batch   : 08
 * Trainer : BASAVARAJU
 * Tool    : Code::Blocks  |  Language: C
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

/* =========================================================
 *  DATA STRUCTURES
 * ========================================================= */
struct Passenger {
    char  name[50];
    int   age;
    char  phone[15];
    int   seat_number;
    int   route;
    int   airline;
    int   travel_class;   /* 1 = Economy, 2 = Business */
    float price;
    bool  cancelled;
};

/* =========================================================
 *  LOOKUP HELPERS
 * ========================================================= */
const char *getRouteName(int route) {
    const char *routes[] = {
        "Gannavaram -> Rajahmundry",
        "Gannavaram -> Hyderabad",
        "Gannavaram -> Vizag",
        "Rajahmundry -> Bangalore",
        "Hyderabad -> Vizag"
    };
    return (route >= 1 && route <= 5) ? routes[route - 1] : "Unknown Route";
}

const char *getAirlineName(int airline) {
    const char *airlines[] = {
        "Emirates", "Air India", "Qatar Airways", "Delta Airlines"
    };
    return (airline >= 1 && airline <= 4) ? airlines[airline - 1] : "Unknown Airline";
}

/* =========================================================
 *  PRICING
 * ========================================================= */
float calculatePrice(int route, int airline, int travel_class) {
    float basePrices[]          = {3500.0f, 4200.0f, 3800.0f, 5500.0f, 4800.0f};
    float airlineMultipliers[]  = {1.3f, 1.0f, 1.2f, 1.1f};

    float basePrice        = (route   >= 1 && route   <= 5) ? basePrices[route - 1]         : 4000.0f;
    float airlineMultiplier= (airline >= 1 && airline <= 4) ? airlineMultipliers[airline - 1]: 1.0f;
    float classMultiplier  = (travel_class == 1)            ? 1.0f                           : 2.5f;

    return basePrice * airlineMultiplier * classMultiplier;
}

/* =========================================================
 *  SEAT MAP
 * ========================================================= */
void displaySeatMap(int seats[][6], int rows) {
    printf("\n=== SEAT MAP ===\n");
    printf("    A  B  C    D  E  F\n");
    for (int i = 0; i < rows; i++) {
        printf("%2d  ", i + 1);
        for (int j = 0; j < 6; j++) {
            if (j == 3) printf("   ");
            printf("%s ", seats[i][j] == 0 ? "[]" : "XX");
        }
        printf("\n");
    }
    printf("\n[] = Available   XX = Booked\n");
}

/* =========================================================
 *  SEAT BOOKING
 *  Returns seat number (1-based) on success, -1 on failure
 * ========================================================= */
int bookSeat(int seats[][6], int rows) {
    int  row;
    char seatCol;
    int  col = -1;

    printf("Enter seat row (1-%d): ", rows);
    if (scanf("%d", &row) != 1) return -1;

    printf("Enter seat column (A-F): ");
    if (scanf(" %c", &seatCol) != 1) return -1;

    switch (seatCol) {
        case 'A': case 'a': col = 0; break;
        case 'B': case 'b': col = 1; break;
        case 'C': case 'c': col = 2; break;
        case 'D': case 'd': col = 3; break;
        case 'E': case 'e': col = 4; break;
        case 'F': case 'f': col = 5; break;
        default:
            printf("Invalid seat column!\n");
            return -1;
    }

    if (row < 1 || row > rows) {
        printf("Invalid seat row!\n");
        return -1;
    }

    row--;  /* convert to 0-based index */

    if (seats[row][col] == 1) {
        printf("Seat %d%c is already booked!\n", row + 1, seatCol);
        return -1;
    }

    seats[row][col] = 1;
    printf("Seat %d%c booked successfully!\n", row + 1, seatCol);
    return (row * 6 + col + 1);
}

/* =========================================================
 *  PASSENGER DETAILS INPUT
 * ========================================================= */
void getPassengerDetails(struct Passenger *p) {
    printf("\n=== PASSENGER DETAILS ===\n");
    printf("Enter passenger name  : ");
    scanf(" %[^\n]", p->name);
    printf("Enter age             : ");
    scanf("%d", &p->age);
    printf("Enter phone number    : ");
    scanf("%s", p->phone);
}

/* =========================================================
 *  TICKET PRINT
 * ========================================================= */
void printTicket(struct Passenger p) {
    printf("\n========================================\n");
    printf("           FLIGHT TICKET\n");
    printf("========================================\n");
    printf("Passenger Name : %s\n", p.name);
    printf("Age            : %d\n", p.age);
    printf("Phone          : %s\n", p.phone);
    printf("----------------------------------------\n");
    printf("Route          : %s\n", getRouteName(p.route));
    printf("Airline        : %s\n", getAirlineName(p.airline));
    printf("Class          : %s\n", (p.travel_class == 1) ? "Economy" : "Business");
    printf("Seat Number    : %d\n", p.seat_number);
    printf("----------------------------------------\n");
    printf("Total Price    : Rs. %.2f\n", p.price);
    printf("----------------------------------------\n");
    printf("Status         : %s\n", p.cancelled ? "CANCELLED" : "Confirmed");
    printf("========================================\n");
    printf("  Thank you for choosing our service!\n");
    printf("         Have a safe journey!\n");
    printf("========================================\n");
}

/* =========================================================
 *  TICKET CANCELLATION
 * ========================================================= */
void cancelTicket(struct Passenger *passengers, int numPassengers) {
    int ticketNumber;
    printf("Enter ticket number to cancel (1-%d): ", numPassengers);
    if (scanf("%d", &ticketNumber) != 1) return;

    if (ticketNumber < 1 || ticketNumber > numPassengers) {
        printf("Invalid ticket number!\n");
        return;
    }
    if (passengers[ticketNumber - 1].cancelled) {
        printf("Ticket already cancelled!\n");
        return;
    }

    passengers[ticketNumber - 1].cancelled = true;
    printf("Ticket for passenger %d cancelled successfully!\n", ticketNumber);
}

/* =========================================================
 *  MAIN
 * ========================================================= */
int main(void) {
    int numPassengers;

    printf("========================================\n");
    printf("   WELCOME TO AIRLINES BOOKING SYSTEM\n");
    printf("========================================\n");
    printf("Enter the number of passengers: ");
    if (scanf("%d", &numPassengers) != 1 || numPassengers <= 0) {
        printf("Invalid number of passengers.\n");
        return 1;
    }

    struct Passenger passengers[numPassengers];
    int economySeats[20][6]  = {{0}};
    int businessSeats[10][6] = {{0}};

    /* ---- Booking loop ---- */
    for (int i = 0; i < numPassengers; i++) {
        printf("\n=== PASSENGER %d ===\n", i + 1);

        int destination, airline, selclass;

        /* Route selection */
        printf("\n=== AVAILABLE FLIGHT ROUTES ===\n");
        printf("1. Gannavaram -> Rajahmundry\n");
        printf("2. Gannavaram -> Hyderabad\n");
        printf("3. Gannavaram -> Vizag\n");
        printf("4. Rajahmundry -> Bangalore\n");
        printf("5. Hyderabad -> Vizag\n");
        printf("\nChoose your destination (1-5): ");
        if (scanf("%d", &destination) != 1 || destination < 1 || destination > 5) {
            printf("Invalid destination selection!\n");
            return 1;
        }

        /* Airline selection */
        printf("\n=== AVAILABLE AIRLINES ===\n");
        printf("1. Emirates\n2. Air India\n3. Qatar Airways\n4. Delta Airlines\n");
        printf("\nChoose your airline (1-4): ");
        if (scanf("%d", &airline) != 1 || airline < 1 || airline > 4) {
            printf("Invalid airline selection!\n");
            return 1;
        }

        /* Class selection */
        printf("\n=== SELECT CLASS ===\n");
        printf("1. Economy Class\n2. Business Class\n");
        printf("Choose class (1-2): ");
        if (scanf("%d", &selclass) != 1 || selclass < 1 || selclass > 2) {
            printf("Invalid class selection!\n");
            return 1;
        }

        float totalPrice = calculatePrice(destination, airline, selclass);

        printf("\n=== BOOKING SUMMARY ===\n");
        printf("Route   : %s\n", getRouteName(destination));
        printf("Airline : %s\n", getAirlineName(airline));
        printf("Class   : %s\n", (selclass == 1) ? "Economy" : "Business");
        printf("Price   : Rs. %.2f\n", totalPrice);

        /* Seat selection */
        int (*selectedSeats)[6];
        int numRows;

        if (selclass == 1) {
            printf("\n=== ECONOMY CLASS SEATING ===\n");
            selectedSeats = economySeats;
            numRows = 20;
        } else {
            printf("\n=== BUSINESS CLASS SEATING ===\n");
            selectedSeats = businessSeats;
            numRows = 10;
        }

        displaySeatMap(selectedSeats, numRows);

        int seatNumber = bookSeat(selectedSeats, numRows);
        if (seatNumber == -1) {
            printf("Seat booking failed for passenger %d!\n", i + 1);
            return 1;
        }

        getPassengerDetails(&passengers[i]);

        passengers[i].seat_number  = seatNumber;
        passengers[i].route        = destination;
        passengers[i].airline      = airline;
        passengers[i].travel_class = selclass;
        passengers[i].price        = totalPrice;
        passengers[i].cancelled    = false;

        displaySeatMap(selectedSeats, numRows);
    }

    /* ---- Confirmation ---- */
    char confirm;
    printf("\nConfirm booking for all passengers? (y/n): ");
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y') {
        printf("\nBooking confirmed for all passengers!\n");
        for (int i = 0; i < numPassengers; i++) {
            printf("\n=== TICKET for PASSENGER %d ===\n", i + 1);
            printTicket(passengers[i]);
        }
    } else {
        printf("Booking cancelled!\n");
        return 0;
    }

    /* ---- Optional cancellation ---- */
    char cancel;
    printf("\nDo you want to cancel any tickets? (y/n): ");
    scanf(" %c", &cancel);

    if (cancel == 'y' || cancel == 'Y') {
        cancelTicket(passengers, numPassengers);
        printf("\n=== UPDATED TICKETS ===\n");
        for (int i = 0; i < numPassengers; i++) {
            printf("\n=== TICKET for PASSENGER %d ===\n", i + 1);
            printTicket(passengers[i]);
        }
    } else {
        printf("No tickets cancelled.\n");
    }

    return 0;
}
