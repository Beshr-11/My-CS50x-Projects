#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    // Prompt the user for some text
    string text = get_string("text: ");

    // Count the number of letters, words, and sentences in the text
    int letters = 0, words = 1, sentences = 0;
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        if (isalpha(text[i]))
            letters++;
        else if (text[i] == ' ')
            words++;
        else if (text[i] == '!' || text[i] == '?' || text[i] == '.')
            sentences++;
    }

    // Compute the Coleman-Liau index
    float L = ((float) letters / words) * 100;
    float S = ((float) sentences / words) * 100;

    float grade = 0.0588 * L - 0.296 * S - 15.8;

    // Print the grade level
    if (grade < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (grade > 1 && grade < 16)
    {
        printf("Grade %i\n", (int) round(grade));
    }
    else
    {
        printf("Grade 16+\n");
    }
}
