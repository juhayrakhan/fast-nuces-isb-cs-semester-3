#pragma once
#include "mytest.h"
#include "../6_DoublyCircularList.h"

namespace Lab6 {

// ---------------------------------------------------------------------------
// Helpers (walk raw nodes with bounded loops so a broken list cannot hang)
// ---------------------------------------------------------------------------

// Forward walk over a null-terminated doubly linked list.
inline string walkFwd(DoublyNode<int>* h) {
	string s;
	DoublyNode<int>* cur = h;
	for (int i = 0; i < 100 && cur != nullptr; ++i) {
		if (i > 0) s += " ";
		s += to_string(cur->getData());
		cur = cur->getNext();
	}
	return s;
}

// Backward walk from the tail, returned in head-to-tail order.
inline string walkBack(DoublyNode<int>* tail) {
	int vals[100];
	int n = 0;
	DoublyNode<int>* cur = tail;
	for (int i = 0; i < 100 && cur != nullptr; ++i) {
		vals[n++] = cur->getData();
		cur = cur->getPrev();
	}
	string s;
	for (int i = n - 1; i >= 0; --i) {
		s += to_string(vals[i]);
		if (i > 0) s += " ";
	}
	return s;
}

// Checks head->prev == nullptr, last->next == nullptr and that every prev is
// consistent, by comparing a forward walk with a backward walk from the tail.
inline bool dllLinked(const DoublyLinkedList<int>& l, const string& expected) {
	string f = walkFwd(l.getHead());
	if (f != expected) return false;
	if (l.getHead() != nullptr && l.getHead()->getPrev() != nullptr) return false;
	if (l.getTail() != nullptr && l.getTail()->getNext() != nullptr) return false;
	return walkBack(l.getTail()) == expected;
}

// Walks a circular doubly list once around forwards and backwards.
inline bool circularOk(const CircularDoublyLinkedList<int>& l, const int* expected, int n) {
	if (n == 0) return l.getHead() == nullptr && l.size() == 0;
	DoublyNode<int>* h = l.getHead();
	if (h == nullptr || l.size() != n) return false;
	DoublyNode<int>* cur = h;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr || cur->getData() != expected[i]) return false;
		if (cur->getNext() == nullptr || cur->getNext()->getPrev() != cur) return false;
		cur = cur->getNext();
	}
	if (cur != h) return false;
	cur = h;
	for (int i = 0; i < n; ++i) {
		cur = cur->getPrev();
		if (cur == nullptr) return false;
		if (cur->getData() != expected[(n - 1 - i + n) % n]) return false;
	}
	return cur == h;
}

// Builds a list from an array.
inline void fillList(DoublyLinkedList<int>& l, const int* vals, int n) {
	for (int i = 0; i < n; ++i) l.insert(vals[i]);
}

// ===========================================================================
// Q1: DoublyNode + DoublyLinkedList
// ===========================================================================

void test_Q1_NodeGettersSetters() {
	DoublyNode<int> a;
	EXPECT_EQ(a.getPrev(), nullptr);
	EXPECT_EQ(a.getNext(), nullptr);
	DoublyNode<int> b(7);
	EXPECT_EQ(b.getData(), 7);
	EXPECT_EQ(b.getPrev(), nullptr);
	EXPECT_EQ(b.getNext(), nullptr);
	DoublyNode<int> c(9, &a, &b);
	EXPECT_EQ(c.getData(), 9);
	EXPECT_TRUE(c.getPrev() == &a);
	EXPECT_TRUE(c.getNext() == &b);
	a.setData(42);
	a.setNext(&c);
	a.setPrev(&b);
	EXPECT_EQ(a.getData(), 42);
	EXPECT_TRUE(a.getNext() == &c);
	EXPECT_TRUE(a.getPrev() == &b);
}

