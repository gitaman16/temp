#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* square(void* arg)
{
    int n = *(int*)arg;

    int *result = malloc(sizeof(int));

    *result = n * n;

    return result;
}

int main()
{
    pthread_t t[5];

    int arr[5] = {1,2,3,4,5};

    int sum = 0;

    for(int i = 0; i < 5; i++)
    {
        pthread_create(&t[i], NULL,
                       square, &arr[i]);
    }

    for(int i = 0; i < 5; i++)
    {
        int *result;

        pthread_join(t[i], (void**)&result);

        printf("Square = %d\n", *result);

        sum += *result;

        free(result);
    }

    printf("Sum = %d\n", sum);

    return 0;
}