#pragma once
#include <string>

namespace Lab13 {

// ===========================================================================
// 1. BINARY HEAPS (MinHeap / MaxHeap)
// ===========================================================================
//
// Both heaps are array based with the ROOT AT INDEX 1 (index 0 unused):
//   left(i) = 2i, right(i) = 2i + 1, parent(i) = i / 2.
// Nothing is printed: whatever the handout "printed" is returned through the
// copyToArray / copyLevel accessors.
// "Empty heap" sentinel: deleteMin/getMin/deleteMax/getMax return
// static_cast<T>(-1) when the heap is empty.
// You may NOT use priority_queue, make_heap, push_heap, pop_heap, sort, set,
// multiset or map. Only the heaps below are allowed in the later questions.

/*
 * Requirement: MinHeap<T>
 * - MinHeap(int capacity): empty heap that can hold `capacity` keys
 *   (dynamically allocated array of capacity + 1 slots). Destructor frees it.
 * - bool insert(T key): adds key at the end and percolates it up.
 *   Returns true, or false (heap unchanged) if the heap is full. Duplicates
 *   are allowed. O(log n).
 * - T deleteMin(): removes and returns the smallest key (last key moves to the
 *   root and percolates down towards the SMALLER child). Returns
 *   static_cast<T>(-1) if empty. O(log n).
 * - T getMin() const: smallest key without removing it, or static_cast<T>(-1)
 *   if empty.
 * - void buildHeap(const T arr[], int n): throws away the current content,
 *   copies the n keys (n <= capacity) in the given order into heap[1..n] and
 *   calls percolate down for i = n/2 down to 1. O(n).
 * - int buildHeapWithSteps(const T arr[], int n, int stepIndices[]): works like
 *   buildHeap, and additionally writes, for every call of percolate down in
 *   the order performed, the index i into stepIndices[0], [1], ...
 *   (the caller guarantees room for n/2 entries). Returns how many were
 *   written (n / 2).
 * - int getSize() const / bool isEmpty() const / bool isFull() const.
 * - int copyToArray(T out[]) const: copies heap[1..size] into out[0..size-1]
 *   (the array view of the heap, i.e. the level order) and returns size.
 * - int getLevelCount() const: number of levels of the tree (0 for empty,
 *   1 for a single key, 3 for 6 keys...).
 * - int copyLevel(int level, T out[]) const: copies the keys of level `level`
 *   (0 = root level, level L holds indexes 2^L .. 2^(L+1)-1) into out[] left to
 *   right and returns how many there are (0 if the level does not exist).
 * - static bool isMinHeap(const T arr[], int n): true if arr[1..n] (index 0 is
 *   NOT used) satisfies the min-heap order (parent <= children). Does not
 *   modify arr. n == 0 or 1 -> true.
 */
template <typename T>
class MinHeap {
private:
	T* heap;
	int capacity;
	int size;

public:
	MinHeap(int cap) {}

	~MinHeap() {}

	bool insert(T key) {
		return 0;
	}

	T deleteMin() {
		return T();
	}

	T getMin() const {
		return T();
	}

	void buildHeap(const T arr[], int n) {
	}

	int buildHeapWithSteps(const T arr[], int n, int stepIndices[]) {
		return 0;
	}

	int getSize() const {
		return 0;
	}

	bool isEmpty() const {
		return 0;
	}

	bool isFull() const {
		return 0;
	}

	int copyToArray(T out[]) const {
		return 0;
	}

	int getLevelCount() const {
		return 0;
	}

	int copyLevel(int level, T out[]) const {
		return 0;
	}

	static bool isMinHeap(const T arr[], int n) {
		return 0;
	}
};

/*
 * Requirement: MaxHeap<T>
 * Same as MinHeap<T> with the comparisons reversed (largest key at the root):
 * insert, deleteMax (returns static_cast<T>(-1) if empty), getMax (same
 * sentinel), buildHeap, getSize, isEmpty, isFull, copyToArray, getLevelCount,
 * copyLevel. (buildHeapWithSteps / isMinHeap are NOT required for MaxHeap.)
 */
template <typename T>
class MaxHeap {
private:
	T* heap;
	int capacity;
	int size;

public:
	MaxHeap(int cap) {}

