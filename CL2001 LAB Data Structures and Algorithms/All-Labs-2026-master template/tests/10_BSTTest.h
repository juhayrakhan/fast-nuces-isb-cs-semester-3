#pragma once
#include "mytest.h"
#include "../10_BST.h"

namespace Lab10 {

// ---------------------------------------------------------------------------
// Test helpers (do not depend on the student's code)
// ---------------------------------------------------------------------------

inline Node<int>* mk(int v, Node<int>* l = nullptr, Node<int>* r = nullptr) {
	Node<int>* n = new Node<int>(v);
	n->left = l;
	n->right = r;
	return n;
}

inline void freeTree(Node<int>* n) {
	if (n == nullptr) return;
	freeTree(n->left);
	freeTree(n->right);
	delete n;
}

inline bool sameTree(Node<int>* a, Node<int>* b) {
	if (a == nullptr || b == nullptr) return a == b;
	return a->data == b->data && sameTree(a->left, b->left) && sameTree(a->right, b->right);
}

inline int treeHeight(Node<int>* n) {
	if (n == nullptr) return 0;
	int l = treeHeight(n->left);
	int r = treeHeight(n->right);
	return 1 + (l > r ? l : r);
}

inline bool balancedTree(Node<int>* n) {
	if (n == nullptr) return true;
	int d = treeHeight(n->left) - treeHeight(n->right);
	if (d < -1 || d > 1) return false;
	return balancedTree(n->left) && balancedTree(n->right);
}

inline bool bstRange(Node<int>* n, long long lo, long long hi) {
	if (n == nullptr) return true;
	if (n->data <= lo || n->data >= hi) return false;
	return bstRange(n->left, lo, n->data) && bstRange(n->right, n->data, hi);
}

inline int fillInorder(Node<int>* n, int out[], int idx) {
	if (n == nullptr) return idx;
	idx = fillInorder(n->left, out, idx);
	out[idx++] = n->data;
	return fillInorder(n->right, out, idx);
}

inline int fillPreorder(Node<int>* n, int out[], int idx) {
	if (n == nullptr) return idx;
	out[idx++] = n->data;
	idx = fillPreorder(n->left, out, idx);
	return fillPreorder(n->right, out, idx);
}

// ---------------------------------------------------------------------------
// Q1. BST class
// ---------------------------------------------------------------------------

inline void buildClassic(BST<int>& t) {
	int vals[7] = { 50, 30, 70, 20, 40, 60, 80 };
	for (int i = 0; i < 7; ++i) t.insert(vals[i]);
}

void test_BSTInsertSearch() {
	BST<int> t;
	EXPECT_FALSE(t.search(5));
	EXPECT_EQ(t.size(), 0);
	buildClassic(t);
	EXPECT_EQ(t.size(), 7);
	EXPECT_TRUE(t.search(40));
	EXPECT_TRUE(t.search(50));
	EXPECT_TRUE(t.search(80));
	EXPECT_FALSE(t.search(45));
	EXPECT_FALSE(t.search(0));
	EXPECT_FALSE(t.search(100));
}

void test_BSTDuplicatesIgnored() {
	BST<int> t;
	int vals[5] = { 8, 3, 10, 3, 1 };
	for (int i = 0; i < 5; ++i) t.insert(vals[i]);
	EXPECT_EQ(t.size(), 4);
	int out[16];
	int n = t.inorder(out);
	ASSERT_EQ(n, 4);
	int exp[4] = { 1, 3, 8, 10 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(out[i], exp[i]);
}

void test_BSTMinMax() {
	BST<int> t;
	buildClassic(t);
	EXPECT_EQ(t.findMin(), 20);
	EXPECT_EQ(t.findMax(), 80);
	BST<int> single;
	single.insert(7);
	EXPECT_EQ(single.findMin(), 7);
	EXPECT_EQ(single.findMax(), 7);
	BST<double> d;
	d.insert(2.5);
	d.insert(-1.5);
	d.insert(9.25);
	EXPECT_DOUBLE_EQ(d.findMin(), -1.5);
	EXPECT_DOUBLE_EQ(d.findMax(), 9.25);
}

void test_BSTTraversals() {
	BST<int> t;
	buildClassic(t);
	int out[16];
	int inExp[7] = { 20, 30, 40, 50, 60, 70, 80 };
	int preExp[7] = { 50, 30, 20, 40, 70, 60, 80 };
	int postExp[7] = { 20, 40, 30, 60, 80, 70, 50 };

	ASSERT_EQ(t.inorder(out), 7);
	for (int i = 0; i < 7; ++i) EXPECT_EQ(out[i], inExp[i]);
	ASSERT_EQ(t.preorder(out), 7);
	for (int i = 0; i < 7; ++i) EXPECT_EQ(out[i], preExp[i]);
	ASSERT_EQ(t.postorder(out), 7);
	for (int i = 0; i < 7; ++i) EXPECT_EQ(out[i], postExp[i]);

	BST<int> empty;
	EXPECT_EQ(empty.inorder(out), 0);
	EXPECT_EQ(empty.preorder(out), 0);
	EXPECT_EQ(empty.postorder(out), 0);
}

void test_BSTDisplay() {
	BST<int> t;
	buildClassic(t);
	string expected = "Inorder: 20 30 40 50 60 70 80\nPreorder: 50 30 20 40 70 60 80\nPostorder: 20 40 30 60 80 70 50";
	EXPECT_TRUE(t.display() == expected);
	BST<int> empty;
	EXPECT_TRUE(empty.display() == "Inorder: \nPreorder: \nPostorder: ");
}

void test_BSTGetRoot() {
	BST<int> t;
	EXPECT_TRUE(t.getRoot() == nullptr);
	buildClassic(t);
	EXPECT_TRUE(t.getRoot() != nullptr);
	EXPECT_EQ(t.getRoot()->data, 50);
	EXPECT_EQ(t.getRoot()->left->data, 30);
	EXPECT_EQ(t.getRoot()->right->data, 70);
}

// ---------------------------------------------------------------------------
// Q2. isValidBST
// ---------------------------------------------------------------------------

void test_IsValidBST() {
	// [2,1,3]
	Node<int>* a = mk(2, mk(1), mk(3));
	EXPECT_TRUE(isValidBST(a));
	freeTree(a);

	// [5,1,4,null,null,3,6]
	Node<int>* b = mk(5, mk(1), mk(4, mk(3), mk(6)));
	EXPECT_FALSE(isValidBST(b));
	freeTree(b);

	// [5,3,7,2,6]: 6 is in the left subtree of 5
	Node<int>* c = mk(5, mk(3, mk(2), mk(6)), mk(7));
	EXPECT_FALSE(isValidBST(c));
	freeTree(c);

	// duplicates are invalid
	Node<int>* d = mk(2, mk(2), mk(3));
	EXPECT_FALSE(isValidBST(d));
	freeTree(d);

	Node<int>* e = mk(10);
	EXPECT_TRUE(isValidBST(e));
	freeTree(e);

	EXPECT_TRUE(isValidBST<int>(nullptr));

	// valid bigger tree
	Node<int>* f = mk(50, mk(30, mk(20), mk(40)), mk(70, mk(60), mk(80)));
	EXPECT_TRUE(isValidBST(f));
	freeTree(f);
}

// ---------------------------------------------------------------------------
// Q3. Lowest common ancestor
// ---------------------------------------------------------------------------

inline Node<int>* lcaTree() {
	// [6,2,8,0,4,7,9,null,null,3,5]
	return mk(6, mk(2, mk(0), mk(4, mk(3), mk(5))), mk(8, mk(7), mk(9)));
}

void test_LowestCommonAncestor() {
	Node<int>* t = lcaTree();
	Node<int>* r = lowestCommonAncestor(t, 2, 8);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 6);

	r = lowestCommonAncestor(t, 2, 4);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 2);