void test_Q1_InsertSearchUpdateDelete() {
	DoublyLinkedList<int> list;
	EXPECT_TRUE(list.isEmpty());
	EXPECT_EQ(list.size(), 0);
	EXPECT_EQ(list.getHead(), nullptr);
	EXPECT_EQ(list.getTail(), nullptr);
	list.insert(10);
	list.insert(20);
	list.insertToHead(5);
	EXPECT_TRUE(list.insertAtIndex(1, 7));
	EXPECT_FALSE(list.isEmpty());
	EXPECT_EQ(list.size(), 4);
	EXPECT_TRUE(dllLinked(list, "5 7 10 20"));
	EXPECT_TRUE(list.search(10));
	EXPECT_FALSE(list.search(99));
	EXPECT_TRUE(list.deleteData(7));
	EXPECT_TRUE(dllLinked(list, "5 10 20"));
	EXPECT_EQ(list.toString(), "5 10 20");
	EXPECT_TRUE(list.update(20, 99));
	EXPECT_FALSE(list.update(1234, 5));
	EXPECT_TRUE(dllLinked(list, "5 10 99"));
}

void test_Q1_InsertToHeadAndEmpty() {
	DoublyLinkedList<int> list;
	list.insertToHead(3);
	EXPECT_EQ(list.size(), 1);
	EXPECT_TRUE(list.getHead() == list.getTail());
	list.insertToHead(2);
	list.insertToHead(1);
	EXPECT_TRUE(dllLinked(list, "1 2 3"));
	DoublyLinkedList<int> e;
	EXPECT_EQ(e.toString(), "");
	EXPECT_FALSE(e.search(1));
	EXPECT_FALSE(e.deleteData(1));
	EXPECT_FALSE(e.update(1, 2));
	e.insert(8);
	EXPECT_TRUE(dllLinked(e, "8"));
}

void test_Q1_InsertAtIndex() {
	DoublyLinkedList<int> list;
	EXPECT_TRUE(list.insertAtIndex(0, 10));
	EXPECT_TRUE(dllLinked(list, "10"));
	EXPECT_TRUE(list.insertAtIndex(0, 5));
	EXPECT_TRUE(list.insertAtIndex(2, 30));
	EXPECT_TRUE(list.insertAtIndex(2, 20));
	EXPECT_TRUE(dllLinked(list, "5 10 20 30"));
	EXPECT_FALSE(list.insertAtIndex(-1, 99));
	EXPECT_FALSE(list.insertAtIndex(5, 99));
	EXPECT_EQ(list.size(), 4);
	EXPECT_TRUE(dllLinked(list, "5 10 20 30"));
}

void test_Q1_DeleteEdges() {
	DoublyLinkedList<int> list;
	int v[5] = { 1, 2, 3, 2, 4 };
	fillList(list, v, 5);
	EXPECT_TRUE(list.deleteData(1));
	EXPECT_TRUE(dllLinked(list, "2 3 2 4"));
	EXPECT_TRUE(list.deleteData(4));
	EXPECT_TRUE(dllLinked(list, "2 3 2"));
	EXPECT_TRUE(list.deleteData(2));
	EXPECT_TRUE(dllLinked(list, "3 2"));
	EXPECT_FALSE(list.deleteData(77));
	EXPECT_TRUE(list.deleteData(2));
	EXPECT_TRUE(list.deleteData(3));
	EXPECT_TRUE(list.isEmpty());
	EXPECT_EQ(list.getHead(), nullptr);
	EXPECT_EQ(list.getTail(), nullptr);
	list.insert(6);
	EXPECT_TRUE(dllLinked(list, "6"));
}

// ===========================================================================
// Q2: Music playlist navigator
// ===========================================================================

void test_Q2_PlaylistWrapAround() {
	Playlist<string> p;
	p.addSong("A");
	p.addSong("B");
	p.addSong("C");
	EXPECT_EQ(p.size(), 3);
	EXPECT_EQ(p.getCurrent(), "A");
	EXPECT_EQ(p.next(), "B");
	EXPECT_EQ(p.next(), "C");
	EXPECT_EQ(p.next(), "A");
	EXPECT_EQ(p.removeCurrent(), "B");
	EXPECT_EQ(p.previous(), "C");
	EXPECT_EQ(p.size(), 2);
	EXPECT_EQ(p.getCurrent(), "C");
}

void test_Q2_PlaylistPreviousFromStart() {
	Playlist<string> p;
	p.addSong("X");
	p.addSong("Y");
	p.addSong("Z");
	EXPECT_EQ(p.previous(), "Z");
	EXPECT_EQ(p.previous(), "Y");
	EXPECT_EQ(p.next(), "Z");
	EXPECT_EQ(p.next(), "X");
}

