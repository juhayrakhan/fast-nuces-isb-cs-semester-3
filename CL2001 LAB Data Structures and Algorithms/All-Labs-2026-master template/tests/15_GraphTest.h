#pragma once
#include "mytest.h"
#include "../15_Graph.h"

namespace Lab15 {

// Example graph of the manual: 5 vertices, edges 0-1 0-2 0-3 1-2 2-4
struct ExampleGraphFixture {
	GraphList g;
	ExampleGraphFixture() : g(5) {
		g.addEdge(0, 1);
		g.addEdge(0, 2);
		g.addEdge(0, 3);
		g.addEdge(1, 2);
		g.addEdge(2, 4);
	}
};

// ---------------------------------------------------------------------------
// Adjacency matrix basics
// ---------------------------------------------------------------------------

void test_MatrixBasics() {
	AdjMatrixGraph<int> m(5);
	m.addEdge(0, 1);
	m.addEdge(0, 2);
	m.addEdge(0, 3);
	m.addEdge(1, 2);
	m.addEdge(2, 4);
	EXPECT_TRUE(m.hasEdge(0, 1));
	EXPECT_TRUE(m.hasEdge(1, 0));
	EXPECT_TRUE(m.hasEdge(4, 2));
	EXPECT_FALSE(m.hasEdge(3, 4));
	EXPECT_FALSE(m.hasEdge(9, 0));
	EXPECT_EQ(m.degree(0), 3);
	EXPECT_EQ(m.degree(1), 2);
	EXPECT_EQ(m.degree(2), 3);
	EXPECT_EQ(m.degree(3), 1);
	EXPECT_EQ(m.degree(4), 1);
	EXPECT_EQ(m.countEdges(), 5);

	AdjMatrixGraph<int> d(4, true);
	d.addEdge(1, 0);
	d.addEdge(2, 0);
	d.addEdge(0, 3);
	d.addEdge(3, 2);
	EXPECT_TRUE(d.hasEdge(1, 0));
	EXPECT_FALSE(d.hasEdge(0, 1));
	EXPECT_EQ(d.inDegree(0), 2);
	EXPECT_EQ(d.outDegree(0), 1);
	EXPECT_EQ(d.inDegree(1), 0);
	EXPECT_EQ(d.outDegree(3), 1);
	EXPECT_EQ(d.countEdges(), 4);

	AdjMatrixGraph<int> w(3);
	w.addEdge(0, 2, 7);
	EXPECT_TRUE(w.hasEdge(2, 0));
	EXPECT_EQ(w.countEdges(), 1);

	AdjMatrixGraph<int> empty(3);
	EXPECT_EQ(empty.countEdges(), 0);
	EXPECT_EQ(empty.degree(1), 0);
}

// ---------------------------------------------------------------------------
// Adjacency list basics, BFS / DFS, components, tree
// ---------------------------------------------------------------------------

void test_ListBasics() {
	ExampleGraphFixture f;
	EXPECT_TRUE(f.g.hasEdge(0, 3));
	EXPECT_TRUE(f.g.hasEdge(3, 0));
	EXPECT_FALSE(f.g.hasEdge(3, 4));
	EXPECT_EQ(f.g.degree(0), 3);
	EXPECT_EQ(f.g.degree(2), 3);
	EXPECT_EQ(f.g.degree(4), 1);
	EXPECT_EQ(f.g.countEdges(), 5);

	GraphList d(3, true);
	d.addEdge(0, 1);
	d.addEdge(1, 2);
	d.addEdge(2, 0);
	EXPECT_TRUE(d.hasEdge(0, 1));
	EXPECT_FALSE(d.hasEdge(1, 0));
	EXPECT_EQ(d.countEdges(), 3);
	EXPECT_EQ(d.degree(0), 1);
}

void test_BFS() {
	ExampleGraphFixture f;
	int size = 0;
	int* order = f.g.bfsOrder(0, size);
	ASSERT_EQ(size, 5);
	int expected[5] = { 0, 1, 2, 3, 4 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(order[i], expected[i]);
	delete[] order;

	int size2 = 0;
	int* order2 = f.g.bfsOrder(4, size2);
	ASSERT_EQ(size2, 5);
	int expected2[5] = { 4, 2, 0, 1, 3 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(order2[i], expected2[i]);
	delete[] order2;

	GraphList part(5);
	part.addEdge(0, 1);
	part.addEdge(3, 4);
	int size3 = 0;
	int* order3 = part.bfsOrder(3, size3);
	ASSERT_EQ(size3, 2);
	EXPECT_EQ(order3[0], 3);
	EXPECT_EQ(order3[1], 4);
	delete[] order3;

	GraphList single(1);
	int size4 = 0;
	int* order4 = single.bfsOrder(0, size4);
	ASSERT_EQ(size4, 1);
	EXPECT_EQ(order4[0], 0);
	delete[] order4;
}

void test_DFS() {
	ExampleGraphFixture f;
	int size = 0;
	int* order = f.g.dfsOrder(0, size);
	ASSERT_EQ(size, 5);
	int expected[5] = { 0, 1, 2, 4, 3 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(order[i], expected[i]);
	delete[] order;

	int size2 = 0;
	int* order2 = f.g.dfsOrder(3, size2);
	ASSERT_EQ(size2, 5);
	int expected2[5] = { 3, 0, 1, 2, 4 };
	for (int i = 0; i < 5; ++i) EXPECT_EQ(order2[i], expected2[i]);
	delete[] order2;

	GraphList part(5);
	part.addEdge(0, 1);
	part.addEdge(3, 4);
	int size3 = 0;
	int* order3 = part.dfsOrder(0, size3);
	ASSERT_EQ(size3, 2);
	EXPECT_EQ(order3[0], 0);
	EXPECT_EQ(order3[1], 1);
	delete[] order3;
}

void test_ComponentsAndTree() {
	ExampleGraphFixture f;
	EXPECT_EQ(f.g.countComponents(), 1);
	EXPECT_FALSE(f.g.isTree());

	GraphList part(6);
	part.addEdge(0, 1);
	part.addEdge(1, 2);
	part.addEdge(3, 4);
	EXPECT_EQ(part.countComponents(), 3);
	EXPECT_FALSE(part.isTree());

	GraphList tree(4);
	tree.addEdge(0, 1);
	tree.addEdge(1, 2);
	tree.addEdge(1, 3);
	EXPECT_EQ(tree.countComponents(), 1);
	EXPECT_TRUE(tree.isTree());

	GraphList none(0);
	EXPECT_EQ(none.countComponents(), 0);

	GraphList isolated(4);
	EXPECT_EQ(isolated.countComponents(), 4);
}

// ---------------------------------------------------------------------------
// Q1 - Find if Path Exists in Graph
// ---------------------------------------------------------------------------

void test_Q1_PathExists() {
	// n = 6, edges: 0-1 0-2 3-4 2-5 1-5
	GraphList g(6);
	g.addEdge(0, 1);
	g.addEdge(0, 2);
	g.addEdge(3, 4);
	g.addEdge(2, 5);
	g.addEdge(1, 5);
	EXPECT_FALSE(g.pathExists(0, 4));
	EXPECT_TRUE(g.pathExists(0, 5));
	EXPECT_TRUE(g.pathExists(5, 0));
	EXPECT_TRUE(g.pathExists(3, 4));
	EXPECT_TRUE(g.pathExists(3, 3));

	GraphList d(3, true);
	d.addEdge(0, 1);
	d.addEdge(1, 2);
	EXPECT_TRUE(d.pathExists(0, 2));
	EXPECT_FALSE(d.pathExists(2, 0));

	GraphList lone(1);
	EXPECT_TRUE(lone.pathExists(0, 0));
}

// ---------------------------------------------------------------------------
// Q2 - Find the Town Judge
// ---------------------------------------------------------------------------

void test_Q2_TownJudge() {
	// people 1..3 -> vertices 0..2 ; 1 trusts 3, 2 trusts 3
	AdjMatrixGraph<int> a(3, true);
	a.addEdge(0, 2);
	a.addEdge(1, 2);
	EXPECT_EQ(a.findTownJudge() + 1, 3);

	// judge trusts somebody -> no judge
	AdjMatrixGraph<int> b(3, true);
	b.addEdge(0, 1);
	b.addEdge(1, 0);
	b.addEdge(1, 2);
	EXPECT_EQ(b.findTownJudge(), -1);

	// nobody trusted by everyone
	AdjMatrixGraph<int> c(3, true);
	c.addEdge(0, 2);
	EXPECT_EQ(c.findTownJudge(), -1);

	// single person
	AdjMatrixGraph<int> d(1, true);
	EXPECT_EQ(d.findTownJudge(), 0);

	// two people, one trusts the other
	AdjMatrixGraph<int> e(2, true);
	e.addEdge(0, 1);
	EXPECT_EQ(e.findTownJudge(), 1);

	// four people, judge is person 2 (vertex 1)
	AdjMatrixGraph<int> f(4, true);
	f.addEdge(0, 1);
	f.addEdge(2, 1);
	f.addEdge(3, 1);
	f.addEdge(0, 2);
	EXPECT_EQ(f.findTownJudge(), 1);
}

// ---------------------------------------------------------------------------
// Q3 - Monk and the Islands
// ---------------------------------------------------------------------------

void test_Q3_MonkIslands() {
	// islands 1..3, bridges 1-2 2-3 -> vertices 0..2
	GraphList a(3);
	a.addEdge(0, 1);
	a.addEdge(1, 2);
	EXPECT_EQ(a.shortestDistance(0, 2), 2);

	// islands 1..5, bridges 1-2 1-3 2-4 3-5
	GraphList b(5);
	b.addEdge(0, 1);
	b.addEdge(0, 2);
	b.addEdge(1, 3);
	b.addEdge(2, 4);
	EXPECT_EQ(b.shortestDistance(0, 4), 2);
	EXPECT_EQ(b.shortestDistance(3, 4), 4);
	EXPECT_EQ(b.shortestDistance(2, 2), 0);

	// a shortcut must be preferred
	GraphList c(5);
	c.addEdge(0, 1);
	c.addEdge(1, 2);
	c.addEdge(2, 3);
	c.addEdge(3, 4);
	c.addEdge(0, 4);
	EXPECT_EQ(c.shortestDistance(0, 4), 1);
	EXPECT_EQ(c.shortestDistance(1, 4), 2);

	// unreachable
	GraphList d(4);
	d.addEdge(0, 1);
	d.addEdge(2, 3);
	EXPECT_EQ(d.shortestDistance(0, 3), -1);
}

// ---------------------------------------------------------------------------
// Q4 - Flood Fill
// ---------------------------------------------------------------------------

void test_Q4_FloodFill() {
	int cells[9] = { 1, 1, 1,
					 1, 1, 0,
					 1, 0, 1 };
	GridGraph<int> g(cells, 3, 3);
	g.floodFill(1, 1, 2);
	int expected[9] = { 2, 2, 2,
						2, 2, 0,
						2, 0, 1 };
	for (int i = 0; i < 9; ++i) EXPECT_EQ(g.get(i / 3, i % 3), expected[i]);

	// same colour: nothing changes and no endless loop
	int same[4] = { 5, 5, 5, 5 };
	GridGraph<int> h(same, 2, 2);
	h.floodFill(0, 0, 5);
	for (int i = 0; i < 4; ++i) EXPECT_EQ(h.get(i / 2, i % 2), 5);

	// start on a single isolated cell
	int iso[6] = { 1, 0, 1,
				   0, 0, 0 };
	GridGraph<int> k(iso, 2, 3);
	k.floodFill(0, 2, 9);
	EXPECT_EQ(k.get(0, 2), 9);
	EXPECT_EQ(k.get(0, 0), 1);
	EXPECT_EQ(k.get(1, 1), 0);

	// non square, char grid
	char letters[6] = { 'a', 'a', 'b',
						'a', 'b', 'b' };
	GridGraph<char> c(letters, 2, 3);
	c.floodFill(0, 2, 'z');
	EXPECT_EQ(c.get(0, 2), 'z');
	EXPECT_EQ(c.get(1, 1), 'z');
	EXPECT_EQ(c.get(1, 2), 'z');
	EXPECT_EQ(c.get(0, 0), 'a');
	EXPECT_EQ(c.get(1, 0), 'a');
}

// ---------------------------------------------------------------------------
// Q5 - Number of Provinces
// ---------------------------------------------------------------------------

void test_Q5_Provinces() {
	int m1[3][3] = { { 1, 1, 0 }, { 1, 1, 0 }, { 0, 0, 1 } };
	AdjMatrixGraph<int> a(3);
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			if (m1[i][j] == 1) a.addEdge(i, j);
	EXPECT_EQ(a.countProvinces(), 2);

	int m2[3][3] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
	AdjMatrixGraph<int> b(3);
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			if (m2[i][j] == 1) b.addEdge(i, j);
	EXPECT_EQ(b.countProvinces(), 3);

	int m3[4][4] = { { 1, 1, 1, 0 }, { 1, 1, 0, 1 }, { 1, 0, 1, 0 }, { 0, 1, 0, 1 } };
	AdjMatrixGraph<int> c(4);
	for (int i = 0; i < 4; ++i)
		for (int j = 0; j < 4; ++j)
			if (m3[i][j] == 1) c.addEdge(i, j);
	EXPECT_EQ(c.countProvinces(), 1);

	AdjMatrixGraph<int> e(0);
	EXPECT_EQ(e.countProvinces(), 0);
}

// ---------------------------------------------------------------------------
// Q6 - Number of Islands
// ---------------------------------------------------------------------------

void test_Q6_Islands() {
	int cells[20] = { 1, 1, 0, 0, 0,
					  1, 1, 0, 1, 1,
					  0, 0, 0, 0, 1,
					  1, 0, 0, 1, 1 };
	GridGraph<int> g(cells, 4, 5);
	EXPECT_EQ(g.countIslands(1), 3);
	EXPECT_EQ(g.countIslands(1), 3);	// grid must not be modified
	EXPECT_EQ(g.get(0, 0), 1);

	int water[4] = { 0, 0, 0, 0 };
	GridGraph<int> w(water, 2, 2);
	EXPECT_EQ(w.countIslands(1), 0);

	int diag[4] = { 1, 0, 0, 1 };
	GridGraph<int> d(diag, 2, 2);
	EXPECT_EQ(d.countIslands(1), 2);

	char chars[6] = { '1', '0', '1',
					  '1', '0', '1' };
	GridGraph<char> c(chars, 2, 3);
	EXPECT_EQ(c.countIslands('1'), 2);
	EXPECT_EQ(c.countIslands('0'), 1);
}

// ---------------------------------------------------------------------------
// Q7 - Rotting Oranges
// ---------------------------------------------------------------------------

void test_Q7_RottingOranges() {
	int a[9] = { 2, 1, 1,
				 1, 1, 0,
				 0, 1, 1 };
	GridGraph<int> g1(a, 3, 3);
	EXPECT_EQ(g1.minutesToRot(), 4);

	int b[9] = { 2, 1, 1,
				 0, 1, 1,
				 1, 0, 1 };
	GridGraph<int> g2(b, 3, 3);
	EXPECT_EQ(g2.minutesToRot(), -1);

	int c[2] = { 0, 2 };
	GridGraph<int> g3(c, 1, 2);
	EXPECT_EQ(g3.minutesToRot(), 0);

	int d[3] = { 2, 1, 2 };
	GridGraph<int> g4(d, 1, 3);
	EXPECT_EQ(g4.minutesToRot(), 1);

	int e[2] = { 0, 0 };
	GridGraph<int> g5(e, 1, 2);
	EXPECT_EQ(g5.minutesToRot(), 0);

	int f[2] = { 1, 0 };
	GridGraph<int> g6(f, 1, 2);
	EXPECT_EQ(g6.minutesToRot(), -1);

	// two sources rot in parallel
	int h[7] = { 2, 1, 1, 1, 1, 1, 2 };
	GridGraph<int> g7(h, 1, 7);
	EXPECT_EQ(g7.minutesToRot(), 3);
}

// ---------------------------------------------------------------------------
// Q8 - Shortest Path in Binary Matrix
// ---------------------------------------------------------------------------

void test_Q8_BinaryMatrix() {
	int a[9] = { 0, 0, 0,
				 1, 1, 0,
				 1, 1, 0 };
	GridGraph<int> g1(a, 3, 3);
	EXPECT_EQ(g1.shortestClearPath(), 4);

	int b[4] = { 0, 1,
				 1, 0 };
	GridGraph<int> g2(b, 2, 2);
	EXPECT_EQ(g2.shortestClearPath(), 2);

	int c[9] = { 0, 0, 0,
				 1, 1, 0,
				 1, 1, 1 };
	GridGraph<int> g3(c, 3, 3);
	EXPECT_EQ(g3.shortestClearPath(), -1);

	int d[4] = { 1, 0,
				 0, 0 };
	GridGraph<int> g4(d, 2, 2);
	EXPECT_EQ(g4.shortestClearPath(), -1);

	int e[1] = { 0 };
	GridGraph<int> g5(e, 1, 1);
	EXPECT_EQ(g5.shortestClearPath(), 1);

	int f[1] = { 1 };
	GridGraph<int> g6(f, 1, 1);
	EXPECT_EQ(g6.shortestClearPath(), -1);

	int h[16] = { 0, 0, 0, 0,
				  1, 1, 1, 0,
				  0, 0, 0, 0,
				  0, 1, 1, 0 };
	GridGraph<int> g7(h, 4, 4);
	EXPECT_EQ(g7.shortestClearPath(), 6);
}

// ---------------------------------------------------------------------------
// Q9 - Clone Graph
// ---------------------------------------------------------------------------

void test_Q9_CloneGraph() {
	// square 1-2-3-4-1
	GraphNode<int>* n[4];
	for (int i = 0; i < 4; ++i) n[i] = new GraphNode<int>(i + 1);
	n[0]->addNeighbor(n[1]); n[0]->addNeighbor(n[3]);
	n[1]->addNeighbor(n[0]); n[1]->addNeighbor(n[2]);
	n[2]->addNeighbor(n[1]); n[2]->addNeighbor(n[3]);
	n[3]->addNeighbor(n[0]); n[3]->addNeighbor(n[2]);

	GraphNode<int>* copy = GraphCloner<int>::cloneGraph(n[0]);
	ASSERT_EQ(copy != nullptr, true);
	if (copy == nullptr) {
		for (int i = 0; i < 4; ++i) { delete[] n[i]->neighbors; delete n[i]; }
		return;
	}
	EXPECT_TRUE(copy != n[0]);
	EXPECT_EQ(copy->val, 1);
	ASSERT_EQ(copy->neighborCount, 2);
	GraphNode<int>* c2 = copy->neighbors[0];
	GraphNode<int>* c4 = copy->neighbors[1];
	EXPECT_EQ(c2->val, 2);
	EXPECT_EQ(c4->val, 4);
	EXPECT_TRUE(c2 != n[1]);
	EXPECT_TRUE(c4 != n[3]);
	ASSERT_EQ(c2->neighborCount, 2);
	ASSERT_EQ(c4->neighborCount, 2);
	// c2's neighbours are 1 and 3, c4's are 1 and 3 -> the copy of 3 is shared
	EXPECT_TRUE(c2->neighbors[0] == copy);
	EXPECT_TRUE(c4->neighbors[0] == copy);
	EXPECT_EQ(c2->neighbors[1]->val, 3);
	EXPECT_TRUE(c2->neighbors[1] == c4->neighbors[1]);
	EXPECT_TRUE(c2->neighbors[1] != n[2]);
	EXPECT_EQ(c2->neighbors[1]->neighborCount, 2);

	// the copy is independent of the original
	n[0]->val = 100;
	EXPECT_EQ(copy->val, 1);
	copy->val = 55;
	EXPECT_EQ(n[0]->val, 100);

	GraphCloner<int>::destroyGraph(copy);

	// original is untouched
	EXPECT_EQ(n[0]->neighborCount, 2);
	EXPECT_TRUE(n[0]->neighbors[0] == n[1]);
	GraphCloner<int>::destroyGraph(n[0]);

	// single node
	GraphNode<int>* solo = new GraphNode<int>(7);
	GraphNode<int>* soloCopy = GraphCloner<int>::cloneGraph(solo);
	if (soloCopy != nullptr) {
		EXPECT_TRUE(soloCopy != solo);
		EXPECT_EQ(soloCopy->val, 7);
		EXPECT_EQ(soloCopy->neighborCount, 0);
	}
	else {
		EXPECT_TRUE(soloCopy != nullptr);
	}
	GraphCloner<int>::destroyGraph(soloCopy);
	GraphCloner<int>::destroyGraph(solo);

	// null graph
	EXPECT_TRUE(GraphCloner<int>::cloneGraph(nullptr) == nullptr);
	GraphCloner<int>::destroyGraph(nullptr);
}

// ---------------------------------------------------------------------------
// Q10 - Social Networking Graph
// ---------------------------------------------------------------------------

void test_Q10_FriendsAtDistance() {
	// people 1..6 -> vertices 0..5 ; friendships 1-2 1-3 2-4 3-5 5-6
	GraphList g(6);
	g.addEdge(0, 1);
	g.addEdge(0, 2);
	g.addEdge(1, 3);
	g.addEdge(2, 4);
	g.addEdge(4, 5);

	int size = 0;
	int* r = g.friendsAtDistance(0, 2, size);
	ASSERT_EQ(size, 2);
	EXPECT_EQ(r[0], 3);
	EXPECT_EQ(r[1], 4);
	delete[] r;

	int size1 = 0;
	int* r1 = g.friendsAtDistance(0, 1, size1);
	ASSERT_EQ(size1, 2);
	EXPECT_EQ(r1[0], 1);
	EXPECT_EQ(r1[1], 2);
	delete[] r1;

	int size0 = 0;
	int* r0 = g.friendsAtDistance(0, 0, size0);
	ASSERT_EQ(size0, 1);
	EXPECT_EQ(r0[0], 0);
	delete[] r0;

	int size3 = 0;
	int* r3 = g.friendsAtDistance(0, 3, size3);
	ASSERT_EQ(size3, 1);
	EXPECT_EQ(r3[0], 5);
	delete[] r3;

	int size9 = -1;
	int* r9 = g.friendsAtDistance(0, 9, size9);
	EXPECT_EQ(size9, 0);
	delete[] r9;

	// results are sorted even when discovered out of order
	GraphList s(5);
	s.addEdge(0, 4);
	s.addEdge(0, 2);
	s.addEdge(0, 3);
	int sizeS = 0;
	int* rs = s.friendsAtDistance(0, 1, sizeS);
	ASSERT_EQ(sizeS, 3);
	EXPECT_EQ(rs[0], 2);
	EXPECT_EQ(rs[1], 3);
	EXPECT_EQ(rs[2], 4);
	delete[] rs;
}

// ---------------------------------------------------------------------------
// Q11 - Word Ladder
// ---------------------------------------------------------------------------

void test_Q11_WordLadder() {
	string dict1[6] = { "hot", "dot", "dog", "lot", "log", "cog" };
	EXPECT_EQ(WordLadder<string>::ladderLength("hit", "cog", dict1, 6), 5);

	string dict2[5] = { "hot", "dot", "dog", "lot", "log" };
	EXPECT_EQ(WordLadder<string>::ladderLength("hit", "cog", dict2, 5), 0);

	string dict3[2] = { "abc", "abd" };
	EXPECT_EQ(WordLadder<string>::ladderLength("abc", "abd", dict3, 2), 2);

	string dict4[4] = { "a", "b", "c", "d" };
	EXPECT_EQ(WordLadder<string>::ladderLength("a", "c", dict4, 4), 2);

	// a longer way exists and a shorter one too
	string dict5[7] = { "hot", "dot", "dog", "lot", "log", "cog", "hog" };
	EXPECT_EQ(WordLadder<string>::ladderLength("hit", "cog", dict5, 7), 4);

	// begin word equal to the dictionary words does not break anything
	string dict6[3] = { "abc", "abd", "acd" };
	EXPECT_EQ(WordLadder<string>::ladderLength("abc", "acd", dict6, 3), 3);
}

// ---------------------------------------------------------------------------
// Q12 - Shortest Path in a Grid with Obstacles Elimination
// ---------------------------------------------------------------------------

void test_Q12_ObstacleElimination() {
	int a[15] = { 0, 0, 0,
				  1, 1, 0,
				  0, 0, 0,
				  0, 1, 1,
				  0, 0, 0 };
	GridGraph<int> g1(a, 5, 3);
	EXPECT_EQ(g1.shortestPathWithRemovals(1), 6);
	EXPECT_EQ(g1.shortestPathWithRemovals(0), 10);

	int b[9] = { 0, 1, 1,
				 1, 1, 1,
				 1, 1, 0 };
	GridGraph<int> g2(b, 3, 3);
	EXPECT_EQ(g2.shortestPathWithRemovals(1), -1);
	EXPECT_EQ(g2.shortestPathWithRemovals(4), 4);

	int c[1] = { 0 };
	GridGraph<int> g3(c, 1, 1);
	EXPECT_EQ(g3.shortestPathWithRemovals(0), 0);

	int d[3] = { 0, 1, 0 };
	GridGraph<int> g4(d, 1, 3);
	EXPECT_EQ(g4.shortestPathWithRemovals(0), -1);
	EXPECT_EQ(g4.shortestPathWithRemovals(1), 2);

	// walking around is better than removing
	int e[9] = { 0, 1, 0,
				 0, 1, 0,
				 0, 0, 0 };
	GridGraph<int> g5(e, 3, 3);
	EXPECT_EQ(g5.shortestPathWithRemovals(1), 4);
	EXPECT_EQ(g5.shortestPathWithRemovals(0), 4);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Basics.AdjacencyMatrix", test_MatrixBasics },
		{ "Basics.AdjacencyList", test_ListBasics },
		{ "Basics.BFSOrder", test_BFS },
		{ "Basics.DFSOrder", test_DFS },
		{ "Basics.ComponentsAndTree", test_ComponentsAndTree },
		{ "Q1.PathExists", test_Q1_PathExists },
		{ "Q2.TownJudge", test_Q2_TownJudge },
		{ "Q3.MonkAndTheIslands", test_Q3_MonkIslands },
		{ "Q4.FloodFill", test_Q4_FloodFill },
		{ "Q5.NumberOfProvinces", test_Q5_Provinces },
		{ "Q6.NumberOfIslands", test_Q6_Islands },
		{ "Q7.RottingOranges", test_Q7_RottingOranges },
		{ "Q8.ShortestPathBinaryMatrix", test_Q8_BinaryMatrix },
		{ "Q9.CloneGraph", test_Q9_CloneGraph },
		{ "Q10.SocialNetworkDistanceK", test_Q10_FriendsAtDistance },
		{ "Q11.WordLadder", test_Q11_WordLadder },
		{ "Q12.ObstacleElimination", test_Q12_ObstacleElimination }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab15

inline int Test15_Graph() {
	return Lab15::RunTests();
}