	r = lowestCommonAncestor(t, 3, 5);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 4);

	r = lowestCommonAncestor(t, 0, 5);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 2);

	r = lowestCommonAncestor(t, 7, 9);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 8);

	r = lowestCommonAncestor(t, 6, 9);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 6);

	r = lowestCommonAncestor(t, 5, 5);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 5);
	freeTree(t);
}

void test_LowestCommonAncestorSkewed() {
	// 1 -> 2 -> 3 -> 4 -> 5 (right skewed, height == number of nodes)
	Node<int>* t = mk(1, nullptr, mk(2, nullptr, mk(3, nullptr, mk(4, nullptr, mk(5)))));
	Node<int>* r = lowestCommonAncestor(t, 4, 5);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 4);
	r = lowestCommonAncestor(t, 2, 5);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 2);
	r = lowestCommonAncestor(t, 1, 3);
	EXPECT_TRUE(r != nullptr);
	EXPECT_EQ(r->data, 1);
	freeTree(t);
	// tree must be untouched
	Node<int>* t2 = lcaTree();
	lowestCommonAncestor(t2, 3, 9);
	Node<int>* orig = lcaTree();
	EXPECT_TRUE(sameTree(t2, orig));
	freeTree(t2);
	freeTree(orig);
}

// ---------------------------------------------------------------------------
// Q4. Serialize / deserialize
// ---------------------------------------------------------------------------

