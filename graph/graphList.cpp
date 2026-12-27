#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

// --- 链表节点定义 ---
// 用于存储邻接点信息
typedef struct Node {
    int vertex;         // 邻接顶点的编号
    struct Node* next;  // 指向下一个邻接点的指针
} Node;

// --- 邻接表结构体 ---
typedef struct {
    // 顶点数量
    int number;
    // 指针数组：adjList[i] 存储的是从顶点 i 出发的所有边
    Node* adjList[MAX_VERTICES];
} GraphList;

// --- 创建新节点 ---
// 辅助函数，用于动态分配内存
Node* createNode(int vertex) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = vertex;
    newNode->next = NULL;
    return newNode;
}

// --- 初始化有向图 ---
void initGraphList(GraphList* graph, int vertices) {
    // 将所有链表头指针初始化为 NULL，表示目前没有任何边
    graph->number = vertices;
    for(int i = 0; i < graph->number; i++) {
        graph->adjList[i] = NULL;
    }
}

// --- 添加有向边 (src -> dest) ---
void addEdgeList(GraphList* graph, int src, int dest) {
    // 1. 创建目标节点的链表节点
    Node* destNode = createNode(dest);
    // 2. 使用“头插法”将新节点插入到 src 的链表中
    // 新节点的 next 指向原本的头节点
    // 更新头节点为新节点
    destNode->next = graph->adjList[src];
    graph->adjList[src] = destNode;
    // 注意：如果是有向图，只需要上面这一步。
    // 如果是无向图，还需要在这里添加反向边 (dest -> src) 的逻辑。
}

// --- 深度优先遍历 (DFS) - 递归版 ---
void dfsList(GraphList* graph, int vertex, bool visited[]) {
    // 1. 访问并标记
    visited[vertex] = true;
    printf("%d ", vertex);
    // 2. 获取当前顶点的邻接链表头指针
    Node* cur = graph->adjList[vertex];
    // 3. 沿着链表遍历所有邻居
    while (cur != NULL) {
        // 获取邻居的编号
        int num = cur->vertex;
        // 如果该邻居未被访问，则递归进入
        if (!visited[num]) {
            dfsList(graph, num, visited);
        }
    // 指针后移，查看下一个邻居
        cur = cur->next;
    }
   
    
}

// --- 广度优先遍历 (BFS) ---
void bfsList(GraphList* graph, int startVertex) {
    bool visited[MAX_VERTICES] = {false};
    // 创建队列
    int queue[MAX_VERTICES];
    int front = 0;
    int rear = 0;
    // 1. 初始节点入队

    queue[rear++] = startVertex;
    visited[startVertex] = true;
    // 2. 队列循环
    while (front < rear) {
        int cur = queue[front++];
        printf("%d ", cur);
        Node* temp = graph->adjList[cur];
        while (temp != NULL) {
            if (!visited[temp->vertex]) {
                // 如果没有被访问则
                queue[rear++] = temp->vertex;
                visited[temp->vertex] = true;
            }
            temp = temp->next;
        }
    }
    // 3. 遍历当前节点的邻接链表
    // 发现未访问的邻居
    // 继续链表的下一个节点

}

// --- 销毁邻接表（释放所有边节点） ---
void destroyGraphList(GraphList* graph) {
    for (int i = 0; i < graph->number; i++) {
        Node* cur = graph->adjList[i];
        while (cur != NULL) {
            Node* temp = cur;
            cur = cur->next;
            free(temp);
        }
        graph->adjList[i] = NULL;
    }
}

int main() {
    GraphList graph;
    int vertices = 8;  // 顶点数量
    initGraphList(&graph, vertices);

    // 添加有向边
    // 注意：因为是头插法，遍历顺序可能与添加顺序相反
    // 例如：添加 0->1, 0->2。链表中可能是 0 -> 2 -> 1
    addEdgeList(&graph, 1, 0);
    addEdgeList(&graph, 0, 4);
    addEdgeList(&graph, 1, 5);
    addEdgeList(&graph, 5, 6);
    addEdgeList(&graph, 2, 5);
    addEdgeList(&graph, 6, 7);
    addEdgeList(&graph, 6, 2);
    addEdgeList(&graph, 6, 3);
    addEdgeList(&graph, 2, 3);
    addEdgeList(&graph, 3, 7);

    printf("DFS遍历");
    bool visited[MAX_VERTICES] = { false };
    dfsList(&graph, 1, visited);
    printf("\n");

    printf("BFS遍历：");
    bfsList(&graph, 1);
    printf("\n");

    destroyGraphList(&graph);

    return 0;
}
