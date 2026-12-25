#pragma once

namespace Lab5 {

// ===========================================================================
// 1. SINGLY LINKED LIST - BASIC DELETION
// ===========================================================================

/*
 * Node<T> is PROVIDED (do not change it, tests use it directly).
 */
template <typename T>
class Node {
public:
	T data;
	Node<T>* next;

	Node(T val) : data(val), next(nullptr) {}
};

/*
 * Requirement: LinkedList<T> (Template class) - basic deletion
 * Singly linked list. `head` is PUBLIC because the tests build and inspect
 * lists directly through it. Every operation below must free the memory of
 * nodes it removes (delete) and must leave no dangling pointers.
 * - Constructor: empty list (head = nullptr).
 * - Destructor: frees every node (no leaks).
 * - isEmpty(): true if the list has no nodes.
 * - deleteFromStart(): removes the first node. Returns false (nothing
 *   happens) if the list is empty, true otherwise.
 * - deleteFromEnd(): removes the last node (a one-node list becomes empty).
 *   Returns false if the list is empty, true otherwise.
 * - deleteAtLocation(index): removes the node at 0-based `index`. Returns
 *   false (list unchanged) if the list is empty or the index is negative or
 *   out of range; true otherwise.
 *
 * All the member functions described in the requirements further down also
 * belong to this class (they operate on `head`). Unless a requirement says
 * "relinking only" it is free to allocate/delete nodes as described.
 */
template <typename T>
class LinkedList {
public:
	Node<T>* head;

	LinkedList() {
	}

	~LinkedList() {
	}

	bool isEmpty() const {
		return false;
	}

	bool deleteFromStart() {
		return 0;
	}

	bool deleteFromEnd() {
		return 0;
	}

	bool deleteAtLocation(int index) {
		return 0;
	}


	// =======================================================================
	// 2. DELETION BASED LIST OPERATIONS
	// =======================================================================

	/*
	 * Requirement: removeDuplicates
	 * Keep only the FIRST occurrence of every value and delete (free) all
	 * later nodes with an already seen value. The original order of the kept
	 * nodes must not change. Use only the head pointer: no arrays, no second
	 * list, no helper container. Empty / one-node lists stay unchanged.
	 * 3,5,3,7,5,3 -> 3,5,7        4,4,4,4 -> 4
	 */
	void removeDuplicates() {
	}

	/*
	 * Requirement: reconcileOpposingPairs
	 * A ledger of signed amounts. Whenever two ADJACENT nodes sum exactly to
	 * zero (e.g. 40 followed by -40) delete both nodes. Deleting a pair can
	 * make new neighbours sum to zero (chain reaction): keep resolving until
	 * no adjacent pair sums to zero. If everything cancels, head = nullptr.
	 * Must work at the head, in the middle and at the tail.
	 * 10,5,-5,-10 -> (empty)        3,4,-4,6 -> 3,6        1,2,3 -> 1,2,3
	 */
	void reconcileOpposingPairs() {
	}

	/*
	 * Requirement: pivotPartitionAndEvict
	 * Every node whose value == pivot is deleted (freed). Of the remaining
	 * nodes, those with value < pivot end up first, followed by those with
	 * value > pivot; inside each group the ORIGINAL relative order is kept.
	 * No auxiliary containers: only pointer rewiring (memory is freed only
	 * for nodes equal to pivot).
	 * 5,1,8,5,3,9,5 with pivot 5 -> 1,3,8,9
	 */
	void pivotPartitionAndEvict(T pivot) {
	}

	/*
	 * Requirement: runLengthEncodeInPlace
	 * Compress every run of identical consecutive values: delete all nodes of
	 * the run except the first one (free them) and insert ONE new node
	 * holding the run length (as T) immediately BEFORE the surviving node.
	 * A run of length 1 also gets a count node of 1. A run at the beginning
	 * makes the count node the new head. Empty list: unchanged.
	 * 7,7,7,2,9,9 -> 3,7,1,2,2,9
	 */
	void runLengthEncodeInPlace() {
	}

