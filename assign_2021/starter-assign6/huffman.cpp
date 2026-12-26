#include "huffman.h"
#include "bits.h"
#include "map.h"
#include "priorityqueue.h"
#include "set.h"
#include "strlib.h"
#include "testing/SimpleTest.h"
#include "treenode.h"
#include "vector.h"
using namespace std;

/* * * * * * Help Functions Below This Point * * * * * */
EncodingTreeNode* createExampleTree();
void deallocateTree(EncodingTreeNode* t);
bool areEqual(EncodingTreeNode* a, EncodingTreeNode* b);
/* Example encoding tree used in multiple test cases:
 *                *
 *              /   \
 *             T     *
 *                  / \
 *                 *   E
 *                / \
 *               R   S
 */
int getTreeHeight(EncodingTreeNode* root) {
    if (root->isLeaf())
        return 1;
    int zero = 1 + getTreeHeight(root->zero);
    int one = 1 + getTreeHeight(root->one);
    return zero > one ? zero : one;
}
void printEncodingTreeHelp(EncodingTreeNode* root, vector<string>& canvas, int canvasRow, int canvasCol, int offset) {
    if (!root)
        return;
    // 画出当前的一层
    canvas[canvasRow][canvasCol] = root->isLeaf() ? root->getChar() : '*';
    // 给两个子节点绘画空间
    if (root->zero) {
        canvas[canvasRow + 1][canvasCol - offset / 2] = '/';
        printEncodingTreeHelp(root->zero, canvas, canvasRow + 2, canvasCol - offset, offset / 2);
    }
    if (root->one) {
        canvas[canvasRow + 1][canvasCol + offset / 2] = '\\';
        printEncodingTreeHelp(root->one, canvas, canvasRow + 2, canvasCol + offset, offset / 2);
    }
}
void printEncodingTree(EncodingTreeNode* root) {
    if (!root) {
        error("printEncodingTree(): root is nullptr");
        return;
    }

    cerr << endl;
    cerr << "---------tree--------" << endl;

    int treeHeight = getTreeHeight(root);
    int canvasRow = 2 * treeHeight - 1;
    int canvasCol = (1 << (treeHeight + 1)) - 1;
    int offset = 1 << (treeHeight - 1);

    vector<string> canvas(canvasRow, string(canvasCol, ' '));

    printEncodingTreeHelp(root, canvas, 0, canvasCol / 2, offset);

    for (const string& str : canvas)
        cerr << str << '\n';

    cerr << "-------tree end-------" << endl;
}
/*
STUDENT_TEST("pintEncodingTree():") {
    EncodingTreeNode* t = createExampleTree_one();
    printEncodingTree(t);
    deallocateTree(t);
    EXPECT(1);
}
*/

/* * * * * * Main Functions Below This Point * * * * * */
/**
 * Given a Queue<Bit> containing the compressed message bits and the encoding tree
 * used to encode those bits, decode the bits back to the original message text.
 *
 * You can assume that tree is a well-formed non-empty encoding tree and
 * messageBits queue contains a valid sequence of encoded bits.
 *
 * Your implementation may change the messageBits queue however you like. There
 * are no requirements about what it should look like after this function
 * returns. The encoding tree should be unchanged.
 */
string decodeText(EncodingTreeNode* tree, Queue<Bit>& messageBits) {
    string result = "";
    EncodingTreeNode* currNode = tree;
    char currChar;
    Bit currBit;

    while (!messageBits.isEmpty()) {
        currBit = messageBits.dequeue();

        if (currBit == 0)
            currNode = currNode->zero;
        else
            currNode = currNode->one;

        if (currNode->isLeaf()) {
            result += currNode->getChar();
            currNode = tree;
        }
    }

    return result;
}

/**
 * Reconstruct encoding tree from flattened form Queue<Bit> and Queue<char>.
 *
 * You can assume that the queues are well-formed and represent
 * a valid encoding tree.
 *
 * Your implementation may change the queue parameters however you like. There
 * are no requirements about what they should look like after this function
 * returns.
 */