void test_Q2_PlaylistRemoveDown() {
	Playlist<string> p;
	p.addSong("X");
	p.addSong("Y");
	EXPECT_EQ(p.next(), "Y");
	EXPECT_EQ(p.removeCurrent(), "X");
	EXPECT_EQ(p.size(), 1);
	EXPECT_EQ(p.next(), "X");
	EXPECT_EQ(p.previous(), "X");
	EXPECT_EQ(p.removeCurrent(), "");
	EXPECT_EQ(p.size(), 0);
	EXPECT_EQ(p.getCurrent(), "");
	EXPECT_EQ(p.next(), "");
	EXPECT_EQ(p.previous(), "");
	EXPECT_EQ(p.removeCurrent(), "");
	p.addSong("W");
	EXPECT_EQ(p.getCurrent(), "W");
}

void test_Q2_PlaylistRemoveLast() {
	Playlist<string> p;
	p.addSong("A");
	p.addSong("B");
	p.addSong("C");
	EXPECT_EQ(p.previous(), "C");
	EXPECT_EQ(p.removeCurrent(), "A");
	EXPECT_EQ(p.previous(), "B");
	EXPECT_EQ(p.next(), "A");
	EXPECT_EQ(p.next(), "B");
}

// ===========================================================================
// Q3: Flatten a multilevel doubly linked list
// ===========================================================================

// Links nodes[0..n-1] with next/prev.
inline void chainNodes(MultiNode<int>** nodes, int n) {
	for (int i = 0; i + 1 < n; ++i) {
		nodes[i]->next = nodes[i + 1];
		nodes[i + 1]->prev = nodes[i];
	}
}

// Checks the flat list against expected and frees it.
inline bool checkAndFreeFlat(MultiNode<int>* head, const int* expected, int n) {
	bool ok = true;
	MultiNode<int>* cur = head;
	MultiNode<int>* nodesSeen[50];
	int seen = 0;
	if (head != nullptr && head->prev != nullptr) ok = false;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr) { ok = false; break; }
		nodesSeen[seen++] = cur;
		if (cur->val != expected[i]) ok = false;
		if (cur->child != nullptr) ok = false;
		if (i > 0 && cur->prev != nodesSeen[i - 1]) ok = false;
		cur = cur->next;
	}
	if (cur != nullptr) ok = false;
	for (int i = 0; i < seen; ++i) delete nodesSeen[i];
	return ok;
}

void test_Q3_FlattenTwoLevels() {
	MultiNode<int>* m[6];
	for (int i = 0; i < 6; ++i) m[i] = new MultiNode<int>(i + 1);
	chainNodes(m, 6);
	MultiNode<int>* c[4];
	for (int i = 0; i < 4; ++i) c[i] = new MultiNode<int>(7 + i);
	chainNodes(c, 4);
	m[2]->child = c[0];
	MultiNode<int>* d[2];
	d[0] = new MultiNode<int>(11);
	d[1] = new MultiNode<int>(12);
	chainNodes(d, 2);
	c[1]->child = d[0];
	MultiNode<int>* flat = flattenMultilevel(m[0]);
	int expected[12] = { 1, 2, 3, 7, 8, 11, 12, 9, 10, 4, 5, 6 };
	EXPECT_TRUE(checkAndFreeFlat(flat, expected, 12));
}

void test_Q3_FlattenNoChildren() {
	EXPECT_EQ(flattenMultilevel<int>(nullptr), nullptr);
	MultiNode<int>* m[3];
	for (int i = 0; i < 3; ++i) m[i] = new MultiNode<int>(i + 1);
	chainNodes(m, 3);
	MultiNode<int>* flat = flattenMultilevel(m[0]);
	int expected[3] = { 1, 2, 3 };
	EXPECT_TRUE(checkAndFreeFlat(flat, expected, 3));
}

