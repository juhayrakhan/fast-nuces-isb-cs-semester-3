#pragma once
#include <string>

namespace Lab6 {

// ===========================================================================
// 1. DOUBLY LINKED LIST CLASS (Q1), REORDER (Q6), SORT (Q10), ADD NUMBERS (Q9)
// ===========================================================================

/*
 * Requirement: DoublyNode<T> (Template class)
 * Node of a doubly linked list.
 * - Data members: T data, DoublyNode<T>* prev, DoublyNode<T>* next.
 * - Default constructor: data = T(), prev = next = nullptr.
 * - Parameterized constructor DoublyNode(T d, DoublyNode<T>* p = nullptr,
 *   DoublyNode<T>* n = nullptr): sets data, prev and next.
 * - Getters: getData(), getPrev(), getNext() (all const).
 * - Setters: setData(T), setPrev(DoublyNode<T>*), setNext(DoublyNode<T>*).
 */
template <typename T>
class DoublyNode {
private:
	T data;
	DoublyNode<T>* prev;
	DoublyNode<T>* next;

public:
	DoublyNode() {}

	DoublyNode(T d, DoublyNode<T>* p = nullptr, DoublyNode<T>* n = nullptr) {}

	T getData() const {
		return T();
	}

	DoublyNode<T>* getPrev() const {
		return nullptr;
	}

	DoublyNode<T>* getNext() const {
		return nullptr;
	}

	void setData(T d) {
	}

	void setPrev(DoublyNode<T>* p) {
	}

	void setNext(DoublyNode<T>* n) {
	}
};

/*
 * Requirement: DoublyLinkedList<T> (Template class)
 * Doubly linked list that owns its nodes (no tail pointer is required, but you
 * may keep one). Every node's prev/next pointers must always be correct; the
 * first node's prev and the last node's next are nullptr.
 * - Constructor: creates an empty list (head == nullptr).
 * - Destructor: frees every node.
 * - insert(T v): inserts `v` at the END of the list. If the list is empty the
 *   new node becomes the head.
 * - insertToHead(T v): inserts `v` at the BEGINNING of the list.
 * - isEmpty(): true if the list has no nodes.
 *   (Why is there no isFull()? Because nodes are allocated dynamically, the
 *   list can only be "full" when the heap is exhausted.)
 * - search(T v): true if `v` is in the list, false otherwise.
 * - update(T oldVal, T newVal): replaces the FIRST node holding `oldVal` with
 *   `newVal`. Returns true on success, false if `oldVal` is not found.
 * - insertAtIndex(int index, T v): counts the nodes and inserts `v` so that it
 *   ends up at 0-based position `index`. Valid indices are 0..size() (size()
 *   means append). Returns true on success; for an invalid index (negative or
 *   > size()) the list is unchanged and false is returned.
 * - deleteData(T v): deletes the FIRST node holding `v`, fixing the previous
 *   node's next and the next node's prev (and head if needed). Returns true if
 *   a node was deleted, false if `v` was not found.
 * - size(): number of nodes.
 * - getHead(): pointer to the first node (nullptr if empty).
 * - getTail(): pointer to the last node (nullptr if empty).
 * - toString(): replaces print(). Returns the data from head to end separated
 *   by a single space with no trailing space, e.g. "5 10 20". An empty list
 *   gives "". Use std::to_string(data) (only needed for numeric T).
 * Q6 (reorder) and Q10 (mergeSort) are also methods of this class; Q9
 * (addNumbers) is a free function that uses it.
 */
template <typename T>
class DoublyLinkedList {
private:
	DoublyNode<T>* head = nullptr;

public:
	DoublyLinkedList() {}

	~DoublyLinkedList() {
	}

	void insert(T v) {
	}

	void insertToHead(T v) {
	}

	bool isEmpty() const {
		return 0;
	}

	bool search(T v) const {
		return 0;
	}

	bool update(T oldVal, T newVal) {
		return 0;
	}

	bool insertAtIndex(int index, T v) {
		return 0;
	}

