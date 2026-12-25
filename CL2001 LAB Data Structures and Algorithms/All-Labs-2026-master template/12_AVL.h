#pragma once
#include <string>

namespace Lab12 {

// ===========================================================================
// 1. AVL TREE (insert, preorder, rotation log)
// ===========================================================================
//
// Conventions used by EVERY question of this lab:
//  - Height of an empty subtree is 0, height of a leaf is 1.
//  - Balance factor = height(left) - height(right).
//  - Rotation names (as in the manual):
//      LL = single LEFT rotation   (node has balance -2, right child -1 or 0)
//      RR = single RIGHT rotation  (node has balance +2, left child +1 or 0)
//      LR = left rotation at the left child, then right rotation at the node
//           (node has balance +2, left child -1)
//      RL = right rotation at the right child, then left rotation at the node
//           (node has balance -2, right child +1)
//  - Nothing is printed. Anything that was "printed" in the handout is
//    returned through the accessor functions listed in each requirement.

/*
 * Requirement: AVLTree<T>::insert
 * Insert `key` so that the tree is an AVL tree after the call.
 * If `key` is already in the tree, the tree does not change and no rotation is
 * recorded. Every rotation performed is appended to the rotation log (see
 * getRotationCount / getRotationType / getRotationKey below). A double
 * rotation (LR or RL) is recorded ONCE, not as two single rotations.
 * The KEY recorded for a rotation is the key of the node whose balance factor
 * became +2 or -2.
 *
 * Requirement: AVLTree<T>::getPreorder
 * Copy the keys in preorder (root, left, right) into `out` (the caller
 * guarantees out has room for size() keys) and return how many keys were
 * written. Empty tree -> returns 0.
 *
 * Requirement: AVLTree<T>::getInorder
 * Same as getPreorder but in inorder (sorted, increasing).
 *
 * Requirement: AVLTree<T>::getRotationCount
 * Number of rotations recorded since the tree was created (insert AND remove
 * both record). 0 means the handout would print "No rotations".
 *
 * Requirement: AVLTree<T>::getRotationType
 * Type of the i-th recorded rotation (0-based, in the order performed):
 * "LL", "RR", "LR" or "RL".
 *
 * Requirement: AVLTree<T>::getRotationKey
 * Key of the node at which the i-th recorded rotation was performed.
 *
 * Requirement: size / getHeight / contains
 * size(): number of keys. getHeight(): height of the whole tree (0 if empty,
 * 1 for a single node). contains(key): true if key is stored.
 */
template <typename T>
class AVLTree {
private:
	struct Node {
		T key;
		int height;
		Node* left;
		Node* right;
	};

	Node* root;
	int nodeCount;

	// Rotation log (the tests never rotate more than MAX_LOG times).
	static const int MAX_LOG = 1000;
	int rotCount;
	std::string rotType[MAX_LOG];
	T rotKey[MAX_LOG];

	// O(1) balance statistics (needed by Section 3).
	int leftHeavy;
	int rightHeavy;
	int balanced;

public:
	AVLTree() {}

	~AVLTree() {}

	void insert(T key) {
	}

	bool contains(T key) const {
		return 0;
	}

	int size() const {
		return 0;
	}

	int getHeight() const {
		return 0;
	}

	int getPreorder(T out[]) const {
		return 0;
	}

	int getInorder(T out[]) const {
		return 0;
	}

	int getRotationCount() const {
		return 0;
	}

	std::string getRotationType(int i) const {
		return "";
	}

	T getRotationKey(int i) const {
		return T();
	}

	// =======================================================================
	// 2. REMOVE
	// =======================================================================

	/*
	 * Requirement: AVLTree<T>::remove
	 * Remove `key` so that, after the call, the tree does not contain `key`
	 * and is an AVL tree. If `key` is not in the tree, nothing changes.
	 * A node with two children is replaced by its in-order successor (the
	 * smallest key of its right subtree).
	 * After a removal, when a node has balance +2 or -2, the rotation is chosen
	 * from the balance factor of that node and of its child on the taller side:
	 *   bf == +2 and bf(left)  >= 0 -> RR     bf == +2 and bf(left)  < 0 -> LR
	 *   bf == -2 and bf(right) <= 0 -> LL     bf == -2 and bf(right) > 0 -> RL
	 * Rebalancing continues all the way up to the root (one removal may need
	 * several rotations). Rotations done by remove are recorded in the same
	 * log as insert, in the order performed.
	 */
	void remove(T key) {
	}

	// =======================================================================
	// 3. O(1) BALANCE COUNTERS
	// =======================================================================

	/*
	 * Requirement: countLeftHeavy / countRightHeavy / countBalanced
	 * Return the number of nodes with balance factor +1 / -1 / 0.
	 * They must run in O(1): do NOT visit the nodes. Keep three counters that
	 * stay correct after every insert and remove (including every rotation),
	 * while insert/remove still run in O(log n). Empty tree: all three are 0.
	 */
	int countLeftHeavy() const {
		return 0;
	}

	int countRightHeavy() const {
		return 0;
	}

	int countBalanced() const {
		return 0;
	}

	// =======================================================================
	// 4. SPARSEST AVL TREES
	// =======================================================================