void test_SerializeRoundTrip() {
	Node<int>* a = mk(2, mk(1), mk(3));
	string s = BSTCodec<int>::serialize(a);
	Node<int>* ra = BSTCodec<int>::deserialize(s);
	EXPECT_TRUE(sameTree(a, ra));
	freeTree(ra);
	freeTree(a);

	Node<int>* b = lcaTree();
	Node<int>* rb = BSTCodec<int>::deserialize(BSTCodec<int>::serialize(b));
	EXPECT_TRUE(sameTree(b, rb));
	freeTree(rb);
	freeTree(b);

	// skewed tree
	Node<int>* c = mk(5, mk(4, mk(3, mk(2, mk(1)))));
	Node<int>* rc = BSTCodec<int>::deserialize(BSTCodec<int>::serialize(c));
	EXPECT_TRUE(sameTree(c, rc));
	freeTree(rc);
	freeTree(c);

	// single node with a multi digit and negative value
	Node<int>* d = mk(-120, mk(-300), mk(4567));
	Node<int>* rd = BSTCodec<int>::deserialize(BSTCodec<int>::serialize(d));
	EXPECT_TRUE(sameTree(d, rd));
	freeTree(rd);
	freeTree(d);
}

void test_SerializeEmptyAndCompact() {
	EXPECT_TRUE(BSTCodec<int>::serialize(nullptr) == "");
	Node<int>* e = BSTCodec<int>::deserialize("");
	EXPECT_TRUE(e == nullptr);

	// compact: no null markers, so the string must be short
	Node<int>* t = mk(2, mk(1), mk(3));
	string s = BSTCodec<int>::serialize(t);
	EXPECT_TRUE(s.size() <= 5);
	EXPECT_TRUE(s.size() >= 3);
	freeTree(t);
}

// ---------------------------------------------------------------------------
// Q5. KthLargest
// ---------------------------------------------------------------------------

void test_KthLargestExample() {
	int nums[4] = { 4, 5, 8, 2 };
	KthLargest<int> k(3, nums, 4);
	EXPECT_EQ(k.add(3), 4);
	EXPECT_EQ(k.add(5), 5);
	EXPECT_EQ(k.add(10), 5);
	EXPECT_EQ(k.add(9), 8);
	EXPECT_EQ(k.add(4), 8);
}

void test_KthLargestDuplicates() {
	int nums[3] = { 7, 7, 7 };
	KthLargest<int> k(2, nums, 3);
	EXPECT_EQ(k.add(7), 7);
	EXPECT_EQ(k.add(9), 7);
	EXPECT_EQ(k.add(10), 9);

	KthLargest<int> one(1, nums, 0);
	EXPECT_EQ(one.add(-5), -5);
	EXPECT_EQ(one.add(-9), -5);
	EXPECT_EQ(one.add(3), 3);

	int more[2] = { 1, 2 };
	KthLargest<int> last(3, more, 2);
	EXPECT_EQ(last.add(0), 0);
	EXPECT_EQ(last.add(5), 1);
	EXPECT_EQ(last.add(5), 2);
}

// ---------------------------------------------------------------------------
// Q6. BST from preorder
// ---------------------------------------------------------------------------

void test_BstFromPreorder() {
	int pre[6] = { 8, 5, 1, 7, 10, 12 };
	Node<int>* t = bstFromPreorder(pre, 6);
	Node<int>* exp = mk(8, mk(5, mk(1), mk(7)), mk(10, nullptr, mk(12)));
	EXPECT_TRUE(sameTree(t, exp));
	freeTree(t);
	freeTree(exp);

	int one[1] = { 3 };
	Node<int>* s = bstFromPreorder(one, 1);
	EXPECT_TRUE(s != nullptr);
	EXPECT_EQ(s->data, 3);
	EXPECT_TRUE(s->left == nullptr);
	EXPECT_TRUE(s->right == nullptr);
	freeTree(s);

	int skew[4] = { 4, 3, 2, 1 };
	Node<int>* k = bstFromPreorder(skew, 4);
	Node<int>* ke = mk(4, mk(3, mk(2, mk(1))));
	EXPECT_TRUE(sameTree(k, ke));
	freeTree(k);
	freeTree(ke);

	EXPECT_TRUE(bstFromPreorder(one, 0) == nullptr);
}

