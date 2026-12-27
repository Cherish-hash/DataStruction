#include <stdio.h>   // 标准输入输出库，提供 printf、scanf 等函数
#include <stdlib.h>  // 标准工具库，提供 malloc、free 等函数

typedef struct TreeNode
{
    char data;               // 数据元素
    struct TreeNode *lchild; // 指向左孩子的指针
    struct TreeNode *rchild; // 指向右孩子的指针
} TreeNode;

typedef struct
{
    TreeNode *root; // 封装二叉树根结点的指针
} BinaryTree;

TreeNode *createNode(char data)
{
    // 使用 malloc 为一个 TreeNode 类型的结点申请内存空间
    // sizeof(TreeNode) 用于获取一个结点所需的字节数
    // malloc 返回申请到的内存空间的首地址
    TreeNode *newNode = (TreeNode *)malloc(sizeof(TreeNode));
    // 将传入的数据赋值给新结点的数据域
    newNode->data = data;
    // 新创建的结点暂时没有左孩子
    newNode->lchild = NULL;
    // 新创建的结点暂时没有右孩子
    newNode->rchild = NULL;
    // 返回新创建结点的地址
    return newNode;
}

void initBinaryTree(BinaryTree *tree)
{
    // 将根结点指针设置为空，表示当前二叉树不包含任何结点
    tree->root = NULL;
}

TreeNode *buildTree()
{
    // 定义字符变量，用于接收用户输入的结点数据
    char data;
    // 提示用户输入结点数据
    printf("输入节点数据（使用 '#' 表示空节点）：");
    // 读取一个字符
    // 注意：%c 前面的空格用于跳过空格、换行符等空白字符
    scanf(" %c", &data);
    // 判断当前输入是否为空结点标记
    // 该判断也是递归算法的终止条件
    if (data == '#')
    {
        return NULL;
    }
    // 当前结点的指针
    // 此处暂时初始化为 NULL，学生需要完成实际的结点创建

    // TODO 1：调用结点创建函数，创建当前结点
    TreeNode * node = createNode(data);
    // TODO 2：递归构建当前结点的左子树
    node->lchild = buildTree();
    // TODO 3：递归构建当前结点的右子树
    node->rchild = buildTree();
    // 返回当前子树的根结点指针
    return node;
}

void preOrderTraversal(TreeNode *root)
{
    if (!root) return;
    // 访问根节点
    printf("%c ",root->data);
    // 递归遍历左子树
    preOrderTraversal(root->lchild);
    // 递归遍历右子树
    preOrderTraversal(root->rchild);
}

void inOrderTraversal(TreeNode *root)
{
    if(!root) return;
    // 递归遍历左子树
    inOrderTraversal(root->lchild);
    // 访问根节点
    printf("%c ",root->data);
    // 递归遍历右子树
    inOrderTraversal(root->rchild);
}

void postOrderTraversal(TreeNode *root)
{
    if(!root) return;
    // 递归遍历左子树
    postOrderTraversal(root->lchild);
    // 递归遍历右子树
    postOrderTraversal(root->rchild);
    // 访问根节点
    printf("%c ",root->data);
}

// 层序遍历
void levelOrderTraversal(TreeNode *root)
{
    if (!root)
        return;

    TreeNode *queue[100];
    int front = 0, rear = 0;
    queue[rear++] = root; // 先把根节点入队

    // 通过堆栈调用的方式，进行层序遍历；
    while(front < rear) {
        // 出队并输出该点
        TreeNode* cur = queue[front++]; 
        printf("%c ", cur->data);
        if (cur->lchild) 
            queue[rear++] = cur->lchild;
        if (cur->rchild) 
            queue[rear++] = cur->rchild;
    }
}

void destroyTree(TreeNode *root)
{
    if (!root) return;
    //递归销毁左子树
    destroyTree(root->lchild);
    // 递归销毁右子树
    destroyTree(root->rchild);
    // 销毁当前节点
    free(root);
}

int main()
{
    BinaryTree tree;
    initBinaryTree(&tree);

    printf("开始构建二叉树：\n");
    tree.root = buildTree();

    printf("前序遍历：");
    preOrderTraversal(tree.root);
    printf("\n");

    printf("中序遍历：");
    inOrderTraversal(tree.root);
    printf("\n");

    printf("后序遍历：");
    postOrderTraversal(tree.root);
    printf("\n");

    printf("层序遍历：");
    levelOrderTraversal(tree.root);
    printf("\n");

    destroyTree(tree.root);
    tree.root = NULL;
    printf("二叉树已销毁。\n");

    return 0;
}
