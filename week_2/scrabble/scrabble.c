#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// CONST LETERS VALUE FOR COMPUTE (in alpha order)
const int LET_VAL[] = {1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,
                       1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

// Method headers
string strupper(string s);
int valSum(string s);

int main(void)
{
    // Prompt the user for two words
    string player1 = get_string("Player 1: ");
    string player2 = get_string("Player 2: ");

    // Compute the score of each word
    player1 = strupper(player1);
    player2 = strupper(player2);

    int plyVal_1 = valSum(player1);
    int plyVal_2 = valSum(player2);

    // Print the winner
    if (plyVal_1 > plyVal_2)
        printf("Player 1 wins!\n");
    else if (plyVal_1 < plyVal_2)
        printf("Player 2 wins!\n");
    else
        printf("Tie!\n");
}

string strupper(string s)
{
    for (int i = 0, len = strlen(s); i < len; i++)
        s[i] = toupper(s[i]);
    return s;
}

int valSum(string s)
{
    int sum = 0;
    for (int i = 0, len = strlen(s); i < len; i++)
    {
        if (isalpha(s[i]))
            sum += LET_VAL[s[i] - 'A'];
    }
    return sum;
}