// ---------------------------------------------------------------------------
// Q7. Recover tree
// ---------------------------------------------------------------------------

void test_RecoverTreeAdjacent() {
	// [3,1,4,null,null,2] -> [2,1,4,null,null,3]
	Node<int>* t = mk(3, mk(1), mk(4, mk(2)));
	recoverTree(t);
	Node<int>* exp = mk(2, mk(1), mk(4, mk(3)));
	EXPECT_TRUE(sameTree(t, exp));
	freeTree(t);
	freeTree(exp);

	// [1,3,null,null,2] -> [3,1,null,null,2]
	Node<int>* u = mk(1, mk(3, nullptr, mk(2)));
	recoverTree(u);
	Node<int>* ue = mk(3, mk(1, nullptr, mk(2)));
	EXPECT_TRUE(sameTree(u, ue));
	freeTree(u);
	freeTree(ue);
}

void test_RecoverTreeFar() {
	// [50,70,30,20,40,60,80] -> [50,30,70,20,40,60,80]
	Node<int>* t = mk(50, mk(70, mk(20), mk(40)), mk(30, mk(60), mk(80)));
	recoverTree(t);
	Node<int>* exp = mk(50, mk(30, mk(20), mk(40)), mk(70, mk(60), mk(80)));
	EXPECT_TRUE(sameTree(t, exp));
	freeTree(t);
	freeTree(exp);

	// root swapped with a leaf: 80 at root, 50 at the far right
	Node<int>* u = mk(80, mk(30, mk(20), mk(40)), mk(70, mk(60), mk(50)));
	recoverTree(u);
	Node<int>* ue = mk(50, mk(30, mk(20), mk(40)), mk(70, mk(60), mk(80)));
	EXPECT_TRUE(sameTree(u, ue));
	freeTree(u);
	freeTree(ue);
}

void test_RecoverTreeAlreadyValid() {
	Node<int>* t = mk(4, mk(2, mk(1), mk(3)), mk(6));
	recoverTree(t);
	Node<int>* exp = mk(4, mk(2, mk(1), mk(3)), mk(6));
	EXPECT_TRUE(sameTree(t, exp));
	freeTree(t);
	freeTree(exp);
}

// ---------------------------------------------------------------------------
// Q8. Complete binary tree
// ---------------------------------------------------------------------------

void test_BinaryTreeComplete() {
	BinaryTree<int> t;
	EXPECT_EQ(t.size(), 0);
	EXPECT_TRUE(t.getRoot() == nullptr);
	for (int i = 1; i <= 7; ++i) t.insert(i);
	EXPECT_EQ(t.size(), 7);
	EXPECT_TRUE(t.getRoot() != nullptr);
	EXPECT_EQ(t.getRoot()->data, 1);
	EXPECT_EQ(t.getRoot()->left->data, 2);
	EXPECT_EQ(t.getRoot()->right->data, 3);

	int out[16];
	int lvl[7] = { 1, 2, 3, 4, 5, 6, 7 };
	int pre[7] = { 1, 2, 4, 5, 3, 6, 7 };
	int in[7] = { 4, 2, 5, 1, 6, 3, 7 };
	int post[7] = { 4, 5, 2, 6, 7, 3, 1 };
	ASSERT_EQ(t.display(out), 7);
	for (int i = 0; i < 7; ++i) EXPECT_EQ(out[i], lvl[i]);
	ASSERT_EQ(t.preorderTraversal(out), 7);
	for (int i = 0; i < 7; ++i) EXPECT_EQ(out[i], pre[i]);
	ASSERT_EQ(t.inorderTraversal(out), 7);
	for (int i = 0; i < 7; ++i) EXPECT_EQ(out[i], in[i]);
	ASSERT_EQ(t.postorderTraversal(out), 7);
	for (int i = 0; i < 7; ++i) EXPECT_EQ(out[i], post[i]);
}

