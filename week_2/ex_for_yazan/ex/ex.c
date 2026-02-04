#include <cs50.h>
#include <stdio.h>

int sum(int x, int y);

int main(void)
{
    int x = 2;
    int y = 3;
    int z;

    z = sum(x,y);

    printf("%i\n", z);
}

int sum(int besher, int yazan)
{
    int ahmed = besher - yazan;
    return ahmed;
}

