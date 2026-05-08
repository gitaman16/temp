#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int arr[10] =
{
    6,28,12,496,15,
    20,8128,18,24,30
};

int count = 0;

pthread_mutex_t lock;

int isPerfect(int n)
{
    int sum = 0;

    for(int i = 1; i < n; i++)
    {
        if(n % i == 0)
        {
            sum += i;
        }
    }

    return sum == n;
}

void* check(void* arg)
{
    int n = *(int*)arg;

    if(isPerfect(n))
    {
        int *result = malloc(sizeof(int));

        *result = n;

        pthread_mutex_lock(&lock);

        count++;

        pthread_mutex_unlock(&lock);

        return result;
    }

    return NULL;
}

int main()
{
    pthread_t t[10];

    pthread_mutex_init(&lock, NULL);

    for(int i = 0; i < 10; i++)
    {
        pthread_create(&t[i], NULL,
                       check, &arr[i]);
    }

    for(int i = 0; i < 10; i++)
    {
        int *result;

        pthread_join(t[i], (void**)&result);

        if(result != NULL)
        {
            printf("Perfect Number = %d\n",
                   *result);

            free(result);
        }
    }

    printf("Total Perfect Numbers = %d\n",
           count);

    pthread_mutex_destroy(&lock);

    return 0;
}