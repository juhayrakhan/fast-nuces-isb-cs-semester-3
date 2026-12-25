#pragma once
#include "mytest.h"
#include "../3_MultiDimArray.h"

namespace Lab3 {

void test_MatchTables() {
	int a[5][5], b[5][5];
	for (int i = 0; i < 5; ++i)
		for (int j = 0; j < 5; ++j) { a[i][j] = i * 5 + j; b[i][j] = i * 5 + j; }
	EXPECT_TRUE(matchTables(a, b));

	for (int k = 0; k < 5; ++k) b[k][k] = -1;
	EXPECT_TRUE(matchTables(a, b));

	b[0][1] = -1;
	EXPECT_FALSE(matchTables(a, b));

	EXPECT_TRUE(matchTables(a, b, 19));
	EXPECT_FALSE(matchTables(a, b, 20));

	// bingo card variant: threshold 15
	char c1[5][5], c2[5][5];
	for (int i = 0; i < 5; ++i)
		for (int j = 0; j < 5; ++j) { c1[i][j] = 'A' + i; c2[i][j] = (i < 3) ? 'A' + i : 'z'; }
	EXPECT_TRUE(matchTables(c1, c2, 15));
	c2[0][0] = 'z';
	EXPECT_FALSE(matchTables(c1, c2, 15));
}

void test_Determinant() {
	int m[3][3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } };
	EXPECT_EQ(calculateDeterminant(m), 0);
	int m2[3][3] = { { 2, 0, 1 }, { 1, 3, 2 }, { 1, 1, 2 } };
	EXPECT_EQ(calculateDeterminant(m2), 6);
	int m3[3][3] = { { 6, 1, 1 }, { 4, -2, 5 }, { 2, 8, 7 } };
	EXPECT_EQ(calculateDeterminant(m3), -306);
	double d[3][3] = { { 1.5, 0, 0 }, { 0, 2.0, 0 }, { 0, 0, 4.0 } };
	EXPECT_DOUBLE_EQ(calculateDeterminant(d), 12.0);
	int id[3][3] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
	EXPECT_EQ(calculateDeterminant(id), 1);
}

void test_EuclideanNorm() {
	int a[2][2] = { { 3, 4 }, { 2, 1 } };
	EXPECT_DOUBLE_EQ(calculateEuclideanNorm(a), 5.477225575051661);
	double b[1][2] = { { 3.0, 4.0 } };
	EXPECT_DOUBLE_EQ(calculateEuclideanNorm(b), 5.0);
	int z[2][3] = { { 0, 0, 0 }, { 0, 0, 0 } };
	EXPECT_DOUBLE_EQ(calculateEuclideanNorm(z), 0.0);
	int n[2][2] = { { -3, -4 }, { 0, 0 } };
	EXPECT_DOUBLE_EQ(calculateEuclideanNorm(n), 5.0);
}

void test_ManhattanNorm() {
	int a[2][2] = { { -3, 4 }, { 2, -1 } };
	EXPECT_EQ(calculateManhattanNorm(a), 10);
	double b[2][3] = { { -1.5, 2.5, 0.0 }, { 3.0, -3.0, 1.0 } };
	EXPECT_DOUBLE_EQ(calculateManhattanNorm(b), 11.0);
	int z[1][3] = { { 0, 0, 0 } };
	EXPECT_EQ(calculateManhattanNorm(z), 0);
}

void test_SpiralOrder() {
	int m[3][4] = { { 1, 4, 7, 10 }, { 2, 5, 8, 11 }, { 3, 6, 9, 12 } };
	int size = 0;
	int* r = spiralOrder(m, size);
	ASSERT_EQ(size, 12);
	int e[12] = { 1, 4, 7, 10, 11, 12, 9, 6, 3, 2, 5, 8 };
	for (int i = 0; i < 12; ++i) EXPECT_EQ(r[i], e[i]);
	delete[] r;

	int sq[3][3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } };
	r = spiralOrder(sq, size);
	ASSERT_EQ(size, 9);
	int e2[9] = { 1, 2, 3, 6, 9, 8, 7, 4, 5 };
	for (int i = 0; i < 9; ++i) EXPECT_EQ(r[i], e2[i]);
	delete[] r;

	int row[1][4] = { { 1, 2, 3, 4 } };
	r = spiralOrder(row, size);
	ASSERT_EQ(size, 4);
	for (int i = 0; i < 4; ++i) EXPECT_EQ(r[i], i + 1);
	delete[] r;

	int col[3][1] = { { 1 }, { 2 }, { 3 } };
	r = spiralOrder(col, size);
	ASSERT_EQ(size, 3);
	for (int i = 0; i < 3; ++i) EXPECT_EQ(r[i], i + 1);
	delete[] r;

	int tall[4][2] = { { 1, 2 }, { 3, 4 }, { 5, 6 }, { 7, 8 } };
	r = spiralOrder(tall, size);
	ASSERT_EQ(size, 8);
	int e3[8] = { 1, 2, 4, 6, 8, 7, 5, 3 };
	for (int i = 0; i < 8; ++i) EXPECT_EQ(r[i], e3[i]);
	delete[] r;
}