	bool deleteData(T v) {
		return 0;
	}

	int size() const {
		return 0;
	}

	DoublyNode<T>* getHead() const {
		return nullptr;
	}

	DoublyNode<T>* getTail() const {
		return nullptr;
	}

	std::string toString() const {
		return "";
	}

	/*
	 * Requirement: reorder (Zig-Zag Merge from Both Ends)
	 * Reorder the list IN PLACE from L0 <-> L1 <-> ... <-> Ln-1 <-> Ln into
	 * L0 <-> Ln <-> L1 <-> Ln-1 <-> L2 <-> Ln-2 <-> ...
	 * Example: 1 2 3 4 5 becomes 1 5 2 4 3.   1 2 3 4 becomes 1 4 2 3.
	 * Use only the list's own next/prev pointers (no arrays/other containers,
	 * no allocating new nodes). Afterwards head->prev and last->next must be
	 * nullptr and every prev pointer must be consistent. Empty and
	 * single-node lists are left unchanged.
	 */
	void reorder() {
	}

	/*
	 * Requirement: mergeSort (Sort a Doubly Linked List)
	 * Sort the list in ASCENDING order with merge sort adapted for a DLL:
	 * split with slow/fast pointers, recursively sort each half, then merge by
	 * re-linking prev/next pointers. No arrays, stacks or queues, and no new
	 * node allocation. Duplicates are allowed. Afterwards head->prev and
	 * last->next must be nullptr and every prev pointer must be consistent.
	 * Empty and single-node lists are left unchanged.
	 */
	void mergeSort() {
	}
};

/*
 * Requirement: addNumbers (Add Two Numbers Stored as Doubly Linked Lists)
 * Two non-negative integers are stored in doubly linked lists, most significant
 * digit first, one digit (0-9) per node. Return a NEW dynamically allocated
 * list holding the sum, most significant digit first (caller deletes it).
 * Do not convert the lists to integers/arrays/strings: walk both lists
 * backward from their tails using prev pointers (getTail / getPrev), add
 * digit-by-digit with carry, and insert every computed digit at the head of the
 * result (insertToHead) so no reversal is needed.
 * Examples: 123 + 99 -> 2 2 2.   999 + 1 -> 1 0 0 0.   0 + 0 -> 0.
 * An empty list counts as the number 0 (if both are empty return an empty list).
 * No leading zeros are produced (apart from the single digit 0 itself).
 */
template <typename T>
DoublyLinkedList<T>* addNumbers(const DoublyLinkedList<T>& a, const DoublyLinkedList<T>& b) {
	return nullptr;
}


// ===========================================================================
// 2. MUSIC PLAYLIST NAVIGATOR - CIRCULAR DOUBLY LINKED LIST (Q2)
// ===========================================================================

/*
 * Requirement: Playlist<T> (Template class)
 * Music playlist built on a circular doubly linked list (use DoublyNode<T>);
 * after the last song it wraps to the first, before the first it wraps to the
 * last. Use only next/prev pointers - no other data structure.
 * - Constructor: empty playlist. Destructor frees all nodes (careful: circular).
 * - addSong(T name): inserts a new node at the END of the circle. If the
 *   playlist was empty the new song becomes the current song.
 * - next(): moves current one step forward (wrapping) and returns the new
 *   current song. Empty playlist -> returns T().
 * - previous(): moves current one step backward (wrapping) and returns the new
 *   current song. Empty playlist -> returns T().
 * - removeCurrent(): unlinks the current node (and frees it), the song that
 *   followed it becomes current and is returned. If it was the only song the
 *   playlist becomes empty and T() is returned. Empty playlist -> returns T().
 * - getCurrent(): returns the current song (T() if empty).
 * - size(): number of songs.
 */
template <typename T>
class Playlist {
private:
	DoublyNode<T>* current = nullptr;
	int count = 0;

public:
	Playlist() {}

	~Playlist() {
	}

	void addSong(T name) {
	}

