efore submitting this file, make sure that there are no more TODO
placeholders remaining in the file (and remove this comment too).

Q1. Use the above encoding tree to decode the bit sequence `0101100011`.

```
A1. MOONS
```

Q2. Prepare a table for the above encoding tree that lists each character with its assigned bit sequence.
Use your table to encode the string `"SONS"`.

```
A2.
N: 00
M: 010
S: 011
O: 1

SONS: 011100011
```

Q3. Huffman codes obey the _prefix_ property: no character's encoded bit sequence is a prefix of any other.
What feature of an encoding tree demonstrates that it obeys the prefix property?

```
A3. 树中节点没有储存任何信息.
```

Q4. Flatten the encoding tree above on the right into its sequence of bits and sequence of characters.

```
A4.
1101000
NMSO
```

Q5. Unflatten the sequences `110100100` and `FLERA` to reconstruct the original encoding tree.
![graph](./q5.jpeg)

Q6. Construct a Huffman coding tree for the input `"BOOKKEEPER"`.

![graph](./q6.jpeg)

Q7. A node in a Huffman coding tree has two non-null children or no children.
Why does it not make sense for a node in a Huffman tree to have just one non-null child?

```
A7.
合成的最初元素和过程共同导致了不可能出现"带有一个非空节点"的节点.
在最初排列出所有叶子列表时,这些叶子都是独立且没有任何子分支的.
合成的过程是两个节点(这个节点可能是叶子,也可能是树中节点)合二为一,因此,任何树中节点,必然有两个子分支.
而最终的合成结果,所有分支的尾部必然是这些叶子中的某一个.
因此,整个树一方面继承了最初"叶子尾部没有任何子分支"的特征;另一方面所有树中节点,也必然会有两个子分支.
所以,不可能出现只带有"一个非空分支的节点".

GPT批改补充:
从压缩效率来看，如果一个节点只有一个子节点，那么经过该节点时只有唯一的路径可供选择。这会使其子树中所有字符的编码无意义地增加一个 bit。删除这个节点并直接连接其子节点，既不会影响解码，又可以提高压缩效率。
```

Q8. Describe the difference in shape of a Huffman coding tree that will lead to significant
savings for compression versus one that will achieve little to no compression.

```
A8.
有很强压缩效果的情况: 有一个元素出现了很多很多次,而其他元素,都只出现了一次.(元素与元素出现次数差异阅读,压缩效果越明显)
没有压缩效果的情况: 所有元素出现的次数是相同的.

GPT批改补充:
压缩效果显著的 Huffman Tree 通常较为不平衡，各叶子节点的深度差异较大。出现频率高的字符靠近根节点，出现频率低的字符距离根节点较远，从而降低平均编码长度。

压缩优势较小的 Huffman Tree 通常较为平衡，各叶子节点的深度相同或接近，因此各字符的编码长度也相同或接近，难以通过变长编码进一步节省空间。
```

Q9. In lecture, we talked about how no compression algorithm can compress every piece of input data. Given the question above, what kinds of input strings would result in a Huffman tree with little to no compression? Provide an example string.

Note: the short_answers.txt file doesn't have a pre-made space for Q9, but please manually add it in yourself!

```
A9.ABCDEFG

GPT批改补充:
ABABABABABABABAB
```
