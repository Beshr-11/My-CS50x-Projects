#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char cipher(int key, int a, char text);

int main(int argc, string argv[])
{
    // --- GET KEY ---
    //     Check if the key is valid
    if (argc == 2)
    {
        for (int i = 0, len = strlen(argv[1]); i < len; i++)
        {
            if (!isdigit(argv[1][i]))
            {
                printf("Usage: ./caesar key\n");
                return 1;
            }
        }
    }
    else
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    //     Save the key as an integer value
    int key = atoi(argv[1]);

    // --- GET PLAINTEXT ---
    string text = get_string("Text: ");

    printf("ciphertext: ");

    // --- ENCHIPER ---
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        if (isalpha(text[i]))
        {
            if (isupper(text[i]))
            {
                text[i] = cipher(key, 'A', text[i]);
            }
            else
            {
                text[i] = cipher(key, 'a', text[i]);
            }
        }
        // --- PRINT SIPHERTEXT ---
        printf("%c", text[i]);
    }
    printf("\n");
}

char cipher(int key, int a, char text)
{
    return (((text - a) + key) % 26) + a;
}