void unflattenTreeHelp(EncodingTreeNode*& root, Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    /*
    cerr << "-------------------------------------------------" << endl;
    cerr << "unflattenTreeHelp() calls: " << endl;
    cerr << "treeShape size():" << treeShape.size() << "   peek():" << treeShape.peek() << endl;
    cerr << "treeLeaves size():" << treeLeaves.size() << "   peek():" << treeLeaves.peek() << endl;
    cerr << "-------------------------------------------------" << endl;
    */

    Bit left = treeShape.dequeue();
    EncodingTreeNode* nextLeft;
    if (left == 1)
        unflattenTreeHelp(nextLeft, treeShape, treeLeaves);
    else //==0
        nextLeft = new EncodingTreeNode { treeLeaves.dequeue() };

    Bit right = treeShape.dequeue();
    EncodingTreeNode* nextRight;
    if (right == 1)
        unflattenTreeHelp(nextRight, treeShape, treeLeaves);
    else //==0
        nextRight = new EncodingTreeNode { treeLeaves.dequeue() };

    root = new EncodingTreeNode(nextLeft, nextRight);
}
EncodingTreeNode* unflattenTree(Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    /*
    cerr << endl;
    cerr << "before unflattenTree()" << endl;
    cerr << "treeShape size: " << treeShape.size() << endl;
    cerr << "treeLeaves size: " << treeLeaves.size() << endl;
    */

    // make root
    treeShape.dequeue();
    EncodingTreeNode* root;
    unflattenTreeHelp(root, treeShape, treeLeaves);

    // two Queues should be empty
    if (!treeShape.isEmpty() && !treeLeaves.isEmpty()) {
        /*
        cerr << endl;
        cerr << "after unflattenTree()" << endl;
        cerr << "treeShape size: " << treeShape.size() << endl;
        cerr << "treeLeaves size: " << treeLeaves.size() << endl;
        printEncodingTree(root);
        */
        error("error!! unflattenTree()");
    }
    /*
      else {
        cerr << endl;
        cerr << "Over!!" << endl;
    }
    */

    return root;
}

/**
 * Decompress the given EncodedData and return the original text.
 *
 * You can assume the input data is well-formed and was created by a correct
 * implementation of compress.
 *
 * Your implementation may change the data parameter however you like. There
 * are no requirements about what it should look like after this function
 * returns.
 */
string decompress(EncodedData& data) {
    EncodingTreeNode* tree = unflattenTree(data.treeShape, data.treeLeaves);
    string result = decodeText(tree, data.messageBits);
    deallocateTree(tree);
    return result;
}

/**
 * Constructs an optimal Huffman coding tree for the given text, using
 * the algorithm described in lecture.
 *
 * Reports an error if the input text does not contain at least
 * two distinct characters.
 *
 * When assembling larger trees out of smaller ones, make sure to set the first
 * tree dequeued from the queue to be the zero subtree of the new tree and the
 * second tree as the one subtree.
 */
Map<char, int> makeTableFromText(string& text) {
    if (text.length() < 2)
        error("input length less than 2");

    Map<char, int> table { };

    for (char c : text) {
        if (table.containsKey(c))
            table[c]++;
        else
            table.put(c, 1);
    }

    if (table.size() < 2)
        error("input text contain at least two distinct characters");

    return table;
}
EncodingTreeNode* buildHuffmanTree(string text) {
    Map<char, int> table = makeTableFromText(text);

    PriorityQueue<EncodingTreeNode*> rank { };

    // add to pq
    for (char c : table) {
        EncodingTreeNode* curr_c = new EncodingTreeNode(c);
        rank.enqueue(curr_c, static_cast<double>(table.get(c)));
    }

    // update
    while (rank.size() != 1) {
        double zeroPriority = rank.peekPriority();
        EncodingTreeNode* zero = rank.dequeue();
        double onePriority = rank.peekPriority();
        EncodingTreeNode* one = rank.dequeue();

        EncodingTreeNode* curr = new EncodingTreeNode(zero, one);
        rank.enqueue(curr, zeroPriority + onePriority);
    }

    return rank.dequeue();
}

/**
 * Given a string and an encoding tree, encode the text using the tree
 * and return a Queue<Bit> of the encoded bit sequence.
 *
 * You can assume tree is a valid non-empty encoding tree and contains an
 * encoding for every character in the text.
 */
void makeTableFromNodeHelp(Map<char, string>& table, string soFar, EncodingTreeNode* root) {
    if (!root)
        return;

    if (root->isLeaf())
        table.put(root->getChar(), soFar);

    if (root->zero)
        makeTableFromNodeHelp(table, soFar + '0', root->zero);
    if (root->one)
        makeTableFromNodeHelp(table, soFar + '1', root->one);
}
Map<char, string> makeTableFromNode(EncodingTreeNode* root) {

    Map<char, string> table { };

    makeTableFromNodeHelp(table, "", root);
    return table;
}
Queue<Bit> encodeText(EncodingTreeNode* tree, string text) {
    Map<char, string> table = makeTableFromNode(tree);

    Queue<Bit> result { };
    for (const char c : text) {
        string c_str = table.get(c);
        for (char c_c : c_str) {
            if (c_c == '0')
                result.enqueue(Bit { 0 });
            else
                result.enqueue(Bit { 1 });
        }
    }

    return result;
}

/**
 * Flatten the given tree into a Queue<Bit> and Queue<char> in the manner
 * specified in the assignment writeup.
 *
 * You can assume the input queues are empty on entry to this function.
 *
 * You can assume tree is a valid well-formed encoding tree.
 */
