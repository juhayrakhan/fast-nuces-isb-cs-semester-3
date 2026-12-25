#pragma once
#include "mytest.h"
#include "../4_LinkedList.h"

namespace Lab4 {

// ---------------------------------------------------------------------------
// Helpers (build / inspect lists directly through head, independent of the
// student's insert functions)
// ---------------------------------------------------------------------------
template <typename T>
void buildList(LinkedList<T>& list, const T arr[], int n) {
	list.head = nullptr;
	list.counter = 0;
	Node<T>* tail = nullptr;
	for (int i = 0; i < n; ++i) {
		Node<T>* nn = new Node<T>(arr[i]);
		if (tail == nullptr) list.head = nn; else tail->next = nn;
		tail = nn;
		list.counter++;
	}
}

// Returns true when the list holds exactly arr[0..n-1] (and ends with nullptr).
template <typename T>
bool listEquals(const LinkedList<T>& list, const T arr[], int n) {
	Node<T>* cur = list.head;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr) return false;
		if (!(cur->data == arr[i])) return false;
		cur = cur->next;
	}
	return cur == nullptr;
}

template <typename T>
void freeChain(Node<T>* h) {
	for (int i = 0; i < 1000 && h != nullptr; ++i) {
		Node<T>* nx = h->next;
		delete h;
		h = nx;
	}
}

template <typename T>
void fillArrayList(ArrayList<T>& l, const T arr[], int n) {
	for (int i = 0; i < n; ++i) l.insert(i, arr[i]);
}

template <typename T>
bool arrayListEquals(const ArrayList<T>& l, const T arr[], int n) {
	if (l.getSize() != n) return false;
	for (int i = 0; i < n; ++i) {
		if (!(l.get(i) == arr[i])) return false;
	}
	return true;
}

// ---------------------------------------------------------------------------
// Q1 - ArrayList core operations
// ---------------------------------------------------------------------------
void test_ArrayListInsertRemove() {
	ArrayList<int> l(4);
	EXPECT_TRUE(l.isEmpty());
	EXPECT_FALSE(l.isFull());
	EXPECT_EQ(l.getSize(), 0);

	EXPECT_TRUE(l.insert(0, 10));
	EXPECT_TRUE(l.insert(1, 30));
	EXPECT_TRUE(l.insert(1, 20));
	int exp1[3] = { 10, 20, 30 };
	EXPECT_TRUE(arrayListEquals(l, exp1, 3));
	EXPECT_FALSE(l.isEmpty());

	EXPECT_FALSE(l.insert(5, 99));
	EXPECT_FALSE(l.insert(-1, 99));
	EXPECT_EQ(l.getSize(), 3);

	EXPECT_TRUE(l.insert(0, 5));
	EXPECT_TRUE(l.isFull());
	EXPECT_FALSE(l.insert(2, 77));
	int exp2[4] = { 5, 10, 20, 30 };
	EXPECT_TRUE(arrayListEquals(l, exp2, 4));

	EXPECT_TRUE(l.remove(1));
	int exp3[3] = { 5, 20, 30 };
	EXPECT_TRUE(arrayListEquals(l, exp3, 3));
	EXPECT_FALSE(l.remove(3));
	EXPECT_FALSE(l.remove(-1));
	EXPECT_TRUE(l.remove(2));
	EXPECT_TRUE(l.remove(0));
	EXPECT_TRUE(l.remove(0));
	EXPECT_TRUE(l.isEmpty());
	EXPECT_FALSE(l.remove(0));
}

void test_ArrayListSearchGetReplace() {
	ArrayList<int> l(6);
	int vals[5] = { 4, 8, 15, 8, 23 };
	fillArrayList(l, vals, 5);

	EXPECT_EQ(l.search(8), 1);
	EXPECT_EQ(l.search(23), 4);
	EXPECT_EQ(l.search(4), 0);
	EXPECT_EQ(l.search(99), -1);

	EXPECT_EQ(l.get(0), 4);
	EXPECT_EQ(l.get(2), 15);
	EXPECT_EQ(l.get(4), 23);
	EXPECT_EQ(l.get(5), -1);
	EXPECT_EQ(l.get(-1), -1);

	EXPECT_TRUE(l.replace(2, 16));
	EXPECT_EQ(l.get(2), 16);
	EXPECT_FALSE(l.replace(5, 1));
	EXPECT_FALSE(l.replace(-1, 1));
	int exp[5] = { 4, 8, 16, 8, 23 };
	EXPECT_TRUE(arrayListEquals(l, exp, 5));

	ArrayList<int> empty(3);
	EXPECT_EQ(empty.get(0), -1);
	EXPECT_FALSE(empty.replace(0, 5));
	EXPECT_EQ(empty.search(1), -1);

	ArrayList<double> d(3);
	d.insert(0, 1.5);
	d.insert(1, 2.5);
	EXPECT_DOUBLE_EQ(d.get(1), 2.5);
	EXPECT_EQ(d.search(1.5), 0);
}