	~MaxHeap() {}

	bool insert(T key) {
		return 0;
	}

	T deleteMax() {
		return T();
	}

	T getMax() const {
		return T();
	}

	void buildHeap(const T arr[], int n) {
	}

	int getSize() const {
		return 0;
	}

	bool isEmpty() const {
		return 0;
	}

	bool isFull() const {
		return 0;
	}

	int copyToArray(T out[]) const {
		return 0;
	}

	int getLevelCount() const {
		return 0;
	}

	int copyLevel(int level, T out[]) const {
		return 0;
	}
};


// ===========================================================================
// 2. PROBLEMS SOLVED WITH YOUR HEAPS
// ===========================================================================

/*
 * Requirement: findKthLargest
 * Return the k-th largest value of arr[0..n-1] (1 <= k <= n); equal values
 * count separately ({5,5,4}: 1st = 5, 2nd = 5, 3rd = 4). Do not sort and do not
 * modify arr: build a MaxHeap with buildHeap, call deleteMax k-1 times and
 * return getMax().
 */
template <typename T>
T findKthLargest(const T arr[], int n, int k) {
	return T();
}

/*
 * Requirement: lastStoneWeight
 * Put all stones in a MaxHeap (buildHeap). While two or more stones remain,
 * take the two heaviest y >= x; if y != x insert y - x. Return the weight of
 * the last remaining stone, or 0 if no stone is left. n >= 0 (n == 0 -> 0).
 */
inline int lastStoneWeight(const int stones[], int n) {
	return 0;
}

/*
 * Requirement: pickGifts
 * Given n positive piles arr[0..n-1] and k seconds: in every second take the
 * pile with the largest size x and replace it by floor(sqrt(x)) (100 -> 10,
 * 64 -> 8, 10 -> 3, 1 -> 1). Return the total number of gifts left after k
 * seconds (as long long). Use a MaxHeap: one deleteMax and one insert per
 * second, O(log n) each. Do not modify arr. (Compute floor(sqrt) yourself,
 * e.g. with an integer loop/binary search: <cmath> is not available.)
 */
inline long long pickGifts(const int arr[], int n, int k) {
	return 0;
}

/*
 * Requirement: MedianFinder
 * Receives numbers one by one and returns the median of all numbers received
 * so far (middle number, or the average of the two middle numbers when the
 * count is even). Do not sort. Use a MaxHeap `low` (smaller half) and a MinHeap
 * `high` (larger half):
 *   1. if low is empty or num <= low.getMax() insert num into low, otherwise
 *      into high;
 *   2. if low.getSize() > high.getSize() + 1 move low's max to high;
 *   3. if high.getSize() > low.getSize() move high's min to low.
 * - MedianFinder(int maxNumbers): the most numbers that will ever be added
 *   (capacity of the heaps, the tests never exceed it).
 * - void addNum(int num)
 * - double findMedian() const: median of the numbers added so far
 *   (0.0 if none were added).
 */
class MedianFinder {
private:
	MaxHeap<int> low;
	MinHeap<int> high;

public:
	MedianFinder(int maxNumbers) : low(maxNumbers), high(maxNumbers) {}

	void addNum(int num) {
	}

	double findMedian() const {
		return 0.0;
	}
};

/*
 * Requirement: KthLargest
 * Streaming k-th highest mark. Keep a MinHeap of AT MOST k elements, so add()
 * is O(log k) and memory O(k) no matter how many marks are added.
 * - KthLargest(int k, const int nums[], int n): k >= 1; the n (>= 0) marks that
 *   already exist.
 * - int add(int val): adds the mark and returns the k-th largest mark among all
 *   marks added so far (including the constructor's), or -1 if fewer than k
 *   marks exist.
 */
class KthLargest {
private:
	MinHeap<int> heap;
	int k;

public:
	KthLargest(int kk, const int nums[], int n) : heap(kk) {}

