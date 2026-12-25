#pragma once

namespace Lab11 {

// ===========================================================================
// 0. PROVIDED NODES (already implemented, do not change)
// ===========================================================================

/*
 * Node<T>: plain BST node (data, left, right). Children start as nullptr.
 */
template <typename T>
struct Node {
	T data;
	Node* left;
	Node* right;
	Node(T d) : data(d), left(nullptr), right(nullptr) {}
};

/*
 * SizedNode<T>: BST node that also stores subtreeSize = number of nodes in the
 * subtree rooted at this node, INCLUDING itself (a new leaf has subtreeSize 1).
 */
template <typename T>
struct SizedNode {
	T marks;
	int subtreeSize;
	SizedNode* left;
	SizedNode* right;
	SizedNode(T m) : marks(m), subtreeSize(1), left(nullptr), right(nullptr) {}
};

/*
 * CountNode<T>: BST node for DUPLICATE values.
 * count = how many equal values are stored here, size = total number of values
 * (counting duplicates) in the subtree rooted at this node.
 */
template <typename T>
struct CountNode {
	T value;
	int count;
	int size;
	CountNode* left;
	CountNode* right;
	CountNode(T v) : value(v), count(1), size(1), left(nullptr), right(nullptr) {}
};


// ===========================================================================
// 1. PRIORITY BST (hospital patients / logistics packages)
// ===========================================================================

/*
 * Requirement: PriorityBST<T> (Template class)
 * BST of UNIQUE priority scores (higher = more urgent). Use Node<T>.
 * ALL insertion and deletion must be recursive. No arrays / vectors / lists /
 * heaps / other containers to store the records. Deletions must really remove
 * nodes from the tree (and free them), and the tree must stay a valid BST after
 * many consecutive deletions.
 * - Constructor: empty tree. Destructor: frees every node.
 * - insert(T priority): BST insert, duplicates ignored.
 * - discharge(T priority): removes that score (any valid BST deletion method).
 *   Does nothing if it is not present.
 * - removeLowerPriority(T threshold): removes every score STRICTLY less than
 *   threshold (a score equal to threshold stays).
 * - findMaximum() / findMinimum(): highest / lowest score remaining. The tree is
 *   assumed to be non-empty when these are called.
 * - contains(T priority): true if the score is in the tree.
 * - size(): number of scores stored. isEmpty(): true if no scores remain.
 * - inorder(T out[]): writes all remaining scores in ascending order into the
 *   caller's array (capacity >= size()) and returns how many were written.
 *   (This replaces the printing inorder().)
 */
template <typename T>
class PriorityBST {
private:
	Node<T>* root;

public:
	PriorityBST() {}

	~PriorityBST() {
	}

	void insert(T priority) {
	}

	void discharge(T priority) {
	}

	void removeLowerPriority(T threshold) {
	}

	T findMaximum() const {
		return T();
	}

	T findMinimum() const {
		return T();
	}

	bool contains(T priority) const {
		return false;
	}

	int size() const {
		return 0;
	}

	bool isEmpty() const {
		return false;
	}

	int inorder(T out[]) const {
		return 0;
	}
};


// ===========================================================================
// 2. ADVANCED BST WITH SUBTREE SIZES (student marks / athlete scores)
// ===========================================================================

/*
 * Requirement: RankedBST<T> (Template class)
 * BST of UNIQUE marks built from SizedNode<T>. ALL insertion and deletion must
 * be recursive; no sort / priority_queue / vector / other container. After every
 * insertion or deletion every affected subtreeSize must be correct.
 * When deleting a node with TWO children, replace it with its INORDER SUCCESSOR
 * (smallest value of its right subtree).
 * - Constructor: empty tree. Destructor: frees every node.
 * - insert(T marks): inserts a unique mark (duplicates ignored), updates sizes.
 * - remove(T marks): removes the mark, updates sizes. Returns true if it was
 *   present and removed, false otherwise.
 * - removeBelow(T cutoff): removes all marks STRICTLY below cutoff and returns the
 *   number of deleted records.
 * - removeAbove(T cutoff): removes all marks STRICTLY above cutoff and returns the
 *   number of deleted records.
 * - kthSmallest(int k): the kth smallest mark (k = 1 is the smallest), found with
 *   the subtree sizes (no full traversal). If k < 1 or k > count() return T().
 * - count(): total number of records.
 * - preorder(T out[]): writes the marks in preorder (node, left, right) into the
 *   caller's array (capacity >= count()) and returns how many were written.
 *   It is used to check the exact shape of the tree after deletions.
 */
template <typename T>
class RankedBST {
private:
	SizedNode<T>* root;

public:
	RankedBST() {}

	~RankedBST() {
	}

	void insert(T marks) {
	}

	bool remove(T marks) {
		return false;
	}

	int removeBelow(T cutoff) {
		return 0;
	}

	int removeAbove(T cutoff) {
		return 0;
	}

