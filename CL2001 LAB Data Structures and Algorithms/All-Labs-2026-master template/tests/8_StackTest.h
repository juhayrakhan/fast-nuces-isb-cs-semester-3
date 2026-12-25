#pragma once
#include "mytest.h"
#include "../8_Stack.h"

namespace Lab8 {

void test_StackBasics() {
	Stack<int> s;
	EXPECT_TRUE(s.isEmpty());
	EXPECT_EQ(s.size(), 0);
	s.push(10);
	s.push(20);
	s.push(30);
	EXPECT_FALSE(s.isEmpty());
	EXPECT_EQ(s.size(), 3);
	EXPECT_EQ(s.peek(), 30);
	int out[3] = { 0, 0, 0 };
	s.toArray(out);
	EXPECT_EQ(out[0], 30);
	EXPECT_EQ(out[1], 20);
	EXPECT_EQ(out[2], 10);
	s.pop();
	EXPECT_EQ(s.peek(), 20);
	EXPECT_EQ(s.size(), 2);
	s.clear();
	EXPECT_TRUE(s.isEmpty());
	EXPECT_EQ(s.size(), 0);
	s.push(5);
	EXPECT_EQ(s.peek(), 5);
}

void test_StackEmptyAndTypes() {
	Stack<int> s;
	s.pop();
	EXPECT_TRUE(s.isEmpty());
	EXPECT_EQ(s.size(), 0);
	EXPECT_EQ(s.peek(), 0);
	s.pop();
	s.pop();
	s.push(1);
	EXPECT_EQ(s.peek(), 1);
	s.pop();
	EXPECT_TRUE(s.isEmpty());

	Stack<double> d;
	d.push(1.5);
	d.push(2.5);
	EXPECT_DOUBLE_EQ(d.peek(), 2.5);

	Stack<string> st;
	st.push("a");
	st.push("b");
	EXPECT_EQ(st.peek(), string("b"));
	st.pop();
	EXPECT_EQ(st.peek(), string("a"));

	Stack<char> c;
	c.push('x');
	EXPECT_EQ(c.peek(), 'x');
}

void test_StackLifoOrder() {
	Stack<int> s;
	for (int i = 1; i <= 50; ++i) s.push(i);
	EXPECT_EQ(s.size(), 50);
	for (int i = 50; i >= 1; --i) {
		EXPECT_EQ(s.peek(), i);
		s.pop();
	}
	EXPECT_TRUE(s.isEmpty());
}

void test_IsValid() {
	EXPECT_TRUE(isValid("()[]{}"));
	EXPECT_TRUE(isValid("{[]}"));
	EXPECT_TRUE(isValid("((()))"));
	EXPECT_TRUE(isValid("{[()()]}"));
	EXPECT_TRUE(isValid(""));
	EXPECT_FALSE(isValid("(]"));
	EXPECT_FALSE(isValid("([)]"));
	EXPECT_FALSE(isValid("(("));
	EXPECT_FALSE(isValid("))"));
	EXPECT_FALSE(isValid("}"));
	EXPECT_FALSE(isValid("{[}"));
}

void test_SimplifyPath() {
	EXPECT_EQ(simplifyPath("/home/"), string("/home"));
	EXPECT_EQ(simplifyPath("/home//foo/"), string("/home/foo"));
	EXPECT_EQ(simplifyPath("/../"), string("/"));
	EXPECT_EQ(simplifyPath("/a/./b/../../c/"), string("/c"));
	EXPECT_EQ(simplifyPath("/.../a/../b/c/../d/./"), string("/.../b/d"));
	EXPECT_EQ(simplifyPath("/"), string("/"));
	EXPECT_EQ(simplifyPath("/a/b/c"), string("/a/b/c"));
	EXPECT_EQ(simplifyPath("/a/../../.."), string("/"));
	EXPECT_EQ(simplifyPath("/home/docs/./../photos/"), string("/home/photos"));
}

void test_RemoveKDigits() {
	EXPECT_EQ(removeKDigits("1432219", 3), string("1219"));
	EXPECT_EQ(removeKDigits("10200", 1), string("200"));
	EXPECT_EQ(removeKDigits("10", 2), string("0"));
	EXPECT_EQ(removeKDigits("12136", 3), string("11"));
	EXPECT_EQ(removeKDigits("112", 1), string("11"));
	EXPECT_EQ(removeKDigits("9", 1), string("0"));
	EXPECT_EQ(removeKDigits("12345", 2), string("123"));
	EXPECT_EQ(removeKDigits("54321", 2), string("321"));
	EXPECT_EQ(removeKDigits("1000", 2), string("0"));
}

void test_DailyTemperatures() {
	int t1[8] = { 73, 74, 75, 71, 69, 72, 76, 73 };
	int a1[8];
	for (int i = 0; i < 8; ++i) a1[i] = -1;
	dailyTemperatures(t1, 8, a1);
	int e1[8] = { 1, 1, 4, 2, 1, 1, 0, 0 };
	for (int i = 0; i < 8; ++i) EXPECT_EQ(a1[i], e1[i]);

	int t2[4] = { 30, 40, 50, 60 };
	int a2[4] = { -1, -1, -1, -1 };
	dailyTemperatures(t2, 4, a2);
	int e2[4] = { 1, 1, 1, 0 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(a2[i], e2[i]);

	int t3[3] = { 30, 60, 90 };
	int a3[3] = { -1, -1, -1 };
	dailyTemperatures(t3, 3, a3);
	int e3[3] = { 1, 1, 0 };
	for (int i = 0; i < 3; ++i) EXPECT_EQ(a3[i], e3[i]);

	int t4[4] = { 90, 80, 70, 60 };
	int a4[4] = { -1, -1, -1, -1 };
	dailyTemperatures(t4, 4, a4);
	for (int i = 0; i < 4; ++i) EXPECT_EQ(a4[i], 0);

	int t5[4] = { 50, 50, 50, 51 };
	int a5[4] = { -1, -1, -1, -1 };
	dailyTemperatures(t5, 4, a5);
	int e5[4] = { 3, 2, 1, 0 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(a5[i], e5[i]);
}

void test_IsReachable() {
	int maze[MAX][MAX] = {
		{ 1, 0, 1, 1 },
		{ 1, 1, 0, 1 },
		{ 0, 1, 1, 1 },
		{ 1, 0, 0, 1 }
	};
	EXPECT_TRUE(isReachable(maze, 4, 4, 2, 3));
	EXPECT_FALSE(isReachable(maze, 4, 4, 3, 0));
	EXPECT_TRUE(isReachable(maze, 4, 4, 0, 0));
	EXPECT_TRUE(isReachable(maze, 4, 4, 3, 3));
	EXPECT_FALSE(isReachable(maze, 4, 4, 0, 1));
	EXPECT_TRUE(isReachable(maze, 4, 4, 0, 3));

	int blocked[MAX][MAX] = { { 0, 1 }, { 1, 1 } };
	EXPECT_FALSE(isReachable(blocked, 2, 2, 1, 1));

	int row[MAX][MAX] = { { 1, 1, 1, 1, 1 } };
	EXPECT_TRUE(isReachable(row, 1, 5, 0, 4));

	int split[MAX][MAX] = {
		{ 1, 1, 0, 1 },
		{ 0, 1, 0, 1 },
		{ 0, 1, 0, 1 }
	};
	EXPECT_FALSE(isReachable(split, 3, 4, 2, 3));
	EXPECT_TRUE(isReachable(split, 3, 4, 2, 1));

	// the only route is a long snake that needs the rat to go up as well
	int snake[MAX][MAX] = {
		{ 1, 0, 1, 1, 1 },
		{ 1, 0, 1, 0, 1 },
		{ 1, 1, 1, 0, 1 }
	};
	EXPECT_TRUE(isReachable(snake, 3, 5, 0, 4));
	EXPECT_TRUE(isReachable(snake, 3, 5, 2, 4));
}

void test_Knapsack() {
	int w1[3] = { 10, 20, 30 };
	int v1[3] = { 60, 100, 120 };
	EXPECT_EQ(knapsackBacktracking(w1, v1, 3, 50), 220);
	int w2[4] = { 5, 4, 6, 3 };
	int v2[4] = { 10, 40, 30, 50 };
	EXPECT_EQ(knapsackBacktracking(w2, v2, 4, 10), 90);
	EXPECT_EQ(knapsackBacktracking(w2, v2, 4, 2), 0);
	EXPECT_EQ(knapsackBacktracking(w2, v2, 4, 100), 130);
	int w3[1] = { 5 };
	int v3[1] = { 7 };
	EXPECT_EQ(knapsackBacktracking(w3, v3, 1, 5), 7);
	EXPECT_EQ(knapsackBacktracking(w3, v3, 1, 4), 0);
	int w4[5] = { 1, 3, 4, 5, 2 };
	int v4[5] = { 1, 4, 5, 7, 3 };
	EXPECT_EQ(knapsackBacktracking(w4, v4, 5, 7), 10);
}

void test_LargestRectangleArea() {
	int h1[6] = { 2, 1, 5, 6, 2, 3 };
	EXPECT_EQ(largestRectangleArea(h1, 6), 10);
	int h2[2] = { 2, 4 };
	EXPECT_EQ(largestRectangleArea(h2, 2), 4);
	int h3[1] = { 6 };
	EXPECT_EQ(largestRectangleArea(h3, 1), 6);
	int h4[5] = { 3, 3, 3, 3, 3 };
	EXPECT_EQ(largestRectangleArea(h4, 5), 15);
	int h5[5] = { 5, 4, 3, 2, 1 };
	EXPECT_EQ(largestRectangleArea(h5, 5), 9);
	int h6[5] = { 1, 2, 3, 4, 5 };
	EXPECT_EQ(largestRectangleArea(h6, 5), 9);
	int h7[3] = { 2, 0, 2 };
	EXPECT_EQ(largestRectangleArea(h7, 3), 2);
	EXPECT_EQ(largestRectangleArea(h7, 0), 0);
}

void test_LongestValidParentheses() {
	EXPECT_EQ(longestValidParentheses("(()"), 2);
	EXPECT_EQ(longestValidParentheses(")()())"), 4);
	EXPECT_EQ(longestValidParentheses("()(())"), 6);
	EXPECT_EQ(longestValidParentheses(""), 0);
	EXPECT_EQ(longestValidParentheses("((("), 0);
	EXPECT_EQ(longestValidParentheses("))))"), 0);
	EXPECT_EQ(longestValidParentheses("()(()"), 2);
	EXPECT_EQ(longestValidParentheses("(()())"), 6);
	EXPECT_EQ(longestValidParentheses("()()"), 4);
}

void test_Calculate() {
	EXPECT_EQ(calculate("1 + 1"), 2);
	EXPECT_EQ(calculate(" 2-1 + 2 "), 3);
	EXPECT_EQ(calculate("(1+(4+5+2)-3)+(6+8)"), 23);
	EXPECT_EQ(calculate("-(2+3)"), -5);
	EXPECT_EQ(calculate("2-(5-6)"), 3);
	EXPECT_EQ(calculate("42"), 42);
	EXPECT_EQ(calculate("10-20"), -10);
	EXPECT_EQ(calculate("1-(2-(3-(4-5)))"), 3);
	EXPECT_EQ(calculate("100 + 200 - (50 - 25)"), 275);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.StackBasics", test_StackBasics },
		{ "Q1.StackEmptyAndTypes", test_StackEmptyAndTypes },
		{ "Q1.StackLifoOrder", test_StackLifoOrder },
		{ "Q2.IsValid", test_IsValid },
		{ "Q3.SimplifyPath", test_SimplifyPath },
		{ "Q4.RemoveKDigits", test_RemoveKDigits },
		{ "Q5.DailyTemperatures", test_DailyTemperatures },
		{ "Q6.IsReachable", test_IsReachable },
		{ "Q7.Knapsack", test_Knapsack },
		{ "Q8.LargestRectangleArea", test_LargestRectangleArea },
		{ "Q9.LongestValidParentheses", test_LongestValidParentheses },
		{ "Q10.Calculate", test_Calculate }
	};
	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab8

inline int Test8_Stack() {
	return Lab8::RunTests();
}