void flattenTree(EncodingTreeNode* tree, Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    if (!tree)
        return;

    if (tree->isLeaf()) {
        treeShape.enqueue(0);
        treeLeaves.enqueue(tree->getChar());
        return;
    }

    treeShape.enqueue(1);
    flattenTree(tree->zero, treeShape, treeLeaves);
    flattenTree(tree->one, treeShape, treeLeaves);
}

/**
 * Compress the input text using Huffman coding, producing as output
 * an EncodedData containing the encoded message and flattened
 * encoding tree used.
 *
 * Reports an error if the message text does not contain at least
 * two distinct characters.
 */
EncodedData compress(string messageText) {
    if (messageText.length() == 0)
        error("compress() error! input string length == 0!");

    EncodingTreeNode* tree = buildHuffmanTree(messageText);
    Queue<Bit> messageBits = encodeText(tree, messageText);
    Queue<Bit> treeshape { };
    Queue<char> treeLeaves { };

    flattenTree(tree, treeshape, treeLeaves);

    deallocateTree(tree);

    return { treeshape, treeLeaves, messageBits };
}

/* * * * * * Testing Helper Functions Below This Point * * * * * */
/*
 * 创建一个模板树(用于测试)
 */
EncodingTreeNode* createExampleTree() {
    /* Example encoding tree used in multiple test cases:
     *                *
     *              /   \
     *             T     *
     *                  / \
     *                 *   E
     *                / \
     *               R   S
     */
    EncodingTreeNode* R = new EncodingTreeNode('R');
    EncodingTreeNode* S = new EncodingTreeNode('S');
    EncodingTreeNode* T = new EncodingTreeNode('T');
    EncodingTreeNode* E = new EncodingTreeNode('E');

    EncodingTreeNode* rs = new EncodingTreeNode(R, S);
    EncodingTreeNode* rs_E = new EncodingTreeNode(rs, E);

    EncodingTreeNode* root = new EncodingTreeNode(T, rs_E);

    return root;
}
/*
 * 从内存中释放
 */
void deallocateTree(EncodingTreeNode* t) {
    // 确认是叶子节点
    if (t->isLeaf()) {
        delete (t);
        return;
    }

    // 不是叶子节点 -> 继续递归
    deallocateTree(t->zero);
    deallocateTree(t->one);
    delete (t);
}
/*
 * 确认两个编码树完全一样
 */
bool areEqual(EncodingTreeNode* a, EncodingTreeNode* b) {
    if (a == nullptr || b == nullptr)
        return a == b;

    if (a->isLeaf() == b->isLeaf()) {
        // 确认 a,b 的状态相同,但不清楚两者都是叶子,或都是中间节点 (状态: a,b 是不是都是叶子节点,或都是中间节点等)
        if (a->isLeaf()) {
            // is a leaf
            return a->getChar() == b->getChar();
        } else {
            // is not a leaf
            bool zeroCheck = areEqual(a->zero, b->zero);
            bool oneCheck = areEqual(a->one, b->one);
            return zeroCheck == true && oneCheck == true;
        }
    }
    // 两者状态不同,直接返回false
    return false;
}

/* * * * * * Test Cases Below This Point * * * * * */
STUDENT_TEST("deallocateTree: no memory leak") {
    EncodingTreeNode* tree = createExampleTree();
    deallocateTree(tree);
}
STUDENT_TEST("areEqual: empty node tree") {
    EncodingTreeNode* zero = nullptr;
    EncodingTreeNode* one = new EncodingTreeNode('S');
    EXPECT(!areEqual(zero, one));
    zero = new EncodingTreeNode('S');
    EXPECT(areEqual(zero, one));
    deallocateTree(zero);
    deallocateTree(one);
}
STUDENT_TEST("areEqual: creatExampleTree trees are equal") {
    EncodingTreeNode* tree_1 = nullptr;
    EncodingTreeNode* tree_2 = createExampleTree();
    EXPECT(!areEqual(tree_1, tree_2));
    tree_1 = createExampleTree();
    EXPECT(areEqual(tree_1, tree_2));
    deallocateTree(tree_1);
    deallocateTree(tree_2);
}
STUDENT_TEST("areEqual: creatExampleTree trees edit makes not equal") {
    EncodingTreeNode* tree_1 = createExampleTree();
    EncodingTreeNode* tree_2 = createExampleTree();
    EXPECT(areEqual(tree_1, tree_2));
    /* Example encoding tree used in multiple test cases:
     *                *
     *              /   \
     *             T     *
     *                  / \
     *                 *   E
     *                / \
     *               R   S
     */
    tree_1->zero->ch = 'P';
    EXPECT(!areEqual(tree_1, tree_2));
    deallocateTree(tree_1);
    deallocateTree(tree_2);
}