	/*
	 * Requirement: mirrorAroundMedian
	 * Turn the list into a palindrome around its median node:
	 *  1) find the median node (odd length n: index n/2; even length n: the
	 *     LEFT-centre node, index n/2 - 1, the right-centre node is deleted);
	 *  2) delete every node after the median (free them);
	 *  3) for every node BEFORE the median append (allocate) a copy of it
	 *     after the median so that the list reads a0..a(m-1), median,
	 *     a(m-1)..a0.
	 * Empty and one-node lists are unchanged.
	 * 1,2,3,4,5 -> 1,2,3,2,1        1,2,3,4 -> 1,2,1        1,2 -> 1
	 */
	void mirrorAroundMedian() {
	}

	/*
	 * Requirement: filterLocalSpikes
	 * Remove noise spikes. Lists with fewer than 3 nodes are unchanged.
	 * Process left to right:
	 *  - head: if |head - second| > threshold, delete the head and put a new
	 *    node holding the value of the old second node at the head.
	 *  - every inner node C with current previous node P and next node N
	 *    (original next): if |C - (P + N) / 2.0| > threshold delete C and
	 *    insert a NEW node valued (P + N) / 2.0 between P and N. The new node
	 *    becomes the "previous" node for the following window.
	 *  - tail: finally if |tail - previous| > threshold delete the tail and
	 *    append a new node holding the value of the previous node.
	 * Intended for T = double.
	 * 10,10,50,10,10 with threshold 25 -> 10,10,10,10,10
	 * 10,20,90,40,50 with threshold 40 -> 10,20,30,40,50
	 */
	void filterLocalSpikes(T threshold) {
	}

	/*
	 * Requirement: processExecutionEpoch
	 * Each node's data is the remaining execution credits of a task. Subtract
	 * `creditCost` from every node. A node whose value becomes <= 0 is a
	 * finished task: delete it (head, middle or tail, free its memory).
	 * Surviving tasks keep their relative order. If everything finishes the
	 * list becomes empty.
	 * 5,2,9,3 with cost 3 -> 2,6        1,2 with cost 5 -> (empty)
	 */
	void processExecutionEpoch(T creditCost) {
	}

	/*
	 * Requirement: unwindExceptionFrames
	 * The list is a call stack (head = bottom). Find the FIRST node whose data
	 * equals exceptionToken (the exception node); if none exists do nothing.
	 * Look backwards for the nearest PRIOR "catch" node (data < 0).
	 *  - catch found: delete every node strictly between the catch node and
	 *    the exception node and the exception node itself.
	 *  - no catch: delete every node from the head up to and including the
	 *    exception node (head moves).
	 * Then allocate a new node with value 9999 and insert it right after the
	 * catch node (or as the new head if there was no catch). Free every
	 * deleted node.
	 * 5,-1,7,8,9,3 with token 8 -> 5,-1,9999,9,3
	 * 4,6,8,2 with token 8 -> 9999,2
	 */
	void unwindExceptionFrames(T exceptionToken) {
	}

	/*
	 * Requirement: hoistInversionsToHead
	 * Scan from head to tail tracking maxSeen (starting with the first node's
	 * value). A node whose data is STRICTLY smaller than maxSeen is an
	 * inversion: unlink it and re-insert that same node at the head, then keep
	 * scanning forward. No new / delete: pointer rewiring only. (A node equal
	 * to maxSeen is not an inversion.)
	 * 1,5,3,7,2,9 -> 2,3,1,5,7,9        1,2,3 -> 1,2,3
	 */
	void hoistInversionsToHead() {
	}

	/*
	 * Requirement: collapseTripletsToMedian
	 * Process the list in disjoint groups of 3 consecutive nodes (A,B,C). In
	 * each group keep only the node holding the median VALUE (if values tie,
	 * keep the first of the median-valued nodes) and delete (free) the other
	 * two. A trailing block of 1 or 2 nodes is left untouched. Relink across
	 * deleted nodes and update head.
	 * 9,1,5,8,2,4,7,7 -> 5,4,7,7
	 */
	void collapseTripletsToMedian() {
	}