void test_Q3_FlattenChildAtHeadAndTail() {
	// 1 - 2 - 3 ; child(1) = 4 - 5 ; child(3) = 6
	MultiNode<int>* m[3];
	for (int i = 0; i < 3; ++i) m[i] = new MultiNode<int>(i + 1);
	chainNodes(m, 3);
	MultiNode<int>* c[2];
	c[0] = new MultiNode<int>(4);
	c[1] = new MultiNode<int>(5);
	chainNodes(c, 2);
	MultiNode<int>* single = new MultiNode<int>(6);
	m[0]->child = c[0];
	m[2]->child = single;
	MultiNode<int>* flat = flattenMultilevel(m[0]);
	int expected[6] = { 1, 4, 5, 2, 3, 6 };
	EXPECT_TRUE(checkAndFreeFlat(flat, expected, 6));
}

void test_Q3_FlattenDeepNesting() {
	// 1 - 2 ; child(1) = 3 ; child(3) = 4 ; child(4) = 5 - 6
	MultiNode<int>* m[2];
	m[0] = new MultiNode<int>(1);
	m[1] = new MultiNode<int>(2);
	chainNodes(m, 2);
	MultiNode<int>* a = new MultiNode<int>(3);
	MultiNode<int>* b = new MultiNode<int>(4);
	MultiNode<int>* c[2];
	c[0] = new MultiNode<int>(5);
	c[1] = new MultiNode<int>(6);
	chainNodes(c, 2);
	m[0]->child = a;
	a->child = b;
	b->child = c[0];
	MultiNode<int>* flat = flattenMultilevel(m[0]);
	int expected[6] = { 1, 3, 4, 5, 6, 2 };
	EXPECT_TRUE(checkAndFreeFlat(flat, expected, 6));
}

// ===========================================================================
// Q4: Rotate a circular linked list
// ===========================================================================

// Walks n nodes from the head, checks values and that the circle closes.
inline bool circularSinglyOk(const CircularLinkedList<int>& l, const int* expected, int n) {
	if (n == 0) return l.getHead() == nullptr && l.size() == 0;
	CircularNode<int>* h = l.getHead();
	if (h == nullptr || l.size() != n) return false;
	CircularNode<int>* cur = h;
	for (int i = 0; i < n; ++i) {
		if (cur == nullptr || cur->data != expected[i]) return false;
		cur = cur->next;
	}
	return cur == h;
}

void test_Q4_RotateExample() {
	CircularLinkedList<int> l;
	for (int i = 1; i <= 5; ++i) l.append(i);
	int base[5] = { 1, 2, 3, 4, 5 };
	EXPECT_TRUE(circularSinglyOk(l, base, 5));
	EXPECT_EQ(l.toString(), "1 2 3 4 5");
	l.rotateRight(2);
	int r[5] = { 4, 5, 1, 2, 3 };
	EXPECT_TRUE(circularSinglyOk(l, r, 5));
	EXPECT_EQ(l.toString(), "4 5 1 2 3");
}

void test_Q4_RotateNormalizeK() {
	CircularLinkedList<int> l;
	for (int i = 1; i <= 5; ++i) l.append(i);
	int same[5] = { 1, 2, 3, 4, 5 };
	l.rotateRight(0);
	EXPECT_TRUE(circularSinglyOk(l, same, 5));
	l.rotateRight(5);
	EXPECT_TRUE(circularSinglyOk(l, same, 5));
	l.rotateRight(10);
	EXPECT_TRUE(circularSinglyOk(l, same, 5));
	l.rotateRight(7); // same as 2
	int r2[5] = { 4, 5, 1, 2, 3 };
	EXPECT_TRUE(circularSinglyOk(l, r2, 5));
	l.rotateRight(1);
	int r3[5] = { 3, 4, 5, 1, 2 };
	EXPECT_TRUE(circularSinglyOk(l, r3, 5));
	l.rotateRight(4);
	int r4[5] = { 4, 5, 1, 2, 3 };
	EXPECT_TRUE(circularSinglyOk(l, r4, 5));
}

void test_Q4_RotateSmallLists() {
	CircularLinkedList<int> e;
	e.rotateRight(3);
	EXPECT_EQ(e.getHead(), nullptr);
	EXPECT_EQ(e.size(), 0);
	EXPECT_EQ(e.toString(), "");
	CircularLinkedList<int> one;
	one.append(9);
	one.rotateRight(4);
	int o[1] = { 9 };
	EXPECT_TRUE(circularSinglyOk(one, o, 1));
	CircularLinkedList<int> two;
	two.append(1);
	two.append(2);
	two.rotateRight(1);
	int t[2] = { 2, 1 };
	EXPECT_TRUE(circularSinglyOk(two, t, 2));
}

