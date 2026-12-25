#pragma once
#include "mytest.h"
#include "../5_LinkedListDeletion.h"

namespace Lab5 {

// ---------------------------------------------------------------------------
// Helpers (build / inspect lists directly through head, independent of the
// student's code)
// ---------------------------------------------------------------------------
template <typename T>
void buildList(LinkedList<T>& list, const T arr[], int n) {
	list.head = nullptr;
	Node<T>* tail = nullptr;
	for (int i = 0; i < n; ++i) {
		Node<T>* nn = new Node<T>(arr[i]);
		if (tail == nullptr) list.head = nn; else tail->next = nn;
		tail = nn;
	}
}

// True when the list holds exactly arr[0..n-1] and then ends (bounded walk,
// so a cyclic list simply fails instead of hanging).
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

inline bool listEqualsDouble(const LinkedList<double>& list, const double arr[], int n) {
	Node<double>* cur = list.head;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr) return false;
		if (mini_gtest::absVal(cur->data - arr[i]) > 1e-6) return false;
		cur = cur->next;
	}
	return cur == nullptr;
}

template <typename T>
int listLength(const LinkedList<T>& list) {
	int n = 0;
	for (Node<T>* c = list.head; c != nullptr && n < 1000; c = c->next) ++n;
	return n;
}

// ---------------------------------------------------------------------------
// Q1 - basic deletion
// ---------------------------------------------------------------------------
void test_DeleteFromStart() {
	int vals[3] = { 1, 2, 3 };
	LinkedList<int> l;
	buildList(l, vals, 3);
	EXPECT_FALSE(l.isEmpty());
	EXPECT_TRUE(l.deleteFromStart());
	int exp[2] = { 2, 3 };
	EXPECT_TRUE(listEquals(l, exp, 2));
	EXPECT_TRUE(l.deleteFromStart());
	EXPECT_TRUE(l.deleteFromStart());
	EXPECT_TRUE(l.head == nullptr);
	EXPECT_TRUE(l.isEmpty());
	EXPECT_FALSE(l.deleteFromStart());
}

void test_DeleteFromEnd() {
	int vals[3] = { 1, 2, 3 };
	LinkedList<int> l;
	buildList(l, vals, 3);
	EXPECT_TRUE(l.deleteFromEnd());
	int exp[2] = { 1, 2 };
	EXPECT_TRUE(listEquals(l, exp, 2));
	EXPECT_TRUE(l.deleteFromEnd());
	int exp2[1] = { 1 };
	EXPECT_TRUE(listEquals(l, exp2, 1));
	EXPECT_TRUE(l.deleteFromEnd());
	EXPECT_TRUE(l.head == nullptr);
	EXPECT_FALSE(l.deleteFromEnd());
}

void test_DeleteAtLocation() {
	int vals[5] = { 10, 20, 30, 40, 50 };
	LinkedList<int> l;
	buildList(l, vals, 5);
	EXPECT_TRUE(l.deleteAtLocation(2));
	int exp[4] = { 10, 20, 40, 50 };
	EXPECT_TRUE(listEquals(l, exp, 4));
	EXPECT_TRUE(l.deleteAtLocation(0));
	int exp2[3] = { 20, 40, 50 };
	EXPECT_TRUE(listEquals(l, exp2, 3));
	EXPECT_TRUE(l.deleteAtLocation(2));
	int exp3[2] = { 20, 40 };
	EXPECT_TRUE(listEquals(l, exp3, 2));
	EXPECT_FALSE(l.deleteAtLocation(2));
	EXPECT_FALSE(l.deleteAtLocation(-1));
	EXPECT_TRUE(listEquals(l, exp3, 2));

	LinkedList<int> empty;
	empty.head = nullptr;
	EXPECT_FALSE(empty.deleteAtLocation(0));
}