// ---------------------------------------------------------------------------
// Q2 - ArrayList reverse / removeDuplicates
// ---------------------------------------------------------------------------
void test_ArrayListReverse() {
	ArrayList<int> l(6);
	int vals[4] = { 10, 20, 30, 40 };
	fillArrayList(l, vals, 4);
	l.reverse();
	int exp[4] = { 40, 30, 20, 10 };
	EXPECT_TRUE(arrayListEquals(l, exp, 4));

	l.insert(4, 5);
	l.reverse();
	int exp2[5] = { 5, 10, 20, 30, 40 };
	EXPECT_TRUE(arrayListEquals(l, exp2, 5));

	ArrayList<int> one(2);
	one.insert(0, 7);
	one.reverse();
	EXPECT_EQ(one.get(0), 7);
	EXPECT_EQ(one.getSize(), 1);

	ArrayList<int> empty(2);
	empty.reverse();
	EXPECT_EQ(empty.getSize(), 0);
}

void test_ArrayListRemoveDuplicates() {
	ArrayList<int> l(8);
	int vals[6] = { 10, 20, 10, 30, 20, 10 };
	fillArrayList(l, vals, 6);
	EXPECT_EQ(l.removeDuplicates(), 3);
	int exp[3] = { 10, 20, 30 };
	EXPECT_TRUE(arrayListEquals(l, exp, 3));

	ArrayList<int> noDup(4);
	int nd[3] = { 1, 2, 3 };
	fillArrayList(noDup, nd, 3);
	EXPECT_EQ(noDup.removeDuplicates(), 0);
	EXPECT_TRUE(arrayListEquals(noDup, nd, 3));

	ArrayList<int> same(5);
	int sm[4] = { 4, 4, 4, 4 };
	fillArrayList(same, sm, 4);
	EXPECT_EQ(same.removeDuplicates(), 3);
	int exp2[1] = { 4 };
	EXPECT_TRUE(arrayListEquals(same, exp2, 1));

	ArrayList<int> empty(2);
	EXPECT_EQ(empty.removeDuplicates(), 0);
}

// ---------------------------------------------------------------------------
// Q3 - ArrayList findMinMax / rotateLeft
// ---------------------------------------------------------------------------
void test_ArrayListFindMinMax() {
	ArrayList<int> l(6);
	int vals[5] = { 7, -3, 12, 0, 9 };
	fillArrayList(l, vals, 5);
	int mn = 1000, mx = -1000;
	l.findMinMax(mn, mx);
	EXPECT_EQ(mn, -3);
	EXPECT_EQ(mx, 12);

	ArrayList<int> one(2);
	one.insert(0, 5);
	one.findMinMax(mn, mx);
	EXPECT_EQ(mn, 5);
	EXPECT_EQ(mx, 5);

	ArrayList<int> empty(2);
	mn = 111;
	mx = 222;
	empty.findMinMax(mn, mx);
	EXPECT_EQ(mn, 111);
	EXPECT_EQ(mx, 222);
}

void test_ArrayListRotateLeft() {
	ArrayList<int> l(6);
	int vals[5] = { 1, 2, 3, 4, 5 };
	fillArrayList(l, vals, 5);
	EXPECT_TRUE(l.rotateLeft(2));
	int exp[5] = { 3, 4, 5, 1, 2 };
	EXPECT_TRUE(arrayListEquals(l, exp, 5));

	EXPECT_TRUE(l.rotateLeft(7)); // 7 % 5 == 2
	int exp2[5] = { 5, 1, 2, 3, 4 };
	EXPECT_TRUE(arrayListEquals(l, exp2, 5));

	EXPECT_TRUE(l.rotateLeft(0));
	EXPECT_TRUE(arrayListEquals(l, exp2, 5));
	EXPECT_TRUE(l.rotateLeft(5));
	EXPECT_TRUE(arrayListEquals(l, exp2, 5));

	ArrayList<int> empty(2);
	EXPECT_FALSE(empty.rotateLeft(3));
	EXPECT_EQ(empty.getSize(), 0);
}