// ===========================================================================
// Q5: Browser history
// ===========================================================================

void test_Q5_BrowserHistoryExample() {
	BrowserHistory<string> bh("leetcode.com");
	EXPECT_EQ(bh.getCurrent(), "leetcode.com");
	bh.visit("google.com");
	bh.visit("facebook.com");
	bh.visit("youtube.com");
	EXPECT_EQ(bh.getCurrent(), "youtube.com");
	EXPECT_EQ(bh.back(1), "facebook.com");
	EXPECT_EQ(bh.back(1), "google.com");
	EXPECT_EQ(bh.forward(1), "facebook.com");
	bh.visit("linkedin.com");
	EXPECT_EQ(bh.forward(2), "linkedin.com");
	EXPECT_EQ(bh.back(2), "google.com");
	EXPECT_EQ(bh.getCurrent(), "google.com");
}

void test_Q5_BrowserHistoryLimits() {
	BrowserHistory<string> bh("home");
	EXPECT_EQ(bh.back(5), "home");
	EXPECT_EQ(bh.forward(5), "home");
	bh.visit("a");
	bh.visit("b");
	bh.visit("c");
	EXPECT_EQ(bh.back(100), "home");
	EXPECT_EQ(bh.forward(2), "b");
	EXPECT_EQ(bh.forward(100), "c");
	EXPECT_EQ(bh.back(0), "c");
	EXPECT_EQ(bh.forward(0), "c");
}

void test_Q5_BrowserHistoryVisitClearsForward() {
	BrowserHistory<string> bh("home");
	bh.visit("a");
	bh.visit("b");
	EXPECT_EQ(bh.back(2), "home");
	bh.visit("x");
	EXPECT_EQ(bh.forward(3), "x");
	EXPECT_EQ(bh.back(1), "home");
	EXPECT_EQ(bh.forward(1), "x");
	bh.visit("y");
	EXPECT_EQ(bh.back(2), "home");
	EXPECT_EQ(bh.forward(5), "y");
}

// ===========================================================================
// Q6: Reorder (zig-zag merge from both ends)
// ===========================================================================

void test_Q6_ReorderOdd() {
	DoublyLinkedList<int> l;
	int v[5] = { 1, 2, 3, 4, 5 };
	fillList(l, v, 5);
	l.reorder();
	EXPECT_TRUE(dllLinked(l, "1 5 2 4 3"));
	EXPECT_EQ(l.size(), 5);
}

void test_Q6_ReorderEven() {
	DoublyLinkedList<int> l;
	int v[4] = { 1, 2, 3, 4 };
	fillList(l, v, 4);
	l.reorder();
	EXPECT_TRUE(dllLinked(l, "1 4 2 3"));
	DoublyLinkedList<int> l6;
	int w[6] = { 10, 20, 30, 40, 50, 60 };
	fillList(l6, w, 6);
	l6.reorder();
	EXPECT_TRUE(dllLinked(l6, "10 60 20 50 30 40"));
}

void test_Q6_ReorderTiny() {
	DoublyLinkedList<int> e;
	e.reorder();
	EXPECT_TRUE(e.isEmpty());
	DoublyLinkedList<int> one;
	one.insert(7);
	one.reorder();
	EXPECT_TRUE(dllLinked(one, "7"));
	DoublyLinkedList<int> two;
	two.insert(1);
	two.insert(2);
	two.reorder();
	EXPECT_TRUE(dllLinked(two, "1 2"));
	DoublyLinkedList<int> three;
	int v[3] = { 1, 2, 3 };
	fillList(three, v, 3);
	three.reorder();
	EXPECT_TRUE(dllLinked(three, "1 3 2"));
}

// ===========================================================================
// Q7: Josephus problem
// ===========================================================================

inline int josephusWinner(int N, int M) {
	CircularDoublyLinkedList<int> c;
	for (int i = 1; i <= N; ++i) c.append(i);
	int w = c.josephus(M);
	return w;
}

