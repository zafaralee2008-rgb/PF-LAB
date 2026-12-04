#include <stdio.h>

int printEven(int arr[], int index, int size, int count)
{
    if (index == size)
    {
        return count;
    }

    if (arr[index] % 2 == 0)
    {
        if (count > 0)
        {
            printf(", ");
        }
        printf("%d", arr[index]);
        count = count + 1;
    }

    return printEven(arr, index + 1, size, count);
}

int main()
{
    int numbers[10];
    int i, evenCount;

    printf("Enter 10 integers: ");
    for (i = 0; i < 10; i++)
    {
        scanf("%d", &numbers[i]);
    }

    printf("Even numbers: ");
    evenCount = printEven(numbers, 0, 10, 0);

    if (evenCount == 0)
    {
        printf("None");
    }
    printf("\n");

    return 0;
}