void test_BinaryTreeNotPerfect() {
	BinaryTree<int> t;
	int vals[6] = { 10, 20, 30, 40, 50, 60 };
	for (int i = 0; i < 6; ++i) t.insert(vals[i]);
	int out[16];
	// shape: 10(20(40,50),30(60))
	int pre[6] = { 10, 20, 40, 50, 30, 60 };
	int in[6] = { 40, 20, 50, 10, 60, 30 };
	int post[6] = { 40, 50, 20, 60, 30, 10 };
	ASSERT_EQ(t.preorderTraversal(out), 6);
	for (int i = 0; i < 6; ++i) EXPECT_EQ(out[i], pre[i]);
	ASSERT_EQ(t.inorderTraversal(out), 6);
	for (int i = 0; i < 6; ++i) EXPECT_EQ(out[i], in[i]);
	ASSERT_EQ(t.postorderTraversal(out), 6);
	for (int i = 0; i < 6; ++i) EXPECT_EQ(out[i], post[i]);

	// duplicates allowed
	BinaryTree<int> d;
	d.insert(5);
	d.insert(5);
	d.insert(5);
	EXPECT_EQ(d.size(), 3);
	EXPECT_EQ(d.display(out), 3);

	BinaryTree<int> empty;
	EXPECT_EQ(empty.display(out), 0);
	EXPECT_EQ(empty.inorderTraversal(out), 0);
}

// ---------------------------------------------------------------------------
// Q9. Sorted array to height balanced BST
// ---------------------------------------------------------------------------

void test_SortedArrayToBST() {
	int nums[5] = { -10, -3, 0, 5, 9 };
	Node<int>* t = sortedArrayToBST(nums, 5);
	EXPECT_TRUE(t != nullptr);
	EXPECT_TRUE(bstRange(t, -1000000, 1000000));
	EXPECT_TRUE(balancedTree(t));
	int out[8];
	int n = fillInorder(t, out, 0);
	ASSERT_EQ(n, 5);
	for (int i = 0; i < 5; ++i) EXPECT_EQ(out[i], nums[i]);
	freeTree(t);

	int big[15];
	for (int i = 0; i < 15; ++i) big[i] = i * 2;
	Node<int>* b = sortedArrayToBST(big, 15);
	EXPECT_TRUE(bstRange(b, -1000000, 1000000));
	EXPECT_TRUE(balancedTree(b));
	EXPECT_EQ(treeHeight(b), 4);
	int out2[20];
	EXPECT_EQ(fillInorder(b, out2, 0), 15);
	for (int i = 0; i < 15; ++i) EXPECT_EQ(out2[i], big[i]);
	freeTree(b);

	int two[2] = { 1, 3 };
	Node<int>* c = sortedArrayToBST(two, 2);
	EXPECT_TRUE(balancedTree(c));
	EXPECT_EQ(fillInorder(c, out, 0), 2);
	freeTree(c);

	EXPECT_TRUE(sortedArrayToBST(two, 0) == nullptr);
}

// ---------------------------------------------------------------------------
// Q10. Range sum
// ---------------------------------------------------------------------------

void test_RangeSumBST() {
	// [10,5,15,3,7,null,18]
	Node<int>* t = mk(10, mk(5, mk(3), mk(7)), mk(15, nullptr, mk(18)));
	EXPECT_EQ(rangeSumBST(t, 7, 15), 32);
	EXPECT_EQ(rangeSumBST(t, 6, 10), 17);
	EXPECT_EQ(rangeSumBST(t, 0, 100), 58);
	EXPECT_EQ(rangeSumBST(t, 20, 30), 0);
	EXPECT_EQ(rangeSumBST(t, 10, 10), 10);
	EXPECT_EQ(rangeSumBST(t, 3, 3), 3);
	freeTree(t);
	EXPECT_EQ(rangeSumBST<int>(nullptr, 1, 5), 0);
}

// ---------------------------------------------------------------------------
// Q11. areIdentical
// ---------------------------------------------------------------------------

