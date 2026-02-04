// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 2340; // 1170 = 26 * 45

// Hash table
node *table[N];

// size of hash table
int lenght = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    // - get the right table for this word:
    node *check = table[hash(word)];
    // - check all the table if this word found:
    while (check != NULL)
    {
        // -- if the word found return true:
        if (strcasecmp(check->word, word) == 0)
            return true;
        // -- if the word did not found in this loop, change the check value to next word in the
        // table, and continue the loop:
        check = check->next;
    }
    // -- if the word did not found in all the table retrun false:
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function

    // addtion algorithm:
    // int sum = 0;
    // int len = strlen(word);
    // for (int i = 0; i < len; i++)
    // {
    //     if (isalpha(word[i]))
    //         sum += toupper(word[i]) - 'A';
    // }
    // return sum;

    // djb2 algorithm:
    unsigned long hash = 5381;
    int c;
    while ((c = *word++))
    {
        hash = hash * 33 + tolower(c);
    }
    return hash % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    for (int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }

    // - open dictionary file:
    FILE *dic = fopen(dictionary, "r");
    if (dic == NULL)
    {
        return false;
    }

    // - creat a string to store recent word (line of char) from the file (dic):
    char word[LENGTH + 1];

    // - loop in every word in the file (dic) and store it in the right speace in bucket:
    while (fscanf(dic, "%s", word) != -1)
    {
        // malloc for new node:
        node *new = malloc(sizeof(node));
        // new->next = malloc(sizeof(node));
        if (new == NULL)
            return false;

        // -- store the new word inside the new node:
        strcpy(new->word, word);
        unsigned int index = hash(word);

        new->next = table[index];
        table[index] = new;
        // -- to get the size of the hash table:
        lenght++;
    }

    // - colse all what was open:
    fclose(dic);
    return true;
}

// Returns number of words in dictionary if loaded
unsigned int size(void)
{
    // TODO
    return lenght;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    for (int i = 0; i < N; i++)
    {
        if (table[i] != NULL)
        {
            // - for every row in this table:
            node *cursor = table[i];
            // -- if the recent word did not == NULL:
            while (cursor != NULL)
            {
                // --- make the tmp value as cursor value:
                node *tmp = cursor;
                // --- move cursor to the next word (preparing to next loop):
                cursor = cursor->next;
                // --- free recent loop word:
                free(tmp);
            }
        }
    }
    return true;
}