// ---------------------------------------------------------------------------
// Q4 - LinkedList basics
// ---------------------------------------------------------------------------
void test_LinkedListInsertHeadTail() {
	LinkedList<int> l;
	EXPECT_TRUE(l.isEmpty());
	l.insertAtHead(20);
	l.insertAtHead(10);
	l.insertAtTail(30);
	l.insertAtTail(40);
	int exp[4] = { 10, 20, 30, 40 };
	EXPECT_TRUE(listEquals(l, exp, 4));
	EXPECT_EQ(l.counter, 4);
	EXPECT_FALSE(l.isEmpty());

	LinkedList<int> l2;
	l2.insertAtTail(5);
	int exp2[1] = { 5 };
	EXPECT_TRUE(listEquals(l2, exp2, 1));
	EXPECT_EQ(l2.counter, 1);
}

void test_LinkedListInsertAfterBefore() {
	int vals[3] = { 1, 3, 5 };
	LinkedList<int> l;
	buildList(l, vals, 3);

	EXPECT_TRUE(l.insertAfter(2, 1));
	EXPECT_TRUE(l.insertAfter(6, 5));
	EXPECT_FALSE(l.insertAfter(99, 42));
	int exp[5] = { 1, 2, 3, 5, 6 };
	EXPECT_TRUE(listEquals(l, exp, 5));
	EXPECT_EQ(l.counter, 5);

	EXPECT_TRUE(l.insertBefore(0, 1));
	EXPECT_TRUE(l.insertBefore(4, 5));
	EXPECT_FALSE(l.insertBefore(99, 42));
	int exp2[7] = { 0, 1, 2, 3, 4, 5, 6 };
	EXPECT_TRUE(listEquals(l, exp2, 7));
	EXPECT_EQ(l.counter, 7);

	LinkedList<int> empty;
	EXPECT_FALSE(empty.insertAfter(1, 2));
	EXPECT_FALSE(empty.insertBefore(1, 2));
	EXPECT_EQ(empty.counter, 0);
}

void test_LinkedListSearchToString() {
	int vals[4] = { 10, 20, 30, 20 };
	LinkedList<int> l;
	buildList(l, vals, 4);
	EXPECT_EQ(l.search(10), 0);
	EXPECT_EQ(l.search(20), 1);
	EXPECT_EQ(l.search(30), 2);
	EXPECT_EQ(l.search(99), -1);
	EXPECT_EQ(l.toString(), string("10 -> 20 -> 30 -> 20 -> NULL"));

	LinkedList<int> empty;
	EXPECT_EQ(empty.search(1), -1);
	EXPECT_EQ(empty.toString(), string("NULL"));
	EXPECT_TRUE(empty.isEmpty());
}

// ---------------------------------------------------------------------------
// Q5..Q14 - LinkedList extra operations
// ---------------------------------------------------------------------------
void test_ReverseKGroup() {
	int vals[8] = { 10, 20, 30, 40, 50, 60, 70, 80 };
	LinkedList<int> l;
	buildList(l, vals, 8);
	l.reverseKGroup(3);
	int exp[8] = { 30, 20, 10, 60, 50, 40, 70, 80 };
	EXPECT_TRUE(listEquals(l, exp, 8));
	EXPECT_EQ(l.counter, 8);

	int v2[6] = { 1, 2, 3, 4, 5, 6 };
	LinkedList<int> l2;
	buildList(l2, v2, 6);
	l2.reverseKGroup(2);
	int exp2[6] = { 2, 1, 4, 3, 6, 5 };
	EXPECT_TRUE(listEquals(l2, exp2, 6));

	LinkedList<int> l3;
	buildList(l3, v2, 3);
	l3.reverseKGroup(5);
	int exp3[3] = { 1, 2, 3 };
	EXPECT_TRUE(listEquals(l3, exp3, 3));

	LinkedList<int> l4;
	buildList(l4, v2, 4);
	l4.reverseKGroup(4);
	int exp4[4] = { 4, 3, 2, 1 };
	EXPECT_TRUE(listEquals(l4, exp4, 4));

	LinkedList<int> l5;
	buildList(l5, v2, 4);
	l5.reverseKGroup(1);
	int exp5[4] = { 1, 2, 3, 4 };
	EXPECT_TRUE(listEquals(l5, exp5, 4));

	LinkedList<int> empty;
	empty.reverseKGroup(3);
	EXPECT_TRUE(empty.head == nullptr);
}

