#include <cs50.h>
#include <stdio.h>

void stairs(int i);

int main(void)
{
    // take from the user a number between 1-8
    int n;
    do
    {
        n = get_int("Height: ");
    }
    while (n < 1 || n > 8);

    // print the virtecal mario stairs
    // i = stairs levels , i = speacs num, i = # num per line
    for (int i = 0; i < n; i++)
    {
        // print the speacs before the "#" or (the blocks)
        for (int s = (n - 1) - i; s > 0; s--)
        {
            printf(" ");
        }

        // // print one line '#' of the stairs
        stairs(i);

        // print two speacs between the two stairs
        printf("  ");

        // print one line of the stairs again
        stairs(i);

        // for the new stais line
        printf("\n");
    }
}

// a method that print the block or '#' for one line
void stairs(int i)
{
    for (int x = 0; x < i + 1; x++)
    {
        printf("#");
    }
}
