#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h> 
#include"header.h"
void flightsearch()
{
     FILE *f,*f1;
    
    int j,i,fn,n=0,found = 0;;
     struct flight t,b[MAX_FLIGHTS];
    char ch;
    char destination[20]={0};
     f=fopen("Flightdata.txt","r");
    if(f==NULL)
    {
        printf("Error :Can't open Flightdata.txt");
        exit(1);
    }
   
       while (fscanf(f, "%d %s %s %02d:%02d %f %d", &b[n].fnumber, b[n].dest.from, b[n].dest.to, &b[n].dt.h, &b[n].dt.m, &b[n].price, &b[n].seats) == 7)
    {
        n++;
    }
    fclose(f);
    data:
     printf("--- Search Flight ---\n");
    printf("1.For destination.\n2.For flight number\n3.To skip\nChoice = ");
  
      while (scanf("%d", &ch) != 1 || (ch < 1 || ch > 3))
    {
        printf("Invalid choice. Please enter 1, 2, or 3: ");
        while (getchar() != '\n')
            ;
    }
     getchar();
    printf("\n");
    switch(ch)
    {
       case 1 :
      
  
     printf("Destination = ");
    fgets(destination,20,stdin);
   destination[strcspn(destination, "\n")] = '\0'; 

            
            for (i = 0; destination[i]!='\0'; i++) {
                destination[i] = tolower(destination[i]);
            }
    for(i=0;i<n;i++)
    {
 

                char tempDest[100];
                strcpy(tempDest, b[i].dest.from);
              
                for (j = 0; tempDest[j]; j++) {
                    tempDest[j] = tolower(tempDest[j]);
                }
             printf("\n");
                if (strcmp(destination,tempDest) == 0) {  
                    printf("Flight no. = %d\n", b[i].fnumber);
                    printf("Destination (From) = %s\n", b[i].dest.from);
                      printf("Destination (To) = %s\n", b[i].dest.to);
                    printf("Departure time (hh:mm) = %02d:%02d\n", b[i].dt.h, b[i].dt.m);
                    printf("Ticket Price = %.2f\n", b[i].price);
                    printf("Seats available = %d\n\n",b[i].seats);
                    found = 1; 
                }
            }

         
        
      
           if (!found) {
                printf("No flights found for destination '%s'.\n", destination);
            }
            break;
case 2 :

  
    printf("Flight number = ");
    scanf("%d",&fn);
              
    for(i=0;i<n;i++)
    {
        printf("\n");
            
        if(fn==b[i].fnumber)
        {
         printf("Flight no. = %d\n",b[i].fnumber);
    printf("Destination (From) = ");
    puts(b[i].dest.from);
     printf("Destination (To) = ");
    puts(b[i].dest.to);
    printf("Departure time (format=hh.mm) = %02d.%02d\n",b[i].dt.h,b[i].dt.m);
    printf("Ticket Price = %.2f\n",b[i].price);
       printf("Seats available = %d",b[i].seats);
 found = 1; }
    }
      
     if (!found) {
                printf("No flights found for flight number '%d'.\n", fn);
            }
break;
case 3:
break;
default :
printf("Invalid input");
goto data;
}
return;
}