	/*
	 * Requirement: enforceZigZagByRelinking
	 * Rearrange the list so that v1 < v2 > v3 < v4 > v5 ... (strict, input
	 * values are distinct). Do NOT swap data and do NOT allocate/delete:
	 * the very same nodes must remain in the list, only their order (next
	 * pointers) changes. Handles the case where the head violates the rule.
	 * Lists of 0 or 1 node are unchanged.
	 * 1,2,3,4,5 -> e.g. 1,3,2,5,4 (any valid zig-zag arrangement is accepted)
	 */
	void enforceZigZagByRelinking() {
	}
};


// ===========================================================================
// 3. TASK SCHEDULER LIST
// ===========================================================================

/*
 * TaskNode<T> is PROVIDED. A scheduler task: id and priority.
 */
template <typename T>
class TaskNode {
public:
	T taskId;
	T priority;
	TaskNode<T>* next;

	TaskNode(T id, T prio) : taskId(id), priority(prio), next(nullptr) {}
};

/*
 * Requirement: TaskList<T> (Template class) + promoteAndDemoteThreshold
 * Singly linked list of TaskNode<T>. `head` is public.
 * - Constructor: empty list. Destructor: frees all nodes.
 * - promoteAndDemoteThreshold(minCutoff, maxCutoff):
 *     * priority < minCutoff  -> "demoted": moved to the TAIL;
 *     * priority > maxCutoff  -> "promoted": moved to the HEAD;
 *     * minCutoff <= priority <= maxCutoff stay in the middle.
 *   The result is: promoted tasks, then middle tasks, then demoted tasks, and
 *   inside each of the three groups the ORIGINAL relative order is kept.
 *   NO node allocation / deallocation: pointer rewiring only (the same
 *   nodes must be in the list). The last node must point to nullptr. Empty
 *   and one-node lists must work.
 *   (id,prio): (1,5) (2,1) (3,9) (4,5) (5,0) (6,10) with min 2, max 8
 *   -> ids 3,6,1,4,2,5
 */
template <typename T>
class TaskList {
public:
	TaskNode<T>* head;

	TaskList() {
	}

	~TaskList() {
	}

	void promoteAndDemoteThreshold(T minCutoff, T maxCutoff) {
	}
};


// ===========================================================================
// 4. FREQUENCY SORTED ACCESS CACHE
// ===========================================================================

/*
 * CacheNode<T> is PROVIDED. A cache record: key and access frequency.
 */
template <typename T>
class CacheNode {
public:
	T key;
	int freq;
	CacheNode<T>* next;

	CacheNode(T k, int f) : key(k), freq(f), next(nullptr) {}
};

/*
 * Requirement: CacheList<T> (Template class) + recordAccess
 * Singly linked list of CacheNode<T> kept sorted by freq in DESCENDING order.
 * `head` is public.
 * - Constructor: empty list. Destructor: frees all nodes.
 * - recordAccess(key): find the FIRST node holding `key` (if none, do
 *   nothing), increment its freq, UNLINK that exact node and re-insert the
 *   SAME node (no new / delete, no copying of data) so the list stays sorted
 *   descending. Among equal frequencies the accessed node goes FIRST in its
 *   tie-block, i.e. right before the first other node whose freq <= the
 *   node's new freq (or at the tail if there is no such node).
 *   (A:3)(B:2)(C:2) recordAccess(C) -> (C:3)(A:3)(B:2)
 *   (A:3)(B:2)(C:2) recordAccess(B) -> (B:3)(A:3)(C:2)
 *   (A:3)(B:2)(C:2) recordAccess(A) -> (A:4)(B:2)(C:2)
 */
template <typename T>
class CacheList {
public:
	CacheNode<T>* head;

	CacheList() {
	}

	~CacheList() {
	}

	void recordAccess(T key) {
	}
};

} // namespace Lab5
