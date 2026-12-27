#include <stdio.h>
#include <stdlib.h>

// 定义最大顶点数，用于分配静态数组空间
#define MAX_VERTICES 100

// --- 邻接矩阵结构体定义 ---
typedef struct {
	int vertices;                              // 图中实际顶点的数量
	int adjMatrix[MAX_VERTICES][MAX_VERTICES]; // 二维数组，存储边的信息
} GraphMatrix;

// --- 初始化无向图 ---
// 将所有边置为0，表示初始状态下没有任何边连接
void initGraphMatrix(GraphMatrix* graph, int vertices) {
	graph->vertices = vertices;
	for (int i = 0; i < vertices; i++) {
		for (int j = 0; j < vertices; j++) {
			graph->adjMatrix[i][j] = 0;
		}
	}
}

// --- 添加无向边 ---
// 参数 u, v 代表两个顶点的索引
void addEdgeMatrix(GraphMatrix* graph, int u, int v) {
	// 因为是无向图，A连B 等于 B连A，所以矩阵是对称的，需要赋值两次
	graph->adjMatrix[u][v] = graph->adjMatrix[v][u] = 1;
}

// --- 深度优先遍历 (DFS) - 递归版 ---
void dfsMatrix(GraphMatrix* graph, int vertex, bool visited[]) {
	// 1. 访问当前节点并打印
	printf("%d ", vertex);
	// 2. 标记当前节点为已访问，防止死循环
	visited[vertex] = true;
	// 3. 遍历所有可能的邻接点 (0 到 vertices-1)
	for (int i = 0; i < graph->vertices; i++){
		if (!visited[i] && graph->adjMatrix[vertex][i]){ // 当前vertex节点可以到达的节点且没被访问过
			dfsMatrix(graph, i, visited); // 把邻接点继续递归遍历
		}
	}
}

// --- 广度优先遍历 (BFS) ---
// 核心思想：层层递进，像水波纹一样扩散（需要用到队列）
void bfsMatrix(GraphMatrix* graph, int startVertex) {
	// 局部变量：访问标记数组
	bool visited[MAX_VERTICES] = { false };
	// 简单的数组模拟队列
	int queue[MAX_VERTICES];
	int front = 0;
	int rear = 0;
	// 1. 访问起始节点，标记并入队
	queue[rear++] = startVertex;
	visited[startVertex] = true;
	// 2. 当队列不为空时循环
	while (front < rear) {
		// 3. 出队：取出队首元素作为当前操作节点,并输出
		int cur = queue[front++];
		printf("%d ", cur);
		// 4. 寻找当前节点的所有邻居
		for (int i = 0; i < graph->vertices; i++) {
			if (!visited[i] && graph->adjMatrix[cur][i]) {
				queue[rear++] = i;  //将当前节点入队
				visited[i] = true; // 标记已访问
			}
		}
		
	}
}

int main() {
	GraphMatrix graph;
	int vertices = 8;  // 设定图有8个顶点 (1-8)

	// 初始化图
	initGraphMatrix(&graph, vertices);

	addEdgeMatrix(&graph, 0, 4);
	addEdgeMatrix(&graph, 0, 1);
	addEdgeMatrix(&graph, 1, 5);
	addEdgeMatrix(&graph, 5, 2);
	addEdgeMatrix(&graph, 5, 6);
	addEdgeMatrix(&graph, 2, 3);
	addEdgeMatrix(&graph, 2, 6);
	addEdgeMatrix(&graph, 6, 3);
	addEdgeMatrix(&graph, 6, 7);
	addEdgeMatrix(&graph, 3, 7);

	printf("DFS遍历 :\n");
	bool visited[MAX_VERTICES] = { false }; // DFS需要外部传入visited数组
	dfsMatrix(&graph, 1, visited);
	printf("\n");

	printf("BFS遍历):\n");
	bfsMatrix(&graph, 1);
	printf("\n");
	system("pause");
	return 0;
}
