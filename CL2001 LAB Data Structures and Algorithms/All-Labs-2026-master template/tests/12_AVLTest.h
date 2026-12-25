#pragma once
#include "mytest.h"
#include "../12_AVL.h"

namespace Lab12 {

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------
inline void expectPreorder(const AVLTree<int>& t, const int* exp, int n) {
	int out[128];
	int got = t.getPreorder(out);
	EXPECT_EQ(got, n);
	for (int i = 0; i < n && i < got; ++i) EXPECT_EQ(out[i], exp[i]);
}

inline void expectRotation(const AVLTree<int>& t, int i, const char* type, int key) {
	EXPECT_EQ(t.getRotationType(i), string(type));
	EXPECT_EQ(t.getRotationKey(i), key);
}

// ---------------------------------------------------------------------------
// Q1: AVLTree insert / preorder / rotation log
// ---------------------------------------------------------------------------
void test_Q1_InsertExample1() {
	AVLTree<int> t;
	int keys[6] = { 10, 20, 30, 40, 50, 25 };
	for (int i = 0; i < 6; ++i) t.insert(keys[i]);
	int exp[6] = { 30, 20, 10, 25, 40, 50 };
	expectPreorder(t, exp, 6);
	ASSERT_EQ(t.getRotationCount(), 3);
	expectRotation(t, 0, "LL", 10);
	expectRotation(t, 1, "LL", 30);
	expectRotation(t, 2, "RL", 20);
	EXPECT_EQ(t.size(), 6);
	EXPECT_EQ(t.getHeight(), 3);
}

void test_Q1_InsertExample2Duplicate() {
	AVLTree<int> t;
	int keys[7] = { 50, 20, 70, 10, 30, 25, 20 };
	for (int i = 0; i < 7; ++i) t.insert(keys[i]);
	int exp[6] = { 30, 20, 10, 25, 50, 70 };
	expectPreorder(t, exp, 6);
	ASSERT_EQ(t.getRotationCount(), 1);
	expectRotation(t, 0, "LR", 50);
	EXPECT_EQ(t.size(), 6);
}

void test_Q1_NoRotations() {
	AVLTree<int> t;
	EXPECT_EQ(t.getRotationCount(), 0);
	EXPECT_EQ(t.size(), 0);
	EXPECT_EQ(t.getHeight(), 0);
	int out[4];
	EXPECT_EQ(t.getPreorder(out), 0);
	t.insert(5);
	EXPECT_EQ(t.getRotationCount(), 0);
	EXPECT_EQ(t.getHeight(), 1);
	t.insert(5);
	EXPECT_EQ(t.size(), 1);
	EXPECT_TRUE(t.contains(5));
	EXPECT_FALSE(t.contains(6));
}

void test_Q1_FourRotationTypes() {
	int ll[3] = { 1, 2, 3 };       // right heavy -> LL (single left)
	int rr[3] = { 3, 2, 1 };       // left heavy  -> RR (single right)
	int lr[3] = { 3, 1, 2 };       // LR
	int rl[3] = { 1, 3, 2 };       // RL
	const char* names[4] = { "LL", "RR", "LR", "RL" };
	int* seqs[4] = { ll, rr, lr, rl };
	int atKey[4] = { 1, 3, 3, 1 };
	int exp[3] = { 2, 1, 3 };
	for (int c = 0; c < 4; ++c) {
		AVLTree<int> t;
		for (int i = 0; i < 3; ++i) t.insert(seqs[c][i]);
		expectPreorder(t, exp, 3);
		ASSERT_EQ(t.getRotationCount(), 1);
		expectRotation(t, 0, names[c], atKey[c]);
	}
}

void test_Q1_SortedInsertStaysBalanced() {
	AVLTree<int> t;
	for (int i = 1; i <= 7; ++i) t.insert(i);
	int exp[7] = { 4, 2, 1, 3, 6, 5, 7 };
	expectPreorder(t, exp, 7);
	EXPECT_EQ(t.getHeight(), 3);
	AVLTree<int> big;
	for (int i = 1; i <= 100; ++i) big.insert(i);
	EXPECT_EQ(big.size(), 100);
	EXPECT_TRUE(big.getHeight() <= 8);
	int out[128];
	EXPECT_EQ(big.getInorder(out), 100);
	for (int i = 0; i < 100; ++i) EXPECT_EQ(out[i], i + 1);
}

void test_Q1_TemplateDouble() {
	AVLTree<double> t;
	t.insert(3.5);
	t.insert(2.5);
	t.insert(1.5);
	double out[4];
	ASSERT_EQ(t.getPreorder(out), 3);
	EXPECT_DOUBLE_EQ(out[0], 2.5);
	EXPECT_DOUBLE_EQ(out[1], 1.5);
	EXPECT_DOUBLE_EQ(out[2], 3.5);
	EXPECT_EQ(t.getRotationType(0), string("RR"));
}

// ---------------------------------------------------------------------------
// Q2: remove
// ---------------------------------------------------------------------------
void test_Q2_RemoveExample() {
	AVLTree<int> t;
	for (int i = 1; i <= 10; ++i) t.insert(i);
	int p0[10] = { 4, 2, 1, 3, 8, 6, 5, 7, 9, 10 };
	expectPreorder(t, p0, 10);
	t.remove(4);
	int p1[9] = { 5, 2, 1, 3, 8, 6, 7, 9, 10 };
	expectPreorder(t, p1, 9);
	t.remove(8);
	int p2[8] = { 5, 2, 1, 3, 9, 6, 7, 10 };
	expectPreorder(t, p2, 8);
	t.remove(10);
	int p3[7] = { 5, 2, 1, 3, 7, 6, 9 };
	expectPreorder(t, p3, 7);
	t.remove(99);
	expectPreorder(t, p3, 7);
	t.remove(1);
	int p4[6] = { 5, 2, 3, 7, 6, 9 };
	expectPreorder(t, p4, 6);
	EXPECT_EQ(t.size(), 6);
	EXPECT_FALSE(t.contains(1));
	EXPECT_TRUE(t.contains(9));
}

void test_Q2_RemoveRecordsRotation() {
	AVLTree<int> t;
	for (int i = 1; i <= 8; ++i) t.insert(i);
	int before = t.getRotationCount();
	t.remove(5);   // node 6 becomes right heavy -> LL at 6
	ASSERT_EQ(t.getRotationCount(), before + 1);
	expectRotation(t, before, "LL", 6);
	int exp[7] = { 4, 2, 1, 3, 7, 6, 8 };
	expectPreorder(t, exp, 7);
}

void test_Q2_RemoveEdgeCases() {
	AVLTree<int> t;
	t.remove(1);                 // empty tree
	EXPECT_EQ(t.size(), 0);
	t.insert(10);
	t.remove(10);                // only node
	EXPECT_EQ(t.size(), 0);
	EXPECT_EQ(t.getHeight(), 0);
	EXPECT_FALSE(t.contains(10));
	t.insert(20);
	t.insert(10);
	t.insert(30);
	t.remove(20);                // root with two children -> successor 30
	int exp[2] = { 30, 10 };
	expectPreorder(t, exp, 2);
	t.remove(30);
	t.remove(10);
	EXPECT_EQ(t.size(), 0);
}

void test_Q2_RemoveEverythingKeepsBalance() {
	AVLTree<int> t;
	for (int i = 1; i <= 31; ++i) t.insert(i);
	EXPECT_EQ(t.getHeight(), 5);
	for (int i = 1; i <= 31; i += 2) t.remove(i);
	EXPECT_EQ(t.size(), 15);
	EXPECT_TRUE(t.getHeight() <= 5);
	int out[64];
	ASSERT_EQ(t.getInorder(out), 15);
	for (int i = 0; i < 15; ++i) EXPECT_EQ(out[i], 2 * (i + 1));
	for (int i = 2; i <= 30; i += 2) t.remove(i);
	EXPECT_EQ(t.size(), 0);
}

// ---------------------------------------------------------------------------
// Q3: O(1) balance counters
// ---------------------------------------------------------------------------
void expectCounts(const AVLTree<int>& t, int l, int r, int b) {
	EXPECT_EQ(t.countLeftHeavy(), l);
	EXPECT_EQ(t.countRightHeavy(), r);
	EXPECT_EQ(t.countBalanced(), b);
}

void test_Q3_CountersExample1() {
	AVLTree<int> t;
	expectCounts(t, 0, 0, 0);
	for (int i = 1; i <= 8; ++i) t.insert(i);
	expectCounts(t, 0, 3, 5);
	t.remove(5);
	expectCounts(t, 0, 0, 7);
	t.remove(1);
	expectCounts(t, 0, 1, 5);
	t.insert(9);
	expectCounts(t, 0, 4, 3);
}

void test_Q3_CountersExample2() {
	AVLTree<int> t;
	int keys[4] = { 40, 20, 60, 10 };
	for (int i = 0; i < 4; ++i) t.insert(keys[i]);
	expectCounts(t, 2, 0, 2);
	t.insert(5);
	expectCounts(t, 1, 0, 4);
}

void test_Q3_CountersAlwaysSumToSize() {
	AVLTree<int> t;
	int seq[12] = { 50, 20, 70, 10, 30, 60, 80, 25, 27, 26, 5, 1 };
	for (int i = 0; i < 12; ++i) {
		t.insert(seq[i]);
		EXPECT_EQ(t.countLeftHeavy() + t.countRightHeavy() + t.countBalanced(), t.size());
	}
	for (int i = 0; i < 12; i += 2) {
		t.remove(seq[i]);
		EXPECT_EQ(t.countLeftHeavy() + t.countRightHeavy() + t.countBalanced(), t.size());
	}
}

// ---------------------------------------------------------------------------
// Q4: ParentAVL
// ---------------------------------------------------------------------------
void test_Q4_ParentAVLExample() {
	ParentAVL t;
	t.insert(10);
	t.insert(20);
	t.insert(30);
	EXPECT_EQ(t.getParent(10), 20);
	EXPECT_EQ(t.getParent(20), 0);
	EXPECT_EQ(t.getParent(30), 20);
	EXPECT_EQ(t.getParent(99), -1);
	t.start();
	EXPECT_EQ(t.next(), 10);
	t.insert(5);
	t.insert(4);
	EXPECT_EQ(t.next(), 20);
	t.insert(25);
	t.insert(27);
	EXPECT_EQ(t.next(), 25);
	EXPECT_EQ(t.next(), 27);
	EXPECT_EQ(t.next(), 30);
	EXPECT_EQ(t.next(), -1);
	int keys[7] = { 4, 5, 10, 20, 25, 27, 30 };
	int par[7] = { 5, 20, 5, 0, 27, 20, 27 };
	for (int i = 0; i < 7; ++i) EXPECT_EQ(t.getParent(keys[i]), par[i]);
	EXPECT_EQ(t.size(), 7);
}

void test_Q4_ParentAVLIterationAndRestart() {
	ParentAVL t;
	for (int i = 1; i <= 15; ++i) t.insert(i);
	t.start();
	for (int i = 1; i <= 15; ++i) EXPECT_EQ(t.next(), i);
	EXPECT_EQ(t.next(), -1);
	t.start();
	EXPECT_EQ(t.next(), 1);
	EXPECT_EQ(t.next(), 2);
	// empty tree
	ParentAVL e;
	e.start();
	EXPECT_EQ(e.next(), -1);
	EXPECT_EQ(e.getParent(1), -1);
}

void test_Q4_ParentAVLParentsAfterRotations() {
	ParentAVL t;
	for (int i = 1; i <= 7; ++i) t.insert(i);   // 4(2(1,3),6(5,7))
	int keys[7] = { 1, 2, 3, 4, 5, 6, 7 };
	int par[7] = { 2, 4, 2, 0, 6, 4, 6 };
	for (int i = 0; i < 7; ++i) EXPECT_EQ(t.getParent(keys[i]), par[i]);
	t.insert(8);
	t.insert(9);                                // rotation at 7
	EXPECT_EQ(t.getParent(8), 6);
	EXPECT_EQ(t.getParent(7), 8);
	EXPECT_EQ(t.getParent(9), 8);
	EXPECT_EQ(t.getParent(4), 0);
}

// ---------------------------------------------------------------------------
// Q5: Leaderboard
// ---------------------------------------------------------------------------
void test_Q5_LeaderboardExample() {
	Leaderboard lb;
	lb.addPlayer(101, 50);
	lb.addPlayer(102, 80);
	lb.addPlayer(103, 50);
	lb.addPlayer(104, 95);
	lb.addPlayer(105, 70);
	int ids[16], sc[16];
	ASSERT_EQ(lb.getTop(3, ids, sc), 3);
	int e1[3] = { 104, 102, 105 };
	int s1[3] = { 95, 80, 70 };
	for (int i = 0; i < 3; ++i) { EXPECT_EQ(ids[i], e1[i]); EXPECT_EQ(sc[i], s1[i]); }
	ASSERT_EQ(lb.getTop(10, ids, sc), 5);
	int e2[5] = { 104, 102, 105, 101, 103 };
	int s2[5] = { 95, 80, 70, 50, 50 };
	for (int i = 0; i < 5; ++i) { EXPECT_EQ(ids[i], e2[i]); EXPECT_EQ(sc[i], s2[i]); }

	EXPECT_TRUE(lb.updateScore(103, 90));
	ASSERT_EQ(lb.getTop(3, ids, sc), 3);
	int e3a[3] = { 104, 103, 102 };   // 104:95 is still the leader here
	for (int i = 0; i < 3; ++i) EXPECT_EQ(ids[i], e3a[i]);
	int e3[3] = { 103, 102, 105 };
	EXPECT_FALSE(lb.updateScore(999, 1));
	EXPECT_TRUE(lb.removePlayer(104));
	ASSERT_EQ(lb.getTop(3, ids, sc), 3);
	for (int i = 0; i < 3; ++i) EXPECT_EQ(ids[i], e3[i]);
	lb.addPlayer(101, 10);              // already exists -> unchanged
	EXPECT_TRUE(lb.updateScore(105, 80));
	ASSERT_EQ(lb.getTop(5, ids, sc), 4);
	int e4[4] = { 103, 102, 105, 101 };
	int s4[4] = { 90, 80, 80, 50 };
	for (int i = 0; i < 4; ++i) { EXPECT_EQ(ids[i], e4[i]); EXPECT_EQ(sc[i], s4[i]); }
	EXPECT_EQ(lb.size(), 4);
}

void test_Q5_LeaderboardEdgeCases() {
	Leaderboard lb;
	int ids[8], sc[8];
	EXPECT_EQ(lb.getTop(3, ids, sc), 0);
	EXPECT_FALSE(lb.removePlayer(1));
	EXPECT_FALSE(lb.updateScore(1, 5));
	lb.addPlayer(1, 5);
	EXPECT_EQ(lb.getTop(0, ids, sc), 0);
	EXPECT_EQ(lb.getTop(-4, ids, sc), 0);
	lb.addPlayer(2, -7);
	lb.addPlayer(3, 5);
	ASSERT_EQ(lb.getTop(8, ids, sc), 3);
	EXPECT_EQ(ids[0], 1);
	EXPECT_EQ(ids[1], 3);
	EXPECT_EQ(ids[2], 2);
	EXPECT_EQ(sc[2], -7);
	EXPECT_TRUE(lb.removePlayer(1));
	EXPECT_FALSE(lb.removePlayer(1));
	EXPECT_EQ(lb.size(), 2);
}

void test_Q5_LeaderboardManyPlayers() {
	Leaderboard lb;
	for (int i = 1; i <= 200; ++i) lb.addPlayer(i, i % 10);
	EXPECT_EQ(lb.size(), 200);
	int ids[4], sc[4];
	ASSERT_EQ(lb.getTop(4, ids, sc), 4);
	int e[4] = { 9, 19, 29, 39 };
	for (int i = 0; i < 4; ++i) { EXPECT_EQ(ids[i], e[i]); EXPECT_EQ(sc[i], 9); }
	for (int i = 1; i <= 200; i += 2) lb.removePlayer(i);
	EXPECT_EQ(lb.size(), 100);
	ASSERT_EQ(lb.getTop(2, ids, sc), 2);
	EXPECT_EQ(ids[0], 8);
	EXPECT_EQ(ids[1], 18);
}

// ---------------------------------------------------------------------------
// Q6: IntervalAVL
// ---------------------------------------------------------------------------
inline void fillIntervals(IntervalAVL& t) {
	int s[7] = { 5, 10, 15, 20, 25, 12, 1 };
	int e[7] = { 50, 12, 30, 22, 26, 13, 3 };
	for (int i = 0; i < 7; ++i) t.insert(s[i], e[i]);
}

void test_Q6_IntervalPreorder() {
	IntervalAVL t;
	fillIntervals(t);
	int s[16], e[16], m[16];
	ASSERT_EQ(t.getPreorder(s, e, m), 7);
	int es[7] = { 15, 10, 5, 1, 12, 20, 25 };
	int ee[7] = { 30, 12, 50, 3, 13, 22, 26 };
	int em[7] = { 50, 50, 50, 3, 13, 26, 26 };
	for (int i = 0; i < 7; ++i) {
		EXPECT_EQ(s[i], es[i]);
		EXPECT_EQ(e[i], ee[i]);
		EXPECT_EQ(m[i], em[i]);
	}
	t.insert(10, 99);   // start 10 already present: unchanged
	ASSERT_EQ(t.getPreorder(s, e, m), 7);
	EXPECT_EQ(e[1], 12);
	EXPECT_EQ(t.size(), 7);
}

void test_Q6_IntervalQueries() {
	IntervalAVL t;
	fillIntervals(t);
	EXPECT_TRUE(t.anyOverlap(23, 24));
	EXPECT_FALSE(t.anyOverlap(51, 60));
	int s[16], e[16];
	ASSERT_EQ(t.getOverlapping(26, 40, s, e), 3);
	int s1[3] = { 5, 15, 25 }, e1[3] = { 50, 30, 26 };
	for (int i = 0; i < 3; ++i) { EXPECT_EQ(s[i], s1[i]); EXPECT_EQ(e[i], e1[i]); }
	ASSERT_EQ(t.getOverlapping(13, 21, s, e), 4);
	int s2[4] = { 5, 12, 15, 20 }, e2[4] = { 50, 13, 30, 22 };
	for (int i = 0; i < 4; ++i) { EXPECT_EQ(s[i], s2[i]); EXPECT_EQ(e[i], e2[i]); }
	EXPECT_EQ(t.getOverlapping(4, 4, s, e), 0);
	EXPECT_FALSE(t.anyOverlap(4, 4));
	EXPECT_TRUE(t.anyOverlap(3, 3));   // touching endpoints overlap
	EXPECT_EQ(t.getOverlapping(0, 1000, s, e), 7);
}

void test_Q6_IntervalMaxEndAfterRotations() {
	IntervalAVL t;
	for (int i = 1; i <= 15; ++i) t.insert(i * 10, i * 10 + (i == 3 ? 500 : 5));
	int s[32], e[32], m[32];
	ASSERT_EQ(t.getPreorder(s, e, m), 15);
	EXPECT_EQ(s[0], 80);          // perfectly balanced
	EXPECT_EQ(m[0], 530);         // 30-530 is somewhere below the root
	int hits[32], hitE[32];
	EXPECT_EQ(t.getOverlapping(400, 400, hits, hitE), 1);
	EXPECT_EQ(hits[0], 30);
	IntervalAVL empty;
	EXPECT_EQ(empty.getPreorder(s, e, m), 0);
	EXPECT_FALSE(empty.anyOverlap(0, 10));
}

// ---------------------------------------------------------------------------
// Q7: sparsest AVL trees
// ---------------------------------------------------------------------------
void test_Q7_MinNodesMaxHeight() {
	AVLTree<int> t;
	int hs[7] = { 0, 1, 2, 3, 4, 5, 6 };
	int mn[7] = { 0, 1, 2, 4, 7, 12, 20 };
	for (int i = 0; i < 7; ++i) EXPECT_EQ(t.minNodes(hs[i]), mn[i]);
	int ns[7] = { 0, 1, 4, 7, 11, 12, 100 };
	int mh[7] = { 0, 1, 3, 4, 4, 5, 9 };
	for (int i = 0; i < 7; ++i) EXPECT_EQ(t.maxHeight(ns[i]), mh[i]);
	EXPECT_EQ(t.minNodes(30), 2178308);
}

void test_Q7_BuildSparsest() {
	AVLTree<int> t;
	t.buildSparsest(4);
	int exp[7] = { 5, 3, 2, 1, 4, 7, 6 };
	expectPreorder(t, exp, 7);
	EXPECT_EQ(t.size(), 7);
	EXPECT_EQ(t.getHeight(), 4);
	EXPECT_EQ(t.getRotationCount(), 0);
	t.buildSparsest(0);
	EXPECT_EQ(t.size(), 0);
	t.buildSparsest(1);
	int one[1] = { 1 };
	expectPreorder(t, one, 1);
	t.buildSparsest(5);
	EXPECT_EQ(t.size(), 12);
	EXPECT_EQ(t.getHeight(), 5);
	int in[16];
	ASSERT_EQ(t.getInorder(in), 12);
	for (int i = 0; i < 12; ++i) EXPECT_EQ(in[i], i + 1);
}

void test_Q7_SparsestBalanceFactors() {
	AVLTree<int> t;
	t.buildSparsest(4);
	// non-leaf nodes: 5, 3, 7 are left heavy; leaves 2? (2 has one child) -> 2,3,5,7 left heavy
	EXPECT_EQ(t.countRightHeavy(), 0);
	EXPECT_EQ(t.countLeftHeavy(), 4);
	EXPECT_EQ(t.countBalanced(), 3);
	t.insert(100);   // still a working AVL tree afterwards
	EXPECT_EQ(t.size(), 8);
	EXPECT_TRUE(t.contains(100));
	EXPECT_TRUE(t.getHeight() <= 4);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.InsertExample1", test_Q1_InsertExample1 },
		{ "Q1.InsertExample2Duplicate", test_Q1_InsertExample2Duplicate },
		{ "Q1.NoRotations", test_Q1_NoRotations },
		{ "Q1.FourRotationTypes", test_Q1_FourRotationTypes },
		{ "Q1.SortedInsertStaysBalanced", test_Q1_SortedInsertStaysBalanced },
		{ "Q1.TemplateDouble", test_Q1_TemplateDouble },
		{ "Q2.RemoveExample", test_Q2_RemoveExample },
		{ "Q2.RemoveRecordsRotation", test_Q2_RemoveRecordsRotation },
		{ "Q2.RemoveEdgeCases", test_Q2_RemoveEdgeCases },
		{ "Q2.RemoveEverythingKeepsBalance", test_Q2_RemoveEverythingKeepsBalance },
		{ "Q3.CountersExample1", test_Q3_CountersExample1 },
		{ "Q3.CountersExample2", test_Q3_CountersExample2 },
		{ "Q3.CountersAlwaysSumToSize", test_Q3_CountersAlwaysSumToSize },
		{ "Q4.ParentAVLExample", test_Q4_ParentAVLExample },
		{ "Q4.ParentAVLIterationAndRestart", test_Q4_ParentAVLIterationAndRestart },
		{ "Q4.ParentAVLParentsAfterRotations", test_Q4_ParentAVLParentsAfterRotations },
		{ "Q5.LeaderboardExample", test_Q5_LeaderboardExample },
		{ "Q5.LeaderboardEdgeCases", test_Q5_LeaderboardEdgeCases },
		{ "Q5.LeaderboardManyPlayers", test_Q5_LeaderboardManyPlayers },
		{ "Q6.IntervalPreorder", test_Q6_IntervalPreorder },
		{ "Q6.IntervalQueries", test_Q6_IntervalQueries },
		{ "Q6.IntervalMaxEndAfterRotations", test_Q6_IntervalMaxEndAfterRotations },
		{ "Q7.MinNodesMaxHeight", test_Q7_MinNodesMaxHeight },
		{ "Q7.BuildSparsest", test_Q7_BuildSparsest },
		{ "Q7.SparsestBalanceFactors", test_Q7_SparsestBalanceFactors }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab12

inline int Test12_AVL() {
	return Lab12::RunTests();
}