void test_Q7_JosephusSequential() {
	CircularDoublyLinkedList<int> c;
	for (int i = 1; i <= 5; ++i) c.append(i);
	int order[4] = { 0, 0, 0, 0 };
	EXPECT_EQ(c.josephus(0, order), 5);
	EXPECT_EQ(order[0], 1);
	EXPECT_EQ(order[1], 2);
	EXPECT_EQ(order[2], 3);
	EXPECT_EQ(order[3], 4);
	int w[1] = { 5 };
	EXPECT_TRUE(circularOk(c, w, 1));
}

void test_Q7_JosephusM1() {
	CircularDoublyLinkedList<int> c;
	for (int i = 1; i <= 5; ++i) c.append(i);
	int order[4] = { 0, 0, 0, 0 };
	EXPECT_EQ(c.josephus(1, order), 3);
	EXPECT_EQ(order[0], 2);
	EXPECT_EQ(order[1], 4);
	EXPECT_EQ(order[2], 1);
	EXPECT_EQ(order[3], 5);
	EXPECT_EQ(c.size(), 1);
	EXPECT_EQ(c.getHead()->getData(), 3);
	EXPECT_TRUE(c.getHead()->getNext() == c.getHead());
	EXPECT_TRUE(c.getHead()->getPrev() == c.getHead());
}

void test_Q7_JosephusTable() {
	EXPECT_EQ(josephusWinner(6, 2), 1);
	EXPECT_EQ(josephusWinner(5, 1), 3);
	EXPECT_EQ(josephusWinner(9, 3), 1);
	EXPECT_EQ(josephusWinner(1, 4), 1);
	EXPECT_EQ(josephusWinner(2, 0), 2);
	EXPECT_EQ(josephusWinner(7, 6), 5);
}

void test_Q7_JosephusNonNumberOrder() {
	// people are the list values, not their positions
	CircularDoublyLinkedList<int> c;
	int people[4] = { 40, 30, 20, 10 };
	for (int i = 0; i < 4; ++i) c.append(people[i]);
	int order[3] = { 0, 0, 0 };
	EXPECT_EQ(c.josephus(1, order), 40);
	EXPECT_EQ(order[0], 30);
	EXPECT_EQ(order[1], 10);
	EXPECT_EQ(order[2], 20);
	CircularDoublyLinkedList<int> empty;
	EXPECT_EQ(empty.josephus(3), 0);
}

// ===========================================================================
// Q8: Split a circular doubly linked list in half
// ===========================================================================

void test_Q8_SplitSix() {
	CircularDoublyLinkedList<int> c, a, b;
	for (int i = 1; i <= 6; ++i) c.append(i);
	int all[6] = { 1, 2, 3, 4, 5, 6 };
	EXPECT_TRUE(circularOk(c, all, 6));
	EXPECT_EQ(c.toString(), "1 2 3 4 5 6");
	c.splitInHalf(a, b);
	int fa[3] = { 1, 2, 3 };
	int fb[3] = { 4, 5, 6 };
	EXPECT_TRUE(circularOk(a, fa, 3));
	EXPECT_TRUE(circularOk(b, fb, 3));
	EXPECT_EQ(a.toString(), "1 2 3");
	EXPECT_EQ(b.toString(), "4 5 6");
	EXPECT_TRUE(c.isEmpty());
	EXPECT_EQ(c.getHead(), nullptr);
}

void test_Q8_SplitSmall() {
	CircularDoublyLinkedList<int> c, a, b;
	c.append(10);
	c.append(20);
	c.splitInHalf(a, b);
	int fa[1] = { 10 };
	int fb[1] = { 20 };
	EXPECT_TRUE(circularOk(a, fa, 1));
	EXPECT_TRUE(circularOk(b, fb, 1));
	EXPECT_TRUE(a.getHead()->getNext() == a.getHead());
	EXPECT_TRUE(b.getHead()->getPrev() == b.getHead());

	CircularDoublyLinkedList<int> e, ea, eb;
	e.splitInHalf(ea, eb);
	EXPECT_TRUE(ea.isEmpty());
	EXPECT_TRUE(eb.isEmpty());
}

