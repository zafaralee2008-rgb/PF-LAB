#include <stdio.h>

struct Owner
{
    int ownerId;
    char ownerName[50];
    char contact[20];
};

struct Vehicle
{
    char regNumber[20];
    char model[30];
    int year;
    struct Owner owner;
};

int main()
{
    struct Vehicle v;
    struct Vehicle *ptr;

    printf("Enter registration number: ");
    scanf(" %19[^\n]", v.regNumber);
    printf("Enter vehicle model: ");
    scanf(" %29[^\n]", v.model);
    printf("Enter manufacturing year: ");
    scanf("%d", &v.year);
    printf("Enter owner ID: ");
    scanf("%d", &v.owner.ownerId);
    printf("Enter owner name: ");
    scanf(" %49[^\n]", v.owner.ownerName);
    printf("Enter owner contact number: ");
    scanf(" %19[^\n]", v.owner.contact);

    ptr = &v;

    printf("\nVehicle and Owner Information\n");
    printf("Registration Number: %s\n", ptr->regNumber);
    printf("Model: %s\n", ptr->model);
    printf("Manufacturing Year: %d\n", ptr->year);
    printf("Owner ID: %d\n", ptr->owner.ownerId);
    printf("Owner Name: %s\n", ptr->owner.ownerName);
    printf("Contact Number: %s\n", ptr->owner.contact);

    return 0;
}
