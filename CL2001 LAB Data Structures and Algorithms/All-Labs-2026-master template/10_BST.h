#pragma once
#include <string>

namespace Lab10 {

// ===========================================================================
// 0. PROVIDED NODE (already implemented, do not change)
// ===========================================================================

/*
 * Node<T>: node used by every tree question below.
 * Members are public so that tests can build / inspect trees by hand.
 * The constructor sets both children to nullptr.
 */
template <typename T>
struct Node {
	T data;
	Node* left;
	Node* right;
	Node(T d) : data(d), left(nullptr), right(nullptr) {}
};


// ===========================================================================
// 1. BINARY SEARCH TREE CLASS (using recursion)
// ===========================================================================

/*
 * Requirement: BST<T> (Template class)
 * Node-based Binary Search Tree of UNIQUE values. Every public operation calls a
 * private recursive helper that takes a Node<T>* (for example, the public
 * inorder() calls the private inorder(Node<T>*)). Use recursion, not loops.
 * - Constructor: creates an empty tree (root == nullptr).
 * - Destructor: frees every node.
 * - insert(T data): BST rule (smaller goes left, larger goes right). Duplicates
 *   are ignored (the tree does not change).
 * - search(T data): true if data exists, false otherwise. Follow ONE side only.
 * - findMin() / findMax(): smallest / largest value (leftmost / rightmost node).
 *   The tree is assumed to be non-empty when these are called.
 * - size(): number of nodes in the tree (0 for an empty tree).
 * - inorder(T out[]): writes the values left, node, right into the caller's array
 *   `out` (caller guarantees capacity >= size()). Returns the number written.
 * - preorder(T out[]): same, but node, left, right.
 * - postorder(T out[]): same, but left, right, node.
 * - display(): returns ONE std::string made of exactly three lines joined by '\n'
 *   (no trailing '\n', values separated by a single space, no trailing spaces):
 *       "Inorder: 20 30 40 50 60 70 80\nPreorder: 50 30 20 40 70 60 80\nPostorder: 20 40 30 60 80 70 50"
 *   (T is an arithmetic type here, so std::to_string(value) can be used.)
 *   For an empty tree each line has nothing after the colon and a space:
 *       "Inorder: \nPreorder: \nPostorder: "
 * - getRoot(): returns the root pointer (nullptr if empty).
 */
template <typename T>
class BST {
private:
	Node<T>* root;

	Node<T>* insert(Node<T>* node, T data) {
		return nullptr;
	}

	bool search(Node<T>* node, T data) const {
		return false;
	}

	int inorder(Node<T>* node, T out[], int idx) const {
		return 0;
	}

public:
	BST() {}

	~BST() {
	}

	void insert(T data) {
	}

	bool search(T data) const {
		return false;
	}

	T findMin() const {
		return T();
	}

	T findMax() const {
		return T();
	}

	int size() const {
		return 0;
	}

	int inorder(T out[]) const {
		return 0;
	}

	int preorder(T out[]) const {
		return 0;
	}

	int postorder(T out[]) const {
		return 0;
	}

	std::string display() const {
		return std::string();
	}

	Node<T>* getRoot() const {
		return nullptr;
	}
};


// ===========================================================================
// 2. VALIDATING AND SEARCHING (free function templates on Node<T>*)
// ===========================================================================

/*
 * Requirement: isValidBST
 * Return true if the binary tree rooted at `root` is a valid BST: every value in
 * a node's left subtree is STRICTLY less than the node, every value in its right
 * subtree is STRICTLY greater, and both subtrees are valid BSTs. Comparing a node
 * only with its children is NOT enough. Recursive, pass the allowed (low, high)
 * range down. No arrays / containers. An empty tree (nullptr) is valid.
 * Equal values (duplicates) make the tree invalid.
 */
template <typename T>
bool isValidBST(Node<T>* root) {
	return false;
}

/*
 * Requirement: lowestCommonAncestor
 * Given a BST (unique values) and two values p and q that both exist in it,
 * return a pointer to their lowest common ancestor node (a node is allowed to be
 * a descendant of itself). Use the BST property (O(h)), do not search the whole
 * tree and do not modify the tree. Must also work on a completely skewed tree.
 */
template <typename T>
Node<T>* lowestCommonAncestor(Node<T>* root, T p, T q) {
	return nullptr;
}

/*
 * Requirement: rangeSumBST
 * Return the sum of the values of all nodes whose value lies in the inclusive range
 * [low, high]. Use the BST property to skip subtrees that cannot contain values
 * in the range. An empty tree returns 0 (T()).
 */
template <typename T>
T rangeSumBST(Node<T>* root, T low, T high) {
	return T();
}


// ===========================================================================
// 3. BUILDING / REPAIRING BSTs
// ===========================================================================

/*
 * Requirement: sortedArrayToBST
 * Given an array `nums` of `n` UNIQUE values sorted in ascending order, build and
 * return (dynamically allocated) a height-balanced BST containing exactly these
 * values (depths of the two subtrees of every node differ by at most 1).
 * Any valid height-balanced answer is accepted. n == 0 returns nullptr.
 * (Caller frees the tree.)
 */
template <typename T>
Node<T>* sortedArrayToBST(const T nums[], int n) {
	return nullptr;
}

/*
 * Requirement: bstFromPreorder
 * Given the preorder traversal `preorder` (n unique values) of a BST, construct
 * the tree and return its root. Aim for O(n) with a single recursive pass using
 * lower / upper bounds. n == 0 returns nullptr.
 * Example: {8,5,1,7,10,12} -> 8( 5(1,7), 10(-,12) )
 * (Caller frees the tree.)
 */
template <typename T>
Node<T>* bstFromPreorder(const T preorder[], int n) {
	return nullptr;
}

/*
 * Requirement: recoverTree
 * Exactly two nodes of a BST (unique values) had their VALUES swapped by mistake.
 * Exchange the two wrong values so the tree becomes a valid BST again.
 * Do NOT create/delete nodes, do NOT change any left/right pointer and do NOT
 * copy values into an array or container. Use a recursive inorder traversal that
 * remembers the previously visited node (the swapped nodes are found where the
 * inorder sequence stops increasing). They may be adjacent or far apart.
 * A tree that is already valid is left unchanged.
 */
template <typename T>
void recoverTree(Node<T>* root) {
}


// ===========================================================================
// 4. SERIALIZATION
// ===========================================================================

/*
 * Requirement: BSTCodec<T> (Template class with static functions)
 * T is an integral type (tests use int).
 * - serialize(Node<T>* root): encode the BST into a std::string that is as compact
 *   as possible: NO null markers, only the node values (e.g. in preorder,
 *   separated by a single character of your choice). An empty tree (nullptr) must
 *   give the empty string "".
 * - deserialize(std::string data): rebuild a BST from a string produced by
 *   serialize and return its root (dynamically allocated). "" gives nullptr.
 *   deserialize(serialize(root)) must have exactly the same structure and values as
 *   the original tree.
 */
template <typename T>
class BSTCodec {
public:
	static std::string serialize(Node<T>* root) {
		return std::string();
	}