	T next() {
		return T();
	}

	T previous() {
		return T();
	}

	T removeCurrent() {
		return T();
	}

	T getCurrent() const {
		return T();
	}

	int size() const {
		return 0;
	}
};


// ===========================================================================
// 3. FLATTEN A MULTILEVEL DOUBLY LINKED LIST (Q3)
// ===========================================================================

/*
 * Requirement: MultiNode<T> (provided, nothing to implement)
 * Doubly linked node that may also own a separate child list.
 */
template <typename T>
struct MultiNode {
	T val;
	MultiNode<T>* prev;
	MultiNode<T>* next;
	MultiNode<T>* child;

	MultiNode(T v) : val(v), prev(nullptr), next(nullptr), child(nullptr) {}
};

/*
 * Requirement: flattenMultilevel
 * `head` is the first node of a doubly linked list in which some nodes also have
 * a `child` pointer to another doubly linked list (which may contain further
 * child lists). Flatten everything into ONE single-level doubly linked list,
 * where a child list is inserted immediately after the node that owns it
 * (before that node's old next). Return the head of the flattened list.
 * Example: 1-2-3-4-5-6 with child(3)=7-8-9-10 and child(8)=11-12 becomes
 *          1 2 3 7 8 11 12 9 10 4 5 6.
 * Use recursion and pure pointer re-linking (no auxiliary data structure, no
 * new nodes). Every child pointer must be set back to nullptr, every prev must
 * be consistent, head->prev and the last next must be nullptr.
 * Return nullptr for a nullptr head. The caller frees the nodes one by one.
 */
template <typename T>
MultiNode<T>* flattenMultilevel(MultiNode<T>* head) {
	return nullptr;
}


// ===========================================================================
// 4. CIRCULAR LISTS: ROTATE (Q4), JOSEPHUS (Q7), SPLIT (Q8)
// ===========================================================================

/*
 * Requirement: CircularLinkedList<T> (Template class)
 * Singly circular linked list: the last node's next points back to the head.
 * - CircularNode<T> {T data; CircularNode<T>* next;} is provided below.
 * - Constructor: empty list. Destructor: frees all nodes (careful: circular).
 * - append(T v): inserts `v` at the END of the circle (list order = insertion
 *   order, the new node's next points to the head). First node points to itself.
 * - size(): number of nodes.  getHead(): current head (nullptr if empty).
 * - rotateRight(int k): rotates the list to the right by k places, i.e. the
 *   node that is k positions before the current head becomes the new head.
 *   Normalize with k = k % length. k == 0, k a multiple of the length, an empty
 *   list and a single-node list all leave the list unchanged. The list must
 *   stay circular. Example: 1 2 3 4 5 with k = 2 gives head 4: 4 5 1 2 3.
 *   (Re-link pointers; do not copy the data around.)
 * - toString(): data from the head around the circle once, separated by single
 *   spaces, no trailing space ("" if empty). Uses std::to_string (numeric T).
 */
template <typename T>
struct CircularNode {
	T data;
	CircularNode<T>* next;

	CircularNode(T d) : data(d), next(nullptr) {}
};

template <typename T>
class CircularLinkedList {
private:
	CircularNode<T>* head = nullptr;

public:
	CircularLinkedList() {}

	~CircularLinkedList() {
	}

	void append(T v) {
	}

	int size() const {
		return 0;
	}

	CircularNode<T>* getHead() const {
		return nullptr;
	}

	void rotateRight(int k) {
	}

