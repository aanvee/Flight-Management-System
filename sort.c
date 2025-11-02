#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "header.h"
void sortdata()
{
    int i, j, ch, n = 0;
    struct flight temp, t;
    struct flight b[MAX_FLIGHTS];

    FILE *f = fopen("Flightdata.txt", "r");
    if (f == NULL)
    {
        printf("Error :Can't open Flightdata.txt");
        exit(1);
    }

    while (fscanf(f, "%d %s %s %02d:%02d %f %d", &b[n].fnumber, b[n].dest.from, b[n].dest.to, &b[n].dt.h, &b[n].dt.m, &b[n].price, &b[n].seats) == 7)
    {
        n++;
    }
    fclose(f);
    if (n == 0)
    {
        printf("No flight data found in Flightdata.txt.\n");
        return;
    }
    printf("--- Sort Flight Information ---\n");
    printf("1. Sort by price\n");
    printf("2. Sort by departure time\n");
    printf("3. Skip sorting\n");
    printf("Enter your choice: ");
    while (scanf("%d", &ch) != 1 || (ch < 1 || ch > 3))
    {
        printf("Invalid choice. Please enter 1, 2, or 3: ");
        while (getchar() != '\n')
            ;
    }
    getchar();

    switch (ch)
    {
    case 1:
        for (i = 0; i < n - 1; i++)
        {
            for (j = (i + 1); j < n; j++)
            {

                if (b[i].price > b[j].price)
                {
                    temp = b[i];
                    b[i] = b[j];
                    b[j] = temp;
                }
            }
        }
        printf("\n===============Sorted on the basis of flight price============= \n\n");
        for (i = 0; i < n; i++)
        {

            break;
        case 2:

            for (i = 0; i < n - 1; i++)
            {
                for (j = i + 1; j < n; j++)
                {
                    int time1 = b[i].dt.h * 60 + b[i].dt.m;
                    int time2 = b[j].dt.h * 60 + b[j].dt.m;
                    if (time1 > time2)
                    {
                        temp = b[i];
                        b[i] = b[j];
                        b[j] = temp;
                    }
                }
            }
            printf("\n===============Sorted on the basis of flight departure time=============== \n\n");

            break;
        case 3:
            break;
        default:
            printf("Invalid choice! No sorting performed.");
            break;
        }
        for (i = 0; i < n; i++)
        {
            printf("Flight no. = %d\n", b[i].fnumber);
            printf("Destination (From)= %s\n", b[i].dest.from);
            printf("Destination (To)= %s\n", b[i].dest.to);
            printf("Departure time (hh:mm) = %02d:%02d\n", b[i].dt.h, b[i].dt.m);
            printf("Ticket Price = %.2f\n", b[i].price);
            printf("Seats available = %d\n\n", b[i].seats);
        }

        return;
    }
}