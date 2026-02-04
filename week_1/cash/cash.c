#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Prompt the user for change owed, in cents
    int cents;
    do
    {
        cents = get_int("Change owed: ");
    }
    while (cents < 0);

    int sum = 0;
    while (cents > 0)
    {
        // Calculate how many quarters you should give customer
        if (cents >= 25)
        {
            // Subtract the value of those quarters from cents
            cents -= 25;
        }
        // Calculate how many dimes you should give customer
        else if (cents >= 10)
        {
            // Subtract the value of those dimes from remaining cents
            cents -= 10;
        }
        // Calculate how many nickels you should give customer
        else if (cents >= 5)
        {
            // Subtract the value of those nickels from remaining cents
            cents -= 5;
        }
        // Calculate how many pennies you should give customer
        else
        {
            // Subtract the value of those pennies from remaining cents
            cents--;
        }

        // Sum the number of quarters, dimes, nickels, and pennies used
        sum++;
    }

    // Print that sum
    printf("%d\n", sum);
}
