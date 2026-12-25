#pragma once
#include "mytest.h"
#include "../9_BinaryTree.h"

namespace Lab9 {

// ---------------------------------------------------------------------------
// Test helpers (not part of your solution)
// ---------------------------------------------------------------------------
typedef Node<int> N;

inline N* mk(int v, N* l = nullptr, N* r = nullptr) {
	N* n = new N(v);
	n->left = l;
	n->right = r;
	return n;
}

inline void freeTree(N* root) {
	if (!root) return;
	freeTree(root->left);
	freeTree(root->right);
	delete root;
}

inline int treeHeight(N* r) {
	if (!r) return 0;
	int a = treeHeight(r->left), b = treeHeight(r->right);
	return 1 + (a > b ? a : b);
}

inline void collectLevel(N* r, int lvl, int* out, int& n) {
	if (!r) return;
	if (lvl == 0) { out[n++] = r->data; return; }
	collectLevel(r->left, lvl - 1, out, n);
	collectLevel(r->right, lvl - 1, out, n);
}

inline int levelOrder(N* r, int* out) {
	int n = 0;
	int h = treeHeight(r);
	for (int l = 0; l < h; ++l) collectLevel(r, l, out, n);
	return n;
}

inline void pre(N* r, int* out, int& n) {
	if (!r) return;
	out[n++] = r->data;
	pre(r->left, out, n);
	pre(r->right, out, n);
}

inline void in(N* r, int* out, int& n) {
	if (!r) return;
	in(r->left, out, n);
	out[n++] = r->data;
	in(r->right, out, n);
}

// Compares a returned array against expected values (also checks the size).
inline void expectArray(const int* got, int gotSize, const int* exp, int expSize) {
	EXPECT_EQ(gotSize, expSize);
	if (gotSize != expSize || !got) return;
	for (int i = 0; i < expSize; ++i) EXPECT_EQ(got[i], exp[i]);
}

// 5 -> (3 -> (1, 4), 8 -> (-, 9))
inline N* sumTree() {
	return mk(5, mk(3, mk(1), mk(4)), mk(8, nullptr, mk(9)));
}

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------
void test_SumOfNodes() {
	N* t = sumTree();
	EXPECT_EQ(sumOfNodes(t), 30);
	freeTree(t);
	EXPECT_EQ(sumOfNodes<int>(nullptr), 0);
	N* one = mk(7);
	EXPECT_EQ(sumOfNodes(one), 7);
	freeTree(one);
	N* neg = mk(-5, mk(-3), mk(10, mk(2), nullptr));
	EXPECT_EQ(sumOfNodes(neg), 4);
	freeTree(neg);
	Node<double>* d = new Node<double>(1.5);
	d->left = new Node<double>(2.5);
	EXPECT_DOUBLE_EQ(sumOfNodes(d), 4.0);
	delete d->left;
	delete d;
}

void test_FindMaxMin() {
	// root 12; max 31 and min 2 are leaves in the left subtree
	N* t = mk(12, mk(7, mk(2), mk(31)), mk(20, mk(15), mk(18)));
	EXPECT_EQ(findMax(t), 31);
	EXPECT_EQ(findMin(t), 2);
	freeTree(t);
	N* one = mk(-4);
	EXPECT_EQ(findMax(one), -4);
	EXPECT_EQ(findMin(one), -4);
	freeTree(one);
	// extremes at the root / on a skewed tree
	N* sk = mk(100, mk(50, mk(-9, mk(3), nullptr), nullptr), nullptr);
	EXPECT_EQ(findMax(sk), 100);
	EXPECT_EQ(findMin(sk), -9);
	freeTree(sk);
	// all negative values
	N* neg = mk(-5, mk(-20), mk(-1));
	EXPECT_EQ(findMax(neg), -1);
	EXPECT_EQ(findMin(neg), -20);
	freeTree(neg);
}

void test_IsBalanced() {
	EXPECT_TRUE(isBalanced<int>(nullptr));
	N* one = mk(1);
	EXPECT_TRUE(isBalanced(one));
	freeTree(one);

	N* two = mk(1, mk(2), nullptr);
	EXPECT_TRUE(isBalanced(two));
	freeTree(two);

	N* three = mk(1, mk(2, mk(3), nullptr), nullptr);
	EXPECT_FALSE(isBalanced(three));
	freeTree(three);

	// root: left height 3, right height 1 -> not balanced
	N* a = mk(1, mk(2, mk(4), mk(5, mk(6), nullptr)), mk(3));
	EXPECT_FALSE(isBalanced(a));
	freeTree(a);

	// perfect tree
	N* p = mk(1, mk(2, mk(4), mk(5)), mk(3, mk(6), mk(7)));
	EXPECT_TRUE(isBalanced(p));
	freeTree(p);

	// root is fine (3 vs 3) but node 2 is not balanced
	N* hid = mk(1, mk(2, mk(4, mk(5), nullptr), nullptr), mk(3, mk(6, mk(8), nullptr), mk(7)));
	EXPECT_FALSE(isBalanced(hid));
	freeTree(hid);
}

void test_PrintLevelK() {
	N* t = mk(8, mk(4, mk(2), mk(6)), mk(9, nullptr, mk(11)));
	int n = -1;
	int* r = printLevelK(t, 2, n);
	int e2[3] = { 2, 6, 11 };
	expectArray(r, n, e2, 3);
	delete[] r;

	r = printLevelK(t, 1, n);
	int e1[2] = { 4, 9 };
	expectArray(r, n, e1, 2);
	delete[] r;

	r = printLevelK(t, 0, n);
	int e0[1] = { 8 };
	expectArray(r, n, e0, 1);
	delete[] r;

	n = -1;
	r = printLevelK(t, 5, n);
	EXPECT_EQ(n, 0);
	delete[] r;
	freeTree(t);

	n = -1;
	r = printLevelK<int>(nullptr, 0, n);
	EXPECT_EQ(n, 0);
	delete[] r;
}

void test_LeftView() {
	N* t = mk(1, mk(2, nullptr, mk(4)), mk(3, mk(5, mk(7), nullptr), mk(6)));
	int n = -1;
	int* r = leftView(t, n);
	int e[4] = { 1, 2, 4, 7 };
	expectArray(r, n, e, 4);
	delete[] r;
	freeTree(t);

	// left-skewed: every node visible
	N* sk = mk(1, mk(2, mk(3), nullptr), nullptr);
	r = leftView(sk, n);
	int e2[3] = { 1, 2, 3 };
	expectArray(r, n, e2, 3);
	delete[] r;
	freeTree(sk);

	// right-skewed: every node visible
	N* rs = mk(1, nullptr, mk(2, nullptr, mk(3)));
	r = leftView(rs, n);
	expectArray(r, n, e2, 3);
	delete[] r;
	freeTree(rs);

	N* one = mk(9);
	r = leftView(one, n);
	int e3[1] = { 9 };
	expectArray(r, n, e3, 1);
	delete[] r;
	freeTree(one);

	n = -1;
	r = leftView<int>(nullptr, n);
	EXPECT_EQ(n, 0);
	delete[] r;
}

void test_BoundaryTraversal() {
	N* t = mk(1, mk(2, mk(4), mk(5, mk(7), mk(8))), mk(3, nullptr, mk(6, mk(9), nullptr)));
	int n = -1;
	int* r = boundaryTraversal(t, n);
	int e[8] = { 1, 2, 4, 7, 8, 9, 6, 3 };
	expectArray(r, n, e, 8);
	delete[] r;
	freeTree(t);

	N* one = mk(1);
	r = boundaryTraversal(one, n);
	int e1[1] = { 1 };
	expectArray(r, n, e1, 1);
	delete[] r;
	freeTree(one);

	// left chain: 1 -> 2 -> 3
	N* lc = mk(1, mk(2, mk(3), nullptr), nullptr);
	r = boundaryTraversal(lc, n);
	int e2[3] = { 1, 2, 3 };
	expectArray(r, n, e2, 3);
	delete[] r;
	freeTree(lc);

	// right chain: 1 -> 2 -> 3 : root, leaf 3, right boundary bottom-up (2)
	N* rc = mk(1, nullptr, mk(2, nullptr, mk(3)));
	r = boundaryTraversal(rc, n);
	int e3[3] = { 1, 3, 2 };
	expectArray(r, n, e3, 3);
	delete[] r;
	freeTree(rc);

	// perfect tree of 7: 1, 2, 4,5,6,7, 3
	N* p = mk(1, mk(2, mk(4), mk(5)), mk(3, mk(6), mk(7)));
	r = boundaryTraversal(p, n);
	int e4[7] = { 1, 2, 4, 5, 6, 7, 3 };
	expectArray(r, n, e4, 7);
	delete[] r;
	freeTree(p);

	n = -1;
	r = boundaryTraversal<int>(nullptr, n);
	EXPECT_EQ(n, 0);
	delete[] r;
}

void test_VerticalOrder() {
	N* t = mk(1, mk(2, mk(4), mk(5)), mk(3, mk(6, nullptr, mk(8)), mk(7, nullptr, mk(9))));
	int n = -1;
	int* r = verticalOrder(t, n);
	int e[9] = { 4, 2, 1, 5, 6, 3, 8, 7, 9 };
	expectArray(r, n, e, 9);
	delete[] r;
	freeTree(t);

	N* one = mk(5);
	r = verticalOrder(one, n);
	int e1[1] = { 5 };
	expectArray(r, n, e1, 1);
	delete[] r;
	freeTree(one);

	// left chain: columns -2, -1, 0
	N* lc = mk(1, mk(2, mk(3), nullptr), nullptr);
	r = verticalOrder(lc, n);
	int e2[3] = { 3, 2, 1 };
	expectArray(r, n, e2, 3);
	delete[] r;
	freeTree(lc);

	// same level + same column: 4 (left side) must come before 5 (right side)
	N* tie = mk(1, mk(2, nullptr, mk(4)), mk(3, mk(5), nullptr));
	r = verticalOrder(tie, n);
	int e3[5] = { 2, 1, 4, 5, 3 };
	expectArray(r, n, e3, 5);
	delete[] r;
	freeTree(tie);

	n = -1;
	r = verticalOrder<int>(nullptr, n);
	EXPECT_EQ(n, 0);
	delete[] r;
}

void test_FindLCA() {
	N* n4 = mk(4);
	N* n7 = mk(7);
	N* n6 = mk(6, n4, nullptr);
	N* n5 = mk(5, n7, n6);
	N* n9 = mk(9);
	N* n8 = mk(8, nullptr, n9);
	N* root = mk(3, n5, n8);

	EXPECT_TRUE(findLCA(root, 7, 6) == n5);
	EXPECT_TRUE(findLCA(root, 7, 8) == root);
	EXPECT_TRUE(findLCA(root, 4, 5) == n5);
	EXPECT_TRUE(findLCA(root, 4, 9) == root);
	EXPECT_TRUE(findLCA(root, 6, 6) == n6);
	EXPECT_TRUE(findLCA(root, 4, 7) == n5);
	EXPECT_TRUE(findLCA(root, 9, 8) == n8);
	EXPECT_TRUE(findLCA(root, 3, 9) == root);
	// one or both values missing
	EXPECT_TRUE(findLCA(root, 7, 100) == nullptr);
	EXPECT_TRUE(findLCA(root, 100, 7) == nullptr);
	EXPECT_TRUE(findLCA(root, 100, 200) == nullptr);
	EXPECT_TRUE(findLCA<int>(nullptr, 1, 2) == nullptr);
	freeTree(root);
}

void test_BuildTree() {
	int pr[8] = { 1, 2, 4, 7, 3, 5, 6, 8 };
	int io[8] = { 4, 7, 2, 1, 5, 3, 8, 6 };
	N* t = buildTree(pr, io, 8);
	ASSERT_EQ(t != nullptr, true);
	int lv[16];
	int n = levelOrder(t, lv);
	int e[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
	expectArray(lv, n, e, 8);
	int a[16];
	int m = 0;
	pre(t, a, m);
	expectArray(a, m, pr, 8);
	m = 0;
	in(t, a, m);
	expectArray(a, m, io, 8);
	freeTree(t);

	// single node
	int p1[1] = { 42 };
	N* one = buildTree(p1, p1, 1);
	ASSERT_EQ(one != nullptr, true);
	EXPECT_EQ(one->data, 42);
	EXPECT_TRUE(one->left == nullptr);
	EXPECT_TRUE(one->right == nullptr);
	freeTree(one);

	// left-skewed: pre 1 2 3, in 3 2 1
	int p2[3] = { 1, 2, 3 };
	int i2[3] = { 3, 2, 1 };
	N* sk = buildTree(p2, i2, 3);
	ASSERT_EQ(sk != nullptr, true);
	EXPECT_TRUE(sk->right == nullptr);
	m = 0;
	pre(sk, a, m);
	expectArray(a, m, p2, 3);
	m = 0;
	in(sk, a, m);
	expectArray(a, m, i2, 3);
	freeTree(sk);

	// right-skewed: pre 1 2 3, in 1 2 3
	int i3[3] = { 1, 2, 3 };
	N* rs = buildTree(p2, i3, 3);
	ASSERT_EQ(rs != nullptr, true);
	EXPECT_TRUE(rs->left == nullptr);
	m = 0;
	in(rs, a, m);
	expectArray(a, m, i3, 3);
	freeTree(rs);

	EXPECT_TRUE(buildTree<int>(p1, p1, 0) == nullptr);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.SumOfNodes", test_SumOfNodes },
		{ "Q2.FindMaxMin", test_FindMaxMin },
		{ "Q3.IsBalanced", test_IsBalanced },
		{ "Q4.PrintLevelK", test_PrintLevelK },
		{ "Q5.LeftView", test_LeftView },
		{ "Q6.BoundaryTraversal", test_BoundaryTraversal },
		{ "Q7.VerticalOrder", test_VerticalOrder },
		{ "Q8.FindLCA", test_FindLCA },
		{ "Q9.BuildTree", test_BuildTree }
	};
	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab9

inline int Test9_BinaryTree() {
	return Lab9::RunTests();
}
