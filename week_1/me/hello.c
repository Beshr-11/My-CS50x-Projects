#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // get a name from the user
    string name = get_string("What's your name? ");

    // print "hello, (name)" in terminal
    printf("hello, %s\n", name);
}
