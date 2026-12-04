#include <stdio.h>

struct Department
{
    int deptId;
    char deptName[50];
    int students;

    struct Head
    {
        int empId;
        char name[50];
        char designation[30];
    } head;
};

int main()
{
    struct Department d;

    printf("Enter department ID: ");
    scanf("%d", &d.deptId);
    printf("Enter department name: ");
    scanf(" %49[^\n]", d.deptName);
    printf("Enter number of enrolled students: ");
    scanf("%d", &d.students);
    printf("Enter head's employee ID: ");
    scanf("%d", &d.head.empId);
    printf("Enter head's name: ");
    scanf(" %49[^\n]", d.head.name);
    printf("Enter head's designation: ");
    scanf(" %29[^\n]", d.head.designation);

    printf("\nDepartment Information\n");
    printf("Department ID: %d\n", d.deptId);
    printf("Department Name: %s\n", d.deptName);
    printf("Enrolled Students: %d\n", d.students);
    printf("Head Employee ID: %d\n", d.head.empId);
    printf("Head Name: %s\n", d.head.name);
    printf("Head Designation: %s\n", d.head.designation);

    return 0;
}