	int add(int val) {
		return 0;
	}
};

/*
 * Requirement: Rearranger
 * Arrange the letters of a word so that no two neighbouring letters are equal.
 * - Rearranger(std::string s): s has 1..500 lowercase letters 'a'..'z'; counts
 *   how often each letter appears.
 * - std::string rearrange() const: returns a string using exactly the letters
 *   of s with no two equal letters adjacent, or "IMPOSSIBLE".
 * The result must be built one character at a time by this deterministic rule:
 *   1. take the letter with the MOST remaining copies that differs from the
 *      last placed letter (first character: no restriction);
 *   2. on equal counts take the SMALLER letter;
 *   3. if the only letters left equal the last placed letter -> "IMPOSSIBLE".
 * Use a max-heap of (count, letter) pairs (larger count on top, for equal
 * counts the smaller letter on top). O(n log 26).
 * e.g. "aab" -> "aba", "aaab" -> "IMPOSSIBLE", "aaabbc" -> "ababac".
 */
class Rearranger {
private:
	std::string word;

public:
	Rearranger(std::string s) {}

	std::string rearrange() const {
		return "";
	}
};

/*
 * Requirement: topThreeProducts
 * For an array A[0..n-1] (values 0..1000000), return a dynamically allocated
 * array R of n long long values where R[i] is the product of the largest,
 * second largest and third largest value among A[0..i] (equal values count as
 * different elements), or -1 if fewer than 3 elements exist (i < 2).
 * Use a max-heap (or heaps) of your own, each answer in O(log n): do not sort
 * the prefix again. (Caller frees with delete[].)
 */
inline long long* topThreeProducts(const int A[], int n) {
	return 0;
}

/*
 * Requirement: maxTicketEarning
 * A stadium has m rows, row i has X[i] empty seats. n fans buy one ticket each,
 * one after another; the price of a ticket equals the number of empty seats of
 * the row the fan picks at that moment, and every fan picks the row with the
 * most empty seats (that row then has one seat less). Return the maximum money
 * earned (long long). The sum of X is greater than n. Use a MaxHeap, O(log m)
 * per ticket. Do not modify X.
 */
inline long long maxTicketEarning(const int X[], int m, int n) {
	return 0;
}

/*
 * Requirement: furthestBuilding
 * You start at building 0 of heights[0..n-1] and walk to the next building one
 * by one. If the next building is not taller you move for free; if it is
 * taller by d you must spend d bricks OR one ladder. Return the index (from 0)
 * of the furthest building reachable with the given bricks and ladders used in
 * the best way. Hint: keep a MinHeap of the climbs that got a ladder; when it
 * holds more climbs than there are ladders, pay for the smallest one with
 * bricks. O(n log L).
 */
inline int furthestBuilding(const int heights[], int n, int bricks, int ladders) {
	return 0;
}

/*
 * Requirement: mostBookedRoom
 * n rooms numbered 0..n-1 and m meetings [starts[i], ends[i]) (all starts
 * different and given in INCREASING order of start). Meetings are assigned in
 * that order:
 *   Rule 1: a meeting gets the free room with the lowest number;
 *   Rule 2: if no room is free the meeting is delayed until a room becomes
 *           free, keeping its duration; if several rooms become free at the
 *           same time the lowest number is chosen.
 * A room is free at time t if its current meeting ended at or before t.
 * Return the number of the room that held the most meetings (lowest number on
 * a tie). Use long long for times. Two min-heaps: free room numbers, and busy
 * rooms ordered by (end time, room number).
 */
inline int mostBookedRoom(int n, const int starts[], const int ends[], int m) {
	return 0;
}

/*
 * Requirement: trapRainWater
 * heights is an m x n grid stored row by row (heights[r * n + c]). Water is
 * trapped in low cells surrounded by higher cells and leaves the map through the
 * border cells (4-neighbour flow). Return the total volume of trapped water.
 * Hint: put every border cell in a min-heap ordered by height; repeatedly take
 * the lowest cell, every unvisited neighbour lower than it traps the
 * difference and is pushed with height max(own height, current height).
 * O(mn log(mn)). Grids with m < 3 or n < 3 trap nothing.
 */
inline int trapRainWater(const int heights[], int m, int n) {
	return 0;
}

} // namespace Lab13