/* * * * * Provided Tests Below This Point * * * * */
STUDENT_TEST("getTreeHeight(): tree one") {
    EncodingTreeNode* t = createExampleTree();
    EXPECT_EQUAL(getTreeHeight(t), 4);
    deallocateTree(t);
}
PROVIDED_TEST("decodeText, small example encoding tree") {
    EncodingTreeNode* tree = createExampleTree(); // see diagram above
    /* Example encoding tree used in multiple test cases:
     *                *
     *              /   \
     *             T     *
     *                  / \
     *                 *   E
     *                / \
     *               R   S
     */
    EXPECT(tree != nullptr);

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(decodeText(tree, messageBits), "E");

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(decodeText(tree, messageBits), "SET");

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1 }; // STREETS
    EXPECT_EQUAL(decodeText(tree, messageBits), "STREETS");

    deallocateTree(tree);
}
PROVIDED_TEST("unflattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit> treeShape = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeLeaves = { 'T', 'R', 'S', 'E' };
    EncodingTreeNode* tree = unflattenTree(treeShape, treeLeaves);

    EXPECT(areEqual(tree, reference));

    deallocateTree(tree);
    deallocateTree(reference);
}
STUDENT_TEST("makeTableFromText(): ") {
    string str = "ABCBCCBA";

    Map<char, int> result = makeTableFromText(str);
    Map<char, int> table = {
        { 'A', 2 },
        { 'B', 3 },
        { 'C', 3 }
    };

    EXPECT_EQUAL(result, table);
}
STUDENT_TEST("makeTableFromText(): error") {
    Map<char, int> result { };
    string str = "AB";
    EXPECT_NO_ERROR(result = makeTableFromText(str));
    str = "A";
    EXPECT_ERROR(result = makeTableFromText(str));
}
PROVIDED_TEST("buildHuffmanTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    EncodingTreeNode* tree = buildHuffmanTree("STREETTEST");
    EXPECT(areEqual(tree, reference));

    deallocateTree(reference);
    deallocateTree(tree);
}
STUDENT_TEST("makeTableFromNode():") {
    EncodingTreeNode* tree = createExampleTree(); // see diagram above
    Map<char, string> table = makeTableFromNode(tree);
    Map<char, string> target = {
        { 'T', "0" },
        { 'R', "100" },
        { 'S', "101" },
        { 'E', "11" }
    };
    EXPECT_EQUAL(table, target);

    deallocateTree(tree);
}
PROVIDED_TEST("encodeText, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(encodeText(reference, "E"), messageBits);

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(encodeText(reference, "SET"), messageBits);

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1 }; // STREETS
    EXPECT_EQUAL(encodeText(reference, "STREETS"), messageBits);

    deallocateTree(reference);
}
STUDENT_TEST("flattenTree() + unflattenTree(): ") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit> treeShape;
    Queue<char> treeLeaves;

    flattenTree(reference, treeShape, treeLeaves);
    EncodingTreeNode* tree = unflattenTree(treeShape, treeLeaves);
    EXPECT(areEqual(reference, tree));

    deallocateTree(tree);
    deallocateTree(reference);
}
PROVIDED_TEST("flattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit> expectedShape = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> expectedLeaves = { 'T', 'R', 'S', 'E' };

    Queue<Bit> treeShape;
    Queue<char> treeLeaves;
    flattenTree(reference, treeShape, treeLeaves);

    EXPECT_EQUAL(treeShape, expectedShape);
    EXPECT_EQUAL(treeLeaves, expectedLeaves);

    deallocateTree(reference);
}
PROVIDED_TEST("compress, small example input") {
    EncodedData data = compress("STREETTEST");
    Queue<Bit> treeShape = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeChars = { 'T', 'R', 'S', 'E' };
    Queue<Bit> messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 1, 0 };

    EXPECT_EQUAL(data.treeShape, treeShape);
    EXPECT_EQUAL(data.treeLeaves, treeChars);
    EXPECT_EQUAL(data.messageBits, messageBits);
}
PROVIDED_TEST("decompress, small example input") {
    EncodedData data = {
        { 1, 0, 1, 1, 0, 0, 0 }, // treeShape
        { 'T', 'R', 'S', 'E' }, // treeLeaves
        { 0, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1 } // messageBits
    };

    EXPECT_EQUAL(decompress(data), "TRESS");
}
PROVIDED_TEST("Test end-to-end compress -> decompress") {
    Vector<string> inputs = {
        "HAPPY HIP HOP",
        "Nana Nana Nana Nana Nana Nana Nana Nana Batman"
        "Research is formalized curiosity. It is poking and prying with a purpose. – Zora Neale Hurston",
    };

    for (string input: inputs) {
        EncodedData data = compress(input);
        string output = decompress(data);

        EXPECT_EQUAL(input, output);
    }
}