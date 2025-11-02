
#ifndef FLIGHT_H
#define FLIGHT_H

struct time
{
    int h, m;
};

struct destination
{
    char from[30];
    char to[30];
};
struct flight
{
    int fnumber;
    struct destination dest;
    struct time dt;
    float price;
    int seats;
};
struct booking
{
    char passenger_name[50];
    int flight_no;
    float paid;
};
#define MAX_FLIGHTS 100

#endif