void test_BoundaryOrder() {
	int m[3][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 }, { 9, 10, 11, 12 } };
	int size = 0;
	int* r = boundaryOrder(m, size);
	ASSERT_EQ(size, 10);
	int e[10] = { 1, 2, 3, 4, 8, 12, 11, 10, 9, 5 };
	for (int i = 0; i < 10; ++i) EXPECT_EQ(r[i], e[i]);
	delete[] r;

	int sq[4][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 }, { 9, 10, 11, 12 }, { 13, 14, 15, 16 } };
	r = boundaryOrder(sq, size);
	ASSERT_EQ(size, 12);
	int e2[12] = { 1, 2, 3, 4, 8, 12, 16, 15, 14, 13, 9, 5 };
	for (int i = 0; i < 12; ++i) EXPECT_EQ(r[i], e2[i]);
	delete[] r;

	int row[1][3] = { { 7, 8, 9 } };
	r = boundaryOrder(row, size);
	ASSERT_EQ(size, 3);
	for (int i = 0; i < 3; ++i) EXPECT_EQ(r[i], 7 + i);
	delete[] r;

	int col[3][1] = { { 4 }, { 5 }, { 6 } };
	r = boundaryOrder(col, size);
	ASSERT_EQ(size, 3);
	for (int i = 0; i < 3; ++i) EXPECT_EQ(r[i], 4 + i);
	delete[] r;
}

void test_RotateMatrix() {
	int m[3][3] = { { 3, 4, 2 }, { 5, 6, 1 }, { 7, 8, 9 } };
	rotateMatrix90DegreesClockwise(m);
	int e[3][3] = { { 7, 5, 3 }, { 8, 6, 4 }, { 9, 1, 2 } };
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j) EXPECT_EQ(m[i][j], e[i][j]);

	int s[2][2] = { { 1, 2 }, { 3, 4 } };
	rotateMatrix90DegreesClockwise(s);
	EXPECT_EQ(s[0][0], 3);
	EXPECT_EQ(s[0][1], 1);
	EXPECT_EQ(s[1][0], 4);
	EXPECT_EQ(s[1][1], 2);

	int f[4][4];
	for (int i = 0; i < 4; ++i)
		for (int j = 0; j < 4; ++j) f[i][j] = i * 4 + j;
	for (int k = 0; k < 4; ++k) rotateMatrix90DegreesClockwise(f);
	for (int i = 0; i < 4; ++i)
		for (int j = 0; j < 4; ++j) EXPECT_EQ(f[i][j], i * 4 + j);

	double d[1][1] = { { 2.5 } };
	rotateMatrix90DegreesClockwise(d);
	EXPECT_DOUBLE_EQ(d[0][0], 2.5);
}

void test_FlipMatrix() {
	int m[3][3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } };
	flipMatrixHorizontally(m);
	int e[3][3] = { { 3, 2, 1 }, { 6, 5, 4 }, { 9, 8, 7 } };
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j) EXPECT_EQ(m[i][j], e[i][j]);

	int r[2][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 } };
	flipMatrixHorizontally(r);
	EXPECT_EQ(r[0][0], 4);
	EXPECT_EQ(r[0][3], 1);
	EXPECT_EQ(r[1][1], 7);
	EXPECT_EQ(r[1][2], 6);

	char c[1][1] = { { 'x' } };
	flipMatrixHorizontally(c);
	EXPECT_EQ(c[0][0], 'x');
}

void test_TraceAndAntiDiagonal() {
	int m[3][3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } };
	EXPECT_EQ(calculateTrace(m), 15);
	EXPECT_EQ(calculateAntiDiagonalProduct(m), 3 * 5 * 7);
	double d[3][3] = { { 1.5, 0, 2 }, { 0, 2.0, 0 }, { 4, 0, 0.5 } };
	EXPECT_DOUBLE_EQ(calculateTrace(d), 4.0);
	EXPECT_DOUBLE_EQ(calculateAntiDiagonalProduct(d), 16.0);
	int n[3][3] = { { -1, 0, -2 }, { 0, -3, 0 }, { -4, 0, -5 } };
	EXPECT_EQ(calculateTrace(n), -9);
	EXPECT_EQ(calculateAntiDiagonalProduct(n), -24);
}

