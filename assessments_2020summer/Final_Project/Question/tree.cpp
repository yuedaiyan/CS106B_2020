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

    /* TODO: FilL me in! */
    return { };
}

/*
 * 释放内存中的模板树
 */
void deallocateTree(Node* root) {
    /* TODO: FilL me in! */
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
    /* TODO: FilL me in! */
    return 1;
}

/*
 * 终端输出树的二维平面展开图
 */
void printTree(Node*& root) {
    /* TODO: FilL me in! */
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