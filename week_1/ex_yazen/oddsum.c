#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int num = 0;
    int sum = 0;
    do
    {
        num = get_int("enter a positeve odd number to add(nigateve number to stop): ");

        if(num >= 0 && num % 2 == 0)
        {
            sum += num;
        }
    }
    while (num >= 0);

    printf("the sum of all odd numbers is: %i\n", sum);

}