void test_LowestCGPA() {
	double g[3][4] = { { 3.0, 3.0, 3.0, 3.0 }, { 2.0, 2.5, 3.0, 2.5 }, { 4.0, 3.5, 3.5, 3.0 } };
	EXPECT_DOUBLE_EQ(computeCGPAsAndFindLowest(g, 3), 2.5);
	double h[2][2] = { { 4.0, 4.0 }, { 3.0, 3.5 } };
	EXPECT_DOUBLE_EQ(computeCGPAsAndFindLowest(h, 2), 3.25);
	double one[1][3] = { { 1.0, 2.0, 3.0 } };
	EXPECT_DOUBLE_EQ(computeCGPAsAndFindLowest(one, 1), 2.0);
	double eq[2][2] = { { 3.0, 3.0 }, { 3.0, 3.0 } };
	EXPECT_DOUBLE_EQ(computeCGPAsAndFindLowest(eq, 2), 3.0);
}

void test_TopStudentPercentage() {
	int marks[3][4] = { { 80, 90, 70, 60 }, { 95, 85, 90, 100 }, { 50, 60, 70, 80 } };
	double pct[3] = { 0, 0, 0 };
	int top = -1;
	double best = computePercentagesAndFindHighest(marks, 3, pct, top);
	EXPECT_EQ(top, 1);
	EXPECT_DOUBLE_EQ(best, 92.5);
	EXPECT_DOUBLE_EQ(pct[0], 75.0);
	EXPECT_DOUBLE_EQ(pct[1], 92.5);
	EXPECT_DOUBLE_EQ(pct[2], 65.0);

	int tie[2][2] = { { 50, 70 }, { 60, 60 } };
	double p2[2] = { 0, 0 };
	computePercentagesAndFindHighest(tie, 2, p2, top);
	EXPECT_EQ(top, 0);
	EXPECT_DOUBLE_EQ(p2[1], 60.0);

	double dm[1][3] = { { 99.5, 100.0, 98.5 } };
	double p3[1] = { 0 };
	EXPECT_DOUBLE_EQ(computePercentagesAndFindHighest(dm, 1, p3, top), 99.333333333);
	EXPECT_EQ(top, 0);
}

void test_PlayerStatistics() {
	int runs[3][4] = { { 10, 20, 30, 40 }, { 0, 0, 0, 0 }, { 5, 5, 5, 6 } };
	int total[3] = { -1, -1, -1 };
	double avg[3] = { -1, -1, -1 };
	computeStatistics(runs, 3, total, avg);
	EXPECT_EQ(total[0], 100);
	EXPECT_EQ(total[1], 0);
	EXPECT_EQ(total[2], 21);
	EXPECT_DOUBLE_EQ(avg[0], 25.0);
	EXPECT_DOUBLE_EQ(avg[1], 0.0);
	EXPECT_DOUBLE_EQ(avg[2], 5.25);

	double goals[2][2] = { { 1.5, 2.5 }, { 3.0, 0.0 } };
	double gt[2] = { 0, 0 };
	double ga[2] = { 0, 0 };
	computeStatistics(goals, 2, gt, ga);
	EXPECT_DOUBLE_EQ(gt[0], 4.0);
	EXPECT_DOUBLE_EQ(ga[1], 1.5);
}

