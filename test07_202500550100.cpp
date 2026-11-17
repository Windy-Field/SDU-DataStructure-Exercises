#include <iostream>
using namespace std;

void swap(int &a, int &b) {
    int tem = a;
    a = b;
    b = tem;
}

int biggerNumberIndex(int *a, int i, int j) {
    if (a[i] >= a[j]) { // 注意：这里要取等，否则虽然大根堆合法，但与答案输出不同
        return i;
    } else {
        return j;
    }
}

void siftUp(int *a, const int &pos) {
    if (pos <= 0) {
        return;
    }
    int curPos = pos;
    while (curPos > 1) { // 注意：堆的下标从 1 开始
        if (a[curPos / 2] < a[curPos]) {
            swap(a[curPos / 2], a[curPos]);
        } else {
            break;
        }
        curPos /= 2;
    }
}

void siftDown(int *a, const int &aSize, const int &pos) {
    if (pos * 2 > aSize) {
        return;
    }
    int curPos = pos;
    while (curPos * 2 <= aSize) {
        if (curPos * 2 + 1 > aSize) {
            if (a[curPos * 2] > a[curPos]) {
                swap(a[curPos * 2], a[curPos]);
                curPos = curPos * 2;
            } else {
                break;
            }
        } else {
            int temIndex = biggerNumberIndex(a, curPos * 2, curPos * 2 + 1);
            if (a[temIndex] > a[curPos]) {
                swap(a[temIndex], a[curPos]);
                curPos = temIndex;
            } else {
                break;
            }
        }
    }
}

void heapInitialize(int *a, const int &aSize) {
    for (int i = aSize / 2; i >= 1; i--) {
        siftDown(a, aSize, i);
    }
    return;
}

void printA(int *a, int end) {
    for (int i = 1; i <= end; i++) {
        if (i == 1) {
            cout << a[i];
        } else {
            cout << "," << a[i];
        }
    }
    cout << endl;
}

void heapSort(int *a, const int &count) {
    int end = count;
    while (end > 1) {
        swap(a[1], a[end--]); // 注意：先减小范围，再下沉
        siftDown(a, end, 1);
    }
    return;
}

struct searchTreeNode {
    int value;
    searchTreeNode *left;
    searchTreeNode *right;

    searchTreeNode(int value) : value(value), left(nullptr), right(nullptr) {}
};

searchTreeNode *insertPos(searchTreeNode *root, int finding) {
    searchTreeNode *read = root;
    searchTreeNode *lastRead = nullptr;
    while (read != nullptr) {
        if (read->value < finding) {
            lastRead = read;
            read = read->right;
        } else if (read->value > finding) {
            lastRead = read;
            read = read->left;
        } else {
            return nullptr;
        }
    }
    return lastRead;
}

searchTreeNode *createSearchTree(int *a, int aSize) {
    if (aSize <= 0) {
        return nullptr;
    }
    searchTreeNode *root = new searchTreeNode(a[1]);
    searchTreeNode *read = root;
    for (int i = 2; i <= aSize; i++) {
        if (insertPos(root, a[i]) == nullptr) {
            continue;
        }
        searchTreeNode *newNode = new searchTreeNode(a[i]);
        searchTreeNode *pos = insertPos(root, a[i]);
        if (pos->value > a[i]) {
            pos->left = newNode;
        } else {
            pos->right = newNode;
        }
    }
    return root;
}

void printPreOrder(searchTreeNode *root, bool &isFirst) {
    if (root == nullptr) {
        return;
    }

    if (isFirst) {
        cout << root->value;
        isFirst = false;
    } else {
        cout << "," << root->value;
    }
    printPreOrder(root->left, isFirst);
    printPreOrder(root->right, isFirst);
}

void printInOrder(searchTreeNode *root, bool &isFirst) {
    if (root == nullptr) {
        return;
    }

    printInOrder(root->left, isFirst);
    if (isFirst) {
        cout << root->value;
        isFirst = false;
    } else {
        cout << "," << root->value;
    }
    printInOrder(root->right, isFirst);
}

int main() {
    cout << "input\n";
    int cnt = 1;
    int a[21];
    while (cnt <= 20) {
        cin >> a[cnt];
        if (a[cnt] == 0) {
            --cnt;
            break;
        }
        ++cnt;
    }
    int b[cnt + 1];
    for (int i = 0; i <= cnt; i++) {
        b[i] = a[i];
    }

    cout << "output\n";
    heapInitialize(a, cnt);
    printA(a, cnt);

    heapSort(a, cnt);
    printA(a, cnt);

    searchTreeNode *root = createSearchTree(b, cnt);

    bool isPreFirst = true;
    printPreOrder(root, isPreFirst);
    cout << endl;

    bool isInFirst = true;
    printInOrder(root, isInFirst);
    cout << endl;
    cout << "end\n";

    return 0;
}