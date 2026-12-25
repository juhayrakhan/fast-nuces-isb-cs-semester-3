#pragma once

// ===========================================================================
// 1. SET OPERATIONS
// ===========================================================================

/*
 * Requirement: elementExists
 * Check whether a given element exists in an array/set of size `size`.
 * Return true if found, false otherwise.
 */
template <typename T>
bool elementExists(const T arr[], int size, T target) {
	return 0;
}

/*
 * Requirement: symmetricDifferenceSets
 * Given two sets A (sizeA) and B (sizeB), dynamically allocate and return a new
 * array containing only the elements unique to either A or B (elements common
 * to both must NOT appear). Update `resultSize` with the number of elements in
 * the returned array. If A and B are identical, `resultSize` must be 0.
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
T* symmetricDifferenceSets(const T A[], int sizeA, const T B[], int sizeB, int& resultSize) {
	return 0;
}

/*
 * Requirement: unionSets
 * Given two sets A (sizeA) and B (sizeB), dynamically allocate and return a new
 * array containing all unique elements from both sets.
 * Update `resultSize` with the total count of unique elements.
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
T* unionSets(const T A[], int sizeA, const T B[], int sizeB, int& resultSize) {
	return 0;
}

/*
 * Requirement: intersectionSets
 * Given two sets A (sizeA) and B (sizeB), dynamically allocate and return a new
 * array containing only the elements common to both sets.
 * Update `resultSize` with the count of common elements.
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
T* intersectionSets(const T A[], int sizeA, const T B[], int sizeB, int& resultSize) {
	return 0;
}

/*
 * Requirement: areDisjoint
 * Return true if sets A (sizeA) and B (sizeB) share NO common elements,
 * and false if they share at least one element.
 */
template <typename T>
bool areDisjoint(const T A[], int sizeA, const T B[], int sizeB) {
	return 0;
}

/*
 * Requirement: cartesianProductSets
 * Given two sets A (sizeA) and B (sizeB), dynamically allocate and return an
 * array of pair<T, T> (matching std::pair layout: first, second) of size
 * (sizeA * sizeB) containing all ordered pairs (A[i], B[j]) in order.
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
struct Pair {
	T first;
	T second;
};

template <typename T>
Pair<T>* cartesianProductSets(const T A[], int sizeA, const T B[], int sizeB) {
	return 0;
}

/*
 * Requirement: isSubset
 * Return true if every element in array `sub` (sizeSub) exists in array `set`
 * (sizeSet). Return false otherwise.
 */
template <typename T>
bool isSubset(const T sub[], int sizeSub, const T set[], int sizeSet) {
	return 0;
}


// ===========================================================================
// 2. FUNCTION TEMPLATES
// ===========================================================================

/*
 * Requirement: RemoveDups
 * Given an array `arr` of size `size` (tested with string and int), dynamically
 * allocate and return a new array with duplicate elements removed while
 * preserving the order of first occurrence. Update `resultSize` with the new
 * array's length. If there are no duplicates, return all elements with the
 * same size.
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
T* RemoveDups(const T arr[], int size, int& resultSize) {
	return 0;
}

/*
 * Requirement: isInRange
 * Return true if `value` is inclusively between `low` and `high`
 * (low <= value <= high), false otherwise.
 * Must work for int, double, and char.
 */
template <typename T>
bool isInRange(T value, T low, T high) {
	return 0;
}

/*
 * Requirement: maxOfThree
 * Return the largest of the three values `a`, `b`, and `c`.
 * Must work for int (including negatives and equal values), double, and char.
 */
template <typename T>
T maxOfThree(T a, T b, T c) {
	return 0;
}

/*
 * Requirement: power
 * Calculate and return `base` raised to the power of `exp` (base^exp).
 * - exp == 0 must return 1.
 * - exp == 1 must return base.
 * - Must work for integer and double bases.
 */
template <typename T>
T power(T base, int exp) {
	return 0;
}

/*
 * Requirement: swapValues
 * Swap the values of variables `a` and `b` by reference.
 * Must work for int, string, and double.
 */
template <typename T>
void swapValues(T& a, T& b) {
}

/*
 * Requirement: absDifference
 * Return the non-negative absolute difference between `a` and `b`.
 * Must work for signed int (positive/negative), unsigned int (avoid underflow),
 * and double.
 */
template <typename T>
T absDifference(T a, T b) {
	return 0;
}


// ===========================================================================
// 3. CLASSES & CLASS TEMPLATES
// ===========================================================================

/*
 * Requirement: BankAccountT<T> (Template class)
 * Generic bank account class that works with int and double balances.
 * - Constructor: initializes balance with `initialBalance` of type T.
 * - deposit(T amount): adds `amount` to balance (void).
 * - withdraw(T amount): if balance >= amount, deducts `amount` and returns true.
 *   Otherwise, leaves balance unchanged and returns false.
 * - getBalance(): returns current balance of type T.
 */
template <typename T>
class BankAccountT {
private:
	T balance;
public:
	BankAccountT(T initialBalance){}

	void deposit(T amount) {
	}

	bool withdraw(T amount) {
		return 0;
	}

	T getBalance() const {
		return 0;
	}
};

/*
 * Requirement: Rectangle<T> (Template class)
 * Represent a rectangle with width and height of generic type T (int, double).
 * - Constructor: initializes width and height.
 * - area(): returns width * height.
 * - perimeter(): returns 2 * (width + height).
 * - scale(T factor): multiplies both width and height by `factor`.
 * - getWidth() / getHeight(): return current width and height.
 * - isSquare(): returns true if width == height, false otherwise.
 */
template <typename T>
class Rectangle {
private:
	T width;
	T height;

public:
	Rectangle(T w, T h) {}

	T area() const {
		return 0;
	}

	T perimeter() const {
		return 0;
	}

	void scale(T factor) {
	}

	T getWidth() const {
		return 0;
	}

	T getHeight() const {
		return 0;
	}

	bool isSquare() const {
		return 0;
	}
};

/*
 * Requirement: Container<T> (Template class)
 * Dynamic fixed-capacity container for storing elements of type T.
 * - Constructor: allocates dynamic array of given `capacity`, initializes count to 0.
 * - isFull(): returns true if count == capacity, false otherwise.
 * - getCount(): returns current number of stored elements.
 * - insert(T value): if not full, inserts `value` and increments count.
 *   If full, ignore the insertion.
 * - search(T value): returns true if `value` exists in the container, false otherwise.
 * - remove(T value): if `value` exists, removes it, shifts subsequent elements
 *   left to fill the gap, and decrements count. If not found, do nothing.
 */
template <typename T>
class Container {
private:
	T* data;
	int capacity;
	int count;

public:
	Container(int cap){
	}

	~Container() {
	}

	bool isFull() const {
		return true;
	}

	int getCount() const {
		return 0;
	}

	void insert(T value) {
		
	}

	bool search(T value) const {
		return 0;
	}

	void remove(T value) {
		
	}
};