void test_SegregateEvenOdd() {
	int vals[9] = { 17, 15, 8, 12, 10, 5, 4, 1, 7 };
	LinkedList<int> l;
	buildList(l, vals, 9);
	Node<int>* oldHead = l.head;
	l.segregateEvenOdd();
	int exp[9] = { 8, 12, 10, 4, 17, 15, 5, 1, 7 };
	EXPECT_TRUE(listEquals(l, exp, 9));
	EXPECT_EQ(l.counter, 9);
	// the old head (17) is odd and must have been relinked, not copied
	Node<int>* cur = l.head;
	bool found = false;
	for (int i = 0; i < 9 && cur != nullptr; ++i) {
		if (cur == oldHead) found = true;
		cur = cur->next;
	}
	EXPECT_TRUE(found);

	int ev[3] = { 2, 4, 6 };
	LinkedList<int> l2;
	buildList(l2, ev, 3);
	l2.segregateEvenOdd();
	EXPECT_TRUE(listEquals(l2, ev, 3));

	int od[3] = { 1, 3, 5 };
	LinkedList<int> l3;
	buildList(l3, od, 3);
	l3.segregateEvenOdd();
	EXPECT_TRUE(listEquals(l3, od, 3));

	int mix[4] = { 1, 2, 3, 4 };
	LinkedList<int> l4;
	buildList(l4, mix, 4);
	l4.segregateEvenOdd();
	int exp4[4] = { 2, 4, 1, 3 };
	EXPECT_TRUE(listEquals(l4, exp4, 4));

	LinkedList<int> empty;
	empty.segregateEvenOdd();
	EXPECT_TRUE(empty.head == nullptr);
}

void test_PairwiseSwap() {
	int vals[5] = { 1, 2, 3, 4, 5 };
	LinkedList<int> l;
	buildList(l, vals, 5);
	Node<int>* n1 = l.head;
	Node<int>* n2 = l.head->next;
	l.pairwiseSwap();
	int exp[5] = { 2, 1, 4, 3, 5 };
	EXPECT_TRUE(listEquals(l, exp, 5));
	// nodes must be swapped, not their data
	EXPECT_TRUE(l.head == n2);
	EXPECT_TRUE(l.head->next == n1);
	EXPECT_EQ(l.counter, 5);

	LinkedList<int> l2;
	buildList(l2, vals, 4);
	l2.pairwiseSwap();
	int exp2[4] = { 2, 1, 4, 3 };
	EXPECT_TRUE(listEquals(l2, exp2, 4));

	LinkedList<int> l3;
	buildList(l3, vals, 1);
	l3.pairwiseSwap();
	int exp3[1] = { 1 };
	EXPECT_TRUE(listEquals(l3, exp3, 1));

	LinkedList<int> l4;
	buildList(l4, vals, 2);
	l4.pairwiseSwap();
	int exp4[2] = { 2, 1 };
	EXPECT_TRUE(listEquals(l4, exp4, 2));

	LinkedList<int> empty;
	empty.pairwiseSwap();
	EXPECT_TRUE(empty.head == nullptr);
}

void test_CalculateSumAndAverage() {
	double vals[4] = { 10.5, 20.5, 30.0, 39.0 };
	LinkedList<double> l;
	buildList(l, vals, 4);
	double sum = -1.0, avg = -1.0;
	l.calculateSumAndAverage(sum, avg);
	EXPECT_DOUBLE_EQ(sum, 100.0);
	EXPECT_DOUBLE_EQ(avg, 25.0);

	LinkedList<double> one;
	buildList(one, vals, 1);
	one.calculateSumAndAverage(sum, avg);
	EXPECT_DOUBLE_EQ(sum, 10.5);
	EXPECT_DOUBLE_EQ(avg, 10.5);

	LinkedList<double> empty;
	sum = 5.0;
	avg = 5.0;
	empty.calculateSumAndAverage(sum, avg);
	EXPECT_DOUBLE_EQ(sum, 0.0);
	EXPECT_DOUBLE_EQ(avg, 0.0);
}

