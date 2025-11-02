#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header.h"
#include "AUTHENTICATION.c"
#include "FDETAIL.c"
#include "search.c"
#include "sort.c"
#include "cancel.c"
#include "book.c"
#include "report.c"
#include "auth.h"

int main()
{
FILE *fp;
    struct flight b;
 int ch, choice, n, z = 0, x;
    printf("=========================================\n");
    printf("1.Admin\n2.User\nEnter choice : ");
    scanf("%d", &ch);
    getchar();
    printf("=========================================\n");
    if (ch == 1)
    {
   x = check();
        if (x == 1)
        {
            return -99;
        }
        struct flight a[50];
        struct flight *ptr;
        ptr = a;
        while (1)
        {
            printf("\n--- MENU ---\n");
            printf("1. Add Flight\n2. Cancel Flight\n3. Generate Report\n4. Exit\n");
            printf("Enter choice : ");
            scanf("%d", &choice);
            switch (choice)
            {
            case 1:
                printf("\nInput total no. of flights = ");
                scanf("%d", &n);
                flightdetail(ptr, n);
                break;
            case 2:
                cancel_flight();
                break;
            case 3:
                generate_report();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
            }
        }
    }
    else
    {
       while (1)
        {
 printf("\n--- MENU ---\n");
            printf("1. Sort Flights\n2. Search Flight\n3. Book Ticket\n4. Exit\n");
            printf("Enter choice: ");
            scanf("%d", &choice);
            switch (choice)
            {

            case 1:
                sortdata();
                break;
            case 2:
                flightsearch();
                break;
            case 3:
                book_ticket();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
            }
        }}
 return 0;
}