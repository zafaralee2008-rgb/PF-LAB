#include <stdio.h>

int calculateSum(int n)
{
    if (n == 1)
    {
        return 1;
    }
    return n + calculateSum(n - 1);
}

int main()
{
    int n;

    printf("Enter a positive integer N: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Please enter a positive integer\n");
        return 0;
    }

    printf("Sum of first %d natural numbers = %d\n", n, calculateSum(n));

    return 0;
}