void test_Q8_SplitTwelveThenAgain() {
	CircularDoublyLinkedList<int> c, a, b;
	for (int i = 1; i <= 12; ++i) c.append(i * 10);
	c.splitInHalf(a, b);
	int fa[6] = { 10, 20, 30, 40, 50, 60 };
	int fb[6] = { 70, 80, 90, 100, 110, 120 };
	EXPECT_TRUE(circularOk(a, fa, 6));
	EXPECT_TRUE(circularOk(b, fb, 6));
	CircularDoublyLinkedList<int> a1, a2;
	a.splitInHalf(a1, a2);
	int g1[3] = { 10, 20, 30 };
	int g2[3] = { 40, 50, 60 };
	EXPECT_TRUE(circularOk(a1, g1, 3));
	EXPECT_TRUE(circularOk(a2, g2, 3));
	EXPECT_TRUE(a.isEmpty());
}

// ===========================================================================
// Q9: Add two numbers stored as doubly linked lists
// ===========================================================================

inline bool sumIs(const int* x, int nx, const int* y, int ny, const string& expected) {
	DoublyLinkedList<int> a, b;
	fillList(a, x, nx);
	fillList(b, y, ny);
	DoublyLinkedList<int>* r = addNumbers(a, b);
	if (r == nullptr) return false;
	bool ok = dllLinked(*r, expected);
	delete r;
	return ok;
}

void test_Q9_AddNumbersExample() {
	int x[3] = { 1, 2, 3 };
	int y[2] = { 9, 9 };
	EXPECT_TRUE(sumIs(x, 3, y, 2, "2 2 2"));
	EXPECT_TRUE(sumIs(y, 2, x, 3, "2 2 2"));
}

void test_Q9_AddNumbersCarry() {
	int x[3] = { 9, 9, 9 };
	int y[1] = { 1 };
	EXPECT_TRUE(sumIs(x, 3, y, 1, "1 0 0 0"));
	int p[4] = { 5, 0, 0, 5 };
	int q[4] = { 4, 9, 9, 5 };
	EXPECT_TRUE(sumIs(p, 4, q, 4, "1 0 0 0 0"));
}

void test_Q9_AddNumbersZerosAndEmpty() {
	int z[1] = { 0 };
	EXPECT_TRUE(sumIs(z, 1, z, 1, "0"));
	int x[2] = { 4, 2 };
	EXPECT_TRUE(sumIs(x, 2, z, 1, "4 2"));
	EXPECT_TRUE(sumIs(x, 2, nullptr, 0, "4 2"));
	DoublyLinkedList<int> e1, e2;
	DoublyLinkedList<int>* r = addNumbers(e1, e2);
	EXPECT_TRUE(r != nullptr);
	if (r != nullptr) {
		EXPECT_TRUE(r->isEmpty());
		delete r;
	}
	// the inputs must be untouched
	DoublyLinkedList<int> a, b;
	int v[3] = { 1, 2, 3 };
	fillList(a, v, 3);
	fillList(b, v, 3);
	DoublyLinkedList<int>* s = addNumbers(a, b);
	EXPECT_TRUE(dllLinked(a, "1 2 3"));
	EXPECT_TRUE(dllLinked(b, "1 2 3"));
	if (s != nullptr) {
		EXPECT_TRUE(dllLinked(*s, "2 4 6"));
		delete s;
	}
}

// ===========================================================================
// Q10: Merge sort a doubly linked list
// ===========================================================================

inline bool sortsTo(const int* v, int n, const string& expected) {
	DoublyLinkedList<int> l;
	fillList(l, v, n);
	l.mergeSort();
	return l.size() == n && dllLinked(l, expected);
}

void test_Q10_MergeSortExample() {
	int v[4] = { 4, 2, 1, 3 };
	EXPECT_TRUE(sortsTo(v, 4, "1 2 3 4"));
}

void test_Q10_MergeSortVariety() {
	int dup[7] = { 5, 1, 5, 3, 1, 3, 5 };
	EXPECT_TRUE(sortsTo(dup, 7, "1 1 3 3 5 5 5"));
	int neg[6] = { 3, -1, 0, -7, 12, -1 };
	EXPECT_TRUE(sortsTo(neg, 6, "-7 -1 -1 0 3 12"));
	int sorted[5] = { 1, 2, 3, 4, 5 };
	EXPECT_TRUE(sortsTo(sorted, 5, "1 2 3 4 5"));
	int rev[6] = { 6, 5, 4, 3, 2, 1 };
	EXPECT_TRUE(sortsTo(rev, 6, "1 2 3 4 5 6"));
	int odd[9] = { 9, 3, 7, 1, 8, 2, 6, 4, 5 };
	EXPECT_TRUE(sortsTo(odd, 9, "1 2 3 4 5 6 7 8 9"));
}

