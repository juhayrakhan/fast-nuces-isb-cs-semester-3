#pragma once

namespace Lab2 {

// ===========================================================================
// 1. ARRAY FUNCTION TEMPLATES
// ===========================================================================

/*
 * Requirement: findMostFrequentElement
 * Return the element of `arr` (size >= 1) that occurs the most number of times.
 * If several elements are tied for the highest count, return the one whose
 * FIRST occurrence is earliest in the array.
 * The array must not be modified. Must work for int, double, char and string.
 */
template <typename T>
T findMostFrequentElement(T arr[], int size) {
	return T();
}

/*
 * Requirement: rearrangeArray
 * `arr` is sorted in ASCENDING order and holds positive integers.
 * Rearrange it IN PLACE so that the order becomes:
 * max, min, 2nd max, 2nd min, 3rd max, 3rd min, ...
 * Example: {1,2,3,4,5,6} -> {6,1,5,2,4,3}
 *          {1,2,3,4,5}   -> {5,1,4,2,3}
 * size == 0 or 1: leave the array untouched.
 */
template <typename T>
void rearrangeArray(T arr[], int size) {
}

/*
 * Requirement: sumOfArrays
 * Given two arrays of the same length `size`, dynamically allocate and return a
 * new array `res` where res[i] = arr1[i] + arr2[i]. The inputs are not modified.
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
T* sumOfArrays(const T arr1[], const T arr2[], int size) {
	return 0;
}

/*
 * Requirement: removeDuplicates
 * Remove duplicate elements from `arr` IN PLACE, keeping only the first
 * occurrence of every value and preserving the original relative order.
 * The unique values must occupy arr[0 .. newSize-1]. Return newSize.
 * Example: {1,2,2,3,1,4} -> arr starts with {1,2,3,4}, returns 4.
 * size == 0 returns 0.
 */
template <typename T>
int removeDuplicates(T arr[], int size) {
	return 0;
}

/*
 * Requirement: findSecondLargest
 * Return the second largest DISTINCT value in `arr` (size >= 1) WITHOUT sorting
 * the array (single pass / no sort). The array must not be modified.
 * If the array holds only one distinct value, return that value.
 * Example: {12, 35, 1, 10, 34, 1} -> 34, {7, 7, 7} -> 7
 */
template <typename T>
T findSecondLargest(T arr[], int size) {
	return T();
}

/*
 * Requirement: reverseArray
 * Reverse the elements of `arr` IN PLACE without using another array.
 * Example: {1,2,3,4,5} -> {5,4,3,2,1}. size 0 or 1: nothing changes.
 */
template <typename T>
void reverseArray(T arr[], int size) {
}

/*
 * Requirement: rotateArray
 * Rotate `arr` to the RIGHT by `k` positions IN PLACE.
 * Example: {1,2,3,4,5}, k = 2 -> {4,5,1,2,3}
 * k may be 0 or larger than `size` (rotation by k % size). k >= 0.
 */
template <typename T>
void rotateArray(T arr[], int size, int k) {
}

/*
 * Requirement: isPalindrome
 * Return true if the array reads the same from left to right and right to left.
 * Example: {1,2,3,2,1} -> true, {1,2,3,4} -> false.
 * An empty array and a single element array are palindromes.
 */
template <typename T>
bool isPalindrome(const T arr[], int size) {
	return 0;
}

/*
 * Requirement: findMinMax
 * Find the minimum and maximum elements of `arr` (size >= 1) and store them in
 * the reference parameters `min` and `max`. The array is not modified.
 */
template <typename T>
void findMinMax(T arr[], int size, T& min, T& max) {
}


// ===========================================================================
// 2. CLASS TEMPLATES
// ===========================================================================

/*
 * Requirement: Container<T> (Template class) - wave form
 * Stores its own dynamically allocated COPY of an input array.
 * - Constructor Container(const T input[], int size): allocates `arr` and copies
 *   the `size` input elements.
 * - Destructor: frees `arr`.
 * - getSize(): returns the number of elements.
 * - sortInWaveForm(): rearranges the stored array so that it is in wave form
 *       arr[0] >= arr[1] <= arr[2] >= arr[3] <= arr[4] >= ...
 *   and returns the pointer to the stored array (`arr`). The returned pointer is
 *   owned by the container and must NOT be deleted by the caller.
 *   The result must contain exactly the same elements as the input (any valid
 *   wave arrangement is accepted).
 * Copying of Container objects is not tested.
 */
template <typename T>
class Container {
private:
	T* arr;
	int size;

public:
	Container(const T input[], int size) {}

	~Container() {
	}

	int getSize() const {
		return 0;
	}

	T* sortInWaveForm() {
		return 0;
	}
};

/*
 * Requirement: ArrayContainer<T> (Template class)
 * Stores a dynamically allocated copy of an input array.
 * - Constructor: allocates memory for `size` elements and copies `input`.
 * - Destructor: releases the memory.
 * - calculateSum(): returns the sum of all elements (type T).
 * - calculateAverage(): returns the average as a double (sum / size).
 * - findLargest(): returns the largest element.
 * Copying of ArrayContainer objects is not tested.
 */
template <typename T>
class ArrayContainer {
private:
	T* arr;
	int size;

public:
	ArrayContainer(T input[], int size) {}

	~ArrayContainer() {
	}

	T calculateSum() {
		return T();
	}

	double calculateAverage() {
		return 0;
	}

	T findLargest() {
		return T();
	}
};

} // namespace Lab2
