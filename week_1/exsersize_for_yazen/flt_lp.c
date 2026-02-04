#include <cs50.h>
#include <stdio.h>

int main(void)
{
    //Write a C program that calculates and prints all the odd numbers between 1 and a user-provided number x.
    //Use a loop to iterate through the numbers and the modulo operator to check for prime numbers.

    // get x value from user
    int x;
    x = get_int("x= ");

    // calculates the odd nubers between 1 and x
    for (int i = 1; i < x; i++)
    {
        if (i % 2 == 0)
        {
            printf("%i\n", i);
        }
    }
}