	std::string toString() const {
		return "";
	}
};

/*
 * Requirement: CircularDoublyLinkedList<T> (Template class)
 * Circular doubly linked list built from DoublyNode<T>: last->next == head and
 * head->prev == last (a single node points to itself both ways).
 * - Constructor: empty list. Destructor: frees all nodes (careful: circular).
 * - append(T v): inserts `v` at the END of the circle, keeping both links
 *   circular.
 * - size(): number of nodes.  isEmpty(): true if no nodes.
 * - getHead(): first node (nullptr if empty).
 * - toString(): data from head once around, separated by single spaces, no
 *   trailing space ("" if empty). Uses std::to_string (numeric T).
 *
 * - splitInHalf(first, second): the list has an EVEN number of nodes (0 is
 *   allowed). Split it into two circular doubly linked lists of equal size: the
 *   first half (original order) goes to `first`, the second half starts right
 *   after the midpoint and goes to `second`. `first` and `second` are empty
 *   lists supplied by the caller. Move the existing nodes (find the midpoint in
 *   one pass with slow/fast pointers and re-link next/prev at the two split
 *   points, no new nodes). Both results must be properly circular in both
 *   directions, and this list becomes empty (head == nullptr).
 *   Example: 1 2 3 4 5 6 -> first: 1 2 3, second: 4 5 6.
 *
 * - josephus(int M, T* eliminated = nullptr): Josephus problem. The nodes are
 *   the people seated in the circle in list order. A hot potato starts with the
 *   first person (head). After M passes the holder is eliminated, the circle
 *   closes ranks and the game continues from the person sitting immediately
 *   after the eliminated one, until one person remains. Returns that winner's
 *   data. The list is left holding only the winner (size() == 1, still
 *   circular). If `eliminated` is not nullptr, write the people in elimination
 *   order into it (the caller guarantees room for size()-1 values).
 *   Examples (people 1..N): M=0,N=5 -> eliminated 1 2 3 4, winner 5;
 *   M=1,N=5 -> eliminated 2 4 1 5, winner 3; M=2,N=6 -> winner 1;
 *   M=3,N=9 -> winner 1. A one-person circle returns that person. Delete
 *   eliminated nodes as you go and keep next/prev correct.
 *   For an empty list return T().
 */
template <typename T>
class CircularDoublyLinkedList {
private:
	DoublyNode<T>* head = nullptr;
	int count = 0;

public:
	CircularDoublyLinkedList() {}

	~CircularDoublyLinkedList() {
	}

	void append(T v) {
	}

	int size() const {
		return 0;
	}

	bool isEmpty() const {
		return 0;
	}

	DoublyNode<T>* getHead() const {
		return nullptr;
	}

	std::string toString() const {
		return "";
	}

	void splitInHalf(CircularDoublyLinkedList<T>& first, CircularDoublyLinkedList<T>& second) {
	}

	T josephus(int M, T* eliminated = nullptr) {
		return T();
	}
};


// ===========================================================================
// 5. BROWSER HISTORY - DOUBLY LINKED LIST (Q5)
// ===========================================================================

/*
 * Requirement: BrowserHistory<T> (Template class, tested with std::string)
 * Browser history modelled as a doubly linked list (use DoublyNode<T>): next
 * moves forward in history, prev moves back.
 * - Constructor BrowserHistory(T homepage): the history starts with homepage as
 *   the only entry and the current page. Destructor frees all nodes.
 * - visit(T url): visits a new page from the current one and DISCARDS (frees)
 *   all forward history; the new page becomes current.
 * - back(int steps): moves back at most `steps` pages (stops at the oldest
 *   page) and returns the resulting current page.
 * - forward(int steps): moves forward at most `steps` pages (stops at the
 *   newest page) and returns the resulting current page.
 * - getCurrent(): the current page.
 * Example: ("leetcode.com") visit google.com, facebook.com, youtube.com;
 *   back(1)=facebook.com, back(1)=google.com, forward(1)=facebook.com,
 *   visit linkedin.com (youtube.com discarded), forward(2)=linkedin.com,
 *   back(2)=google.com.
 */
template <typename T>
class BrowserHistory {
private:
	DoublyNode<T>* current = nullptr;

public:
	BrowserHistory(T homepage) {}

	~BrowserHistory() {
	}

	void visit(T url) {
	}

	T back(int steps) {
		return T();
	}

	T forward(int steps) {
		return T();
	}

	T getCurrent() const {
		return T();
	}
};

} // namespace Lab6
