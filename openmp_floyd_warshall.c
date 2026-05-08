#include <stdio.h>
#include <omp.h>

#define V 4
#define INF 99999

void printMatrix(int dist[V][V])
{
    for(int i = 0; i < V; i++)
    {
        for(int j = 0; j < V; j++)
        {
            if(dist[i][j] == INF)
                printf("INF ");
            else
                printf("%3d ", dist[i][j]);
        }

        printf("\n");
    }
}

void floydWarshall(int dist[V][V])
{
    for(int k = 0; k < V; k++)
    {
        #pragma omp parallel for collapse(2)
        for(int i = 0; i < V; i++)
        {
            for(int j = 0; j < V; j++)
            {
                if(dist[i][k] + dist[k][j] < dist[i][j])
                {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
}

int main()
{
    int dist[V][V] =
    {
        {0, 3, INF, 7},
        {8, 0, 2, INF},
        {5, INF, 0, 1},
        {2, INF, INF, 0}
    };

    floydWarshall(dist);

    printMatrix(dist);

    return 0;
}