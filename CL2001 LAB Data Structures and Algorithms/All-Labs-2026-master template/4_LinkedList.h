#pragma once
#include <string>

namespace Lab4 {

// ===========================================================================
// 1. ARRAY BASED LIST  (ArrayList<T>)
// ===========================================================================

/*
 * Requirement: ArrayList<T> (Template class) - core operations
 * Array based list backed by a dynamically allocated array.
 * - Constructor: ArrayList(int size) allocates an array of `size` slots,
 *   capacity = size, count = 0.
 * - Destructor: frees the array.
 * - isFull(): true if count >= capacity.
 * - isEmpty(): true if count == 0.
 * - getSize(): returns the number of stored elements (count).
 * - insert(index, value): valid index range is 0..count (inclusive). Shifts
 *   elements right to open a slot. Returns false (list unchanged) if the list
 *   is full or the index is out of range; otherwise inserts and returns true.
 * - remove(index): valid index range is 0..count-1. Shifts elements left to
 *   close the gap. Returns false (list unchanged) if the list is empty or the
 *   index is out of range; otherwise removes and returns true.
 * - search(value): linear search, returns the index of the FIRST match or -1.
 * - get(index): returns the element at `index` (0..count-1). If the list is
 *   empty or the index is out of range, returns -1 (as T) instead.
 *   (Do not print anything.)
 * - replace(index, value): overwrites the element at `index` (0..count-1) and
 *   returns true. If the list is empty or the index is out of range, returns
 *   false and leaves the list unchanged.
 *
 * The functions listed in Requirements 2 and 3 below are also members of this
 * same class.
 */
template <typename T>
class ArrayList {
private:
	T* arr;
	int capacity;
	int count;

public:
	ArrayList(int size) {
	}

	~ArrayList() {
	}

	bool isFull() const {
		return true;
	}

	bool isEmpty() const {
		return false;
	}

	int getSize() const {
		return 0;
	}

	bool insert(int index, T value) {
		return 0;
	}

	bool remove(int index) {
		return 0;
	}

	int search(T value) const {
		return 0;
	}

	T get(int index) const {
		return T();
	}

	bool replace(int index, T value) {
		return 0;
	}

	/*
	 * Requirement: ArrayList::reverse
	 * Reverse the order of the stored elements IN PLACE (no second array).
	 * [10, 20, 30, 40] -> [40, 30, 20, 10]. Empty / single element lists are
	 * left unchanged.
	 */
	void reverse() {
	}

	/*
	 * Requirement: ArrayList::removeDuplicates
	 * Keep only the FIRST occurrence of every value, preserve the relative
	 * order, shift the remaining elements left to close the gaps and update
	 * count. Return the number of duplicate elements that were removed.
	 * [10, 20, 10, 30, 20, 10] -> [10, 20, 30], returns 3.
	 */
	int removeDuplicates() {
		return 0;
	}

	/*
	 * Requirement: ArrayList::findMinMax
	 * Traverse the list once and store the smallest value in `minVal` and the
	 * largest value in `maxVal` (by reference). If the list is empty, leave
	 * `minVal` and `maxVal` UNCHANGED. (Do not print anything.)
	 */
	void findMinMax(T& minVal, T& maxVal) const {
	}

	/*
	 * Requirement: ArrayList::rotateLeft
	 * Rotate the elements to the LEFT by k positions (k >= 0).
	 * If k > count use k % count. If the list is empty return false and leave
	 * it unchanged; otherwise rotate and return true.
	 * [1, 2, 3, 4, 5] rotateLeft(2) -> [3, 4, 5, 1, 2].
	 */
	bool rotateLeft(int k) {
		return 0;
	}
};


// ===========================================================================
// 2. SINGLY LINKED LIST  (Node<T> / LinkedList<T>)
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
 * Requirement: LinkedList<T> (Template class) - basic operations
 * Singly linked list. `head` and `counter` are PUBLIC because the tests build
 * and inspect lists directly through them.
 * - Constructor: empty list (head = nullptr, counter = 0).
 * - Destructor: frees every node (no leaks).
 * - insertAtHead(item): insert a new node at the start. counter++.
 * - insertAtTail(item): insert a new node at the end (works on an empty list).
 *   counter++.
 * - insertAfter(itemToInsert, existingItem): find the FIRST node holding
 *   existingItem and insert a new node holding itemToInsert right after it.
 *   Returns true on success, false if existingItem is not found (list
 *   unchanged). counter++ on success.
 * - insertBefore(itemToInsert, existingItem): find the FIRST node holding
 *   existingItem and insert a new node holding itemToInsert right before it
 *   (handle the head case). Returns true on success, false if existingItem is
 *   not found. counter++ on success.
 * - isEmpty(): true if the list has no elements.
 * - search(item): 0-based index of the first node holding item, or -1.
 * - toString(): replaces print(). Returns the elements in order, each followed
 *   by " -> ", ending with "NULL". Example: "10 -> 20 -> 30 -> NULL".
 *   An empty list returns "NULL". Use std::to_string for the elements.
 *
 * Every member function listed in the requirements below belongs to this
 * class too. Unless stated otherwise they must not allocate new nodes, must
 * keep `counter` correct and must leave head/next pointers consistent.
 */
template <typename T>
class LinkedList {
public:
	Node<T>* head;
	int counter;