void test_Q10_MergeSortTiny() {
	DoublyLinkedList<int> e;
	e.mergeSort();
	EXPECT_TRUE(e.isEmpty());
	int one[1] = { 8 };
	EXPECT_TRUE(sortsTo(one, 1, "8"));
	int two[2] = { 2, 1 };
	EXPECT_TRUE(sortsTo(two, 2, "1 2"));
	int same[3] = { 4, 4, 4 };
	EXPECT_TRUE(sortsTo(same, 3, "4 4 4"));
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.NodeGettersSetters", test_Q1_NodeGettersSetters },
		{ "Q1.InsertSearchUpdateDelete", test_Q1_InsertSearchUpdateDelete },
		{ "Q1.InsertToHeadAndEmpty", test_Q1_InsertToHeadAndEmpty },
		{ "Q1.InsertAtIndex", test_Q1_InsertAtIndex },
		{ "Q1.DeleteEdges", test_Q1_DeleteEdges },
		{ "Q2.PlaylistWrapAround", test_Q2_PlaylistWrapAround },
		{ "Q2.PlaylistPreviousFromStart", test_Q2_PlaylistPreviousFromStart },
		{ "Q2.PlaylistRemoveDown", test_Q2_PlaylistRemoveDown },
		{ "Q2.PlaylistRemoveLast", test_Q2_PlaylistRemoveLast },
		{ "Q3.FlattenTwoLevels", test_Q3_FlattenTwoLevels },
		{ "Q3.FlattenNoChildren", test_Q3_FlattenNoChildren },
		{ "Q3.FlattenChildAtHeadAndTail", test_Q3_FlattenChildAtHeadAndTail },
		{ "Q3.FlattenDeepNesting", test_Q3_FlattenDeepNesting },
		{ "Q4.RotateExample", test_Q4_RotateExample },
		{ "Q4.RotateNormalizeK", test_Q4_RotateNormalizeK },
		{ "Q4.RotateSmallLists", test_Q4_RotateSmallLists },
		{ "Q5.BrowserHistoryExample", test_Q5_BrowserHistoryExample },
		{ "Q5.BrowserHistoryLimits", test_Q5_BrowserHistoryLimits },
		{ "Q5.BrowserHistoryVisitClearsForward", test_Q5_BrowserHistoryVisitClearsForward },
		{ "Q6.ReorderOdd", test_Q6_ReorderOdd },
		{ "Q6.ReorderEven", test_Q6_ReorderEven },
		{ "Q6.ReorderTiny", test_Q6_ReorderTiny },
		{ "Q7.JosephusSequential", test_Q7_JosephusSequential },
		{ "Q7.JosephusM1", test_Q7_JosephusM1 },
		{ "Q7.JosephusTable", test_Q7_JosephusTable },
		{ "Q7.JosephusNonNumberOrder", test_Q7_JosephusNonNumberOrder },
		{ "Q8.SplitSix", test_Q8_SplitSix },
		{ "Q8.SplitSmall", test_Q8_SplitSmall },
		{ "Q8.SplitTwelveThenAgain", test_Q8_SplitTwelveThenAgain },
		{ "Q9.AddNumbersExample", test_Q9_AddNumbersExample },
		{ "Q9.AddNumbersCarry", test_Q9_AddNumbersCarry },
		{ "Q9.AddNumbersZerosAndEmpty", test_Q9_AddNumbersZerosAndEmpty },
		{ "Q10.MergeSortExample", test_Q10_MergeSortExample },
		{ "Q10.MergeSortVariety", test_Q10_MergeSortVariety },
		{ "Q10.MergeSortTiny", test_Q10_MergeSortTiny }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab6

inline int Test6_DoublyCircularList() {
	return Lab6::RunTests();
}
