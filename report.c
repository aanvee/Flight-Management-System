#include <stdio.h>
#include "header.h"

void generate_report() {
    struct flight f;
    struct booking b;

    int total_bookings = 0;
    float total_revenue = 0;
    int total_available_seats = 0;

    FILE *bp = fopen("bookings.txt", "r");
    if (bp) {
        while (fscanf(bp, "%s %d %f", b.passenger_name, &b.flight_no, &b.paid) == 3) {
            total_bookings++;
            total_revenue += b.paid;
        }
        fclose(bp);
    } else {
        printf("No booking records found.\n");
    }

    FILE *fp = fopen("Flightdata.txt", "r");
    if (fp) {
        while (fscanf(fp, "%d %s %s %02d:%02d %.2f %d\n",
                      &f.fnumber, f.dest.from,f.dest.to, &f.dt.h, &f.dt.m, &f.price, &f.seats) == 7) {
            total_available_seats += f.seats;
        }
        fclose(fp);
    } else {
        printf("Flight data not found.\n");
    }

    printf("\n========= Flight Booking Report =========\n");
    printf("Total Bookings        : %d\n", total_bookings);
    printf("Total Available Seats : %d\n", total_available_seats);
    printf("Total Revenue         : $%.2f\n", total_revenue);
    printf("=========================================\n");
}
