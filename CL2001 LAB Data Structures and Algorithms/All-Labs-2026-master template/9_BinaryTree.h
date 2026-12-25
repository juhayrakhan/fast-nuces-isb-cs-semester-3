#pragma once

namespace Lab9 {

// ===========================================================================
// 0. NODE (GIVEN - do not change)
// ===========================================================================

/*
 * A binary tree node. Tests build trees by linking nodes by hand and free
 * them themselves, so your functions must NEVER delete nodes of the input tree
 * and must NEVER modify the input tree.
 */
template <typename T>
struct Node {
	T data;
	Node* left;
	Node* right;
	Node(const T& d) : data(d), left(nullptr), right(nullptr) {}
};


// ===========================================================================
// 1. BASIC RECURSIVE FUNCTIONS
// ===========================================================================

/*
 * Requirement: sumOfNodes
 * Recursively return the sum of the values of all nodes of the tree.
 * An empty tree (root == nullptr) returns 0.
 * Example: tree 5 -> (3 -> (1, 4), 8 -> (-, 9)) returns 30.
 */
template <typename T>
T sumOfNodes(Node<T>* root) {
	return 0;
}

/*
 * Requirement: findMax / findMin
 * Recursively return the largest / smallest value stored in the tree. The tree
 * is NOT a BST, so every node must be compared. Do not copy values into an
 * array. Assume the tree is not empty.
 * Example: root 12, with the largest value 31 and the smallest value 2 both
 * being leaves in the left subtree -> findMax = 31, findMin = 2.
 */
template <typename T>
T findMax(Node<T>* root) {
	return 0;
}

template <typename T>
T findMin(Node<T>* root) {
	return 0;
}

/*
 * Requirement: isBalanced
 * A tree is height-balanced if for EVERY node the heights of its left and right
 * subtrees differ by at most 1. Return true if the tree is balanced, false
 * otherwise. An empty tree is balanced.
 * Challenge: visit every node only once (O(n)) by returning the height and the
 * balance check together.
 * Example: root 1 with left subtree (2,4,5,6) of height 3 and right subtree (3)
 * of height 1 -> false.
 */
template <typename T>
bool isBalanced(Node<T>* root) {
	return 0;
}


// ===========================================================================
// 2. TRAVERSAL-BASED VIEWS
//    (All of these used to PRINT. Now they RETURN a new[] array of the values in
//     the printed order and set `resultSize` to its length. The caller frees it
//     with delete[]. For an empty result return nullptr and resultSize = 0.)
// ===========================================================================

/*
 * Requirement: printLevelK
 * Return all nodes at level k from left to right. The root is level 0, its
 * children are level 1, and so on. If there is no node at level k (or the tree
 * is empty) return nullptr with resultSize = 0.
 * Example: tree 8 -> (4 -> (2, 6), 9 -> (-, 11)):
 *   k = 2 -> {2, 6, 11}     k = 1 -> {4, 9}     k = 0 -> {8}     k = 5 -> {}
 */
template <typename T>
T* printLevelK(Node<T>* root, int k, int& resultSize) {
	return 0;
}

/*
 * Requirement: leftView
 * The left view is the first node (leftmost) of every level, from the top level
 * to the bottom level. A right child or a node in the right subtree is still
 * visible if no other node comes before it on its level.
 * Example: tree 1 -> (2 -> (-, 4), 3 -> (5 -> (7, -), 6)) -> {1, 2, 4, 7}
 */
template <typename T>
T* leftView(Node<T>* root, int& resultSize) {
	return 0;
}

/*
 * Requirement: boundaryTraversal
 * Visit the outline of the tree anticlockwise, each node ONLY ONCE:
 *   1. the root,
 *   2. the left boundary from top to bottom (WITHOUT leaves),
 *   3. all the leaves from left to right,
 *   4. the right boundary from bottom to top (WITHOUT leaves).
 * When a boundary node has no child on its own side, the boundary continues
 * through its other child.
 * Example: tree 1 -> (2 -> (4, 5 -> (7, 8)), 3 -> (-, 6 -> (9, -)))
 *   -> {1, 2, 4, 7, 8, 9, 6, 3}      (node 5 is neither outer edge nor leaf)
 * A single-node tree returns just {root}. An empty tree returns {} .
 */
template <typename T>
T* boundaryTraversal(Node<T>* root, int& resultSize) {
	return 0;
}

/*
 * Requirement: verticalOrder
 * The root has column 0; a left child is at column-1, a right child at column+1.
 * Return the nodes column by column from the leftmost column to the rightmost
 * column (all columns flattened into one array). Inside one column list the
 * nodes from top to bottom; two nodes at the same level in the same column:
 * the left one first.
 * Example: tree 1 -> (2 -> (4, 5), 3 -> (6 -> (-, 8), 7 -> (-, 9)))
 *   columns: [4] [2] [1 5 6] [3 8] [7] [9]
 *   -> {4, 2, 1, 5, 6, 3, 8, 7, 9}
 */
template <typename T>
T* verticalOrder(Node<T>* root, int& resultSize) {
	return 0;
}


// ===========================================================================
// 3. LOWEST COMMON ANCESTOR
// ===========================================================================

/*
 * Requirement: findLCA
 * Return a pointer to the lowest common ancestor of the nodes holding values
 * n1 and n2: the deepest node that has both of them as descendants (a node is a
 * descendant of itself). All values are unique. The tree is NOT a BST, so
 * values cannot decide left/right. If n1 or n2 is NOT present in the tree
 * return nullptr. Returned pointer must point to a node of the input tree.
 * Example: tree 3 -> (5 -> (7, 6 -> (4, -)), 8 -> (-, 9))
 *   (7, 6) -> node 5      (7, 8) -> node 3      (4, 5) -> node 5
 */
template <typename T>
Node<T>* findLCA(Node<T>* root, T n1, T n2) {
	return 0;
}


// ===========================================================================
// 4. CONSTRUCTING A TREE
// ===========================================================================

/*
 * Requirement: buildTree
 * Given the preorder and inorder traversals (all values unique, n values each)
 * of a binary tree, construct the ORIGINAL tree with new Node<T> and return its
 * root. n == 0 returns nullptr. (The caller frees the nodes.)
 * Hint: keep an index into the preorder array that advances every time a node
 * is created.
 * Example: preorder {1,2,4,7,3,5,6,8}, inorder {4,7,2,1,5,3,8,6}
 *   -> level order of the result is 1 2 3 4 5 6 7 8.
 */
template <typename T>
Node<T>* buildTree(const T preorder[], const T inorder[], int n) {
	return 0;
}

} // namespace Lab9
