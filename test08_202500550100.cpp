#include <bits/stdc++.h>
using namespace std;
class Graph { // 无向图
  private:
    int v;
    vector<vector<int>> edgeWeight;

    void print(int &number, bool &isFirst) {
        if (isFirst) {
            isFirst = false;
            printf("%d", number);
        } else {
            printf(",%d", number);
        }
    }

  public:
    Graph() = default;
    Graph(int v) : v(v) { edgeWeight.resize(v + 1, vector<int>(v + 1, INT_MAX)); }

    void createEdge(int m, int n, int w) { edgeWeight[m][n] = edgeWeight[n][m] = w; }
    void deleteEdge(int m, int n) { edgeWeight[m][n] = edgeWeight[n][m] = INT_MAX; }

    void printBfs(int firstNode = 1) {
        vector<bool> isVisited(v + 1, false);

        queue<int> nodeQueue;
        nodeQueue.push(firstNode);
        bool isFirst = true;
        while (!nodeQueue.empty()) {
            int cur = nodeQueue.front();
            nodeQueue.pop();
            if (isVisited[cur] == true) {
                continue;
            }
            isVisited[cur] = true;
            print(cur, isFirst);
            isFirst = false;

            for (int i = 1; i <= v; i++) {
                if (!isVisited[i] && edgeWeight[cur][i] != INT_MAX) {
                    nodeQueue.push(i);
                }
            }
        }
        printf("\n");
    }

    void printDfs(int firstNode = 1) {
        vector<bool> isVisited(v + 1, false);

        stack<int> nodeStack;
        bool isFirst = true;
        nodeStack.push(firstNode);
        while (!nodeStack.empty()) {
            int cur = nodeStack.top();
            nodeStack.pop();
            if (isVisited[cur] == true) { // 注意：DFS 必须出栈再标记 isVisited，入栈就标记会提前锁死别的路能走到的点
                continue;
            }
            isVisited[cur] = true;
            print(cur, isFirst);
            isFirst = false;

            for (int i = v; i >= 1; i--) { // 注意：栈是倒序遍历！
                if (!isVisited[i] && edgeWeight[cur][i] != INT_MAX) {
                    nodeStack.push(i);
                }
            }
        }
        printf("\n");
    }

    int shortestPath(int start = 1, int end = -1) {
        if (end == -1) {
            end = v;
        }

        vector<int> dist(v + 1, INT_MAX);
        dist[start] = 0;
        vector<bool> isFinished(v + 1, false);
        int go = start;
        while (go != end) {
            isFinished[go] = true;
            int minDistance = INT_MAX;
            int nextStep = -1;
            for (int i = 1; i <= v; i++) {
                if (isFinished[i] == true) {
                    continue;
                }
                if (edgeWeight[go][i] != INT_MAX && dist[go] + edgeWeight[go][i] < dist[i]) { // 前半句是为了提防溢出
                    dist[i] = dist[go] + edgeWeight[go][i];
                }

                if (dist[i] < minDistance) {
                    minDistance = dist[i];
                    nextStep = i;
                }
            }
            if (minDistance == INT_MAX) { // 不可达
                return 0;
            }

            go = nextStep;
        }
        return dist[end];
    }
};

int main() {
    cout << "input" << endl;
    int e, v;
    char rubbish;
    cin >> v >> rubbish >> e;
    Graph graph(v);
    while (e--) {
        int m, n, w;
        cin >> m >> rubbish >> n >> rubbish >> w;
        graph.createEdge(m, n, w);
    }

    cout << "output" << endl;
    graph.printBfs();
    graph.printDfs();
    cout << graph.shortestPath() << endl;

    cout << "end" << endl;
    return 0;
}