void test_AreIdentical() {
	Node<int>* a = mk(1, mk(2, mk(4), mk(5)), mk(3));
	Node<int>* b = mk(1, mk(2, mk(4), mk(5)), mk(3));
	EXPECT_TRUE(areIdentical(a, b));

	// same values, node 4 on a different side of node 2
	Node<int>* c = mk(1, mk(2, nullptr, mk(4)), mk(3, mk(5)));
	Node<int>* d = mk(1, mk(2, mk(4)), mk(3, mk(5)));
	EXPECT_FALSE(areIdentical(c, d));

	Node<int>* e = mk(1, mk(2, mk(4), mk(6)), mk(3));
	EXPECT_FALSE(areIdentical(a, e));

	Node<int>* f = mk(1, mk(2, mk(4)), mk(3));
	EXPECT_FALSE(areIdentical(a, f));

	EXPECT_TRUE(areIdentical<int>(nullptr, nullptr));
	EXPECT_FALSE(areIdentical(a, static_cast<Node<int>*>(nullptr)));
	EXPECT_FALSE(areIdentical(static_cast<Node<int>*>(nullptr), a));
	EXPECT_TRUE(areIdentical(a, a));

	freeTree(a);
	freeTree(b);
	freeTree(c);
	freeTree(d);
	freeTree(e);
	freeTree(f);
}

// ---------------------------------------------------------------------------
// Q12. Zigzag traversal
// ---------------------------------------------------------------------------

void test_ZigzagTraversal() {
	Node<int>* t = mk(1, mk(2, mk(4, mk(8), mk(9)), mk(5)), mk(3, mk(6), mk(7)));
	int size = -1;
	int* z = zigzagTraversal(t, size);
	ASSERT_EQ(size, 9);
	int exp[9] = { 1, 3, 2, 4, 5, 6, 7, 9, 8 };
	for (int i = 0; i < 9; ++i) EXPECT_EQ(z[i], exp[i]);
	delete[] z;
	freeTree(t);

	Node<int>* one = mk(42);
	int* s = zigzagTraversal(one, size);
	ASSERT_EQ(size, 1);
	EXPECT_EQ(s[0], 42);
	delete[] s;
	freeTree(one);

	// left skewed: every level has one node
	Node<int>* sk = mk(1, mk(2, mk(3)));
	int* k = zigzagTraversal(sk, size);
	ASSERT_EQ(size, 3);
	EXPECT_EQ(k[0], 1);
	EXPECT_EQ(k[1], 2);
	EXPECT_EQ(k[2], 3);
	delete[] k;
	freeTree(sk);

	size = -1;
	int* e = zigzagTraversal<int>(nullptr, size);
	EXPECT_EQ(size, 0);
	delete[] e;
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.BST.InsertSearch", test_BSTInsertSearch },
		{ "Q1.BST.DuplicatesIgnored", test_BSTDuplicatesIgnored },
		{ "Q1.BST.MinMax", test_BSTMinMax },
		{ "Q1.BST.Traversals", test_BSTTraversals },
		{ "Q1.BST.Display", test_BSTDisplay },
		{ "Q1.BST.GetRoot", test_BSTGetRoot },
		{ "Q2.IsValidBST", test_IsValidBST },
		{ "Q3.LowestCommonAncestor", test_LowestCommonAncestor },
		{ "Q3.LowestCommonAncestorSkewed", test_LowestCommonAncestorSkewed },
		{ "Q4.Serialize.RoundTrip", test_SerializeRoundTrip },
		{ "Q4.Serialize.EmptyAndCompact", test_SerializeEmptyAndCompact },
		{ "Q5.KthLargest.Example", test_KthLargestExample },
		{ "Q5.KthLargest.Duplicates", test_KthLargestDuplicates },
		{ "Q6.BstFromPreorder", test_BstFromPreorder },
		{ "Q7.RecoverTree.Adjacent", test_RecoverTreeAdjacent },
		{ "Q7.RecoverTree.Far", test_RecoverTreeFar },
		{ "Q7.RecoverTree.AlreadyValid", test_RecoverTreeAlreadyValid },
		{ "Q8.BinaryTree.Complete", test_BinaryTreeComplete },
		{ "Q8.BinaryTree.NotPerfect", test_BinaryTreeNotPerfect },
		{ "Q9.SortedArrayToBST", test_SortedArrayToBST },
		{ "Q10.RangeSumBST", test_RangeSumBST },
		{ "Q11.AreIdentical", test_AreIdentical },
		{ "Q12.ZigzagTraversal", test_ZigzagTraversal }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab10

inline int Test10_BST() {
	return Lab10::RunTests();
}