	T kthSmallest(int k) const {
		return T();
	}

	int count() const {
		return 0;
	}

	int preorder(T out[]) const {
		return 0;
	}
};


// ===========================================================================
// 3. BST DELETION (inorder successor) - delete keys from a given tree
// ===========================================================================

/*
 * Requirement: DeletableBST<T> (Template class)
 * Recursive BST of unique keys used to practise the three deletion cases.
 * - Constructor: empty tree. Destructor: frees every node.
 * - insert(T key): BST insert, duplicates ignored.
 * - remove(T key): deletes key and returns true, or returns false (tree unchanged)
 *   if it is not present. Rules:
 *     leaf node       -> simply remove it
 *     one child       -> replace the node with its child
 *     two children    -> copy the INORDER SUCCESSOR (smallest key of the right
 *                        subtree) into the node, then delete that successor node
 * - lastDeleteCase(): which case the most recent remove() applied:
 *     1 = leaf, 2 = one child, 3 = two children, 0 = nothing was deleted
 *     (key not found, or no remove() called yet).
 * - preorder(T out[]): writes the keys in preorder (node, left, right) into the
 *   caller's array (capacity >= number of keys) and returns the number written.
 * Example: insert 5,3,6,2,4,7 (preorder 5 3 2 4 6 7)
 *   remove(2) -> 5 3 4 6 7 (case 1); remove(6) -> 5 3 2 4 7 (case 2);
 *   remove(3) -> 5 4 2 6 7 (case 3).
 */
template <typename T>
class DeletableBST {
private:
	Node<T>* root;
	int deleteCase;

public:
	DeletableBST() {}

	~DeletableBST() {
	}

	void insert(T key) {
	}

	bool remove(T key) {
		return false;
	}

	int lastDeleteCase() const {
		return -1;
	}

	int preorder(T out[]) const {
		return 0;
	}
};


// ===========================================================================
// 4. KTH LARGEST WITH ADDITIONS, WITHDRAWALS AND CUT-OFFS
// ===========================================================================

/*
 * Requirement: KthLargest<T> (Template class)
 * Scores live in your OWN BST built from CountNode<T> (no heap / priority_queue /
 * sort / other container). Equal scores are counted separately: keep `count` in
 * the node and the subtree `size` (number of scores incl. duplicates) so the kth
 * largest is found without visiting every node.
 * - Constructor KthLargest(int k, const T nums[], int n): remembers k and inserts
 *   the n initial scores. Destructor: frees all nodes.
 * - add(T val): adds a score and returns the kth highest score (highest = rank 1).
 * - remove(T val): withdraws ONE occurrence of val and returns true; returns false
 *   if val is not present. If the node's count is more than 1 decrease the count,
 *   otherwise delete the node (leaf, one child, or two children using the inorder
 *   successor). Sizes must stay correct.
 * - removeBelow(T cutoff): deletes ALL scores strictly less than cutoff (every
 *   occurrence) and returns how many scores were deleted.
 * - getKthLargest(): the kth highest score, or static_cast<T>(-1) if fewer than k
 *   scores are stored.
 * - totalScores(): number of scores stored (duplicates counted).
 * Example: k=3, nums={4,5,8,2}: add(3)->4, add(10)->5, remove(5)->true,
 * getKthLargest()->4, removeBelow(5)->3, getKthLargest()->-1.
 */
template <typename T>
class KthLargest {
private:
	int k;
	CountNode<T>* root;

public:
	KthLargest(int k, const T nums[], int n) {}

	~KthLargest() {
	}

	T add(T val) {
		return T();
	}

	bool remove(T val) {
		return false;
	}

	int removeBelow(T cutoff) {
		return 0;
	}

	T getKthLargest() const {
		return T();
	}

	int totalScores() const {
		return 0;
	}
};


// ===========================================================================
// 5. EMERGENCY ROOM QUEUE
// ===========================================================================

/*
 * Requirement: ERQueue<T> (Template class)
 * Urgency codes of the waiting patients are kept in a BST (Node<T>); the higher
 * the code the more urgent the case.
 * - Constructor: empty queue. Destructor: frees every node.
 * - addPatient(T code): BST insert; if code is already waiting nothing changes.
 * - callNext(): removes the HIGHEST code from the tree and returns it. If the
 *   queue is empty it returns static_cast<T>(-1). Must run in O(h).
 * - cancel(T code): removes code and returns true, or returns false if it is not
 *   waiting. When the node has TWO children, the code that takes its place must be
 *   its inorder PREDECESSOR (the largest code smaller than it).
 * - isEmpty(): true if nobody is waiting.
 * - preorder(T out[]): writes the codes in preorder into the caller's array
 *   (capacity >= number of codes) and returns how many were written
 *   (0 means the queue is empty). Replaces printPreorder().
 * Memory of every removed node must be released.
 * Example: add 40,20,60,10,30,50,70,25,35; callNext()->70;
 *   preorder 40 20 10 30 25 35 60 50; cancel(20)->true (10 replaces 20);
 *   preorder 40 10 30 25 35 60 50; callNext()->60; cancel(99)->false;
 *   cancel(40)->true (35 replaces 40); preorder 35 10 30 25 50.
 */
template <typename T>
class ERQueue {
private:
	Node<T>* root;

public:
	ERQueue() {}

