#include <algorithm>
#include <climits>
#include <cstddef>
#include <queue>
#include <stack>
#include <vector>
using namespace std;

// 用邻接矩阵保存无向带权图，顶点编号从 1 开始
class Graph_1 {
  private:
    int v;
    vector<vector<int>> edgeWeight;

  public:
    // 为 v 个顶点创建方阵，INT_MAX 表示两点之间没有边
    Graph_1(int v) {
        this->v = v;
        vector<int> row(v + 1, INT_MAX);
        edgeWeight.resize(v + 1, row);
    }

    // 在顶点 m 和 n 之间添加权值为 w 的无向边
    void createEdge(int m, int n, int w) {
        edgeWeight[m][n] = w;
        edgeWeight[n][m] = w;
    }

    // 只检查主对角线上方的元素，避免重复统计无向边
    int calcutateEdges() const {
        int edges = 0;
        for (int i = 1; i <= v; i = i + 1) {
            for (int j = i + 1; j <= v; j = j + 1) {
                if (edgeWeight[i][j] != INT_MAX) {
                    edges = edges + 1;
                }
            }
        }
        return edges;
    }

    // 从 firstNode 做 BFS，指定 end 时返回边数最少的路径，省略时返回父节点数组
    vector<int> bfs(int firstNode = 1, int end = -1) const {
        vector<bool> isVisited(v + 1, false);
        vector<int> parent(v + 1, 0);

        queue<int> nodeQueue;
        parent[firstNode] = -1;
        nodeQueue.push(firstNode);

        while (!nodeQueue.empty()) {
            int cur = nodeQueue.front();
            nodeQueue.pop();
            if (isVisited[cur] == true) {
                continue;
            }
            isVisited[cur] = true; // 出队时再标记

            // 正序入队，编号较小的邻接点先出队
            for (int i = 1; i <= v; i = i + 1) {
                if (!isVisited[i] && edgeWeight[cur][i] != INT_MAX) {
                    // 同一顶点可能多次入队，保留第一次发现它时的父节点
                    if (parent[i] == 0) {
                        parent[i] = cur;
                    }
                    nodeQueue.push(i);
                }
            }
        }

        if (end == -1) { // 此时不可达
            return parent;
        }

        // 终点不可达时，路径为空
        vector<int> path;
        if (!isVisited[end]) {
            return path;
        }

        // 从终点沿父节点走到起点，再把路径翻转为正序，可以视为数组表示的链表
        int cur = end;
        while (cur != -1) {
            path.push_back(cur);
            cur = parent[cur];
        }
        reverse(path.begin(), path.end());
        return path; // TODO: 此时得到的一定是无向或有向无权图最短路径
    }

    // 从 firstNode 做 DFS，指定 end 时返回搜索到的路径，省略时返回父节点数组
    vector<int> dfs(int firstNode = 1, int end = -1) const {
        vector<bool> isVisited(v + 1, false);
        vector<int> parent(v + 1, 0);

        stack<int> nodeStack;
        parent[firstNode] = -1;
        nodeStack.push(firstNode);

        while (!nodeStack.empty()) {
            int cur = nodeStack.top();
            nodeStack.pop();
            if (isVisited[cur] == true) {
                continue;
            }
            isVisited[cur] = true; // 出来时再标记

            // 倒序入栈，编号较小的邻接点先出栈
            for (int i = v; i >= 1; i = i - 1) {
                if (!isVisited[i] && edgeWeight[cur][i] != INT_MAX) {
                    // 最后一次入栈的记录最先弹出，出栈标记后就不会再改父节点
                    parent[i] = cur;
                    nodeStack.push(i);
                }
            }
        }

        if (end == -1) {
            return parent;
        }

        // 终点不可达时，路径为空
        vector<int> path;
        if (!isVisited[end]) {
            return path;
        }

        // 从终点沿父节点走到起点，再把路径翻转为正序
        int cur = end;
        while (cur != -1) {
            path.push_back(cur);
            cur = parent[cur];
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

// 用不带头节点的邻接链表保存无向带权图
class Graph_2 {
  private:
    int v;

    // 一个节点记录邻接点、边权和同一起点的下一条边
    struct EdgeNode {
        int nodeNumber;
        int edgeWeight;
        EdgeNode *next;

        // 让新节点指向原来的第一个节点，保留已有的邻接点
        EdgeNode(int number, int weight, EdgeNode *next = nullptr) {
            nodeNumber = number;
            edgeWeight = weight;
            this->next = next;
        }
    };

    vector<EdgeNode *> startEdge;

  public:
    // 每个顶点只保存一个指针，空链表的指针为 nullptr
    Graph_2(int v) {
        this->v = v;
        startEdge.resize(v + 1, nullptr);
    }

    // 禁止直接复制头指针，避免两个图重复释放同一批节点
    Graph_2(const Graph_2 &other) = delete;

    // 赋值时也不能让两个图共用链表
    Graph_2 &operator=(const Graph_2 &other) = delete;

    // 图销毁时逐条释放链表中的节点
    ~Graph_2() {
        for (int i = 1; i <= v; i = i + 1) {
            EdgeNode *read = startEdge[i];
            while (read != nullptr) {
                // 释放当前节点前，先记住下一个节点的位置
                EdgeNode *readNext = read->next;
                delete read;
                read = readNext;
            }
        }
    }

    // 在顶点 m 和 n 的链表中分别插入权值为 w 的边
    void createEdge(int m, int n, int w) {
        // 原来的第一个节点会成为新节点的下一个节点，空表时它就是 nullptr
        EdgeNode *readNext = startEdge[m];
        EdgeNode *read = new EdgeNode(n, w, readNext);
        startEdge[m] = read;

        // 反向边的邻接点是 m
        readNext = startEdge[n];
        read = new EdgeNode(m, w, readNext);
        startEdge[n] = read;
    }

    // 从每条链表的第一个节点开始统计，返回无向边数
    int calculateEdges() const {
        int count = 0;
        for (int i = 1; i <= v; i = i + 1) {
            const EdgeNode *read = startEdge[i];
            while (read != nullptr) {
                count = count + 1;
                read = read->next;
            }
        }

        // 每条无向边对应两个链表节点
        return count / 2;
    }
};

// 用邻接数组保存有向带权图，startEdge[m] 存放从顶点 m 出发的所有边
class Graph_3 {
  private:
    int v;

    // 起点由数组下标确定，每条边只需记录终点和权值
    struct EdgeNode {
        int nodeNumber;
        int edgeWeight;
    };

    vector<vector<EdgeNode>> startEdge;

  public:
    // 为每个顶点准备一个空数组，顶点编号从 1 开始
    Graph_3(int v) {
        this->v = v;
        startEdge.resize(v + 1);
    }

    // 添加一条从 m 到 n、权值为 w 的有向边
    void createEdge(int m, int n, int w) {
        EdgeNode node;
        node.nodeNumber = n;
        node.edgeWeight = w;
        startEdge[m].push_back(node);
    }

    // 每条有向边只存一次，各顶点的出度之和就是边数
    size_t calculateEdges() const {
        size_t count = 0;
        for (int i = 1; i <= v; i = i + 1) {
            count = count + startEdge[i].size();
        }
        return count;
    }
};
