#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h> // For exit() and NULL

#include "header.h" // Assuming this contains struct flight definition

void cancel_flight()
{
    int flight_to_cancel;
    struct flight b; // Using a single struct variable for current flight

    printf("Enter flight number to cancel: ");
    if (scanf("%d", &flight_to_cancel) != 1) { // Always check scanf return value
        printf("Invalid flight number entered.\n");
        return;
    }
    getchar(); // Consume the leftover newline from scanf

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
        fclose(fp); // Close the already opened file
        return;
    }

    int found = 0;
    int line_count = 0; // To keep track of lines for debugging

    // The fscanf format string should now PERFECTLY match the fprintf from your latest FDETAIL.c
    // %d %s %s %02d:%02d %.2f %d\n
    // Note: The final '\n' in fscanf is generally problematic in loops as it consumes arbitrary
    // whitespace including the beginning of the next line. Let's remove it for now.
    const char *READ_FORMAT = "%d %s %s %d:%d %f %d"; // Removed %02d (not needed for input) and final \n

    printf("DEBUG: Starting file read loop...\n"); // DEBUG

    // Loop through each line in Flightdata.txt
    // fscanf returns the number of items successfully matched and assigned.
    while (fscanf(fp, READ_FORMAT,
                  &b.fnumber,
                  b.dest.from,
                  b.dest.to,
                  &b.dt.h,
                  &b.dt.m,
                  &b.price,
                  &b.seats) == 7) // Expect 7 successful conversions
    {
        line_count++;
        printf("DEBUG: Line %d parsed. Items matched: 7\n", line_count); // DEBUG
        printf("DEBUG: FNo: %d, From: '%s', To: '%s', Time: %02d:%02d, Price: %.2f, Seats: %d\n", // DEBUG
               b.fnumber, b.dest.from, b.dest.to, b.dt.h, b.dt.m, b.price, b.seats); // DEBUG

        if (b.fnumber != flight_to_cancel)
        {
            // Rewrite to temp.txt in the exact same format as FDETAIL.c writes
            fprintf(temp, "%d %s %s %02d:%02d %.2f %d\n",
                    b.fnumber,
                    b.dest.from,
                    b.dest.to,
                    b.dt.h,
                    b.dt.m,
                    b.price,
                    b.seats);
            printf("DEBUG: Wrote FNo %d to temp.txt\n", b.fnumber); // DEBUG
        }
        else
        {
            // Flight found, so we don't write it to temp.txt (effectively canceling it)
            found = 1;
            printf("DEBUG: Flight %d matched and skipped (canceled).\n", flight_to_cancel); // DEBUG
        }
    }

    // After the loop, check why it terminated
    if (!feof(fp) && ferror(fp)) {
        perror("DEBUG: Error reading Flightdata.txt"); // DEBUG: Check for read errors
    } else if (!feof(fp)) {
        // This happens if fscanf failed to match, but not due to EOF or explicit error
        // (e.g., malformed line in the middle)
        printf("DEBUG: fscanf loop terminated before EOF due to format mismatch or invalid data.\n"); // DEBUG
        char remaining_line[200];
        if (fgets(remaining_line, sizeof(remaining_line), fp) != NULL) {
            printf("DEBUG: Remainder of line causing issues: '%s'\n", remaining_line); // DEBUG
        }
    } else {
         printf("DEBUG: fscanf loop terminated due to End Of File (EOF).\n"); // DEBUG
    }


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











#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "header.h"
void cancel_flight()
{
    int flight_no, i = 0;
    struct flight b;
    printf("Enter flight number to cancel: ");
    scanf("%d",&flight_no);
    getchar();
    FILE *fp = fopen("Flightdata.txt", "r");
    if (fp == NULL)
    {
        printf("Error :Can't open Flightdata.txt");
        exit(1);
    }
    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL)
    {
        printf("Error :Can't open temp.txt");
        exit(1);
    }
    int found = 0;
    while (fscanf(fp,"%d %s %s %02d:%02d %.2f %d\n", &b.fnumber,b.dest.from, b.dest.to,&b.dt.h,&b.dt.m,&b.price,&b.seats) == 7)
    {
        if (b.fnumber != flight_no)
        {
            fprintf(temp, "%d %s %s %02d:%02d %.2f %d\n", b.fnumber, b.dest.from, b.dest.to, b.dt.h, b.dt.m, b.price,b.seats);
        }
        else
        {
            found = 1;
        }
        
    }
    fclose(fp);
    fclose(temp);
    if(remove("Flightdata.txt")!=0)
    {perror("Error renaming temp.txt to Flightdata.txt");
    
        }
            if(rename("temp.txt", "Flightdata.txt")!=0)
            {
                perror("Error renaming temp.txt to Fligthdata.txt");
            }
    if (found)
        printf("Flight canceled.\n");
    else
        printf("Flight not found.\n");
}