	static Node<T>* deserialize(std::string data) {
		return nullptr;
	}
};


// ===========================================================================
// 5. KTH LARGEST WITH A BST
// ===========================================================================

/*
 * Requirement: KthLargest<T> (Template class)
 * Tracks applicants' scores in your OWN BST and answers "what is the kth highest
 * score so far". No heap / priority_queue / sort / other container.
 * - Constructor KthLargest(int k, const T nums[], int n): remembers k and inserts
 *   the n initial scores.
 * - Destructor: frees all nodes.
 * - add(T val): adds a new score and returns the kth highest score among all
 *   scores received so far (including val). Highest score has rank 1.
 *   It is guaranteed that at least k scores exist after the call.
 * Equal scores are all stored and each occurrence counts separately (keep a count
 * in each node, or put equal values in the right subtree), and keep the size of
 * each subtree so the kth largest is found by a guided reverse-inorder search.
 * Example: k = 3, nums = {4,5,8,2}; add(3)->4, add(5)->5, add(10)->5, add(9)->8,
 * add(4)->8.
 */
template <typename T>
class KthLargest {
private:
	int k;
	Node<T>* root;

public:
	KthLargest(int k, const T nums[], int n) {}

	~KthLargest() {
	}

	T add(T val) {
		return T();
	}
};


// ===========================================================================
// 6. BINARY TREE (NOT A SEARCH TREE) QUESTIONS
// ===========================================================================

/*
 * Requirement: BinaryTree<T> (Template class)
 * Node-based binary tree that is always filled as a COMPLETE binary tree:
 * every insert(T data) places the new node at the first free position in
 * level order (top to bottom, left to right). Duplicates are allowed.
 * - Constructor: empty tree. Destructor: frees every node.
 * - insert(T data): described above.
 * - size(): number of nodes.
 * - getRoot(): root pointer (nullptr if empty).
 * - inorderTraversal(T out[]) / preorderTraversal(T out[]) /
 *   postorderTraversal(T out[]): recursive traversals; they write the values into
 *   the caller's array (capacity >= size()) and return the number written.
 * - display(T out[]): writes the values level by level (level order) and
 *   returns the number written. (This replaces the printing Display().)
 * Example: insert 1..7 -> level order 1 2 3 4 5 6 7, preorder 1 2 4 5 3 6 7,
 * inorder 4 2 5 1 6 3 7, postorder 4 5 2 6 7 3 1.
 */
template <typename T>
class BinaryTree {
private:
	Node<T>* root;
	int count;

public:
	BinaryTree() {}

	~BinaryTree() {
	}

	void insert(T data) {
	}

	int size() const {
		return 0;
	}

	Node<T>* getRoot() const {
		return nullptr;
	}

	int inorderTraversal(T out[]) const {
		return 0;
	}

	int preorderTraversal(T out[]) const {
		return 0;
	}

	int postorderTraversal(T out[]) const {
		return 0;
	}

	int display(T out[]) const {
		return 0;
	}
};

/*
 * Requirement: areIdentical
 * Return true if the two binary trees have exactly the same structure and every
 * pair of matching nodes has the same value, false otherwise.
 * Two empty trees are identical; an empty and a non-empty tree are not.
 */
template <typename T>
bool areIdentical(Node<T>* root1, Node<T>* root2) {
	return false;
}

/*
 * Requirement: zigzagTraversal
 * Zigzag (spiral) level order: level 0 left to right, level 1 right to left,
 * level 2 left to right, and so on. Return a dynamically allocated array with the
 * node values in that order and set `resultSize` to its length.
 * For an empty tree set resultSize to 0 and return nullptr.
 * Example: 1( 2(4(8,9),5), 3(6,7) ) -> 1 3 2 4 5 6 7 9 8
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
T* zigzagTraversal(Node<T>* root, int& resultSize) {
	return nullptr;
}

} // namespace Lab10