// ---------------------------------------------------------------------------
// Q2 - removeDuplicates
// ---------------------------------------------------------------------------
void test_RemoveDuplicates() {
	int v1[6] = { 3, 5, 3, 7, 5, 3 };
	LinkedList<int> l1;
	buildList(l1, v1, 6);
	l1.removeDuplicates();
	int e1[3] = { 3, 5, 7 };
	EXPECT_TRUE(listEquals(l1, e1, 3));

	int v2[4] = { 4, 4, 4, 4 };
	LinkedList<int> l2;
	buildList(l2, v2, 4);
	l2.removeDuplicates();
	int e2[1] = { 4 };
	EXPECT_TRUE(listEquals(l2, e2, 1));

	int v3[5] = { 1, 1, 2, 2, 3 };
	LinkedList<int> l3;
	buildList(l3, v3, 5);
	l3.removeDuplicates();
	int e3[3] = { 1, 2, 3 };
	EXPECT_TRUE(listEquals(l3, e3, 3));

	int v4[3] = { 1, 2, 3 };
	LinkedList<int> l4;
	buildList(l4, v4, 3);
	l4.removeDuplicates();
	EXPECT_TRUE(listEquals(l4, v4, 3));

	int v5[5] = { 9, 8, 7, 8, 9 };
	LinkedList<int> l5;
	buildList(l5, v5, 5);
	l5.removeDuplicates();
	int e5[3] = { 9, 8, 7 };
	EXPECT_TRUE(listEquals(l5, e5, 3));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.removeDuplicates();
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q3 - reconcileOpposingPairs
// ---------------------------------------------------------------------------
void test_ReconcileOpposingPairs() {
	int v1[4] = { 10, 5, -5, -10 };
	LinkedList<int> l1;
	buildList(l1, v1, 4);
	l1.reconcileOpposingPairs();
	EXPECT_TRUE(l1.head == nullptr);

	int v2[4] = { 3, 4, -4, 6 };
	LinkedList<int> l2;
	buildList(l2, v2, 4);
	l2.reconcileOpposingPairs();
	int e2[2] = { 3, 6 };
	EXPECT_TRUE(listEquals(l2, e2, 2));

	int v3[3] = { 1, 2, 3 };
	LinkedList<int> l3;
	buildList(l3, v3, 3);
	l3.reconcileOpposingPairs();
	EXPECT_TRUE(listEquals(l3, v3, 3));

	int v4[3] = { -4, 4, 7 };
	LinkedList<int> l4;
	buildList(l4, v4, 3);
	l4.reconcileOpposingPairs();
	int e4[1] = { 7 };
	EXPECT_TRUE(listEquals(l4, e4, 1));

	int v5[3] = { 7, 2, -2 };
	LinkedList<int> l5;
	buildList(l5, v5, 3);
	l5.reconcileOpposingPairs();
	EXPECT_TRUE(listEquals(l5, e4, 1));

	int v6[5] = { 5, 3, -3, -5, 8 };
	LinkedList<int> l6;
	buildList(l6, v6, 5);
	l6.reconcileOpposingPairs();
	int e6[1] = { 8 };
	EXPECT_TRUE(listEquals(l6, e6, 1));

	int v7[4] = { 1, -1, 2, -2 };
	LinkedList<int> l7;
	buildList(l7, v7, 4);
	l7.reconcileOpposingPairs();
	EXPECT_TRUE(l7.head == nullptr);

	int v8[5] = { 1, 2, -2, -1, 1 };
	LinkedList<int> l8;
	buildList(l8, v8, 5);
	l8.reconcileOpposingPairs();
	int e8[1] = { 1 };
	EXPECT_TRUE(listEquals(l8, e8, 1));

	double v9[4] = { 40.0, -40.0, 12.5, -2.5 };
	LinkedList<double> l9;
	buildList(l9, v9, 4);
	l9.reconcileOpposingPairs();
	double e9[2] = { 12.5, -2.5 };
	EXPECT_TRUE(listEqualsDouble(l9, e9, 2));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.reconcileOpposingPairs();
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q4 - pivotPartitionAndEvict
// ---------------------------------------------------------------------------
void test_PivotPartitionAndEvict() {
	int v1[7] = { 5, 1, 8, 5, 3, 9, 5 };
	LinkedList<int> l1;
	buildList(l1, v1, 7);
	l1.pivotPartitionAndEvict(5);
	int e1[4] = { 1, 3, 8, 9 };
	EXPECT_TRUE(listEquals(l1, e1, 4));

	int v2[3] = { 5, 5, 5 };
	LinkedList<int> l2;
	buildList(l2, v2, 3);
	l2.pivotPartitionAndEvict(5);
	EXPECT_TRUE(l2.head == nullptr);

	int v3[3] = { 4, 2, 6 };
	LinkedList<int> l3;
	buildList(l3, v3, 3);
	l3.pivotPartitionAndEvict(5);
	int e3[3] = { 4, 2, 6 };
	EXPECT_TRUE(listEquals(l3, e3, 3));

	int v4[3] = { 7, 9, 8 };
	LinkedList<int> l4;
	buildList(l4, v4, 3);
	l4.pivotPartitionAndEvict(1);
	EXPECT_TRUE(listEquals(l4, v4, 3));

	int v5[4] = { 9, 1, 9, 1 };
	LinkedList<int> l5;
	buildList(l5, v5, 4);
	l5.pivotPartitionAndEvict(5);
	int e5[4] = { 1, 1, 9, 9 };
	EXPECT_TRUE(listEquals(l5, e5, 4));

	int v6[5] = { 8, 3, 6, 2, 7 };
	LinkedList<int> l6;
	buildList(l6, v6, 5);
	l6.pivotPartitionAndEvict(6);
	int e6[4] = { 3, 2, 8, 7 };
	EXPECT_TRUE(listEquals(l6, e6, 4));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.pivotPartitionAndEvict(3);
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q5 - runLengthEncodeInPlace
// ---------------------------------------------------------------------------
void test_RunLengthEncodeInPlace() {
	int v1[6] = { 7, 7, 7, 2, 9, 9 };
	LinkedList<int> l1;
	buildList(l1, v1, 6);
	l1.runLengthEncodeInPlace();
	int e1[6] = { 3, 7, 1, 2, 2, 9 };
	EXPECT_TRUE(listEquals(l1, e1, 6));

	int v2[1] = { 4 };
	LinkedList<int> l2;
	buildList(l2, v2, 1);
	l2.runLengthEncodeInPlace();
	int e2[2] = { 1, 4 };
	EXPECT_TRUE(listEquals(l2, e2, 2));

	int v3[4] = { 5, 5, 5, 5 };
	LinkedList<int> l3;
	buildList(l3, v3, 4);
	l3.runLengthEncodeInPlace();
	int e3[2] = { 4, 5 };
	EXPECT_TRUE(listEquals(l3, e3, 2));

	int v4[3] = { 1, 2, 3 };
	LinkedList<int> l4;
	buildList(l4, v4, 3);
	l4.runLengthEncodeInPlace();
	int e4[6] = { 1, 1, 1, 2, 1, 3 };
	EXPECT_TRUE(listEquals(l4, e4, 6));

	int v5[5] = { 1, 2, 2, 3, 3 };
	LinkedList<int> l5;
	buildList(l5, v5, 5);
	l5.runLengthEncodeInPlace();
	int e5[6] = { 1, 1, 2, 2, 2, 3 };
	// 1,2,2,3,3 -> (1)1 (2)2 (2)3 -> 1,1,2,2,2,3
	EXPECT_TRUE(listEquals(l5, e5, 6));

	double v6[3] = { 2.5, 2.5, 1.0 };
	LinkedList<double> l6;
	buildList(l6, v6, 3);
	l6.runLengthEncodeInPlace();
	double e6[4] = { 2.0, 2.5, 1.0, 1.0 };
	EXPECT_TRUE(listEqualsDouble(l6, e6, 4));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.runLengthEncodeInPlace();
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q6 - mirrorAroundMedian
// ---------------------------------------------------------------------------
void test_MirrorAroundMedian() {
	int v1[5] = { 1, 2, 3, 4, 5 };
	LinkedList<int> l1;
	buildList(l1, v1, 5);
	l1.mirrorAroundMedian();
	int e1[5] = { 1, 2, 3, 2, 1 };
	EXPECT_TRUE(listEquals(l1, e1, 5));

	LinkedList<int> l2;
	buildList(l2, v1, 4);
	l2.mirrorAroundMedian();
	int e2[3] = { 1, 2, 1 };
	EXPECT_TRUE(listEquals(l2, e2, 3));

	LinkedList<int> l3;
	buildList(l3, v1, 3);
	l3.mirrorAroundMedian();
	int e3[3] = { 1, 2, 1 };
	EXPECT_TRUE(listEquals(l3, e3, 3));

	LinkedList<int> l4;
	buildList(l4, v1, 2);
	l4.mirrorAroundMedian();
	int e4[1] = { 1 };
	EXPECT_TRUE(listEquals(l4, e4, 1));

	LinkedList<int> l5;
	buildList(l5, v1, 1);
	l5.mirrorAroundMedian();
	EXPECT_TRUE(listEquals(l5, e4, 1));

	int v6[6] = { 10, 20, 30, 40, 50, 60 };
	LinkedList<int> l6;
	buildList(l6, v6, 6);
	l6.mirrorAroundMedian();
	int e6[5] = { 10, 20, 30, 20, 10 };
	EXPECT_TRUE(listEquals(l6, e6, 5));

	int v7[7] = { 1, 2, 3, 4, 5, 6, 7 };
	LinkedList<int> l7;
	buildList(l7, v7, 7);
	l7.mirrorAroundMedian();
	int e7[7] = { 1, 2, 3, 4, 3, 2, 1 };
	EXPECT_TRUE(listEquals(l7, e7, 7));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.mirrorAroundMedian();
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q7 - filterLocalSpikes
// ---------------------------------------------------------------------------
void test_FilterLocalSpikes() {
	double v1[5] = { 10, 10, 50, 10, 10 };
	LinkedList<double> l1;
	buildList(l1, v1, 5);
	l1.filterLocalSpikes(25.0);
	double e1[5] = { 10, 10, 10, 10, 10 };
	EXPECT_TRUE(listEqualsDouble(l1, e1, 5));

	double v2[5] = { 100, 10, 10, 10, 10 };
	LinkedList<double> l2;
	buildList(l2, v2, 5);
	l2.filterLocalSpikes(50.0);
	double e2[5] = { 10, 10, 10, 10, 10 };
	EXPECT_TRUE(listEqualsDouble(l2, e2, 5));

	double v3[5] = { 10, 10, 10, 10, 100 };
	LinkedList<double> l3;
	buildList(l3, v3, 5);
	l3.filterLocalSpikes(50.0);
	EXPECT_TRUE(listEqualsDouble(l3, e2, 5));

	double v4[5] = { 10, 20, 90, 40, 50 };
	LinkedList<double> l4;
	buildList(l4, v4, 5);
	l4.filterLocalSpikes(40.0);
	double e4[5] = { 10, 20, 30, 40, 50 };
	EXPECT_TRUE(listEqualsDouble(l4, e4, 5));

	double v5[5] = { 1, 2, 3, 4, 5 };
	LinkedList<double> l5;
	buildList(l5, v5, 5);
	l5.filterLocalSpikes(10.0);
	EXPECT_TRUE(listEqualsDouble(l5, v5, 5));

	double v6[2] = { 1, 100 };
	LinkedList<double> l6;
	buildList(l6, v6, 2);
	l6.filterLocalSpikes(1.0);
	EXPECT_TRUE(listEqualsDouble(l6, v6, 2));

	LinkedList<double> empty;
	empty.head = nullptr;
	empty.filterLocalSpikes(1.0);
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q8 - processExecutionEpoch
// ---------------------------------------------------------------------------
void test_ProcessExecutionEpoch() {
	int v1[4] = { 5, 2, 9, 3 };
	LinkedList<int> l1;
	buildList(l1, v1, 4);
	l1.processExecutionEpoch(3);
	int e1[2] = { 2, 6 };
	EXPECT_TRUE(listEquals(l1, e1, 2));

	int v2[2] = { 1, 2 };
	LinkedList<int> l2;
	buildList(l2, v2, 2);
	l2.processExecutionEpoch(5);
	EXPECT_TRUE(l2.head == nullptr);

	int v3[3] = { 10, 20, 30 };
	LinkedList<int> l3;
	buildList(l3, v3, 3);
	l3.processExecutionEpoch(5);
	int e3[3] = { 5, 15, 25 };
	EXPECT_TRUE(listEquals(l3, e3, 3));

	int v4[5] = { 1, 8, 1, 8, 1 };
	LinkedList<int> l4;
	buildList(l4, v4, 5);
	l4.processExecutionEpoch(1);
	int e4[2] = { 7, 7 };
	EXPECT_TRUE(listEquals(l4, e4, 2));

	double v5[3] = { 2.5, 1.0, 4.0 };
	LinkedList<double> l5;
	buildList(l5, v5, 3);
	l5.processExecutionEpoch(1.5);
	double e5[2] = { 1.0, 2.5 };
	EXPECT_TRUE(listEqualsDouble(l5, e5, 2));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.processExecutionEpoch(3);
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q9 - unwindExceptionFrames
// ---------------------------------------------------------------------------
void test_UnwindExceptionFrames() {
	int v1[6] = { 5, -1, 7, 8, 9, 3 };
	LinkedList<int> l1;
	buildList(l1, v1, 6);
	l1.unwindExceptionFrames(8);
	int e1[5] = { 5, -1, 9999, 9, 3 };
	EXPECT_TRUE(listEquals(l1, e1, 5));

	int v2[4] = { 4, 6, 8, 2 };
	LinkedList<int> l2;
	buildList(l2, v2, 4);
	l2.unwindExceptionFrames(8);
	int e2[2] = { 9999, 2 };
	EXPECT_TRUE(listEquals(l2, e2, 2));

	int v3[3] = { 8, 1, 2 };
	LinkedList<int> l3;
	buildList(l3, v3, 3);
	l3.unwindExceptionFrames(8);
	int e3[3] = { 9999, 1, 2 };
	EXPECT_TRUE(listEquals(l3, e3, 3));

	int v4[3] = { 1, 2, 3 };
	LinkedList<int> l4;
	buildList(l4, v4, 3);
	l4.unwindExceptionFrames(42);
	EXPECT_TRUE(listEquals(l4, v4, 3));

	int v5[4] = { 1, -2, 8, 5 };
	LinkedList<int> l5;
	buildList(l5, v5, 4);
	l5.unwindExceptionFrames(8);
	int e5[4] = { 1, -2, 9999, 5 };
	EXPECT_TRUE(listEquals(l5, e5, 4));

	int v6[5] = { 3, -1, 4, 5, 8 };
	LinkedList<int> l6;
	buildList(l6, v6, 5);
	l6.unwindExceptionFrames(8);
	int e6[3] = { 3, -1, 9999 };
	EXPECT_TRUE(listEquals(l6, e6, 3));

	int v7[5] = { -1, 3, -2, 4, 8 };
	LinkedList<int> l7;
	buildList(l7, v7, 5);
	l7.unwindExceptionFrames(8);
	int e7[4] = { -1, 3, -2, 9999 };
	EXPECT_TRUE(listEquals(l7, e7, 4));

	int v8[4] = { 1, 8, 2, 8 };
	LinkedList<int> l8;
	buildList(l8, v8, 4);
	l8.unwindExceptionFrames(8);
	int e8[3] = { 9999, 2, 8 };
	EXPECT_TRUE(listEquals(l8, e8, 3));
}

// ---------------------------------------------------------------------------
// Q10 - hoistInversionsToHead
// ---------------------------------------------------------------------------
void test_HoistInversionsToHead() {
	int v1[6] = { 1, 5, 3, 7, 2, 9 };
	LinkedList<int> l1;
	buildList(l1, v1, 6);
	Node<int>* p[6];
	Node<int>* cur = l1.head;
	for (int i = 0; i < 6; ++i) {
		p[i] = cur;
		cur = cur->next;
	}
	l1.hoistInversionsToHead();
	int e1[6] = { 2, 3, 1, 5, 7, 9 };
	EXPECT_TRUE(listEquals(l1, e1, 6));
	// the very same nodes must be reused: 2,3,1,5,7,9 = p4,p2,p0,p1,p3,p5
	int order[6] = { 4, 2, 0, 1, 3, 5 };
	cur = l1.head;
	for (int i = 0; i < 6; ++i) {
		EXPECT_TRUE(cur == p[order[i]]);
		if (cur != nullptr) cur = cur->next;
	}

	int v2[3] = { 1, 2, 3 };
	LinkedList<int> l2;
	buildList(l2, v2, 3);
	l2.hoistInversionsToHead();
	EXPECT_TRUE(listEquals(l2, v2, 3));

	int v3[5] = { 5, 4, 3, 2, 1 };
	LinkedList<int> l3;
	buildList(l3, v3, 5);
	l3.hoistInversionsToHead();
	int e3[5] = { 1, 2, 3, 4, 5 };
	EXPECT_TRUE(listEquals(l3, e3, 5));

	int v4[3] = { 3, 3, 3 };
	LinkedList<int> l4;
	buildList(l4, v4, 3);
	l4.hoistInversionsToHead();
	EXPECT_TRUE(listEquals(l4, v4, 3));

	int v5[4] = { 2, 9, 1, 1 };
	LinkedList<int> l5;
	buildList(l5, v5, 4);
	l5.hoistInversionsToHead();
	int e5[4] = { 1, 1, 2, 9 };
	EXPECT_TRUE(listEquals(l5, e5, 4));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.hoistInversionsToHead();
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q11 - collapseTripletsToMedian
// ---------------------------------------------------------------------------
void test_CollapseTripletsToMedian() {
	int v1[8] = { 9, 1, 5, 8, 2, 4, 7, 7 };
	LinkedList<int> l1;
	buildList(l1, v1, 8);
	l1.collapseTripletsToMedian();
	int e1[4] = { 5, 4, 7, 7 };
	EXPECT_TRUE(listEquals(l1, e1, 4));

	int v2[3] = { 1, 2, 3 };
	LinkedList<int> l2;
	buildList(l2, v2, 3);
	l2.collapseTripletsToMedian();
	int e2[1] = { 2 };
	EXPECT_TRUE(listEquals(l2, e2, 1));

	int v3[2] = { 3, 2 };
	LinkedList<int> l3;
	buildList(l3, v3, 2);
	l3.collapseTripletsToMedian();
	EXPECT_TRUE(listEquals(l3, v3, 2));

	int v4[6] = { 3, 1, 2, 9, 8, 7 };
	LinkedList<int> l4;
	buildList(l4, v4, 6);
	l4.collapseTripletsToMedian();
	int e4[2] = { 2, 8 };
	EXPECT_TRUE(listEquals(l4, e4, 2));

	int v5[7] = { 1, 2, 3, 4, 5, 6, 7 };
	LinkedList<int> l5;
	buildList(l5, v5, 7);
	l5.collapseTripletsToMedian();
	int e5[3] = { 2, 5, 7 };
	EXPECT_TRUE(listEquals(l5, e5, 3));

	int v6[3] = { 5, 5, 7 };
	LinkedList<int> l6;
	buildList(l6, v6, 3);
	l6.collapseTripletsToMedian();
	int e6[1] = { 5 };
	EXPECT_TRUE(listEquals(l6, e6, 1));

	int v7[3] = { 9, 1, 5 };
	LinkedList<int> l7;
	buildList(l7, v7, 3);
	l7.collapseTripletsToMedian();
	int e7[1] = { 5 };
	EXPECT_TRUE(listEquals(l7, e7, 1));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.collapseTripletsToMedian();
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q12 - enforceZigZagByRelinking
// ---------------------------------------------------------------------------
// Checks the zig-zag invariant, that the same nodes are present exactly once
// and that no node's data changed.
static bool checkZigZag(LinkedList<int>& l, int n) {
	Node<int>* before[16];
	int dataBefore[16];
	int seen[16];
	Node<int>* cur = l.head;
	for (int i = 0; i < n; ++i) {
		before[i] = cur;
		dataBefore[i] = cur->data;
		seen[i] = 0;
		cur = cur->next;
	}
	l.enforceZigZagByRelinking();
	cur = l.head;
	int prevVal = 0;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr) return false;
		int idx = -1;
		for (int j = 0; j < n; ++j) {
			if (before[j] == cur) idx = j;
		}
		if (idx < 0 || seen[idx] != 0 || cur->data != dataBefore[idx]) return false;
		seen[idx] = 1;
		if (i > 0) {
			if (i % 2 == 1 && !(prevVal < cur->data)) return false;
			if (i % 2 == 0 && !(prevVal > cur->data)) return false;
		}
		prevVal = cur->data;
		cur = cur->next;
	}
	return cur == nullptr;
}

void test_EnforceZigZagByRelinking() {
	int v1[5] = { 1, 2, 3, 4, 5 };
	LinkedList<int> l1;
	buildList(l1, v1, 5);
	EXPECT_TRUE(checkZigZag(l1, 5));

	int v2[5] = { 5, 4, 3, 2, 1 };
	LinkedList<int> l2;
	buildList(l2, v2, 5);
	EXPECT_TRUE(checkZigZag(l2, 5));

	int v3[3] = { 3, 1, 2 };
	LinkedList<int> l3;
	buildList(l3, v3, 3);
	EXPECT_TRUE(checkZigZag(l3, 3));

	int v4[2] = { 9, 8 };
	LinkedList<int> l4;
	buildList(l4, v4, 2);
	EXPECT_TRUE(checkZigZag(l4, 2));

	int v5[8] = { 2, 1, 4, 3, 6, 5, 8, 7 };
	LinkedList<int> l5;
	buildList(l5, v5, 8);
	EXPECT_TRUE(checkZigZag(l5, 8));

	int v6[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
	LinkedList<int> l6;
	buildList(l6, v6, 8);
	EXPECT_TRUE(checkZigZag(l6, 8));

	int v7[6] = { 10, 30, 20, 60, 50, 40 };
	LinkedList<int> l7;
	buildList(l7, v7, 6);
	EXPECT_TRUE(checkZigZag(l7, 6));

	int v8[1] = { 4 };
	LinkedList<int> l8;
	buildList(l8, v8, 1);
	l8.enforceZigZagByRelinking();
	EXPECT_TRUE(listEquals(l8, v8, 1));

	LinkedList<int> empty;
	empty.head = nullptr;
	empty.enforceZigZagByRelinking();
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q13 - TaskList promoteAndDemoteThreshold
// ---------------------------------------------------------------------------
static void buildTasks(TaskList<int>& t, const int ids[], const int prios[], int n) {
	t.head = nullptr;
	TaskNode<int>* tail = nullptr;
	for (int i = 0; i < n; ++i) {
		TaskNode<int>* nn = new TaskNode<int>(ids[i], prios[i]);
		if (tail == nullptr) t.head = nn; else tail->next = nn;
		tail = nn;
	}
}

static bool tasksEqual(const TaskList<int>& t, const int ids[], int n) {
	TaskNode<int>* cur = t.head;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr) return false;
		if (cur->taskId != ids[i]) return false;
		cur = cur->next;
	}
	return cur == nullptr;
}

void test_PromoteAndDemoteThreshold() {
	int ids[6] = { 1, 2, 3, 4, 5, 6 };
	int pr[6] = { 5, 1, 9, 5, 0, 10 };
	TaskList<int> t;
	buildTasks(t, ids, pr, 6);
	TaskNode<int>* p[6];
	TaskNode<int>* cur = t.head;
	for (int i = 0; i < 6; ++i) {
		p[i] = cur;
		cur = cur->next;
	}
	t.promoteAndDemoteThreshold(2, 8);
	int e1[6] = { 3, 6, 1, 4, 2, 5 };
	EXPECT_TRUE(tasksEqual(t, e1, 6));
	// same nodes, no allocation: ids 3,6,1,4,2,5 = p2,p5,p0,p3,p1,p4
	int order[6] = { 2, 5, 0, 3, 1, 4 };
	cur = t.head;
	for (int i = 0; i < 6; ++i) {
		EXPECT_TRUE(cur == p[order[i]]);
		if (cur != nullptr) cur = cur->next;
	}

	// everything inside the middle band
	int pr2[3] = { 4, 5, 6 };
	TaskList<int> t2;
	buildTasks(t2, ids, pr2, 3);
	t2.promoteAndDemoteThreshold(3, 7);
	int e2[3] = { 1, 2, 3 };
	EXPECT_TRUE(tasksEqual(t2, e2, 3));

	// everything demoted keeps order
	int pr3[3] = { 0, 1, 2 };
	TaskList<int> t3;
	buildTasks(t3, ids, pr3, 3);
	t3.promoteAndDemoteThreshold(5, 9);
	EXPECT_TRUE(tasksEqual(t3, e2, 3));

	// everything promoted keeps order
	int pr4[3] = { 20, 30, 40 };
	TaskList<int> t4;
	buildTasks(t4, ids, pr4, 3);
	t4.promoteAndDemoteThreshold(5, 9);
	EXPECT_TRUE(tasksEqual(t4, e2, 3));

	// demoted first, promoted last: [low, mid, high]
	int pr5[3] = { 0, 5, 99 };
	TaskList<int> t5;
	buildTasks(t5, ids, pr5, 3);
	t5.promoteAndDemoteThreshold(2, 8);
	int e5[3] = { 3, 2, 1 };
	EXPECT_TRUE(tasksEqual(t5, e5, 3));

	// boundaries are inclusive for the middle band
	int pr6[4] = { 2, 8, 1, 9 };
	int ids6[4] = { 1, 2, 3, 4 };
	TaskList<int> t6;
	buildTasks(t6, ids6, pr6, 4);
	t6.promoteAndDemoteThreshold(2, 8);
	int e6[4] = { 4, 1, 2, 3 };
	EXPECT_TRUE(tasksEqual(t6, e6, 4));

	TaskList<int> one;
	buildTasks(one, ids, pr, 1);
	one.promoteAndDemoteThreshold(2, 8);
	int e7[1] = { 1 };
	EXPECT_TRUE(tasksEqual(one, e7, 1));

	TaskList<int> empty;
	empty.head = nullptr;
	empty.promoteAndDemoteThreshold(1, 2);
	EXPECT_TRUE(empty.head == nullptr);
}

// ---------------------------------------------------------------------------
// Q14 - CacheList recordAccess
// ---------------------------------------------------------------------------
static void buildCache(CacheList<int>& c, const int keys[], const int freqs[], int n) {
	c.head = nullptr;
	CacheNode<int>* tail = nullptr;
	for (int i = 0; i < n; ++i) {
		CacheNode<int>* nn = new CacheNode<int>(keys[i], freqs[i]);
		if (tail == nullptr) c.head = nn; else tail->next = nn;
		tail = nn;
	}
}

static bool cacheEquals(const CacheList<int>& c, const int keys[], const int freqs[], int n) {
	CacheNode<int>* cur = c.head;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr) return false;
		if (cur->key != keys[i] || cur->freq != freqs[i]) return false;
		cur = cur->next;
	}
	return cur == nullptr;
}

void test_RecordAccess() {
	int keys[3] = { 1, 2, 3 };
	int fr[3] = { 3, 2, 2 };

	// access C (tail) -> goes in front of the tie block
	CacheList<int> c1;
	buildCache(c1, keys, fr, 3);
	CacheNode<int>* nodeC = c1.head->next->next;
	c1.recordAccess(3);
	int k1[3] = { 3, 1, 2 };
	int f1[3] = { 3, 3, 2 };
	EXPECT_TRUE(cacheEquals(c1, k1, f1, 3));
	EXPECT_TRUE(c1.head == nodeC); // the same node object was moved

	// access B (middle)
	CacheList<int> c2;
	buildCache(c2, keys, fr, 3);
	c2.recordAccess(2);
	int k2[3] = { 2, 1, 3 };
	int f2[3] = { 3, 3, 2 };
	EXPECT_TRUE(cacheEquals(c2, k2, f2, 3));

	// access A (head) stays at the head
	CacheList<int> c3;
	buildCache(c3, keys, fr, 3);
	c3.recordAccess(1);
	int k3[3] = { 1, 2, 3 };
	int f3[3] = { 4, 2, 2 };
	EXPECT_TRUE(cacheEquals(c3, k3, f3, 3));

	// key not found
	CacheList<int> c4;
	buildCache(c4, keys, fr, 3);
	c4.recordAccess(99);
	EXPECT_TRUE(cacheEquals(c4, keys, fr, 3));

	// the accessed node stays at the tail when nobody else is <= its new freq
	int keys5[4] = { 10, 20, 30, 40 };
	int fr5[4] = { 5, 4, 4, 1 };
	CacheList<int> c5;
	buildCache(c5, keys5, fr5, 4);
	c5.recordAccess(40);
	int f5[4] = { 5, 4, 4, 2 };
	EXPECT_TRUE(cacheEquals(c5, keys5, f5, 4));

	// moves up to the front of the freq-5 block
	CacheList<int> c6;
	buildCache(c6, keys5, fr5, 4);
	c6.recordAccess(30);
	int k6[4] = { 30, 10, 20, 40 };
	int f6[4] = { 5, 5, 4, 1 };
	EXPECT_TRUE(cacheEquals(c6, k6, f6, 4));

	// ends up in the middle
	int keys7[4] = { 1, 2, 3, 4 };
	int fr7[4] = { 5, 3, 3, 3 };
	CacheList<int> c7;
	buildCache(c7, keys7, fr7, 4);
	c7.recordAccess(4);
	int k7[4] = { 1, 4, 2, 3 };
	int f7[4] = { 5, 4, 3, 3 };
	EXPECT_TRUE(cacheEquals(c7, k7, f7, 4));

	// single node
	CacheList<int> c8;
	buildCache(c8, keys, fr, 1);
	c8.recordAccess(1);
	int f8[1] = { 4 };
	EXPECT_TRUE(cacheEquals(c8, keys, f8, 1));

	CacheList<int> empty;
	empty.head = nullptr;
	empty.recordAccess(1);
	EXPECT_TRUE(empty.head == nullptr);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.DeleteFromStart", test_DeleteFromStart },
		{ "Q1.DeleteFromEnd", test_DeleteFromEnd },
		{ "Q1.DeleteAtLocation", test_DeleteAtLocation },
		{ "Q2.RemoveDuplicates", test_RemoveDuplicates },
		{ "Q3.ReconcileOpposingPairs", test_ReconcileOpposingPairs },
		{ "Q4.PivotPartitionAndEvict", test_PivotPartitionAndEvict },
		{ "Q5.RunLengthEncodeInPlace", test_RunLengthEncodeInPlace },
		{ "Q6.MirrorAroundMedian", test_MirrorAroundMedian },
		{ "Q7.FilterLocalSpikes", test_FilterLocalSpikes },
		{ "Q8.ProcessExecutionEpoch", test_ProcessExecutionEpoch },
		{ "Q9.UnwindExceptionFrames", test_UnwindExceptionFrames },
		{ "Q10.HoistInversionsToHead", test_HoistInversionsToHead },
		{ "Q11.CollapseTripletsToMedian", test_CollapseTripletsToMedian },
		{ "Q12.EnforceZigZagByRelinking", test_EnforceZigZagByRelinking },
		{ "Q13.PromoteAndDemoteThreshold", test_PromoteAndDemoteThreshold },
		{ "Q14.RecordAccess", test_RecordAccess }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab5

inline int Test5_LinkedListDeletion() {
	return Lab5::RunTests();
}
