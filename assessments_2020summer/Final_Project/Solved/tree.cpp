#include "MemoryDiagnostics.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
#include "console.h"
#include "error.h"
#include "simpio.h"
#include "vector.h"
using namespace std;

/*
 * 定义标准节点
 */
struct Node {
    char ch;
    Node* left;
    Node* right;

    Node(char s) {
        ch = s;
        left = nullptr;
        right = nullptr;
    }
    Node(char s, Node* l, Node* r) {
        ch = s;
        left = l;
        right = r;
    }

    bool isLeaf() const {
        return left == nullptr && right == nullptr;
    }

    TRACK_ALLOCATIONS_OF(Node);
};

/*
 * 在内存中创建一个模板树(用于测试)
 */
Node* createExampleTree() {
    /*
     *     A
     *   /   \
     *  B     C
     *       / \
     *      D   G
     *     / \
     *    E   F
     */
    Node* E = new Node('E');
    Node* F = new Node('F');
    Node* D = new Node('D', E, F);
    Node* G = new Node('G');
    Node* C = new Node('C', D, G);
    Node* B = new Node('B');
    Node* A = new Node('A', B, C);

    return A;
}

/*
 * 释放内存中的模板树
 */
void deallocateTree(Node* root) {
    // 确认是叶子节点
    if (root->isLeaf()) {
        delete (root);
        return;
    }
    // 不是叶子节点 -> 继续递归
    deallocateTree(root->left);
    deallocateTree(root->right);
    delete (root);
}

/*
 * 获得当前树的高度
 *
 * example:
 * tree height = 4
 *     A
 *   /   \
 *  B     C
 *       / \
 *      D   G
 *     / \
 *    E   F
 */
int getHeight(const Node* root) {
    if (!root)
        return 0;
    if (root->isLeaf())
        return 1;

    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

/*
 * 终端输出树的二维平面展开图
 */
void printTreeHelp(Node*& root, Vector<string>& canvas, int currRow, int canvasWidth, int offset) {

    canvas[currRow][offset + canvasWidth / 2] = root->ch;

    int nextCanvasWidth = canvasWidth / 2;

    int leftSlashOffset;
    int rightSlashOffset;

    if (nextCanvasWidth <= 3) {
        leftSlashOffset = offset + canvasWidth / 2 - 1;
        rightSlashOffset = offset + canvasWidth / 2 + 1;
    } else {
        leftSlashOffset = offset + (canvasWidth + 1) / 2 - canvasWidth / 4 - 1;
        rightSlashOffset = offset + (canvasWidth + 1) / 2 + canvasWidth / 4 - 1;
    }

    if (root->left != nullptr) {
        canvas[currRow + 1][leftSlashOffset] = '/';
        printTreeHelp(root->left, canvas, currRow + 2, nextCanvasWidth, offset);
    }
    if (root->right != nullptr) {
        canvas[currRow + 1][rightSlashOffset] = '\\';
        printTreeHelp(root->right, canvas, currRow + 2, nextCanvasWidth, offset + (canvasWidth + 1) / 2);
    }
}
void printTree(Node*& root) {
    if (root == nullptr) {
        cerr << '\n';
        cerr << "tree is empty" << '\n';
        return;
    }

    int treeHeight = getHeight(root);
    int canvasHeight = treeHeight * 2 - 1;
    int canvasWidth = (1 << treeHeight) - 1;

    Vector<string> canvas(canvasHeight, string(canvasWidth, ' '));

    printTreeHelp(root, canvas, 0, canvasWidth, 0);

    cerr << '\n';
    for (string str : canvas) {
        cerr << str << '\n';
    }
}

/* * * * * * Test Cases Below This Point * * * * * */
PROVIDED_TEST("deallocateTree: no memory leak") {
    Node* tree = createExampleTree();
    EXPECT(tree != nullptr);
    deallocateTree(tree);
}

PROVIDED_TEST("getHeight(): height =4 ") {
    Node* tree = createExampleTree();
    int height = getHeight(tree);
    EXPECT_EQUAL(4, height);
    deallocateTree(tree);
}

PROVIDED_TEST("getHeight(): height =0") {
    Node* tree = nullptr;
    int height = getHeight(tree);
    EXPECT_EQUAL(0, height);
}

PROVIDED_TEST("printTree(): ") {
    Node* tree = createExampleTree();
    EXPECT(tree != nullptr);
    /*
     *     A
     *   /   \
     *  B     C
     *       / \
     *      D   G
     *     / \
     *    E   F
     */
    printTree(tree);

    deallocateTree(tree);
}