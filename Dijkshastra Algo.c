#include <limits.h> 
#include <stdio.h>
#define MAX 20
int V, E;
int graph[MAX][MAX];
#define INFINITY 99999

void dijkstra(int G[MAX][MAX], int n, int startnode) {
    int distance[MAX], visited[MAX], prev[MAX];
    int i, count, mindistance, nextnode;


    for(i = 1; i <= n; i++) {
        distance[i] = INFINITY;
        visited[i] = 0;
        prev[i] = -1;
    }
    distance[startnode] = 0;

    for(count = 1; count <= n - 1; count++) {
        mindistance = INFINITY;
        for(i = 1; i <= n; i++) {
            if(distance[i] < mindistance && !visited[i]) {
                            mindistance = distance[i];
                nextnode = i;
            }
        }

        visited[nextnode] = 1;

        for(i = 1; i <= n; i++) {
            if(!visited[i] && G[nextnode][i] && distance[nextnode] + G[nextnode][i] < distance[i]) {
                distance[i] = distance[nextnode] + G[nextnode][i];
                prev[i] = nextnode;
            }
        }
    }
    printf("Node\tDistance\tPath\n");
    for(i = 1; i <= n; i++) {
        if(i == startnode) continue;

        if(distance[i] == INFINITY) {
            printf("%4d\t     INF\tNO PATH\n", i);
        } else {
            printf("%4d\t%8d\t", i, distance[i]);
            int path[MAX], pathIndex = 0;
            int current = i;
while(current != -1) {
    path[pathIndex++] = current;
    current = prev[current];
}
for(int j = 0; j < pathIndex; j++) {
    printf("%d", path[j]);      // prints 1<-2 (wrong)
    if(j != pathIndex - 1)
        printf("<-");
            }
            printf("\n");
        }
    }

	
}
int main() { 
	int s, d, w, i, j;
	printf("Enter the number of vertices : ");
	scanf("%d", &V);
	printf("Enter the number of edges : ");
	scanf("%d", &E);
	for(i = 1 ; i <= V; i++) {
		for(j = 1; j <= V; j++) {
			graph[i][i] = 0;
		}
	}
	for(i = 1; i <= E; i++) {
		printf("Enter source : ");
		scanf("%d", &s);
		printf("Enter destination : ");
		scanf("%d", &d);
		printf("Enter weight : ");
		scanf("%d", &w);
		if(s > V || d > V || s <= 0 || d <= 0) {
			printf("Invalid index. Try again.\n");
			i--;
			continue;
		} else {
			graph[s][d] = w;
		}
	}
	printf("Enter the source :");
	scanf("%d", &s);
	dijkstra(graph, V, s); 
	return 0; 
} 
