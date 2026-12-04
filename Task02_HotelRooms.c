#include <stdio.h>

struct Room
{
    int roomNumber;
    char type[20];
    int occupants;
    float rent;
};

int main()
{
    struct Room rooms[5];
    float total = 0;
    int i;

    for (i = 0; i < 5; i++)
    {
        printf("\nEnter details of room %d\n", i + 1);
        printf("Room number: ");
        scanf("%d", &rooms[i].roomNumber);
        printf("Room type: ");
        scanf(" %19[^\n]", rooms[i].type);
        printf("Number of occupants: ");
        scanf("%d", &rooms[i].occupants);
        printf("Daily rent: ");
        scanf("%f", &rooms[i].rent);
    }

    printf("\nRoom Records\n");
    for (i = 0; i < 5; i++)
    {
        printf("Room %d: Number = %d, Type = %s, Occupants = %d, Daily Rent = Rs %.2f\n",
               i + 1, rooms[i].roomNumber, rooms[i].type, rooms[i].occupants, rooms[i].rent);
        total = total + rooms[i].rent;
    }

    printf("\nTotal daily rent of all rooms: Rs %.2f\n", total);

    return 0;
}
