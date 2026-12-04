#include <stdio.h>

int multiply(int a, int b)
{
    if (b == 0)
    {
        return 0;
    }
    return a + multiply(a, b - 1);
}

int main()
{
    int a, b;

    printf("Enter two positive integers: ");
    scanf("%d %d", &a, &b);

    if (a <= 0 || b <= 0)
    {
        printf("Please enter positive integers only\n");
        return 0;
    }

    printf("Product of %d and %d is %d\n", a, b, multiply(a, b));

    return 0;
}
