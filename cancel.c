#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h> 

#include "header.h" 

void cancel_flight()
{
    int flight_to_cancel;
    struct flight b; 

    printf("Enter flight number to cancel: ");
    if (scanf("%d", &flight_to_cancel) != 1) { 
        printf("Invalid flight number entered.\n");
        return;
    }
    getchar(); 

    FILE *fp = fopen("Flightdata.txt", "r");
    if (fp == NULL)
    {
        printf("Error: Can't open Flightdata.txt. It might not exist or be empty.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL)
    {
        printf("Error: Can't open temp.txt. Check permissions or disk space.\n");
        fclose(fp); 
        return;
    }

    int found = 0;
    int line_count = 0; 

    
    const char *READ_FORMAT = "%d %s %s %d:%d %f %d"; 

   
    while (fscanf(fp, READ_FORMAT,
                  &b.fnumber,
                  b.dest.from,
                  b.dest.to,
                  &b.dt.h,
                  &b.dt.m,
                  &b.price,
                  &b.seats) == 7) 
    {
        line_count++;
        

        if (b.fnumber != flight_to_cancel)
        {
            
            fprintf(temp, "%d %s %s %02d:%02d %.2f %d\n",
                    b.fnumber,
                    b.dest.from,
                    b.dest.to,
                    b.dt.h,
                    b.dt.m,
                    b.price,
                    b.seats);
           
        }
        else
        {
            
            found = 1;
            printf("Flight %d matched and skipped (canceled).\n", flight_to_cancel); 
        }
    }

   
 /*   if (!feof(fp) && ferror(fp)) {
        perror("Error reading Flightdata.txt"); 
    } else if (!feof(fp)) {
        char remaining_line[200];
        if (fgets(remaining_line, sizeof(remaining_line), fp) != NULL) {
            printf("Remainder of line causing issues: '%s'\n", remaining_line);
        }
    } else {
        
    }*/


    fclose(fp);
    fclose(temp);

    // Perform the file replacement
    if (remove("Flightdata.txt") != 0)
    {
        perror("Error removing old Flightdata.txt");
        return;
    }

    if (rename("temp.txt", "Flightdata.txt") != 0)
    {
        perror("Error renaming temp.txt to Flightdata.txt");
        return;
    }

    if (found)
    {
        printf("Flight %d canceled successfully.\n", flight_to_cancel);
    }
    else
    {
        printf("Flight %d not found.\n", flight_to_cancel);
    }
}
