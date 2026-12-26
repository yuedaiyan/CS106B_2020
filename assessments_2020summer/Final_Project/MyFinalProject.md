# 树的图形化输出

## I. Problem description

我们在编写、调试二叉树的时候，使用 debug 模式并不方便，直接在终端中输出树的结构是最高效的办法。但如何稳定输出二叉树，并且清晰地呈现出父子元素之间的指向关系，是一个有难度的问题。

你的主要任务是完成这个函数：

```cpp
void printTree(Node* root);
```

该函数接受一颗二叉树的根节点 `Node*`，按下面的形式输出树的图形结构。

```
    A
  /   \
 B     C
      / \
     D   G
    / \
   E   F
```

你的函数还应满足下面的要求:

- 随着输出树宽度和深度的变化，自动排版。
- 如果是空树，将会提示该树为空树。
- 如果树只有一个元素，将正常输出唯一节点。
- 所有函数输入默认合法，树的深度不会大于3。

在不知道二叉树完整高度的情况下，输出一棵树首先需要知道树的高度和宽度，而宽度可以通过高度推算得出。 因此，完成打印输出完整树函数的第一步是完成求树高的函数，

## II. Solutions

### Help Function Solutions

```cpp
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
```

这一部分包含：**Node\* createExampleTree()** 和 **void deallocateTree()**，它们将提供严谨的测试用二叉树，以确保 **void printTree(Node\* root)** 输出来的树和自己预想状态完全一样。

```cpp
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
```

**int GetHeight(Node\* root)** 将返回二叉树的高度。二叉树高度是用于打印树的关键函数。

### printTree Function Solutions

```cpp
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
```

这里将是打印函数**void printTree(Node\*& root)** 的核心部分，其中包括一个用于递归的辅助函数 **void printTreeHelp(Node\*& root, Vector<string>& canvas, int currRow, int canvasWidth, int offset)** 。主要思路是先定义一块可以容纳完整树的画布，之后逐行在画布中添加树中的元素，以及斜杠和反斜杠的指示线。难点在于树中元素的位置计算，以及指示线的计算。

## III. Problem motivation

### Concept coverage

将覆盖二叉树元素的遍历与迭代、遍历与递归，二叉树展开元素的位置关系，以及如何预留空格，来确保输出的时候不拥挤，并有合理的指向关系。

### Personal significance

在日常编程中，我一直习惯通过插入 cout 和 cerr 来实时监控变量状态；但面对二叉树——尤其是像哈夫曼编码（Huffman coding）这样需要手动构建树结构的场景时，仅仅以一条文字的形式将二叉树中的元素内容输出是不够的，其损失了元素之间的指向信息；而debug 模式下逐层观察内存也不方便，我们更需要直观地看到树当前的形态，以厘清内存中实际结构与个人构想之间的差异。我最初曾尝试通过传递深度参数来控制 Tab 缩进的数量，但这种方式依然无法清晰地展现节点间的父子指向关系。相比之下，在未知树具体形态的前提下，预先开辟一块完整的空画布再逐行填入，不仅能将二叉树直观地打印出来，也是处理此类可视化问题的常见思维。因此，完成这道题目不仅能帮助学生更深刻地理解二叉树，掌握这项输出技术后，在未来编写和调试其他程序时也必将事半功倍。

## IV. Common misconceptions

学生可能会尝试通过递归传递一个整数来代表当前层树，以此计算缩进的数量来表达深度，但这样会丧失表现父子的指向关系。

其次，在排布元素位置的时候，需要有非常精确和合理的数学计算，来理清每个元素的具体位置，确保指向的准确性。这一过程极易出现问题后，并且难以调试和确定错误。
建议解决方法是，提前多声名一些整数变量，让它们代表不同位置的距离；同时在纸上画出一个小二叉树，并将每段距离的算法搞清楚。最后再带入计算。
