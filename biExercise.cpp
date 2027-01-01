#include <bits/stdc++.h>
using namespace std;
class TreeNode {
  public:
    int value;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : left(nullptr), right(nullptr) {}
};

// 二叉树万能模板
// 所有递归所需维护的公共数据
// int count = 0;
// void model(TreeNode *root, int counts) { // 函数的返回值类型可用于提供需要给上层的信息，而 counts 则是需要传给下一层递归的信息
//     if (root == nullptr) {
//         return;
//     }

//     // 前序遍历的任务

//     model(root->left, counts + 1);
//     // 中序遍历的任务

//     model(root->right, counts + 1);
//     // 后序遍历的任务

// }

// 向下传，用参数。
// 向上传，用返回值。
// 跨分支共享，用全局变量或引用参数。

// 例 1a 求二叉树结点个数
int nodeCount = 0;
void countNode(TreeNode *root) {
    if (root == nullptr) {
        return;
    }
    nodeCount++;
    countNode(root->left);
    countNode(root->right);
}

// 例 1b 求二叉树叶子节点的个数
int leafCount = 0;
void countLeaf(TreeNode *root) {
    if (root == nullptr) {
        return;
    }
    if (root->left == nullptr && root->right == nullptr) {
        ++leafCount;
    }
    countLeaf(root->left);
    countLeaf(root->right);
}

// 例 2 求所有非叶结点的数据之和
int nodeSum = 0;
void sumNode(TreeNode *root) {
    if (root == nullptr) {
        return;
    }
    if (root->left != nullptr || root->right != nullptr) {
        nodeSum += root->value;
    }
    sumNode(root->left);
    sumNode(root->right);
}

// 例 3 输出二叉搜索树中所有非叶结点的数据，要求从小到大排列
void printMidOrder(TreeNode *root) {
    if (root == nullptr) {
        return;
    }

    printMidOrder(root->left);
    if (root->left != nullptr || root->right != nullptr) {
        cout << root->value << " ";
    }
    printMidOrder(root->right);
}

// 例 4 输出结点值为 x 的祖先（假设树的结点值各不相同）
bool printAncestor(TreeNode *root, int x) { // 下层需要在告诉上层是否找到
    if (root == nullptr) {
        return false;
    }
    if (root->value == x) {
        return true;
    }
    bool leftFinding = printAncestor(root->left, x);
    bool rightFinding = printAncestor(root->right, x);
    if (leftFinding || rightFinding) {
        cout << root->value << " ";
    }
    return leftFinding || rightFinding;
}

// 例 5 统计左右子树结点数量相同的结点个数
int nodeNumbers = 0;
int countEqualSubtreeNodes(TreeNode *root) { // 下层需要在遍历结束后告诉上层当前左右结点数
    if (root == nullptr) {
        return 0;
    }
    int leftCount = countEqualSubtreeNodes(root->left);
    int rightCount = countEqualSubtreeNodes(root->right);
    if (rightCount == leftCount) {
        nodeNumbers++;
    }
    return leftCount + rightCount + 1; // 向上层返回信息，即结点个数
}

// 例 6 统计二叉树第 k 层的结点个数
int kNodeNumbers = 0;
void countLevelNodes(TreeNode *root, int curLevel, int k) { // 上层需要告诉下层：你所在当前的层数
    if (root == nullptr) {
        return;
    }
    if (curLevel == k) {
        ++kNodeNumbers;
    }
    countLevelNodes(root->left, curLevel + 1, k);
    countLevelNodes(root->right, curLevel + 1, k);
}

// 例 7 统计二叉树中所有左叶结点的数据之和
int leftSum = 0;
void sumLeftLeaves(TreeNode *root, bool isLeft) { // 上层需要告诉下层：你是否是左子树
    if (root == nullptr) {
        return;
    }
    if (isLeft && root->left == nullptr && root->right == nullptr) {
        leftSum += root->value;
    }
    sumLeftLeaves(root->left, true);
    sumLeftLeaves(root->right, false);
}

// 例 8 寻找最近公共祖先
TreeNode *commonAncestor = nullptr;

// 查找两个目标的最近公共祖先，返回当前子树中是否存在目标
bool findLowestCommonAncestor(TreeNode *root, int first, int second) {
    if (root == nullptr) {
        return false;
    }

    // 前序任务：记录自己是否为目标结点
    bool selfFound = root->value == first || root->value == second; // 不要提前 return！

    bool leftFound = findLowestCommonAncestor(root->left, first, second);
    bool rightFound = findLowestCommonAncestor(root->right, first, second);

    // 后序任务：递归结束后确定公共祖先
    if ((commonAncestor == nullptr) && ((leftFound && rightFound) || (selfFound && leftFound) || (selfFound && rightFound))) {
        commonAncestor = root;
    }

    // 向父结点报告当前子树中是否存在目标
    return selfFound || leftFound || rightFound;
}

// 例 9 统计一棵二叉树中，所有左子树结点数大于右子树结点数的结点个数
int leftHeavyNodeCount = 0;
int countLeftHeavyNodes(TreeNode *root) {
    if (root == nullptr) {
        return 0;
    }
    int leftNodes = countLeftHeavyNodes(root->left);
    int rightNodes = countLeftHeavyNodes(root->right);
    if (leftNodes > rightNodes) {
        leftHeavyNodeCount++;
    }
    return 1 + leftNodes + rightNodes;
}

// 例 10a 计算带权路径和
int WPL = 0;
void getWPL(TreeNode *root, int depth) {
    if (root == nullptr) {
        return;
    }
    if (root->left == nullptr && root->right == nullptr) {
        WPL += root->value * depth;
    }
    getWPL(root->left, depth + 1);
    getWPL(root->right, depth + 1);
}

// 例 10b 不使用全局变量求 WPL
int getWPLII(TreeNode *root, int depth) {
    if (root == nullptr) {
        return 0;
    }
    if (root->left == nullptr && root->right == nullptr) {
        return root->value * depth;
    }
    int leftWPL = getWPLII(root->left, depth + 1);
    int rightWPL = getWPLII(root->right, depth + 1);
    return leftWPL + rightWPL;
}

// 例 11 将二叉树的叶结点串成单链表
TreeNode *lastLeaf = nullptr;
void linkLeaves(TreeNode *root, TreeNode *head) {
    if (root == nullptr) {
        return;
    }
    if (lastLeaf == nullptr && root->right == nullptr && root->left == nullptr) {
        lastLeaf = head;
        lastLeaf->right = root;
        lastLeaf = root;
    } else if (lastLeaf != nullptr && root->right == nullptr && root->left == nullptr) {
        lastLeaf->right = root;
        lastLeaf = root;
    }
    linkLeaves(root->left, head);
    linkLeaves(root->right, head);
}

// 例 12 判断是否为二叉搜索树
bool isBST = true;
TreeNode *previous = nullptr; // 非父子之间的传递必须使用全局变量或引用，不可用普通变量
void checkBST(TreeNode *root) {
    if (root == nullptr) {
        return;
    }
    checkBST(root->left);
    if (previous != nullptr) {
        if (root->value <= previous->value) {
            isBST = false;
        }
    }
    previous = root;
    checkBST(root->right);
}

// 例 13 二叉搜索树的查找
bool isFound = false;
void findBST(TreeNode *root, int value) {
    if (root == nullptr) {
        return;
    }
    int curValue = root->value;
    if (curValue == value) {
        isFound = true;
        return;
    }
    if (curValue > value) {
        findBST(root->left, value);
    } else if (curValue < value) {
        findBST(root->right, value);
    }
}