void test_IsPalindrome() {
	int p1[5] = { 1, 2, 3, 2, 1 };
	LinkedList<int> l;
	buildList(l, p1, 5);
	EXPECT_TRUE(l.isPalindrome());
	EXPECT_TRUE(listEquals(l, p1, 5)); // must be restored

	int p2[4] = { 1, 2, 2, 1 };
	LinkedList<int> l2;
	buildList(l2, p2, 4);
	EXPECT_TRUE(l2.isPalindrome());
	EXPECT_TRUE(listEquals(l2, p2, 4));

	int np[4] = { 1, 2, 3, 4 };
	LinkedList<int> l3;
	buildList(l3, np, 4);
	EXPECT_FALSE(l3.isPalindrome());
	EXPECT_TRUE(listEquals(l3, np, 4));

	int np2[5] = { 1, 2, 3, 4, 1 };
	LinkedList<int> l4;
	buildList(l4, np2, 5);
	EXPECT_FALSE(l4.isPalindrome());
	EXPECT_TRUE(listEquals(l4, np2, 5));

	LinkedList<int> one;
	buildList(one, p1, 1);
	EXPECT_TRUE(one.isPalindrome());

	LinkedList<int> empty;
	EXPECT_TRUE(empty.isPalindrome());
}

void test_ReorderList() {
	int v5[5] = { 1, 2, 3, 4, 5 };
	LinkedList<int> l;
	buildList(l, v5, 5);
	Node<int>* oldHead = l.head;
	l.reorderList();
	int exp[5] = { 1, 5, 2, 4, 3 };
	EXPECT_TRUE(listEquals(l, exp, 5));
	EXPECT_TRUE(l.head == oldHead);

	int v4[4] = { 1, 2, 3, 4 };
	LinkedList<int> l2;
	buildList(l2, v4, 4);
	l2.reorderList();
	int exp2[4] = { 1, 4, 2, 3 };
	EXPECT_TRUE(listEquals(l2, exp2, 4));

	int v6[6] = { 10, 20, 30, 40, 50, 60 };
	LinkedList<int> l3;
	buildList(l3, v6, 6);
	l3.reorderList();
	int exp3[6] = { 10, 60, 20, 50, 30, 40 };
	EXPECT_TRUE(listEquals(l3, exp3, 6));

	LinkedList<int> l4;
	buildList(l4, v4, 2);
	l4.reorderList();
	int exp4[2] = { 1, 2 };
	EXPECT_TRUE(listEquals(l4, exp4, 2));

	LinkedList<int> empty;
	empty.reorderList();
	EXPECT_TRUE(empty.head == nullptr);
}

void test_CountFrequency() {
	int vals[5] = { 10, 20, 10, 30, 10 };
	LinkedList<int> l;
	buildList(l, vals, 5);
	EXPECT_EQ(l.countFrequency(10), 3);
	EXPECT_EQ(l.countFrequency(20), 1);
	EXPECT_EQ(l.countFrequency(99), 0);

	LinkedList<int> empty;
	EXPECT_EQ(empty.countFrequency(1), 0);

	double dv[3] = { 1.5, 1.5, 2.5 };
	LinkedList<double> d;
	buildList(d, dv, 3);
	EXPECT_EQ(d.countFrequency(1.5), 2);
}

void test_AddTwoNumbers() {
	int a[3] = { 2, 4, 3 };
	int b[3] = { 5, 6, 4 };
	LinkedList<int> la, lb;
	buildList(la, a, 3);
	buildList(lb, b, 3);
	Node<int>* r = addTwoNumbers(la.head, lb.head);
	int exp[3] = { 7, 0, 8 };
	Node<int>* cur = r;
	for (int i = 0; i < 3; ++i) {
		ASSERT_EQ(cur != nullptr, true);
		EXPECT_EQ(cur->data, exp[i]);
		cur = cur->next;
	}
	EXPECT_TRUE(cur == nullptr);
	EXPECT_TRUE(r != la.head && r != lb.head);
	freeChain(r);
	EXPECT_TRUE(listEquals(la, a, 3)); // inputs untouched
	EXPECT_TRUE(listEquals(lb, b, 3));

	// unequal lengths + final carry: 99 + 1 = 100 -> 0,0,1
	int c[2] = { 9, 9 };
	int d[1] = { 1 };
	LinkedList<int> lc, ld;
	buildList(lc, c, 2);
	buildList(ld, d, 1);
	Node<int>* r2 = addTwoNumbers(lc.head, ld.head);
	int exp2[3] = { 0, 0, 1 };
	cur = r2;
	for (int i = 0; i < 3; ++i) {
		ASSERT_EQ(cur != nullptr, true);
		EXPECT_EQ(cur->data, exp2[i]);
		cur = cur->next;
	}
	EXPECT_TRUE(cur == nullptr);
	freeChain(r2);

	// 0 + 0 = 0
	int z[1] = { 0 };
	LinkedList<int> lz1, lz2;
	buildList(lz1, z, 1);
	buildList(lz2, z, 1);
	Node<int>* r3 = addTwoNumbers(lz1.head, lz2.head);
	ASSERT_EQ(r3 != nullptr, true);
	EXPECT_EQ(r3->data, 0);
	EXPECT_TRUE(r3->next == nullptr);
	freeChain(r3);
}