void test_SortPlayers() {
	int totals[4] = { 10, 30, 20, 30 };
	int idx[4] = { -1, -1, -1, -1 };
	sortPlayersByTotalRuns(totals, idx, 4);
	int e[4] = { 1, 3, 2, 0 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(idx[i], e[i]);
	EXPECT_EQ(totals[0], 10);
	EXPECT_EQ(totals[1], 30);
	EXPECT_EQ(totals[2], 20);
	EXPECT_EQ(totals[3], 30);

	double t2[3] = { 1.5, 0.5, 2.5 };
	int i2[3] = { 0, 0, 0 };
	sortPlayersByTotalRuns(t2, i2, 3);
	EXPECT_EQ(i2[0], 2);
	EXPECT_EQ(i2[1], 0);
	EXPECT_EQ(i2[2], 1);
}

void test_SelectTopPlayers() {
	int totals[12];
	for (int i = 0; i < 12; ++i) totals[i] = i * 10;
	int idx[12];
	for (int i = 0; i < 12; ++i) idx[i] = 11 - i;
	int top[10];
	for (int i = 0; i < 10; ++i) top[i] = -1;
	int n = selectTopPlayers(totals, idx, 12, 10, top);
	EXPECT_EQ(n, 10);
	for (int i = 0; i < 10; ++i) EXPECT_EQ(top[i], 11 - i);

	int top2[10];
	for (int i = 0; i < 10; ++i) top2[i] = -1;
	int n2 = selectTopPlayers(totals, idx, 4, 10, top2);
	EXPECT_EQ(n2, 4);
	EXPECT_EQ(top2[3], 8);
	EXPECT_EQ(top2[4], -1);
}

void test_ClassRecords() {
	ClassRecords<int, 3, 10> c;
	int s1[3] = { 80, 70, 90 };
	int s2[3] = { 60, 95, 90 };
	int s3[3] = { 75, 50, 85 };
	EXPECT_TRUE(c.addStudent(1001, s1));
	EXPECT_TRUE(c.addStudent(1002, s2));
	EXPECT_TRUE(c.addStudent(1003, s3));
	ASSERT_EQ(c.getCount(), 3);
	EXPECT_EQ(c.getRollNo(1), 1002);

	EXPECT_EQ(c.quizHigh(1), 80);
	EXPECT_EQ(c.quizHighRoll(1), 1001);
	EXPECT_EQ(c.quizLow(1), 60);
	EXPECT_EQ(c.quizLowRoll(1), 1002);
	EXPECT_EQ(c.quizHigh(2), 95);
	EXPECT_EQ(c.quizHighRoll(2), 1002);
	EXPECT_EQ(c.quizLow(2), 50);
	EXPECT_EQ(c.quizLowRoll(2), 1003);
	EXPECT_EQ(c.quizHigh(3), 90);
	EXPECT_EQ(c.quizHighRoll(3), 1001);

	EXPECT_DOUBLE_EQ(c.quizAverage(1), 215.0 / 3);
	EXPECT_DOUBLE_EQ(c.quizAverage(2), 215.0 / 3);
	EXPECT_DOUBLE_EQ(c.quizAverage(3), 265.0 / 3);
	EXPECT_DOUBLE_EQ(c.overallAverage(), 695.0 / 9);

	EXPECT_DOUBLE_EQ(c.highestQuizAverage(), 265.0 / 3);
	EXPECT_EQ(c.highestQuizAverageNo(), 3);
	EXPECT_DOUBLE_EQ(c.lowestQuizAverage(), 215.0 / 3);
	EXPECT_EQ(c.lowestQuizAverageNo(), 1);

	EXPECT_EQ(c.studentHigh(0), 90);
	EXPECT_EQ(c.studentHighQuiz(0), 3);
	EXPECT_EQ(c.studentLow(0), 70);
	EXPECT_EQ(c.studentLowQuiz(0), 2);
	EXPECT_EQ(c.studentHigh(1), 95);
	EXPECT_EQ(c.studentHighQuiz(1), 2);
	EXPECT_EQ(c.studentLow(1), 60);
	EXPECT_EQ(c.studentLowQuiz(1), 1);
	EXPECT_EQ(c.studentLow(2), 50);
	EXPECT_EQ(c.studentLowQuiz(2), 2);

	ClassRecords<int, 3, 2> small;
	EXPECT_TRUE(small.addStudent(1, s1));
	EXPECT_TRUE(small.addStudent(2, s2));
	EXPECT_FALSE(small.addStudent(3, s3));
	EXPECT_EQ(small.getCount(), 2);

	ClassRecords<double, 2, 5> d;
	double a[2] = { 5.5, 7.5 };
	double b[2] = { 6.5, 7.5 };
	d.addStudent(2001, a);
	d.addStudent(2002, b);
	EXPECT_DOUBLE_EQ(d.quizHigh(1), 6.5);
	EXPECT_EQ(d.quizHighRoll(2), 2001);
	EXPECT_EQ(d.studentHighQuiz(0), 2);
	EXPECT_DOUBLE_EQ(d.overallAverage(), 6.75);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.MatchTables", test_MatchTables },
		{ "Q2.ClassRecords", test_ClassRecords },
		{ "Q3.Determinant", test_Determinant },
		{ "Q4.EuclideanNorm", test_EuclideanNorm },
		{ "Q5.SpiralOrder", test_SpiralOrder },
		{ "Q6.LowestCGPA", test_LowestCGPA },
		{ "Q7.PlayerStatistics", test_PlayerStatistics },
		{ "Q7.SortPlayers", test_SortPlayers },
		{ "Q7.SelectTopPlayers", test_SelectTopPlayers },
		{ "Q8.RotateMatrix90", test_RotateMatrix },
		{ "Q9.TraceAndAntiDiagonal", test_TraceAndAntiDiagonal },
		{ "Q10.ManhattanNorm", test_ManhattanNorm },
		{ "Q11.BoundaryOrder", test_BoundaryOrder },
		{ "Q12.TopStudentPercentage", test_TopStudentPercentage },
		{ "Q13.FlipMatrixHorizontally", test_FlipMatrix }
	};
	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab3

inline int Test3_MultiDimArray() {
	return Lab3::RunTests();
}
