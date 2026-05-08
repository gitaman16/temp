#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int prime[10] =
{
    2,3,5,7,11,13,17,19,23,29
};

unsigned long long factorial(int n)
{
    unsigned long long f = 1;

    for(int i = 1; i <= n; i++)
    {
        f *= i;
    }

    return f;
}

void* solve(void* arg)
{
    int index = *(int*)arg;

    unsigned long long *result =
        malloc(sizeof(unsigned long long));

    *result = factorial(prime[index]);

    return result;
}

int main()
{
    pthread_t t[10];

    int index[10];

    unsigned long long sum = 0;

    for(int i = 0; i < 10; i++)
    {
        index[i] = i;

        pthread_create(&t[i], NULL,
                       solve, &index[i]);
    }

    for(int i = 0; i < 10; i++)
    {
        unsigned long long *result;

        pthread_join(t[i], (void**)&result);

        printf("Factorial = %llu\n",
               *result);

        sum += *result;

        free(result);
    }

    printf("Sum = %llu\n", sum);

    return 0;
}