	LinkedList() {
	}

	~LinkedList() {
	}

	void insertAtHead(T item) {
	}

	void insertAtTail(T item) {
	}

	bool insertAfter(T itemToInsert, T existingItem) {
		return 0;
	}

	bool insertBefore(T itemToInsert, T existingItem) {
		return 0;
	}

	bool isEmpty() const {
		return false;
	}

	int search(T item) const {
		return 0;
	}

	std::string toString() const {
		return std::string();
	}

	/*
	 * Requirement: reverseKGroup
	 * Reverse the nodes of the list k at a time (by relinking) and update
	 * head. If the final remaining block has fewer than k nodes, leave it in
	 * its original order. k <= 1 leaves the list unchanged.
	 * 10,20,30,40,50,60,70,80 with k = 3 -> 30,20,10,60,50,40,70,80
	 */
	void reverseKGroup(int k) {
	}

	/*
	 * Requirement: segregateEvenOdd (intended for integer T)
	 * Rearrange so ALL even values come before ALL odd values, preserving the
	 * original relative order inside each group. No new nodes, no auxiliary
	 * container: relink pointers only.
	 * 17,15,8,12,10,5,4,1,7 -> 8,12,10,4,17,15,5,1,7
	 */
	void segregateEvenOdd() {
	}

	/*
	 * Requirement: pairwiseSwap
	 * Swap every two adjacent NODES by altering pointers (NOT by swapping the
	 * data). Update head. With an odd number of nodes the last one stays.
	 * 1,2,3,4,5 -> 2,1,4,3,5
	 */
	void pairwiseSwap() {
	}

	/*
	 * Requirement: calculateSumAndAverage
	 * Traverse the list, store the sum of all node values in `sum` and the
	 * mean in `average`. If the list is empty set BOTH to 0.0.
	 */
	void calculateSumAndAverage(double& sum, double& average) {
	}

	/*
	 * Requirement: isPalindrome
	 * Return true if the list reads the same forwards and backwards (an
	 * empty or one-node list is a palindrome). Intended approach: slow/fast
	 * pointers, reverse the second half in place, compare, then RESTORE the
	 * list to its original structure before returning. After the call the list
	 * must be exactly as it was.
	 */
	bool isPalindrome() {
		return 0;
	}

	/*
	 * Requirement: reorderList
	 * Reorder in place: L0 -> L1 -> ... -> Ln-1 -> Ln becomes
	 * L0 -> Ln -> L1 -> Ln-1 -> L2 -> Ln-2 -> ... Pointer rewiring only,
	 * node data must not be overwritten.
	 * 1,2,3,4,5 -> 1,5,2,4,3        1,2,3,4 -> 1,4,2,3
	 */
	void reorderList() {
	}

	/*
	 * Requirement: countFrequency
	 * Return how many nodes hold a value equal to `target`.
	 * 10,20,10,30,10 with target 10 -> 3
	 */
	int countFrequency(T target) {
		return 0;
	}

	/*
	 * Requirement: findMinMax
	 * Traverse the list once and store the smallest value in `minVal` and the
	 * largest in `maxVal`. If the list is empty leave both UNCHANGED.
	 */
	void findMinMax(T& minVal, T& maxVal) {
	}

	/*
	 * Requirement: rotateRight
	 * Rotate the list to the RIGHT by k places (k >= 0). If k >= length use
	 * k % length. Empty and one-node lists are unchanged.
	 * 1,2,3,4,5 with k = 2 -> 4,5,1,2,3
	 */
	void rotateRight(int k) {
	}
};

/*
 * Requirement: addTwoNumbers
 * `l1` and `l2` are the heads of two non-empty lists, each node holding one
 * digit (0-9) of a non-negative number in REVERSE order (the 1's place is the
 * head). Return the head of a NEW list (freshly allocated nodes, the caller
 * deletes them) holding the sum in the same reverse-order convention. The
 * input lists must not be modified. Propagate the carry across lists of
 * unequal length, and a final carry creates one extra node.
 * 2->4->3 (342) + 5->6->4 (465) = 7->0->8 (807)
 */
template <typename T>
Node<T>* addTwoNumbers(Node<T>* l1, Node<T>* l2) {
	return nullptr;
}

} // namespace Lab4