	/*
	 * Requirement: minNodes
	 * Minimum number of nodes of an AVL tree of height h (h >= 0):
	 * minNodes(0)=0, minNodes(1)=1, minNodes(h)=1+minNodes(h-1)+minNodes(h-2).
	 * Must run in O(h) time (no exponential recursion).
	 *
	 * Requirement: maxHeight
	 * Largest height an AVL tree with exactly n nodes can have (n >= 0).
	 * maxHeight(0) == 0.
	 *
	 * Requirement: buildSparsest
	 * Release all current nodes and build an AVL tree of height h that has
	 * exactly minNodes(h) nodes with the keys 1, 2, ..., minNodes(h)
	 * (key type T is built from the ints, e.g. static_cast<T>(1)).
	 * Every non-leaf node must have balance factor +1 (left subtree is the
	 * taller one), the correct height must be stored in every node, and the
	 * counters of Section 3 must be correct. The nodes must be created
	 * directly in O(minNodes(h)) time: do NOT call insert, and record no
	 * rotations. buildSparsest(0) leaves an empty tree. The log of previous
	 * rotations is left as it is.
	 * Hint: the root's left subtree is the sparsest tree of height h-1, its
	 * right subtree the sparsest tree of height h-2, keys given in inorder.
	 */
	int minNodes(int h) const {
		return 0;
	}

	int maxHeight(int n) const {
		return 0;
	}

	void buildSparsest(int h) {
	}
};


// ===========================================================================
// 5. AVL WITH PARENT POINTERS
// ===========================================================================

/*
 * Requirement: ParentAVL
 * AVL tree of distinct POSITIVE int keys where every node stores key, height,
 * left, right AND parent. All rotations must keep every parent pointer correct.
 * - insert(key): same behaviour (same rotations) as AVLTree::insert; keys
 *   already present are ignored.
 * - getParent(key): key of the parent of the node holding `key`; 0 if that node
 *   is the root; -1 if `key` is not in the tree. O(log n).
 * - start(): starts a new iteration over the keys in increasing order.
 * - next(): returns the smallest key larger than the key returned by the
 *   previous call of next() (after start(): the smallest key of the tree), or
 *   -1 if there is no such key. Keys may be inserted between two calls; next()
 *   always works on the current tree. next() must walk child/parent pointers
 *   from the node of the previously returned key: no recursion, no stack, no
 *   root restart (O(1) extra memory).
 * - size(): number of keys.
 */
class ParentAVL {
private:
	struct Node {
		int key;
		int height;
		Node* left;
		Node* right;
		Node* parent;
	};

	Node* root;
	int nodeCount;
	Node* current;      // node returned by the previous next()
	int lastKey;        // key returned by the previous next() (0 after start)

public:
	ParentAVL() {}

	~ParentAVL() {}

	void insert(int key) {
	}

	int getParent(int key) const {
		return 0;
	}

	void start() {
	}

	int next() {
		return 0;
	}

	int size() const {
		return 0;
	}
};


// ===========================================================================
// 6. LEADERBOARD
// ===========================================================================

/*
 * Requirement: Leaderboard
 * Players have a unique int id and an int score (scores may repeat).
 * Ranking order: higher score first; equal scores -> smaller id first.
 * - addPlayer(id, score): adds a new player; if the id already exists nothing
 *   changes.
 * - updateScore(id, newScore): sets the score of that player and returns true;
 *   false if there is no such player.
 * - removePlayer(id): removes the player and returns true; false if no such
 *   player.
 * - getTop(n, ids, scores): writes the first n players of the ranking into
 *   ids[] / scores[] (index 0 = rank 1) and returns how many were written
 *   (min(n, number of players); 0 if n <= 0). The caller guarantees both
 *   arrays have room for n entries.
 * - size(): number of players.
 * addPlayer, updateScore and removePlayer must run in O(log P) and getTop in
 * O(log P + n). Build it on AVL trees that YOU implement (e.g. one AVL tree
 * keyed by (-score, id) for the ranking and one keyed by id for lookups).
 * No STL, no linear scans.
 */
class Leaderboard {
public:
	Leaderboard() {}

	~Leaderboard() {}

	void addPlayer(int id, int score) {
	}

	bool updateScore(int id, int newScore) {
		return 0;
	}

	bool removePlayer(int id) {
		return 0;
	}

	int getTop(int n, int ids[], int scores[]) const {
		return 0;
	}

	int size() const {
		return 0;
	}
};


// ===========================================================================
// 7. INTERVAL AVL
// ===========================================================================

/*
 * Requirement: IntervalAVL
 * Closed intervals [start, end] (start <= end) stored in an AVL tree ordered by
 * start (all starts are different). Every node also stores maxEnd, the largest
 * end of all intervals in its subtree; every rotation must keep maxEnd correct
 * in O(1). Two intervals [a,b] and [c,d] overlap when a <= d and c <= b.
 * - insert(start, end): inserts the interval keeping the tree AVL; if an
 *   interval with the same start already exists nothing changes.
 * - anyOverlap(l, r): true if at least one stored interval overlaps [l, r].
 *   O(log n).
 * - getOverlapping(l, r, starts, ends): writes every stored interval that
 *   overlaps [l, r] in increasing order of start into starts[] / ends[] and
 *   returns the count (0 when none). It must use maxEnd to skip every subtree
 *   that cannot contain an overlapping interval. The caller guarantees the
 *   arrays are big enough (size() entries).
 * - getPreorder(starts, ends, maxEnds): writes every node in preorder (start,
 *   end and the maxEnd stored in that node) and returns the node count (0 for
 *   an empty tree).
 * - size(): number of intervals.
 */
class IntervalAVL {
private:
	struct Node {
		int start;
		int end;
		int maxEnd;
		int height;
		Node* left;
		Node* right;
	};

	Node* root;
	int nodeCount;

public:
	IntervalAVL() {}

	~IntervalAVL() {}

	void insert(int start, int end) {
	}

	bool anyOverlap(int l, int r) const {
		return 0;
	}

	int getOverlapping(int l, int r, int starts[], int ends[]) const {
		return 0;
	}

	int getPreorder(int starts[], int ends[], int maxEnds[]) const {
		return 0;
	}

	int size() const {
		return 0;
	}
};

} // namespace Lab12
