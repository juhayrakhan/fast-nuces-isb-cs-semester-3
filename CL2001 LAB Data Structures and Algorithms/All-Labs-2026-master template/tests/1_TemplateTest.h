#pragma once
#include "mytest.h"
#include "../1_Template.h"

struct Q1SetFixture {
	double A[9] = { 10.43, 4.3, 5.61, 6.90, 11.57, 12.11, 3.8, 2.4, 9.5 };
	int sizeA = 9;
	double B[13] = { 11.01, 12.34, 16.5, 3.8, 8.1, 2.4, 9.11, 12.11, 6.75,
					 10.43, 20.2, 2.1, 4.3 };
	int sizeB = 13;
};

void test_SymmetricDifferenceUnique() {
	Q1SetFixture f;
	int resultSize = 0;
	double* diff = symmetricDifferenceSets(f.A, f.sizeA, f.B, f.sizeB, resultSize);

	double common[5] = { 3.8, 4.3, 12.11, 2.4, 10.43 };
	for (int i = 0; i < 5; ++i) {
		EXPECT_FALSE(elementExists(diff, resultSize, common[i]));
	}
	EXPECT_TRUE(elementExists(diff, resultSize, 5.61));
	EXPECT_TRUE(elementExists(diff, resultSize, 16.5));
	delete[] diff;
}

void test_SymmetricDifferenceSelfEmpty() {
	Q1SetFixture f;
	int resultSize = -1;
	double* diff = symmetricDifferenceSets(f.A, f.sizeA, f.A, f.sizeA, resultSize);
	EXPECT_EQ(resultSize, 0);
	delete[] diff;
}

void test_UnionSets() {
	Q1SetFixture f;
	int resultSize = 0;
	double* u = unionSets(f.A, f.sizeA, f.B, f.sizeB, resultSize);
	EXPECT_EQ(resultSize, 9 + 13 - 5);
	EXPECT_TRUE(elementExists(u, resultSize, 5.61));
	EXPECT_TRUE(elementExists(u, resultSize, 16.5));
	EXPECT_TRUE(elementExists(u, resultSize, 9.5));
	delete[] u;
}

void test_IntersectionSets() {
	Q1SetFixture f;
	int resultSize = 0;
	double* inter = intersectionSets(f.A, f.sizeA, f.B, f.sizeB, resultSize);
	EXPECT_EQ(resultSize, 5);
	double common[5] = { 10.43, 4.3, 3.8, 2.4, 12.11 };
	for (int i = 0; i < 5; ++i) {
		EXPECT_TRUE(elementExists(inter, resultSize, common[i]));
	}
	EXPECT_FALSE(elementExists(inter, resultSize, 5.61));
	delete[] inter;
}

void test_AreDisjoint() {
	Q1SetFixture f;
	EXPECT_FALSE(areDisjoint(f.A, f.sizeA, f.B, f.sizeB));
	double C[2] = { 1000.1, 2000.2 };
	EXPECT_TRUE(areDisjoint(f.A, f.sizeA, C, 2));
}

void test_CartesianProduct() {
	int small1[2] = { 1, 2 };
	int small2[3] = { 3, 4, 5 };
	Pair<int>* product = cartesianProductSets(small1, 2, small2, 3);
	int expFirst[6] = { 1, 1, 1, 2, 2, 2 };
	int expSecond[6] = { 3, 4, 5, 3, 4, 5 };
	for (int i = 0; i < 6; ++i) {
		EXPECT_EQ(product[i].first, expFirst[i]);
		EXPECT_EQ(product[i].second, expSecond[i]);
	}
	delete[] product;
}

void test_IsSubset() {
	Q1SetFixture f;
	double sub[3] = { 3.8, 2.4, 12.11 };
	EXPECT_TRUE(isSubset(sub, 3, f.B, f.sizeB));
	double notSub[2] = { 5.61, 100.0 };
	EXPECT_FALSE(isSubset(notSub, 2, f.B, f.sizeB));
}

