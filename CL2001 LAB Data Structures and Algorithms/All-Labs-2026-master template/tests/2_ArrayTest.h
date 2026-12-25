#pragma once
#include "mytest.h"
#include "../2_Array.h"

namespace Lab2 {

void test_FindMostFrequent() {
	int a[7] = { 1, 3, 2, 3, 3, 2, 1 };
	EXPECT_EQ(findMostFrequentElement(a, 7), 3);
	int single[1] = { 42 };
	EXPECT_EQ(findMostFrequentElement(single, 1), 42);
	int tie[6] = { 5, 7, 7, 5, 9, 9 };
	EXPECT_EQ(findMostFrequentElement(tie, 6), 5);
	char c[5] = { 'a', 'b', 'b', 'c', 'b' };
	EXPECT_EQ(findMostFrequentElement(c, 5), 'b');
	string s[5] = { "ali", "sara", "sara", "ali", "sara" };
	EXPECT_TRUE(findMostFrequentElement(s, 5) == "sara");
	EXPECT_EQ(a[0], 1);
	EXPECT_EQ(a[6], 1);
}

void test_RearrangeArray() {
	int a[6] = { 1, 2, 3, 4, 5, 6 };
	rearrangeArray(a, 6);
	int e1[6] = { 6, 1, 5, 2, 4, 3 };
	for (int i = 0; i < 6; ++i) EXPECT_EQ(a[i], e1[i]);

	int b[5] = { 1, 2, 3, 4, 5 };
	rearrangeArray(b, 5);
	int e2[5] = { 5, 1, 4, 2, 3 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(b[i], e2[i]);

	int c[1] = { 9 };
	rearrangeArray(c, 1);
	EXPECT_EQ(c[0], 9);

	int d[2] = { 4, 8 };
	rearrangeArray(d, 2);
	EXPECT_EQ(d[0], 8);
	EXPECT_EQ(d[1], 4);
}

void test_SumOfArrays() {
	int a[4] = { 1, 2, 3, 4 };
	int b[4] = { 10, 20, 30, 40 };
	int* r = sumOfArrays(a, b, 4);
	int e[4] = { 11, 22, 33, 44 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(r[i], e[i]);
	delete[] r;

	double x[3] = { 1.5, -2.5, 0.0 };
	double y[3] = { 2.5, 2.5, 0.25 };
	double* rd = sumOfArrays(x, y, 3);
	EXPECT_DOUBLE_EQ(rd[0], 4.0);
	EXPECT_DOUBLE_EQ(rd[1], 0.0);
	EXPECT_DOUBLE_EQ(rd[2], 0.25);
	delete[] rd;

	EXPECT_EQ(a[3], 4);
	EXPECT_EQ(b[3], 40);
}

void test_RemoveDuplicates() {
	int a[6] = { 1, 2, 2, 3, 1, 4 };
	int n = removeDuplicates(a, 6);
	ASSERT_EQ(n, 4);
	int e[4] = { 1, 2, 3, 4 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(a[i], e[i]);

	int b[3] = { 7, 8, 9 };
	EXPECT_EQ(removeDuplicates(b, 3), 3);

	int c[4] = { 5, 5, 5, 5 };
	EXPECT_EQ(removeDuplicates(c, 4), 1);
	EXPECT_EQ(c[0], 5);

	int d[1] = { 3 };
	EXPECT_EQ(removeDuplicates(d, 1), 1);

	string s[4] = { "x", "y", "x", "z" };
	ASSERT_EQ(removeDuplicates(s, 4), 3);
	EXPECT_TRUE(s[0] == "x");
	EXPECT_TRUE(s[1] == "y");
	EXPECT_TRUE(s[2] == "z");
}

void test_FindSecondLargest() {
	int a[6] = { 12, 35, 1, 10, 34, 1 };
	EXPECT_EQ(findSecondLargest(a, 6), 34);
	int b[4] = { 9, 9, 5, 9 };
	EXPECT_EQ(findSecondLargest(b, 4), 5);
	int c[3] = { 7, 7, 7 };
	EXPECT_EQ(findSecondLargest(c, 3), 7);
	int d[3] = { -4, -9, -1 };
	EXPECT_EQ(findSecondLargest(d, 3), -4);
	double e[4] = { 1.5, 9.25, 9.0, 3.0 };
	EXPECT_DOUBLE_EQ(findSecondLargest(e, 4), 9.0);
	int f[5] = { 1, 2, 3, 4, 5 };
	findSecondLargest(f, 5);
	for (int i = 0; i < 5; ++i) EXPECT_EQ(f[i], i + 1);
}

void test_ReverseArray() {
	int a[5] = { 1, 2, 3, 4, 5 };
	reverseArray(a, 5);
	for (int i = 0; i < 5; ++i) EXPECT_EQ(a[i], 5 - i);

	int b[4] = { 1, 2, 3, 4 };
	reverseArray(b, 4);
	int e[4] = { 4, 3, 2, 1 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(b[i], e[i]);

	int c[1] = { 8 };
	reverseArray(c, 1);
	EXPECT_EQ(c[0], 8);

	char s[3] = { 'a', 'b', 'c' };
	reverseArray(s, 3);
	EXPECT_EQ(s[0], 'c');
	EXPECT_EQ(s[2], 'a');
}

void test_RotateArray() {
	int a[5] = { 1, 2, 3, 4, 5 };
	rotateArray(a, 5, 2);
	int e[5] = { 4, 5, 1, 2, 3 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(a[i], e[i]);

	int b[5] = { 1, 2, 3, 4, 5 };
	rotateArray(b, 5, 0);
	for (int i = 0; i < 5; ++i) EXPECT_EQ(b[i], i + 1);

	int c[5] = { 1, 2, 3, 4, 5 };
	rotateArray(c, 5, 5);
	for (int i = 0; i < 5; ++i) EXPECT_EQ(c[i], i + 1);

	int d[5] = { 1, 2, 3, 4, 5 };
	rotateArray(d, 5, 7);
	for (int i = 0; i < 5; ++i) EXPECT_EQ(d[i], e[i]);

	double f[3] = { 1.5, 2.5, 3.5 };
	rotateArray(f, 3, 1);
	EXPECT_DOUBLE_EQ(f[0], 3.5);
	EXPECT_DOUBLE_EQ(f[1], 1.5);
	EXPECT_DOUBLE_EQ(f[2], 2.5);
}

void test_IsPalindrome() {
	int a[5] = { 1, 2, 3, 2, 1 };
	EXPECT_TRUE(isPalindrome(a, 5));
	int b[4] = { 1, 2, 3, 4 };
	EXPECT_FALSE(isPalindrome(b, 4));
	int c[4] = { 4, 7, 7, 4 };
	EXPECT_TRUE(isPalindrome(c, 4));
	int d[1] = { 9 };
	EXPECT_TRUE(isPalindrome(d, 1));
	int e[4] = { 1, 2, 3, 1 };
	EXPECT_FALSE(isPalindrome(e, 4));
	char s[5] = { 'r', 'a', 'd', 'a', 'r' };
	EXPECT_TRUE(isPalindrome(s, 5));
}

void test_FindMinMax() {
	int a[6] = { 4, -2, 9, 0, 9, -7 };
	int mn = 0, mx = 0;
	findMinMax(a, 6, mn, mx);
	EXPECT_EQ(mn, -7);
	EXPECT_EQ(mx, 9);

	int b[1] = { 5 };
	findMinMax(b, 1, mn, mx);
	EXPECT_EQ(mn, 5);
	EXPECT_EQ(mx, 5);

	double c[4] = { 2.5, 1.25, 8.75, 3.0 };
	double dmn = 0, dmx = 0;
	findMinMax(c, 4, dmn, dmx);
	EXPECT_DOUBLE_EQ(dmn, 1.25);
	EXPECT_DOUBLE_EQ(dmx, 8.75);
}

static bool isWave(const int* a, int n) {
	for (int i = 0; i + 1 < n; ++i) {
		if (i % 2 == 0) { if (!(a[i] >= a[i + 1])) return false; }
		else { if (!(a[i] <= a[i + 1])) return false; }
	}
	return true;
}

void test_ContainerWaveForm() {
	int in[7] = { 10, 5, 6, 3, 2, 20, 100 };
	Container<int> c(in, 7);
	EXPECT_EQ(c.getSize(), 7);
	int* w = c.sortInWaveForm();
	ASSERT_EQ(c.getSize(), 7);
	EXPECT_TRUE(isWave(w, 7));
	int sumIn = 0, sumOut = 0, prodIn = 1, prodOut = 1;
	for (int i = 0; i < 7; ++i) { sumIn += in[i]; sumOut += w[i]; }
	EXPECT_EQ(sumIn, sumOut);
	for (int i = 0; i < 7; ++i) { prodIn += in[i] * in[i]; prodOut += w[i] * w[i]; }
	EXPECT_EQ(prodIn, prodOut);

	int in2[4] = { 1, 2, 3, 4 };
	Container<int> c2(in2, 4);
	int* w2 = c2.sortInWaveForm();
	EXPECT_TRUE(isWave(w2, 4));

	int in3[1] = { 5 };
	Container<int> c3(in3, 1);
	int* w3 = c3.sortInWaveForm();
	EXPECT_EQ(w3[0], 5);

	int in4[5] = { 4, 4, 4, 1, 1 };
	Container<int> c4(in4, 5);
	EXPECT_TRUE(isWave(c4.sortInWaveForm(), 5));
}

void test_ArrayContainer() {
	int in[5] = { 4, 8, 15, 16, 23 };
	ArrayContainer<int> ac(in, 5);
	EXPECT_EQ(ac.calculateSum(), 66);
	EXPECT_DOUBLE_EQ(ac.calculateAverage(), 13.2);
	EXPECT_EQ(ac.findLargest(), 23);

	in[0] = 1000;
	EXPECT_EQ(ac.calculateSum(), 66);

	double d[3] = { 1.5, 2.5, 5.0 };
	ArrayContainer<double> ad(d, 3);
	EXPECT_DOUBLE_EQ(ad.calculateSum(), 9.0);
	EXPECT_DOUBLE_EQ(ad.calculateAverage(), 3.0);
	EXPECT_DOUBLE_EQ(ad.findLargest(), 5.0);

	int neg[3] = { -5, -2, -9 };
	ArrayContainer<int> an(neg, 3);
	EXPECT_EQ(an.findLargest(), -2);
	EXPECT_EQ(an.calculateSum(), -16);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.FindMostFrequentElement", test_FindMostFrequent },
		{ "Q2.RearrangeArray", test_RearrangeArray },
		{ "Q3.SumOfArrays", test_SumOfArrays },
		{ "Q4.ContainerWaveForm", test_ContainerWaveForm },
		{ "Q5.RemoveDuplicates", test_RemoveDuplicates },
		{ "Q6.FindSecondLargest", test_FindSecondLargest },
		{ "Q7.ArrayContainer", test_ArrayContainer },
		{ "Q8.ReverseArray", test_ReverseArray },
		{ "Q9.RotateArray", test_RotateArray },
		{ "Q10.IsPalindrome", test_IsPalindrome },
		{ "Q11.FindMinMax", test_FindMinMax }
	};
	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab2

inline int Test2_Array() {
	return Lab2::RunTests();
}
