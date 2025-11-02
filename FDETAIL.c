#include"header.h"
#include<stdio.h>
    void flightdetail(struct flight *a,int n)
{
    int i;
    FILE *fp;
    fp=fopen("Flightdata.txt","a");
    if(fp==NULL)
    {
        printf("Error :Can't open Flightdata.txt");
        exit(1);
    }
    
      printf("Input flight data : \n");
    for(i=0;i<n;i++)
{    printf("Flight %d\n",(i+1));
    printf("Flight no. = ");
    scanf("%d",&(a+i)->fnumber);
   getchar();
    printf("Destination (from)= ");
    fgets((a+i)->dest.from,sizeof((a+i)->dest.from),stdin);
    (a + i)->dest.from[strcspn((a + i)->dest.from, "\n")] = '\0';
     printf("Destination (to)= ");
    fgets((a+i)->dest.to,sizeof((a+i)->dest.to),stdin);
    (a + i)->dest.to[strcspn((a + i)->dest.to, "\n")] = '\0';
    printf("Departure time (format=hh.mm) = ");
    scanf("%d%*c%d",&(a+i)->dt.h,&(a+i)->dt.m);
    printf("Ticket Price = ");
    scanf("%f",&(a+i)->price);
      printf("Total Seats: ");
    scanf("%d", &(a+i)->seats);
    fprintf(fp,"%d %s %s %02d:%02d %.2f %d\n",(a+i)->fnumber,(a+i)->dest.from,(a+i)->dest.to,(a+i)->dt.h,(a+i)->dt.m,(a+i)->price,(a+i)->seats);
}
fclose(fp);
}