void test_ElementExists() {
	Q1SetFixture f;
	EXPECT_TRUE(elementExists(f.A, f.sizeA, 9.5));
	EXPECT_FALSE(elementExists(f.A, f.sizeA, 999.9));
}

void test_RemoveDupsStringsNames() {
	const char* names[4] = { "sara", "mary", "larry", "sara" };
	int resultSize = 0;
	const char** dedup = RemoveDups(names, 4, resultSize);
	ASSERT_EQ(resultSize, 3);
	EXPECT_EQ(dedup[0], "sara");
	EXPECT_EQ(dedup[1], "mary");
	EXPECT_EQ(dedup[2], "larry");
	delete[] dedup;
}

void test_RemoveDupsStringsSubjects() {
	const char* subjects[4] = { "Math", "OOP", "DataStructure", "OOP" };
	int resultSize = 0;
	const char** dedup = RemoveDups(subjects, 4, resultSize);
	ASSERT_EQ(resultSize, 3);
	EXPECT_EQ(dedup[0], "Math");
	EXPECT_EQ(dedup[1], "OOP");
	EXPECT_EQ(dedup[2], "DataStructure");
	delete[] dedup;
}

void test_RemoveDupsInts() {
	int sections[5] = { 2, 3, 1, 3, 4 };
	int resultSize = 0;
	int* dedup = RemoveDups(sections, 5, resultSize);
	ASSERT_EQ(resultSize, 4);
	int expected[4] = { 2, 3, 1, 4 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(dedup[i], expected[i]);
	delete[] dedup;

	int noDup[3] = { 7, 8, 9 };
	int noDupSize = 0;
	int* same = RemoveDups(noDup, 3, noDupSize);
	EXPECT_EQ(noDupSize, 3);
	delete[] same;
}

void test_IsInRange() {
	EXPECT_TRUE(isInRange(5, 1, 10));
	EXPECT_FALSE(isInRange(15, 1, 10));
	EXPECT_TRUE(isInRange(1, 1, 10));
	EXPECT_TRUE(isInRange(10, 1, 10));
	EXPECT_TRUE(isInRange(5.5, 1.0, 10.0));
	EXPECT_FALSE(isInRange(10.5, 1.0, 10.0));
	EXPECT_TRUE(isInRange('m', 'a', 'z'));
	EXPECT_FALSE(isInRange('5', 'a', 'z'));
}

void test_MaxOfThree() {
	EXPECT_EQ(maxOfThree(3, 7, 5), 7);
	EXPECT_EQ(maxOfThree(-1, -5, -3), -1);
	EXPECT_DOUBLE_EQ(maxOfThree(2.5, 9.9, 4.4), 9.9);
	EXPECT_EQ(maxOfThree('a', 'z', 'm'), 'z');
	EXPECT_EQ(maxOfThree(4, 4, 4), 4);
}

void test_Power() {
	EXPECT_EQ(power(2, 10), 1024);
	EXPECT_EQ(power(5, 3), 125);
	EXPECT_EQ(power(9, 0), 1);
	EXPECT_EQ(power(7, 1), 7);
	EXPECT_DOUBLE_EQ(power(2.5, 2), 6.25);
}

void test_SwapValues() {
	int ia = 5, ib = 10;
	swapValues(ia, ib);
	EXPECT_EQ(ia, 10);
	EXPECT_EQ(ib, 5);

	const char* sa = "hello";
	const char* sb = "world";
	swapValues(sa, sb);
	EXPECT_EQ(sa, "world");
	EXPECT_EQ(sb, "hello");

	double da = 1.5, db = 2.5;
	swapValues(da, db);
	EXPECT_DOUBLE_EQ(da, 2.5);
	EXPECT_DOUBLE_EQ(db, 1.5);
}

void test_AbsDifference() {
	EXPECT_EQ(absDifference(10, 4), 6);
	EXPECT_EQ(absDifference(4, 10), 6);
	EXPECT_EQ(absDifference(-5, -10), 5);
	unsigned int ua = 3, ub = 10;
	EXPECT_EQ(absDifference(ua, ub), 7u);
	EXPECT_DOUBLE_EQ(absDifference(2.5, 7.5), 5.0);
}

void test_BankAccountT() {
	BankAccountT<int> accInt(100);
	accInt.deposit(50);
	EXPECT_EQ(accInt.getBalance(), 150);
	EXPECT_FALSE(accInt.withdraw(200));
	EXPECT_EQ(accInt.getBalance(), 150);

	BankAccountT<double> accDbl(200.0);
	EXPECT_TRUE(accDbl.withdraw(50.0));
	EXPECT_DOUBLE_EQ(accDbl.getBalance(), 150.0);
	EXPECT_FALSE(accDbl.withdraw(500.0));
	EXPECT_DOUBLE_EQ(accDbl.getBalance(), 150.0);
}

void test_Rectangle() {
	Rectangle<int> r(4, 5);
	EXPECT_EQ(r.area(), 20);
	EXPECT_EQ(r.perimeter(), 18);
	EXPECT_FALSE(r.isSquare());

	Rectangle<int> sq(5, 5);
	EXPECT_TRUE(sq.isSquare());

	Rectangle<double> rd(2.0, 3.0);
	rd.scale(2.0);
	EXPECT_DOUBLE_EQ(rd.getWidth(), 4.0);
	EXPECT_DOUBLE_EQ(rd.getHeight(), 6.0);
	EXPECT_DOUBLE_EQ(rd.area(), 24.0);
}

void test_Container() {
	Container<int> c(3);
	EXPECT_FALSE(c.isFull());
	EXPECT_EQ(c.getCount(), 0);

	c.insert(10);
	c.insert(20);
	EXPECT_EQ(c.getCount(), 2);
	EXPECT_TRUE(c.search(10));
	EXPECT_TRUE(c.search(20));
	EXPECT_FALSE(c.search(99));

	c.insert(30);
	EXPECT_TRUE(c.isFull());
	c.insert(40);
	EXPECT_EQ(c.getCount(), 3);
	EXPECT_FALSE(c.search(40));

	c.remove(20);
	EXPECT_EQ(c.getCount(), 2);
	EXPECT_TRUE(c.search(10));
	EXPECT_TRUE(c.search(30));
	EXPECT_FALSE(c.search(20));
	EXPECT_FALSE(c.isFull());

	c.remove(42);
	EXPECT_EQ(c.getCount(), 2);
}

int Test1_Template() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1Set.SymmetricDifferenceUnique", test_SymmetricDifferenceUnique },
		{ "Q1Set.SymmetricDifferenceSelfEmpty", test_SymmetricDifferenceSelfEmpty },
		{ "Q1Set.UnionSets", test_UnionSets },
		{ "Q1Set.IntersectionSets", test_IntersectionSets },
		{ "Q1Set.AreDisjoint", test_AreDisjoint },
		{ "Q1Set.CartesianProduct", test_CartesianProduct },
		{ "Q1Set.IsSubset", test_IsSubset },
		{ "Q1Set.ElementExists", test_ElementExists },
		{ "RemoveDups.StringsNames", test_RemoveDupsStringsNames },
		{ "RemoveDups.StringsSubjects", test_RemoveDupsStringsSubjects },
		{ "RemoveDups.Ints", test_RemoveDupsInts },
		{ "IsInRange.All", test_IsInRange },
		{ "MaxOfThree.All", test_MaxOfThree },
		{ "Power.All", test_Power },
		{ "SwapValues.All", test_SwapValues },
		{ "AbsDifference.All", test_AbsDifference },
		{ "BankAccountT.All", test_BankAccountT },
		{ "Rectangle.All", test_Rectangle },
		{ "Container.All", test_Container }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}