void test_ListFindMinMax() {
	int vals[5] = { 8, -2, 15, 3, 0 };
	LinkedList<int> l;
	buildList(l, vals, 5);
	int mn = 500, mx = -500;
	l.findMinMax(mn, mx);
	EXPECT_EQ(mn, -2);
	EXPECT_EQ(mx, 15);

	LinkedList<int> one;
	buildList(one, vals, 1);
	one.findMinMax(mn, mx);
	EXPECT_EQ(mn, 8);
	EXPECT_EQ(mx, 8);

	LinkedList<int> empty;
	mn = 11;
	mx = 22;
	empty.findMinMax(mn, mx);
	EXPECT_EQ(mn, 11);
	EXPECT_EQ(mx, 22);

	double dv[3] = { 2.5, 9.25, -1.5 };
	LinkedList<double> d;
	buildList(d, dv, 3);
	double dmn = 0, dmx = 0;
	d.findMinMax(dmn, dmx);
	EXPECT_DOUBLE_EQ(dmn, -1.5);
	EXPECT_DOUBLE_EQ(dmx, 9.25);
}

void test_RotateRight() {
	int vals[5] = { 1, 2, 3, 4, 5 };
	LinkedList<int> l;
	buildList(l, vals, 5);
	l.rotateRight(2);
	int exp[5] = { 4, 5, 1, 2, 3 };
	EXPECT_TRUE(listEquals(l, exp, 5));

	l.rotateRight(7); // 7 % 5 == 2
	int exp2[5] = { 2, 3, 4, 5, 1 };
	EXPECT_TRUE(listEquals(l, exp2, 5));

	l.rotateRight(0);
	EXPECT_TRUE(listEquals(l, exp2, 5));
	l.rotateRight(5);
	EXPECT_TRUE(listEquals(l, exp2, 5));
	EXPECT_EQ(l.counter, 5);

	LinkedList<int> one;
	buildList(one, vals, 1);
	one.rotateRight(3);
	EXPECT_TRUE(listEquals(one, vals, 1));

	LinkedList<int> empty;
	empty.rotateRight(2);
	EXPECT_TRUE(empty.head == nullptr);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.ArrayList.InsertRemove", test_ArrayListInsertRemove },
		{ "Q1.ArrayList.SearchGetReplace", test_ArrayListSearchGetReplace },
		{ "Q2.ArrayList.Reverse", test_ArrayListReverse },
		{ "Q2.ArrayList.RemoveDuplicates", test_ArrayListRemoveDuplicates },
		{ "Q3.ArrayList.FindMinMax", test_ArrayListFindMinMax },
		{ "Q3.ArrayList.RotateLeft", test_ArrayListRotateLeft },
		{ "Q4.LinkedList.InsertHeadTail", test_LinkedListInsertHeadTail },
		{ "Q4.LinkedList.InsertAfterBefore", test_LinkedListInsertAfterBefore },
		{ "Q4.LinkedList.SearchToString", test_LinkedListSearchToString },
		{ "Q5.ReverseKGroup", test_ReverseKGroup },
		{ "Q6.SegregateEvenOdd", test_SegregateEvenOdd },
		{ "Q7.PairwiseSwap", test_PairwiseSwap },
		{ "Q8.CalculateSumAndAverage", test_CalculateSumAndAverage },
		{ "Q9.IsPalindrome", test_IsPalindrome },
		{ "Q10.ReorderList", test_ReorderList },
		{ "Q11.CountFrequency", test_CountFrequency },
		{ "Q12.AddTwoNumbers", test_AddTwoNumbers },
		{ "Q13.ListFindMinMax", test_ListFindMinMax },
		{ "Q14.RotateRight", test_RotateRight }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab4

inline int Test4_LinkedList() {
	return Lab4::RunTests();
}
