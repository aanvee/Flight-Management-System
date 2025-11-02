#include <stdio.h>
#include <string.h>
#include "header.h"

void book_ticket() {
 
    struct booking bk;
    char name[50];
    int flight_no, found = 0,n=0,i=0;
   struct flight b[MAX_FLIGHTS];
    printf("Enter flight number to book: ");
    scanf("%d", &flight_no);

    FILE *fp = fopen("Flightdata.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!fp || !temp) {
        printf("File error.\n");
        return;
    }
while (fscanf(fp, "%d %s %s %02d:%02d %f %d", &b[n].fnumber, b[n].dest.from, b[n].dest.to, &b[n].dt.h, &b[n].dt.m, &b[n].price, &b[n].seats) == 7)
    {
        n++;
    }
   
//rewind(fp);
    for(i=0;i<n;i++)
    {
        if (b[i].fnumber == flight_no && b[i].seats > 0) {
            found = 1;
            printf("Enter passenger name: ");
            scanf(" %s", name);

            FILE *bp = fopen("bookings.txt", "a");
            strcpy(bk.passenger_name, name);
            bk.flight_no = b[i].fnumber;
            bk.paid = b[i].price;
            fprintf(bp,"%s  %d  %.2f",bk.passenger_name,bk.flight_no,bk.paid);
            fclose(bp);

            printf("Booking successful. $%.2f charged.\n", b[i].price);
            b[i].seats--;
        }
      
        fprintf(temp, "%d %s %s %d:%d %.2f %d\n",
                b[i].fnumber, b[i].dest.from,b[i].dest.to, b[i].dt.h, b[i].dt.m, b[i].price, b[i].seats);
    }

    fclose(fp);
    fclose(temp);

   // remove("Flightdata.txt");
    if (remove("Flightdata.txt") != 0) {
    perror("Error removing old Flightdata.txt");}
   // rename("temp.txt", "Flightdata.txt");
if (rename("temp.txt", "Flightdata.txt") != 0) {
    perror("Error renaming temp.txt to Flightdata.txt");
}
    if (!found) {
        printf("Flight not found or full.\n");
    }
    return;
}
