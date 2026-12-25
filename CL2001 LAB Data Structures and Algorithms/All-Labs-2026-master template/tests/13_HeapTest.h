#pragma once
#include "mytest.h"
#include "../13_Heap.h"

namespace Lab13 {

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------
template <typename H>
void expectHeapArray(const H& h, const int* exp, int n) {
	int out[64];
	int got = h.copyToArray(out);
	EXPECT_EQ(got, n);
	for (int i = 0; i < n && i < got; ++i) EXPECT_EQ(out[i], exp[i]);
}

// ---------------------------------------------------------------------------
// Q1: MinHeap / MaxHeap
// ---------------------------------------------------------------------------
void test_Q1_MinHeapExample1() {
	MinHeap<int> h(10);
	int keys[6] = { 40, 20, 30, 10, 50, 5 };
	for (int i = 0; i < 6; ++i) EXPECT_TRUE(h.insert(keys[i]));
	int e0[6] = { 5, 20, 10, 40, 50, 30 };
	expectHeapArray(h, e0, 6);
	EXPECT_EQ(h.getMin(), 5);
	EXPECT_EQ(h.getSize(), 6);
	EXPECT_FALSE(h.isEmpty());

	EXPECT_EQ(h.deleteMin(), 5);
	int e1[5] = { 10, 20, 30, 40, 50 };
	expectHeapArray(h, e1, 5);
	EXPECT_EQ(h.deleteMin(), 10);
	int e2[4] = { 20, 40, 30, 50 };
	expectHeapArray(h, e2, 4);
}

void test_Q1_MinHeapLevels() {
	MinHeap<int> h(10);
	int out[8];
	EXPECT_EQ(h.getLevelCount(), 0);
	EXPECT_EQ(h.copyLevel(0, out), 0);
	int keys[6] = { 40, 20, 30, 10, 50, 5 };
	for (int i = 0; i < 6; ++i) h.insert(keys[i]);
	EXPECT_EQ(h.getLevelCount(), 3);
	ASSERT_EQ(h.copyLevel(0, out), 1);
	EXPECT_EQ(out[0], 5);
	ASSERT_EQ(h.copyLevel(1, out), 2);
	EXPECT_EQ(out[0], 20);
	EXPECT_EQ(out[1], 10);
	ASSERT_EQ(h.copyLevel(2, out), 3);
	EXPECT_EQ(out[0], 40);
	EXPECT_EQ(out[1], 50);
	EXPECT_EQ(out[2], 30);
	EXPECT_EQ(h.copyLevel(3, out), 0);
	h.deleteMin();
	h.deleteMin();
	EXPECT_EQ(h.getLevelCount(), 3);
	ASSERT_EQ(h.copyLevel(2, out), 1);
	EXPECT_EQ(out[0], 50);
}

void test_Q1_MinHeapFullAndEmpty() {
	MinHeap<int> h(2);
	EXPECT_EQ(h.deleteMin(), -1);
	EXPECT_EQ(h.getMin(), -1);
	EXPECT_TRUE(h.isEmpty());
	EXPECT_TRUE(h.insert(7));
	EXPECT_TRUE(h.insert(3));
	EXPECT_FALSE(h.insert(1));
	EXPECT_TRUE(h.isFull());
	int e[2] = { 3, 7 };
	expectHeapArray(h, e, 2);
	EXPECT_EQ(h.deleteMin(), 3);
	EXPECT_EQ(h.deleteMin(), 7);
	EXPECT_TRUE(h.isEmpty());
	EXPECT_EQ(h.deleteMin(), -1);
	int none[1];
	EXPECT_EQ(h.copyToArray(none), 0);
}

void test_Q1_MinHeapDuplicatesAndOrder() {
	MinHeap<int> h(12);
	int keys[10] = { 5, 3, 5, 1, 3, 9, 1, 7, 5, 2 };
	for (int i = 0; i < 10; ++i) h.insert(keys[i]);
	int sorted[10] = { 1, 1, 2, 3, 3, 5, 5, 5, 7, 9 };
	for (int i = 0; i < 10; ++i) EXPECT_EQ(h.deleteMin(), sorted[i]);
	EXPECT_TRUE(h.isEmpty());
}

void test_Q1_MinHeapDouble() {
	MinHeap<double> h(5);
	h.insert(2.5);
	h.insert(0.5);
	h.insert(1.5);
	EXPECT_DOUBLE_EQ(h.getMin(), 0.5);
	EXPECT_DOUBLE_EQ(h.deleteMin(), 0.5);
	EXPECT_DOUBLE_EQ(h.deleteMin(), 1.5);
	EXPECT_DOUBLE_EQ(h.getMin(), 2.5);
}

void test_Q1_MaxHeap() {
	MaxHeap<int> h(10);
	EXPECT_EQ(h.getMax(), -1);
	EXPECT_EQ(h.deleteMax(), -1);
	int in[6] = { 3, 9, 2, 1, 4, 5 };
	h.buildHeap(in, 6);
	int e0[6] = { 9, 4, 5, 1, 3, 2 };
	expectHeapArray(h, e0, 6);
	EXPECT_EQ(h.getMax(), 9);
	EXPECT_EQ(h.deleteMax(), 9);
	int e1[5] = { 5, 4, 2, 1, 3 };
	expectHeapArray(h, e1, 5);
	EXPECT_TRUE(h.insert(8));
	EXPECT_EQ(h.getMax(), 8);
	EXPECT_EQ(h.getSize(), 6);

	MaxHeap<int> tiny(1);
	EXPECT_TRUE(tiny.insert(4));
	EXPECT_FALSE(tiny.insert(9));
	EXPECT_TRUE(tiny.isFull());
	EXPECT_EQ(tiny.getMax(), 4);
}

void test_Q1_BuildHeapMin() {
	MinHeap<int> h(20);
	int in[15] = { 150, 80, 40, 30, 10, 70, 110, 100, 20, 90, 60, 50, 120, 140, 130 };
	h.buildHeap(in, 15);
	int e[15] = { 10, 20, 40, 30, 60, 50, 110, 100, 150, 90, 80, 70, 120, 140, 130 };
	expectHeapArray(h, e, 15);
	EXPECT_EQ(in[0], 150);   // input untouched
	h.buildHeap(in, 0);      // rebuilding replaces the old content
	EXPECT_EQ(h.getSize(), 0);
	EXPECT_TRUE(h.isEmpty());
}

void test_Q1_BuildHeapWithStepsAndIsMinHeap() {
	MinHeap<int> h(10);
	int in[4] = { 9, 4, 7, 1 };
	int steps[8];
	ASSERT_EQ(h.buildHeapWithSteps(in, 4, steps), 2);
	EXPECT_EQ(steps[0], 2);
	EXPECT_EQ(steps[1], 1);
	int e0[4] = { 1, 4, 7, 9 };
	expectHeapArray(h, e0, 4);
	h.insert(6);
	int e1[5] = { 1, 4, 7, 9, 6 };
	expectHeapArray(h, e1, 5);
	EXPECT_EQ(h.deleteMin(), 1);
	int e2[4] = { 4, 6, 7, 9 };
	expectHeapArray(h, e2, 4);
	EXPECT_EQ(h.deleteMin(), 4);
	int e3[3] = { 6, 9, 7 };
	expectHeapArray(h, e3, 3);

	MinHeap<int> g(10);
	int in8[8] = { 15, 8, 20, 3, 12, 5, 10, 2 };
	ASSERT_EQ(g.buildHeapWithSteps(in8, 8, steps), 4);
	EXPECT_EQ(steps[0], 4);
	EXPECT_EQ(steps[1], 3);
	EXPECT_EQ(steps[2], 2);
	EXPECT_EQ(steps[3], 1);
	int out[16];
	ASSERT_EQ(g.copyToArray(out), 8);
	EXPECT_TRUE(MinHeap<int>::isMinHeap(out - 1, 8));   // out[0..7] seen as arr[1..8]

	int good[6] = { 0, 1, 3, 2, 7, 4 };
	int bad[5] = { 0, 1, 3, 2, 0 };
	EXPECT_TRUE(MinHeap<int>::isMinHeap(good, 5));
	EXPECT_FALSE(MinHeap<int>::isMinHeap(bad, 4));
	EXPECT_TRUE(MinHeap<int>::isMinHeap(good, 1));
	EXPECT_TRUE(MinHeap<int>::isMinHeap(good, 0));
	EXPECT_EQ(good[4], 7);   // not modified
}

// ---------------------------------------------------------------------------
// Q2: findKthLargest
// ---------------------------------------------------------------------------
void test_Q2_FindKthLargest() {
	int a[6] = { 3, 2, 1, 5, 6, 4 };
	EXPECT_EQ(findKthLargest(a, 6, 2), 5);
	EXPECT_EQ(a[0], 3);   // array not modified
	EXPECT_EQ(a[3], 5);
	int b[9] = { 3, 2, 3, 1, 2, 4, 5, 5, 6 };
	EXPECT_EQ(findKthLargest(b, 9, 4), 4);
	EXPECT_EQ(findKthLargest(b, 9, 1), 6);
	EXPECT_EQ(findKthLargest(b, 9, 9), 1);
	int c[3] = { 5, 5, 4 };
	EXPECT_EQ(findKthLargest(c, 3, 1), 5);
	EXPECT_EQ(findKthLargest(c, 3, 2), 5);
	EXPECT_EQ(findKthLargest(c, 3, 3), 4);
	double d[4] = { 1.5, 9.5, 3.5, 7.5 };
	EXPECT_DOUBLE_EQ(findKthLargest(d, 4, 2), 7.5);
}

// ---------------------------------------------------------------------------
// Q3: MedianFinder
// ---------------------------------------------------------------------------
void test_Q3_MedianFinder() {
	MedianFinder m(20);
	EXPECT_DOUBLE_EQ(m.findMedian(), 0.0);
	int nums[8] = { 5, 15, 1, 3, 8, 7, 9, 10 };
	double exp[8] = { 5.0, 10.0, 5.0, 4.0, 5.0, 6.0, 7.0, 7.5 };
	for (int i = 0; i < 8; ++i) {
		m.addNum(nums[i]);
		EXPECT_DOUBLE_EQ(m.findMedian(), exp[i]);
	}
}

void test_Q3_MedianFinderEdge() {
	MedianFinder m(10);
	for (int i = 0; i < 5; ++i) m.addNum(4);
	EXPECT_DOUBLE_EQ(m.findMedian(), 4.0);
	MedianFinder d(10);
	int desc[5] = { 50, 40, 30, 20, 10 };
	double exp[5] = { 50.0, 45.0, 40.0, 35.0, 30.0 };
	for (int i = 0; i < 5; ++i) {
		d.addNum(desc[i]);
		EXPECT_DOUBLE_EQ(d.findMedian(), exp[i]);
	}
	MedianFinder n(4);
	n.addNum(-5);
	n.addNum(-1);
	EXPECT_DOUBLE_EQ(n.findMedian(), -3.0);
}

// ---------------------------------------------------------------------------
// Q4: lastStoneWeight
// ---------------------------------------------------------------------------
void test_Q4_LastStoneWeight() {
	int a[6] = { 2, 7, 4, 1, 8, 1 };
	EXPECT_EQ(lastStoneWeight(a, 6), 1);
	EXPECT_EQ(a[0], 2);   // input untouched
	int b[3] = { 10, 4, 6 };
	EXPECT_EQ(lastStoneWeight(b, 3), 0);
	int c[1] = { 5 };
	EXPECT_EQ(lastStoneWeight(c, 1), 5);
	EXPECT_EQ(lastStoneWeight(c, 0), 0);
	int d[2] = { 9, 9 };
	EXPECT_EQ(lastStoneWeight(d, 2), 0);
	int e[4] = { 1, 1, 1, 10 };
	EXPECT_EQ(lastStoneWeight(e, 4), 7);
}

// ---------------------------------------------------------------------------
// Q5: pickGifts
// ---------------------------------------------------------------------------
void test_Q5_PickGifts() {
	int a[5] = { 25, 64, 9, 4, 100 };
	EXPECT_EQ(pickGifts(a, 5, 4), 29LL);
	EXPECT_EQ(a[4], 100);   // input untouched
	int b[2] = { 9, 16 };
	EXPECT_EQ(pickGifts(b, 2, 3), 5LL);
	int c[4] = { 1, 1, 1, 1 };
	EXPECT_EQ(pickGifts(c, 4, 4), 4LL);
	int d[3] = { 10, 20, 30 };
	EXPECT_EQ(pickGifts(d, 3, 0), 60LL);
	int e[1] = { 1000000000 };
	EXPECT_EQ(pickGifts(e, 1, 1), 31622LL);
	int f[2] = { 2000000000, 2000000000 };
	EXPECT_EQ(pickGifts(f, 2, 0), 4000000000LL);
}

// ---------------------------------------------------------------------------
// Q6: KthLargest (streaming)
// ---------------------------------------------------------------------------
void test_Q6_KthLargest() {
	int init[4] = { 4, 5, 8, 2 };
	KthLargest k(3, init, 4);
	int add[5] = { 3, 5, 10, 9, 4 };
	int exp[5] = { 4, 5, 5, 8, 8 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(k.add(add[i]), exp[i]);

	KthLargest e(2, init, 0);
	int add2[5] = { 7, 3, 9, 1, 8 };
	int exp2[5] = { -1, 3, 7, 7, 8 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(e.add(add2[i]), exp2[i]);

	KthLargest one(1, init, 4);
	EXPECT_EQ(one.add(1), 8);
	EXPECT_EQ(one.add(20), 20);
}

// ---------------------------------------------------------------------------
// Q7: Rearranger
// ---------------------------------------------------------------------------
void test_Q7_Rearranger() {
	EXPECT_EQ(Rearranger("aab").rearrange(), string("aba"));
	EXPECT_EQ(Rearranger("aaab").rearrange(), string("IMPOSSIBLE"));
	EXPECT_EQ(Rearranger("aaabbc").rearrange(), string("ababac"));
	EXPECT_EQ(Rearranger("a").rearrange(), string("a"));
	EXPECT_EQ(Rearranger("abc").rearrange(), string("abc"));
	EXPECT_EQ(Rearranger("aabb").rearrange(), string("abab"));
	EXPECT_EQ(Rearranger("aa").rearrange(), string("IMPOSSIBLE"));
	EXPECT_EQ(Rearranger("vvvlo").rearrange(), string("vlvov"));
}

// ---------------------------------------------------------------------------
// Q8: topThreeProducts (Monk)
// ---------------------------------------------------------------------------
void test_Q8_TopThreeProducts() {
	int a[5] = { 1, 2, 3, 4, 5 };
	long long* r = topThreeProducts(a, 5);
	long long e[5] = { -1, -1, 6, 24, 60 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(r[i], e[i]);
	delete[] r;

	int b[6] = { 5, 1, 7, 1, 10, 2 };
	r = topThreeProducts(b, 6);
	long long e2[6] = { -1, -1, 35, 35, 350, 350 };
	for (int i = 0; i < 6; ++i) EXPECT_EQ(r[i], e2[i]);
	delete[] r;

	int c[4] = { 5, 5, 5, 5 };
	r = topThreeProducts(c, 4);
	EXPECT_EQ(r[2], 125LL);
	EXPECT_EQ(r[3], 125LL);
	delete[] r;

	int d[4] = { 1000000, 1000000, 1000000, 0 };
	r = topThreeProducts(d, 4);
	EXPECT_EQ(r[2], 1000000000000000000LL);
	EXPECT_EQ(r[3], 1000000000000000000LL);
	delete[] r;
}

// ---------------------------------------------------------------------------
// Q9: maxTicketEarning (Champions League)
// ---------------------------------------------------------------------------
void test_Q9_MaxTicketEarning() {
	int x[3] = { 1, 2, 4 };
	EXPECT_EQ(maxTicketEarning(x, 3, 4), 11LL);
	EXPECT_EQ(x[2], 4);   // input untouched
	int y[1] = { 5 };
	EXPECT_EQ(maxTicketEarning(y, 1, 3), 12LL);
	int z[2] = { 1000000, 1000000 };
	EXPECT_EQ(maxTicketEarning(z, 2, 2), 2000000LL);
	int w[3] = { 3, 3, 3 };
	EXPECT_EQ(maxTicketEarning(w, 3, 5), 3 + 3 + 3 + 2 + 2);
}

// ---------------------------------------------------------------------------
// Q10: furthestBuilding
// ---------------------------------------------------------------------------
void test_Q10_FurthestBuilding() {
	int a[7] = { 4, 2, 7, 6, 9, 14, 12 };
	EXPECT_EQ(furthestBuilding(a, 7, 5, 1), 4);
	int b[9] = { 4, 12, 2, 7, 3, 18, 20, 3, 19 };
	EXPECT_EQ(furthestBuilding(b, 9, 10, 2), 7);
	int c[4] = { 9, 5, 3, 1 };
	EXPECT_EQ(furthestBuilding(c, 4, 0, 0), 3);
	int d[2] = { 1, 2 };
	EXPECT_EQ(furthestBuilding(d, 2, 0, 0), 0);
	int e[5] = { 1, 5, 1, 2, 3 };
	EXPECT_EQ(furthestBuilding(e, 5, 4, 1), 4);
	int f[1] = { 7 };
	EXPECT_EQ(furthestBuilding(f, 1, 0, 0), 0);
}

// ---------------------------------------------------------------------------
// Q11: mostBookedRoom
// ---------------------------------------------------------------------------
void test_Q11_MostBookedRoom() {
	int s1[4] = { 0, 1, 2, 3 };
	int e1[4] = { 10, 5, 7, 4 };
	EXPECT_EQ(mostBookedRoom(2, s1, e1, 4), 0);
	int s2[5] = { 1, 2, 3, 4, 6 };
	int e2[5] = { 20, 10, 5, 9, 8 };
	EXPECT_EQ(mostBookedRoom(3, s2, e2, 5), 1);
	int s3[1] = { 5 };
	int e3[1] = { 6 };
	EXPECT_EQ(mostBookedRoom(4, s3, e3, 1), 0);
	int s4[3] = { 0, 1, 2 };
	int e4[3] = { 5, 6, 7 };
	EXPECT_EQ(mostBookedRoom(3, s4, e4, 3), 0);
}

// ---------------------------------------------------------------------------
// Q12: trapRainWater
// ---------------------------------------------------------------------------
void test_Q12_TrapRainWater() {
	int a[18] = { 1, 4, 3, 1, 3, 2,
				  3, 2, 1, 3, 2, 4,
				  2, 3, 3, 2, 3, 1 };
	EXPECT_EQ(trapRainWater(a, 3, 6), 4);
	int b[25] = { 3, 3, 3, 3, 3,
				  3, 2, 2, 2, 3,
				  3, 2, 1, 2, 3,
				  3, 2, 2, 2, 3,
				  3, 3, 3, 3, 3 };
	EXPECT_EQ(trapRainWater(b, 5, 5), 10);
	int c[9] = { 3, 3, 3, 3, 1, 3, 3, 3, 3 };
	EXPECT_EQ(trapRainWater(c, 3, 3), 2);
	int d[9] = { 2, 2, 2, 2, 2, 2, 2, 2, 2 };
	EXPECT_EQ(trapRainWater(d, 3, 3), 0);
	int e[8] = { 5, 1, 5, 1, 5, 1, 5, 1 };
	EXPECT_EQ(trapRainWater(e, 2, 4), 0);
	int f[9] = { 5, 5, 5, 5, 1, 5, 5, 0, 5 };   // centre leaks through the low border cell
	EXPECT_EQ(trapRainWater(f, 3, 3), 0);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.MinHeapExample1", test_Q1_MinHeapExample1 },
		{ "Q1.MinHeapLevels", test_Q1_MinHeapLevels },
		{ "Q1.MinHeapFullAndEmpty", test_Q1_MinHeapFullAndEmpty },
		{ "Q1.MinHeapDuplicatesAndOrder", test_Q1_MinHeapDuplicatesAndOrder },
		{ "Q1.MinHeapDouble", test_Q1_MinHeapDouble },
		{ "Q1.MaxHeap", test_Q1_MaxHeap },
		{ "Q1.BuildHeapMin", test_Q1_BuildHeapMin },
		{ "Q1.BuildHeapWithStepsAndIsMinHeap", test_Q1_BuildHeapWithStepsAndIsMinHeap },
		{ "Q2.FindKthLargest", test_Q2_FindKthLargest },
		{ "Q3.MedianFinder", test_Q3_MedianFinder },
		{ "Q3.MedianFinderEdge", test_Q3_MedianFinderEdge },
		{ "Q4.LastStoneWeight", test_Q4_LastStoneWeight },
		{ "Q5.PickGifts", test_Q5_PickGifts },
		{ "Q6.KthLargest", test_Q6_KthLargest },
		{ "Q7.Rearranger", test_Q7_Rearranger },
		{ "Q8.TopThreeProducts", test_Q8_TopThreeProducts },
		{ "Q9.MaxTicketEarning", test_Q9_MaxTicketEarning },
		{ "Q10.FurthestBuilding", test_Q10_FurthestBuilding },
		{ "Q11.MostBookedRoom", test_Q11_MostBookedRoom },
		{ "Q12.TrapRainWater", test_Q12_TrapRainWater }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab13

inline int Test13_Heap() {
	return Lab13::RunTests();
}