	~ERQueue() {
	}

	void addPatient(T code) {
	}

	T callNext() {
		return T();
	}

	bool cancel(T code) {
		return false;
	}

	bool isEmpty() const {
		return false;
	}

	int preorder(T out[]) const {
		return 0;
	}
};


// ===========================================================================
// 6. RELAY TOWER NETWORK
// ===========================================================================

/*
 * Requirement: TowerNetwork<T> (Template class)
 * Relay towers (unique IDs) are stored in a BST (Node<T>). When a tower is
 * decommissioned it is removed and each of its children becomes the main tower
 * (root) of a separate network; nothing else is reconnected. A tower that is not
 * decommissioned keeps the same children it had, except links to decommissioned
 * towers disappear. If the original root survives it is the main tower of one of
 * the networks.
 * No STL container may be used (implement any helper structure yourself); every
 * removed node must be freed; decommission visits each node at most once.
 * - Constructor: empty. Destructor: frees all remaining nodes.
 * - addTower(T id): BST insert (before any decommission), duplicates ignored.
 * - decommission(const T ids[], int n): removes every tower whose ID occurs in
 *   ids (size n); IDs not present are ignored; the result must not depend on the
 *   order of ids. Returns the number of separate networks that remain
 *   (0 if no tower remains).
 * - getNetworkCount(): number of networks that exist now (before any decommission
 *   the whole tree is one network, or 0 if empty).
 * - getNetwork(int index, T out[]): writes the preorder of the index-th network
 *   (0-based; networks ordered by INCREASING ID of their main tower) into out
 *   and returns how many IDs were written (0 if index is invalid). Replaces
 *   printNetworks().
 * Example: add 40,20,60,10,30,50,70,5,15,25,35,65; decommission({20,60,35,99},4)
 *   returns 5; networks: [10 5 15] [30 25] [40] [50] [70 65].
 *   (Alternatively decommission({40},1) returns 2: [20 10 5 15 30 25 35] [60 50 70 65].)
 */
template <typename T>
class TowerNetwork {
private:
	Node<T>* root;

public:
	TowerNetwork() {}

	~TowerNetwork() {
	}

	void addTower(T id) {
	}

	int decommission(const T ids[], int n) {
		return 0;
	}

	int getNetworkCount() const {
		return 0;
	}

	int getNetwork(int index, T out[]) const {
		return 0;
	}
};


// ===========================================================================
// 7. RECYCLE BIN WITH UNDO
// ===========================================================================

/*
 * Requirement: FileTree<T> (Template class)
 * File IDs are stored in a BST (Node<T>). Deleting a file removes its ID; Undo
 * brings back the most recently deleted file and the tree must then look EXACTLY
 * as it did before that deletion (every ID in the same position). Undo can be
 * pressed repeatedly.
 * - Constructor: empty tree. Destructor: frees all nodes (and any undo data).
 * - addFile(T id): BST insert (duplicates ignored). Adding a file CLEARS the undo
 *   history (earlier deletions can no longer be undone). If the id was a duplicate
 *   and nothing was added, the history is still left unchanged.
 * - deleteFile(T id): removes id and returns true; returns false (and records
 *   nothing) if id is not in the tree. With two children the ID that takes its
 *   place is its inorder SUCCESSOR.
 * - undo(): restores the tree to exactly the state before the most recent deletion
 *   that has not been undone yet and returns true; returns false (nothing changes)
 *   if there is none.
 * - preorder(T out[]): writes the IDs in preorder into the caller's array
 *   (capacity >= number of ids) and returns how many were written.
 *   (0 means the folder is empty; replaces printPreorder().)
 * Requirements: deleteFile and undo run in O(h); memory remembered per deletion
 * must not depend on the number of files (no copying of the tree/preorder/keys);
 * no STL container.
 * Example: add 50,30,70,20,40,60,80,35,45; deleteFile(30)->true;
 *   deleteFile(50)->true; preorder 60 35 20 40 45 70 80; undo()->true,
 *   preorder 50 35 20 40 45 70 60 80; undo()->true,
 *   preorder 50 30 20 40 35 45 70 60 80; undo()->false; deleteFile(99)->false.
 */
template <typename T>
class FileTree {
private:
	Node<T>* root;

public:
	FileTree() {}

	~FileTree() {
	}

	void addFile(T id) {
	}

	bool deleteFile(T id) {
		return false;
	}

	bool undo() {
		return false;
	}

	int preorder(T out[]) const {
		return 0;
	}
};

} // namespace Lab11
