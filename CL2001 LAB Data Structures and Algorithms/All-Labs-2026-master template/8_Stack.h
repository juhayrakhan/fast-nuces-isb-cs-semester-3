#pragma once
#include <string>

namespace Lab8 {

// ===========================================================================
// 1. STACK CLASS (TEMPLATE, SINGLY LINKED LIST)
// ===========================================================================

/*
 * Node<T> is GIVEN to you (do not change it). It is the building block of the
 * linked-list stack below.
 */
template <typename T>
struct Node {
	T data;
	Node* next;
	Node(const T& d) : data(d), next(nullptr) {}
};

/*
 * Requirement: Stack<T> (Template class, singly linked list, top = head)
 * - Stack(): creates an empty stack.
 * - ~Stack(): frees every remaining node (no leaks).
 * - push(item): adds `item` on top of the stack.
 * - pop(): removes the top element. If the stack is empty, do nothing
 *   (no exception is thrown in this version).
 * - peek(): returns the top element WITHOUT removing it. If the stack is
 *   empty, return T() (a default value).
 * - clear(): removes all elements (stack becomes empty and can be reused).
 * - isEmpty(): true if the stack has no elements, false otherwise.
 * - size(): number of elements currently stored.
 * - toArray(out): "print" replacement. Copies the elements from TOP to BOTTOM
 *   into the caller-provided array `out` (out[0] is the top). The caller
 *   guarantees `out` has room for size() elements. Empty stack -> writes nothing.
 *   Example: push 10, 20, 30 -> out = {30, 20, 10}.
 */
template <typename T>
class Stack {
private:
	Node<T>* head;

public:
	Stack() : head(nullptr) {}

	~Stack() {
	}

	void push(const T& item) {
	}

	void pop() {
	}

	T peek() const {
		return T();
	}

	void clear() {
	}

	bool isEmpty() const {
		return false;
	}

	int size() const {
		return 0;
	}

	void toArray(T out[]) const {
	}
};


// ===========================================================================
// 2. STACK APPLICATIONS
// ===========================================================================

/*
 * Requirement: isValid (Valid Parentheses)
 * `s` contains only the characters ( ) { } [ ]. Return true only if every
 * opening bracket is closed by the SAME type of bracket in the CORRECT order.
 * Use a Stack<char>. The empty string is valid.
 *   "()[]{}" -> true     "{[]}" -> true
 *   "(]" -> false (wrong type)   "([)]" -> false (wrong order)
 *   "((" -> false (never closed) "))" -> false (nothing to close)
 */
inline bool isValid(std::string s) {
	return 0;
}

/*
 * Requirement: simplifyPath (Simplify Path)
 * Convert an absolute path into its canonical form.
 * - "."  means current folder: ignore it.
 * - ".." means go up one folder (at the root "/" it does nothing).
 * - Several slashes in a row ("//") count as one.
 * - Names such as "..." are normal folder names.
 * The result starts with one '/' and has no trailing '/' (except the root "/").
 *   "/home/" -> "/home"            "/home//foo/" -> "/home/foo"
 *   "/../" -> "/"                  "/a/./b/../../c/" -> "/c"
 *   "/.../a/../b/c/../d/./" -> "/.../b/d"
 */
inline std::string simplifyPath(std::string path) {
	return "";
}

/*
 * Requirement: removeKDigits (Remove K Digits)
 * `num` is a string of digits. Erase exactly `k` digits so that the remaining
 * digits (same order) form the SMALLEST possible number, returned as a string.
 * The result must not have leading zeros (unless it is just "0"). If every
 * digit is erased the result is "0".
 *   ("1432219", 3) -> "1219"   ("10200", 1) -> "200"
 *   ("10", 2) -> "0"           ("12136", 3) -> "11"
 * Assume 1 <= k <= num.length().
 */
inline std::string removeKDigits(std::string num, int k) {
	return "";
}

/*
 * Requirement: dailyTemperatures (Daily Temperatures)
 * temperatures[0..n-1] holds the temperature of each day. Fill the
 * caller-provided array answer[0..n-1] so that answer[i] is the number of days
 * to wait after day i for a WARMER (strictly greater) temperature, or 0 if
 * no warmer day ever comes. Use a stack (single pass).
 *   [73,74,75,71,69,72,76,73] -> [1,1,4,2,1,1,0,0]
 *   [30,40,50,60] -> [1,1,1,0]      [30,60,90] -> [1,1,0]
 */
inline void dailyTemperatures(int temperatures[], int n, int answer[]) {
}

/*
 * Requirement: isReachable (Rat in a Maze)
 * The rat starts at (0,0) of an N x M maze (1 = open, 0 = dead end). It moves
 * up/down/left/right (no diagonals) and cannot enter a 0 cell. Return true if
 * the food at (fx, fy) (row fx, column fy) can be reached, false otherwise.
 * If (0,0) itself is 0 the rat cannot move: return false.
 * You must use a Stack<Cell> (NO recursion) and a visited 2D array.
 *   maze = 1 0 1 1      Food (2,3) -> true
 *          1 1 0 1      Food (3,0) -> false (its neighbours are dead ends)
 *          0 1 1 1
 *          1 0 0 1
 */
const int MAX = 10;

struct Cell {
	int x;
	int y;
};

inline bool isReachable(int maze[MAX][MAX], int N, int M, int fx, int fy) {
	return 0;
}

/*
 * Requirement: knapsackBacktracking (0/1 Knapsack)
 * weights[] and values[] describe numItems (1..20) items; the bag holds at
 * most `capacity` (1..100). Every item is taken once or not at all. Return the
 * MAXIMUM total value that fits. Solve with backtracking using a stack
 * (no recursion, no vectors).
 *   w={10,20,30}, v={60,100,120}, cap=50 -> 220
 *   w={5,4,6,3},  v={10,40,30,50},  cap=10 -> 90
 */
inline int knapsackBacktracking(int weights[], int values[], int numItems, int capacity) {
	return 0;
}

/*
 * Requirement: largestRectangleArea (Largest Rectangle in Histogram)
 * heights[0..n-1] are building heights, each 1 unit wide. Return the area of
 * the largest rectangle that fits inside the skyline. O(n) with a stack.
 *   [2,1,5,6,2,3] -> 10     [2,4] -> 4     [6] -> 6
 * n == 0 -> 0.
 */
inline int largestRectangleArea(int heights[], int n) {
	return 0;
}

/*
 * Requirement: longestValidParentheses (Longest Valid Parentheses)
 * `s` contains only '(' and ')'. Return the length of the longest continuous
 * substring that is a perfectly matched parentheses string.
 *   "(()" -> 2     ")()())" -> 4     "()(())" -> 6     "" -> 0
 */
inline int longestValidParentheses(std::string s) {
	return 0;
}

/*
 * Requirement: calculate (Basic Calculator)
 * `s` is a valid expression with non-negative whole numbers, '+', '-',
 * brackets ( ) and spaces. A '-' may come before a bracket, e.g. -(2+3).
 * Return the integer result. Do NOT use any built-in expression evaluator.
 *   "1 + 1" -> 2          " 2-1 + 2 " -> 3
 *   "(1+(4+5+2)-3)+(6+8)" -> 23     "-(2+3)" -> -5     "2-(5-6)" -> 3
 */
inline int calculate(std::string s) {
	return 0;
}

} // namespace Lab8
