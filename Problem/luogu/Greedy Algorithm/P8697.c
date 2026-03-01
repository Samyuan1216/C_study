#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char S[1010] = {}, T[1010] = {};
    scanf("%s", S);
    scanf("%s", T);

    int j = 0;
    for (int i = 0; i < strlen(S); i++)
    {
        if (S[i] == T[j])
        {
            j++;
        }
    }

    printf("%d\n", j);

    return 0;
}