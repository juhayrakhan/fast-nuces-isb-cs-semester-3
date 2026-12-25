#pragma once
#include "mytest.h"
#include "../11_BSTRecursion.h"

namespace Lab11 {

// ---------------------------------------------------------------------------
// Small helper: compare an int array written by the student's code with the
// expected values (count and every element).
// ---------------------------------------------------------------------------
inline void expectArray(const int got[], int gotCount, const int exp[], int expCount) {
	EXPECT_EQ(gotCount, expCount);
	if (gotCount != expCount) return;
	for (int i = 0; i < expCount; ++i) {
		EXPECT_EQ(got[i], exp[i]);
	}
}

// ---------------------------------------------------------------------------
// Q1. PriorityBST
// ---------------------------------------------------------------------------

inline void fillPriority(PriorityBST<int>& t) {
	int v[9] = { 50, 30, 70, 20, 40, 60, 80, 35, 65 };
	for (int i = 0; i < 9; ++i) t.insert(v[i]);
}

void test_PriorityInsertAndQuery() {
	PriorityBST<int> t;
	EXPECT_TRUE(t.isEmpty());
	EXPECT_EQ(t.size(), 0);
	fillPriority(t);
	EXPECT_FALSE(t.isEmpty());
	EXPECT_EQ(t.size(), 9);
	EXPECT_EQ(t.findMaximum(), 80);
	EXPECT_EQ(t.findMinimum(), 20);
	EXPECT_TRUE(t.contains(35));
	EXPECT_FALSE(t.contains(36));
	t.insert(50);
	t.insert(20);
	EXPECT_EQ(t.size(), 9);
	int out[16];
	int exp[9] = { 20, 30, 35, 40, 50, 60, 65, 70, 80 };
	expectArray(out, t.inorder(out), exp, 9);
}

void test_PriorityDischarge() {
	PriorityBST<int> t;
	fillPriority(t);
	int out[16];

	t.discharge(20);	// leaf
	EXPECT_FALSE(t.contains(20));
	EXPECT_EQ(t.findMinimum(), 30);

	t.discharge(40);	// one child (35)
	EXPECT_FALSE(t.contains(40));
	EXPECT_TRUE(t.contains(35));

	t.discharge(50);	// root with two children
	EXPECT_FALSE(t.contains(50));
	int exp[6] = { 30, 35, 60, 65, 70, 80 };
	expectArray(out, t.inorder(out), exp, 6);
	EXPECT_EQ(t.size(), 6);

	t.discharge(999);	// not present: nothing happens
	EXPECT_EQ(t.size(), 6);

	t.discharge(80);
	EXPECT_EQ(t.findMaximum(), 70);
}

void test_PriorityRemoveLower() {
	PriorityBST<int> t;
	fillPriority(t);
	int out[16];

	t.removeLowerPriority(40);
	int exp[6] = { 40, 50, 60, 65, 70, 80 };
	expectArray(out, t.inorder(out), exp, 6);
	EXPECT_EQ(t.findMinimum(), 40);
	EXPECT_FALSE(t.contains(35));

	t.removeLowerPriority(10);	// nothing is lower
	EXPECT_EQ(t.size(), 6);

	t.removeLowerPriority(66);
	int exp2[2] = { 70, 80 };
	expectArray(out, t.inorder(out), exp2, 2);
	EXPECT_EQ(t.findMinimum(), 70);
	EXPECT_EQ(t.findMaximum(), 80);

	t.removeLowerPriority(1000);	// everything goes
	EXPECT_TRUE(t.isEmpty());
	EXPECT_EQ(t.size(), 0);
	EXPECT_EQ(t.inorder(out), 0);
}

void test_PriorityStaysValid() {
	PriorityBST<int> t;
	for (int i = 1; i <= 15; ++i) t.insert((i * 7) % 16);	// 7 14 5 12 3 10 1 8 15 6 13 4 11 2 9
	int out[32];
	EXPECT_EQ(t.size(), 15);
	for (int i = 1; i <= 15; i += 2) t.discharge(i);
	t.removeLowerPriority(4);
	int n = t.inorder(out);
	int exp[6] = { 4, 6, 8, 10, 12, 14 };
	expectArray(out, n, exp, 6);
	for (int i = 0; i < 6; ++i) EXPECT_TRUE(t.contains(exp[i]));
	EXPECT_FALSE(t.contains(5));
	EXPECT_EQ(t.findMaximum(), 14);
	EXPECT_EQ(t.findMinimum(), 4);
}

// ---------------------------------------------------------------------------
// Q2. RankedBST
// ---------------------------------------------------------------------------

inline void fillRanked(RankedBST<int>& t) {
	int v[9] = { 50, 30, 70, 20, 40, 60, 80, 35, 45 };
	for (int i = 0; i < 9; ++i) t.insert(v[i]);
}

void test_RankedInsertKth() {
	RankedBST<int> t;
	EXPECT_EQ(t.count(), 0);
	fillRanked(t);
	EXPECT_EQ(t.count(), 9);
	t.insert(50);	// duplicate ignored
	EXPECT_EQ(t.count(), 9);
	int sorted[9] = { 20, 30, 35, 40, 45, 50, 60, 70, 80 };
	for (int k = 1; k <= 9; ++k) EXPECT_EQ(t.kthSmallest(k), sorted[k - 1]);
	EXPECT_EQ(t.kthSmallest(0), 0);
	EXPECT_EQ(t.kthSmallest(10), 0);
	int out[16];
	int pre[9] = { 50, 30, 20, 40, 35, 45, 70, 60, 80 };
	expectArray(out, t.preorder(out), pre, 9);
}

void test_RankedRemove() {
	RankedBST<int> t;
	fillRanked(t);
	int out[16];

	EXPECT_FALSE(t.remove(99));
	EXPECT_EQ(t.count(), 9);

	EXPECT_TRUE(t.remove(20));	// leaf
	int pre1[8] = { 50, 30, 40, 35, 45, 70, 60, 80 };
	expectArray(out, t.preorder(out), pre1, 8);

	EXPECT_TRUE(t.remove(30));	// one child (40)
	int pre2[7] = { 50, 40, 35, 45, 70, 60, 80 };
	expectArray(out, t.preorder(out), pre2, 7);

	EXPECT_TRUE(t.remove(50));	// two children: inorder successor 60 takes the place
	int pre3[6] = { 60, 40, 35, 45, 70, 80 };
	expectArray(out, t.preorder(out), pre3, 6);
	EXPECT_EQ(t.count(), 6);

	int sorted[6] = { 35, 40, 45, 60, 70, 80 };
	for (int k = 1; k <= 6; ++k) EXPECT_EQ(t.kthSmallest(k), sorted[k - 1]);
	EXPECT_FALSE(t.remove(50));
}

void test_RankedRemoveBelow() {
	RankedBST<int> t;
	fillRanked(t);
	int out[16];
	EXPECT_EQ(t.removeBelow(40), 3);	// 20, 30, 35
	EXPECT_EQ(t.count(), 6);
	int exp[6] = { 40, 45, 50, 60, 70, 80 };
	for (int k = 1; k <= 6; ++k) EXPECT_EQ(t.kthSmallest(k), exp[k - 1]);
	int pre[6] = { 50, 40, 45, 70, 60, 80 };
	expectArray(out, t.preorder(out), pre, 6);

	EXPECT_EQ(t.removeBelow(10), 0);
	EXPECT_EQ(t.count(), 6);
	EXPECT_EQ(t.removeBelow(100), 6);
	EXPECT_EQ(t.count(), 0);
	EXPECT_EQ(t.preorder(out), 0);
}

void test_RankedRemoveAbove() {
	RankedBST<int> t;
	fillRanked(t);
	EXPECT_EQ(t.removeAbove(50), 3);	// 60, 70, 80
	EXPECT_EQ(t.count(), 6);
	int exp[6] = { 20, 30, 35, 40, 45, 50 };
	for (int k = 1; k <= 6; ++k) EXPECT_EQ(t.kthSmallest(k), exp[k - 1]);

	EXPECT_EQ(t.removeAbove(1000), 0);
	EXPECT_EQ(t.removeAbove(32), 4);	// 35, 40, 45, 50
	EXPECT_EQ(t.count(), 2);
	EXPECT_EQ(t.kthSmallest(1), 20);
	EXPECT_EQ(t.kthSmallest(2), 30);
	EXPECT_EQ(t.removeAbove(0), 2);
	EXPECT_EQ(t.count(), 0);
}

void test_RankedMixedSizes() {
	RankedBST<int> t;
	for (int i = 1; i <= 15; ++i) t.insert((i * 7) % 16);
	EXPECT_EQ(t.count(), 15);
	EXPECT_TRUE(t.remove(8));
	EXPECT_TRUE(t.remove(1));
	EXPECT_EQ(t.removeBelow(4), 2);	// 2, 3
	EXPECT_EQ(t.removeAbove(12), 3);	// 13, 14, 15
	EXPECT_EQ(t.count(), 15 - 2 - 2 - 3);
	int exp[8] = { 4, 5, 6, 7, 9, 10, 11, 12 };
	for (int k = 1; k <= 8; ++k) EXPECT_EQ(t.kthSmallest(k), exp[k - 1]);
}

// ---------------------------------------------------------------------------
// Q3. DeletableBST (the M, I, S ... tree of the lab figure)
// ---------------------------------------------------------------------------

inline void fillLetters(DeletableBST<char>& t) {
	const char keys[11] = { 'M', 'I', 'S', 'D', 'O', 'W', 'E', 'R', 'U', 'X', 'V' };
	for (int i = 0; i < 11; ++i) t.insert(keys[i]);
}

inline void expectChars(const char got[], int gotCount, const char* exp) {
	int n = 0;
	while (exp[n] != '\0') ++n;
	EXPECT_EQ(gotCount, n);
	if (gotCount != n) return;
	for (int i = 0; i < n; ++i) EXPECT_EQ(got[i], exp[i]);
}

void test_DeleteFigureTree() {
	DeletableBST<char> t;
	char out[32];
	EXPECT_EQ(t.lastDeleteCase(), 0);
	fillLetters(t);
	expectChars(out, t.preorder(out), "MIDESORWUVX");

	EXPECT_TRUE(t.remove('I'));	// one child (D)
	EXPECT_EQ(t.lastDeleteCase(), 2);
	expectChars(out, t.preorder(out), "MDESORWUVX");

	EXPECT_TRUE(t.remove('E'));	// leaf
	EXPECT_EQ(t.lastDeleteCase(), 1);
	expectChars(out, t.preorder(out), "MDSORWUVX");

	EXPECT_TRUE(t.remove('S'));	// two children, successor U
	EXPECT_EQ(t.lastDeleteCase(), 3);
	expectChars(out, t.preorder(out), "MDUORWVX");

	EXPECT_FALSE(t.remove('Z'));
	EXPECT_EQ(t.lastDeleteCase(), 0);
	expectChars(out, t.preorder(out), "MDUORWVX");
}

void test_DeleteExamples() {
	int keys[6] = { 5, 3, 6, 2, 4, 7 };
	int out[16];

	DeletableBST<int> a;
	for (int i = 0; i < 6; ++i) a.insert(keys[i]);
	int base[6] = { 5, 3, 2, 4, 6, 7 };
	expectArray(out, a.preorder(out), base, 6);
	EXPECT_TRUE(a.remove(2));
	EXPECT_EQ(a.lastDeleteCase(), 1);
	int e1[5] = { 5, 3, 4, 6, 7 };
	expectArray(out, a.preorder(out), e1, 5);

	DeletableBST<int> b;
	for (int i = 0; i < 6; ++i) b.insert(keys[i]);
	EXPECT_TRUE(b.remove(6));
	EXPECT_EQ(b.lastDeleteCase(), 2);
	int e2[5] = { 5, 3, 2, 4, 7 };
	expectArray(out, b.preorder(out), e2, 5);

	DeletableBST<int> c;
	for (int i = 0; i < 6; ++i) c.insert(keys[i]);
	EXPECT_TRUE(c.remove(3));
	EXPECT_EQ(c.lastDeleteCase(), 3);
	int e3[5] = { 5, 4, 2, 6, 7 };
	expectArray(out, c.preorder(out), e3, 5);

	// deleting the root until empty
	DeletableBST<int> d;
	for (int i = 0; i < 6; ++i) d.insert(keys[i]);
	EXPECT_TRUE(d.remove(5));
	int e4[5] = { 6, 3, 2, 4, 7 };
	expectArray(out, d.preorder(out), e4, 5);
	for (int i = 0; i < 6; ++i) d.remove(keys[i]);
	EXPECT_EQ(d.preorder(out), 0);
}

// ---------------------------------------------------------------------------
// Q4. KthLargest with remove / removeBelow
// ---------------------------------------------------------------------------

void test_KthLargestScenario() {
	int nums[4] = { 4, 5, 8, 2 };
	KthLargest<int> k(3, nums, 4);
	EXPECT_EQ(k.totalScores(), 4);
	EXPECT_EQ(k.getKthLargest(), 4);	// 8 5 4 2 -> 3rd highest is 4
}

void test_KthLargestExample() {
	int nums[4] = { 4, 5, 8, 2 };
	KthLargest<int> k(3, nums, 4);
	EXPECT_EQ(k.add(3), 4);
	EXPECT_EQ(k.add(10), 5);
	EXPECT_TRUE(k.remove(5));
	EXPECT_EQ(k.getKthLargest(), 4);
	EXPECT_EQ(k.removeBelow(5), 3);
	EXPECT_EQ(k.totalScores(), 2);
	EXPECT_EQ(k.getKthLargest(), -1);
}

void test_KthLargestDuplicates() {
	int nums[5] = { 7, 7, 9, 9, 9 };
	KthLargest<int> k(3, nums, 5);
	EXPECT_EQ(k.getKthLargest(), 9);
	EXPECT_EQ(k.totalScores(), 5);
	EXPECT_TRUE(k.remove(9));	// only one occurrence is removed
	EXPECT_EQ(k.totalScores(), 4);
	EXPECT_EQ(k.getKthLargest(), 7);	// 9 9 7 7
	EXPECT_TRUE(k.remove(9));
	EXPECT_TRUE(k.remove(9));
	EXPECT_FALSE(k.remove(9));
	EXPECT_EQ(k.totalScores(), 2);
	EXPECT_EQ(k.getKthLargest(), -1);
	EXPECT_EQ(k.add(1), 1);
	EXPECT_EQ(k.add(7), 7);
	EXPECT_EQ(k.removeBelow(7), 1);	// removes the 1
	EXPECT_EQ(k.removeBelow(8), 3);	// removes both 7s and the new 7
	EXPECT_EQ(k.totalScores(), 0);
	EXPECT_EQ(k.getKthLargest(), -1);
}

void test_KthLargestRemoveStructure() {
	int nums[9] = { 50, 30, 70, 20, 40, 60, 80, 35, 45 };
	KthLargest<int> k(2, nums, 9);
	EXPECT_EQ(k.getKthLargest(), 70);
	EXPECT_TRUE(k.remove(50));	// root with two children
	EXPECT_EQ(k.totalScores(), 8);
	EXPECT_TRUE(k.remove(80));
	EXPECT_EQ(k.getKthLargest(), 60);
	EXPECT_TRUE(k.remove(30));	// two children again
	EXPECT_FALSE(k.remove(50));
	EXPECT_EQ(k.removeBelow(40), 2);	// 20, 35
	EXPECT_EQ(k.totalScores(), 4);	// 40 45 60 70
	EXPECT_EQ(k.getKthLargest(), 60);
	EXPECT_EQ(k.add(100), 70);
}

// ---------------------------------------------------------------------------
// Q5. ERQueue
// ---------------------------------------------------------------------------

inline void fillER(ERQueue<int>& q) {
	int v[9] = { 40, 20, 60, 10, 30, 50, 70, 25, 35 };
	for (int i = 0; i < 9; ++i) q.addPatient(v[i]);
}

void test_ERQueueExample() {
	ERQueue<int> q;
	int out[16];
	EXPECT_TRUE(q.isEmpty());
	EXPECT_EQ(q.preorder(out), 0);
	fillER(q);
	EXPECT_FALSE(q.isEmpty());
	int p0[9] = { 40, 20, 10, 30, 25, 35, 60, 50, 70 };
	expectArray(out, q.preorder(out), p0, 9);

	EXPECT_EQ(q.callNext(), 70);
	int p1[8] = { 40, 20, 10, 30, 25, 35, 60, 50 };
	expectArray(out, q.preorder(out), p1, 8);

	EXPECT_TRUE(q.cancel(20));	// predecessor 10 takes the place
	int p2[7] = { 40, 10, 30, 25, 35, 60, 50 };
	expectArray(out, q.preorder(out), p2, 7);

	EXPECT_EQ(q.callNext(), 60);
	EXPECT_FALSE(q.cancel(99));
	EXPECT_TRUE(q.cancel(40));	// predecessor 35 takes the place
	int p3[5] = { 35, 10, 30, 25, 50 };
	expectArray(out, q.preorder(out), p3, 5);
}

void test_ERQueueEdgeCases() {
	ERQueue<int> q;
	EXPECT_EQ(q.callNext(), -1);
	EXPECT_FALSE(q.cancel(5));
	q.addPatient(5);
	q.addPatient(5);	// duplicate ignored
	int out[8];
	int p[1] = { 5 };
	expectArray(out, q.preorder(out), p, 1);
	EXPECT_EQ(q.callNext(), 5);
	EXPECT_TRUE(q.isEmpty());
	EXPECT_EQ(q.callNext(), -1);

	// calling next repeatedly returns the codes in descending order
	fillER(q);
	int desc[9] = { 70, 60, 50, 40, 35, 30, 25, 20, 10 };
	for (int i = 0; i < 9; ++i) EXPECT_EQ(q.callNext(), desc[i]);
	EXPECT_TRUE(q.isEmpty());
	EXPECT_EQ(q.preorder(out), 0);

	// callNext when the maximum has a left child
	ERQueue<int> r;
	r.addPatient(10);
	r.addPatient(30);
	r.addPatient(20);
	EXPECT_EQ(r.callNext(), 30);
	int p2[2] = { 10, 20 };
	expectArray(out, r.preorder(out), p2, 2);
}

// ---------------------------------------------------------------------------
// Q6. TowerNetwork
// ---------------------------------------------------------------------------

inline void fillTowers(TowerNetwork<int>& t) {
	int v[12] = { 40, 20, 60, 10, 30, 50, 70, 5, 15, 25, 35, 65 };
	for (int i = 0; i < 12; ++i) t.addTower(v[i]);
}

void test_TowerNetworkExample1() {
	TowerNetwork<int> t;
	EXPECT_EQ(t.getNetworkCount(), 0);
	fillTowers(t);
	EXPECT_EQ(t.getNetworkCount(), 1);
	int ids[4] = { 20, 60, 35, 99 };
	EXPECT_EQ(t.decommission(ids, 4), 5);
	EXPECT_EQ(t.getNetworkCount(), 5);
	int out[16];
	int n0[3] = { 10, 5, 15 };
	int n1[2] = { 30, 25 };
	int n2[1] = { 40 };
	int n3[1] = { 50 };
	int n4[2] = { 70, 65 };
	expectArray(out, t.getNetwork(0, out), n0, 3);
	expectArray(out, t.getNetwork(1, out), n1, 2);
	expectArray(out, t.getNetwork(2, out), n2, 1);
	expectArray(out, t.getNetwork(3, out), n3, 1);
	expectArray(out, t.getNetwork(4, out), n4, 2);
	EXPECT_EQ(t.getNetwork(5, out), 0);
}

void test_TowerNetworkExample2() {
	TowerNetwork<int> t;
	fillTowers(t);
	int ids[1] = { 40 };
	EXPECT_EQ(t.decommission(ids, 1), 2);
	int out[16];
	int n0[7] = { 20, 10, 5, 15, 30, 25, 35 };
	int n1[4] = { 60, 50, 70, 65 };
	expectArray(out, t.getNetwork(0, out), n0, 7);
	expectArray(out, t.getNetwork(1, out), n1, 4);
}

void test_TowerNetworkOrderAndEdges() {
	// order of the ids in the array must not matter
	TowerNetwork<int> a;
	TowerNetwork<int> b;
	fillTowers(a);
	fillTowers(b);
	int ida[4] = { 20, 60, 35, 99 };
	int idb[4] = { 99, 35, 60, 20 };
	EXPECT_EQ(a.decommission(ida, 4), 5);
	EXPECT_EQ(b.decommission(idb, 4), 5);
	int oa[16];
	int ob[16];
	for (int i = 0; i < 5; ++i) {
		int na = a.getNetwork(i, oa);
		int nb = b.getNetwork(i, ob);
		expectArray(oa, na, ob, nb);
	}

	// no tower is decommissioned
	TowerNetwork<int> c;
	fillTowers(c);
	int none[2] = { 1, 2 };
	EXPECT_EQ(c.decommission(none, 2), 1);
	int pre[12] = { 40, 20, 10, 5, 15, 30, 25, 35, 60, 50, 70, 65 };
	expectArray(oa, c.getNetwork(0, oa), pre, 12);

	// everything is decommissioned
	TowerNetwork<int> d;
	fillTowers(d);
	int all[12] = { 5, 10, 15, 20, 25, 30, 35, 40, 50, 60, 65, 70 };
	EXPECT_EQ(d.decommission(all, 12), 0);
	EXPECT_EQ(d.getNetworkCount(), 0);
	EXPECT_EQ(d.getNetwork(0, oa), 0);

	// leaves only: the main tower stays a single network
	TowerNetwork<int> e;
	fillTowers(e);
	int leaves[4] = { 5, 15, 65, 25 };
	EXPECT_EQ(e.decommission(leaves, 4), 1);
	int rest[8] = { 40, 20, 10, 30, 35, 60, 50, 70 };
	expectArray(oa, e.getNetwork(0, oa), rest, 8);
}

// ---------------------------------------------------------------------------
// Q7. FileTree with undo
// ---------------------------------------------------------------------------

inline void fillFiles(FileTree<int>& f) {
	int v[9] = { 50, 30, 70, 20, 40, 60, 80, 35, 45 };
	for (int i = 0; i < 9; ++i) f.addFile(v[i]);
}

void test_FileTreeExample() {
	FileTree<int> f;
	int out[16];
	fillFiles(f);
	EXPECT_TRUE(f.deleteFile(30));
	EXPECT_TRUE(f.deleteFile(50));
	int p1[7] = { 60, 35, 20, 40, 45, 70, 80 };
	expectArray(out, f.preorder(out), p1, 7);
	EXPECT_TRUE(f.undo());
	int p2[8] = { 50, 35, 20, 40, 45, 70, 60, 80 };
	expectArray(out, f.preorder(out), p2, 8);
	EXPECT_TRUE(f.undo());
	int p3[9] = { 50, 30, 20, 40, 35, 45, 70, 60, 80 };
	expectArray(out, f.preorder(out), p3, 9);
	EXPECT_FALSE(f.undo());
	EXPECT_FALSE(f.deleteFile(99));
	expectArray(out, f.preorder(out), p3, 9);
}

void test_FileTreeAllCases() {
	FileTree<int> f;
	int out[16];
	fillFiles(f);
	int orig[9] = { 50, 30, 20, 40, 35, 45, 70, 60, 80 };

	EXPECT_TRUE(f.deleteFile(20));	// leaf
	EXPECT_TRUE(f.deleteFile(70));	// two children, successor 80
	EXPECT_TRUE(f.deleteFile(40));	// two children, successor 45
	EXPECT_TRUE(f.deleteFile(50));	// root, two children
	EXPECT_TRUE(f.deleteFile(30));	// one child
	int after[4] = { 60, 45, 35, 80 };
	expectArray(out, f.preorder(out), after, 4);

	for (int i = 0; i < 5; ++i) EXPECT_TRUE(f.undo());
	expectArray(out, f.preorder(out), orig, 9);
	EXPECT_FALSE(f.undo());
}

void test_FileTreeDeepSuccessor() {
	// successor is deep in the right subtree and has a right child
	FileTree<int> f;
	int out[16];
	int v[7] = { 10, 5, 20, 15, 30, 12, 17 };
	for (int i = 0; i < 7; ++i) f.addFile(v[i]);
	int orig[7] = { 10, 5, 20, 15, 12, 17, 30 };
	expectArray(out, f.preorder(out), orig, 7);
	EXPECT_TRUE(f.deleteFile(10));	// successor 12 (leaf deep in the tree)
	int p1[6] = { 12, 5, 20, 15, 17, 30 };
	expectArray(out, f.preorder(out), p1, 6);
	EXPECT_TRUE(f.deleteFile(12));	// root again, successor 15
	int p2[5] = { 15, 5, 20, 17, 30 };
	expectArray(out, f.preorder(out), p2, 5);
	EXPECT_TRUE(f.undo());
	expectArray(out, f.preorder(out), p1, 6);
	EXPECT_TRUE(f.undo());
	expectArray(out, f.preorder(out), orig, 7);
}

void test_FileTreeAddClearsHistory() {
	FileTree<int> f;
	int out[16];
	fillFiles(f);
	EXPECT_TRUE(f.deleteFile(45));
	EXPECT_TRUE(f.deleteFile(35));
	f.addFile(5);	// clears the undo history
	EXPECT_FALSE(f.undo());
	int p[8] = { 50, 30, 20, 5, 40, 70, 60, 80 };
	expectArray(out, f.preorder(out), p, 8);

	EXPECT_TRUE(f.deleteFile(5));
	EXPECT_TRUE(f.undo());
	expectArray(out, f.preorder(out), p, 8);

	FileTree<int> empty;
	EXPECT_FALSE(empty.deleteFile(1));
	EXPECT_FALSE(empty.undo());
	EXPECT_EQ(empty.preorder(out), 0);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.PriorityBST.InsertAndQuery", test_PriorityInsertAndQuery },
		{ "Q1.PriorityBST.Discharge", test_PriorityDischarge },
		{ "Q1.PriorityBST.RemoveLowerPriority", test_PriorityRemoveLower },
		{ "Q1.PriorityBST.StaysValid", test_PriorityStaysValid },
		{ "Q2.RankedBST.InsertKth", test_RankedInsertKth },
		{ "Q2.RankedBST.Remove", test_RankedRemove },
		{ "Q2.RankedBST.RemoveBelow", test_RankedRemoveBelow },
		{ "Q2.RankedBST.RemoveAbove", test_RankedRemoveAbove },
		{ "Q2.RankedBST.MixedSizes", test_RankedMixedSizes },
		{ "Q3.DeletableBST.FigureTree", test_DeleteFigureTree },
		{ "Q3.DeletableBST.Examples", test_DeleteExamples },
		{ "Q4.KthLargest.Initial", test_KthLargestScenario },
		{ "Q4.KthLargest.Example", test_KthLargestExample },
		{ "Q4.KthLargest.Duplicates", test_KthLargestDuplicates },
		{ "Q4.KthLargest.RemoveStructure", test_KthLargestRemoveStructure },
		{ "Q5.ERQueue.Example", test_ERQueueExample },
		{ "Q5.ERQueue.EdgeCases", test_ERQueueEdgeCases },
		{ "Q6.TowerNetwork.Example1", test_TowerNetworkExample1 },
		{ "Q6.TowerNetwork.Example2", test_TowerNetworkExample2 },
		{ "Q6.TowerNetwork.OrderAndEdges", test_TowerNetworkOrderAndEdges },
		{ "Q7.FileTree.Example", test_FileTreeExample },
		{ "Q7.FileTree.AllCases", test_FileTreeAllCases },
		{ "Q7.FileTree.DeepSuccessor", test_FileTreeDeepSuccessor },
		{ "Q7.FileTree.AddClearsHistory", test_FileTreeAddClearsHistory }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab11

inline int Test11_BSTRecursion() {
	return Lab11::RunTests();
}
