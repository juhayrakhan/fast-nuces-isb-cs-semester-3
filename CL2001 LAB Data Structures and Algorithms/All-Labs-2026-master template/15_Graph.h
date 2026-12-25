#pragma once

// ===========================================================================
// LAB 15 - GRAPHS (Adjacency Matrix, Adjacency List, BFS, DFS)
// ---------------------------------------------------------------------------
// General rules for this lab:
//  - Vertices are always numbered 0 .. n-1 (0-based). If a problem statement
//    talks about people/islands 1..n, vertex i stands for label i+1.
//  - "Undirected" edge u-v means BOTH u->v and v->u are stored.
//  - Anything returned as a raw pointer is allocated with new[] and the
//    CALLER frees it with delete[] (unless stated otherwise).
//  - You write your own containers (no includes are allowed): use plain
//    arrays / linked nodes / your own queue and stack.
// ===========================================================================

namespace Lab15 {

// ===========================================================================
// 1. GRAPH REPRESENTATION - ADJACENCY MATRIX
// ===========================================================================

/*
 * Requirement: AdjMatrixGraph<T> (Template class)
 * Graph stored as a V x V matrix of T (T is int, 0 = no edge, non-zero = edge;
 * the cell holds the edge weight, 1 for unweighted edges).
 * - Constructor(int n, bool isDirected = false): allocates an n x n matrix
 *   filled with 0 (dynamic memory). The destructor frees it.
 * - addEdge(int u, int v, T w = 1): sets matrix[u][v] = w. If the graph is NOT
 *   directed it also sets matrix[v][u] = w. Out of range vertices are ignored.
 * - hasEdge(u, v): true if matrix[u][v] != 0 (false for out of range vertices).
 * - degree(u): number of non-zero cells in ROW u (use for undirected graphs).
 * - outDegree(u): number of non-zero cells in ROW u.
 * - inDegree(u): number of non-zero cells in COLUMN u.
 * - countEdges(): undirected graph -> count non-zero cells with column >= row
 *   (upper half incl. diagonal). Directed graph -> count ALL non-zero cells.
 * - Q2 (Find the Town Judge) findTownJudge(): the graph is DIRECTED, edge a->b
 *   means "a trusts b". The judge trusts nobody (out-degree 0) and is trusted
 *   by every other person (in-degree n-1). Return the VERTEX INDEX of the judge
 *   or -1 if there is no judge. (n == 1 with no edges: vertex 0 is the judge.)
 * - Q5 (Number of Provinces) countProvinces(): the matrix is an adjacency
 *   matrix of cities (symmetric). Count groups of directly/indirectly
 *   connected cities by running DFS from every unvisited city on the matrix.
 *   Do NOT convert it to a list. An empty graph (n == 0) has 0 provinces.
 */
template <typename T>
class AdjMatrixGraph {
private:
	T** matrix;
	int V;
	bool directed;

public:
	AdjMatrixGraph(int n, bool isDirected = false) {
	}

	~AdjMatrixGraph() {
	}

	void addEdge(int u, int v, T w = 1) {
	}

	bool hasEdge(int u, int v) const {
		return 0;
	}

	int degree(int u) const {
		return 0;
	}

	int outDegree(int u) const {
		return 0;
	}

	int inDegree(int u) const {
		return 0;
	}

	int countEdges() const {
		return 0;
	}

	int findTownJudge() const {
		return 0;
	}

	int countProvinces() const {
		return 0;
	}
};


// ===========================================================================
// 2. GRAPH REPRESENTATION - ADJACENCY LIST, BFS AND DFS
// ===========================================================================

/*
 * Requirement: GraphList (class, adjacency list = array of linked lists)
 * Each vertex u owns a singly linked list of its neighbours. A new neighbour is
 * appended at the END of the list, so neighbours are kept in insertion order.
 * Design your own node struct inside the class.
 * - Constructor(int n, bool isDirected = false): n vertices, no edges.
 *   The destructor frees every list node and the array of heads.
 * - addEdge(u, v): appends v to list of u; if undirected also appends u to
 *   the list of v. Out of range vertices are ignored.
 * - hasEdge(u, v): true if v is in the list of u.
 * - degree(u): number of nodes in the list of u.
 * - countEdges(): undirected -> (sum of all degrees) / 2,
 *   directed -> sum of all list sizes.
 *
 * Basic traversals (neighbours are visited in list order):
 * - bfsOrder(start, resultSize): BFS from `start` using a queue; mark a vertex
 *   visited when it is ADDED to the queue. Return a new array holding the
 *   vertices in the order they were visited (only vertices reachable from
 *   `start`) and set resultSize to its length.
 *   Example (edges 0-1 0-2 0-3 1-2 2-4): BFS(0) = 0 1 2 3 4.
 * - dfsOrder(start, resultSize): DFS from `start` (recursion or your own
 *   stack): visit a vertex, then fully explore its first unvisited neighbour
 *   before the next one. Return the visit order like bfsOrder.
 *   Example (same graph): DFS(0) = 0 1 2 4 3.
 * - countComponents(): number of connected components (run DFS/BFS from each
 *   unvisited vertex; treat the graph as undirected). 0 vertices -> 0.
 * - isTree(): true if the graph is connected AND has exactly V-1 edges.
 *
 * Requirement: Q1 pathExists (Find if Path Exists in Graph)
 * - pathExists(src, dest): true if at least one path exists from src to dest
 *   (use one BFS or DFS starting at src). Must handle disconnected graphs and
 *   src == dest (true).
 *
 * Requirement: Q3 shortestDistance (Monk and the Islands)
 * - shortestDistance(src, dest): the minimum number of EDGES on a path from
 *   src to dest, using BFS with a distance array. Return -1 if dest cannot be
 *   reached. shortestDistance(x, x) is 0.
 *
 * Requirement: Q10 friendsAtDistance (Social Networking Graph)
 * - friendsAtDistance(start, k, resultSize): BFS from `start` with a distance
 *   array. Return a new array with the vertices whose shortest distance from
 *   `start` is EXACTLY k, sorted in increasing order, and set resultSize to
 *   its length. `start` itself is included only when k == 0. If nobody is at
 *   distance k, resultSize is 0 (the returned pointer may be nullptr or an
 *   empty array; the caller still calls delete[] on it).
 */
class GraphList {
private:
	int V;
	bool directed;

public:
	GraphList(int n, bool isDirected = false) {
	}

	~GraphList() {
	}

	void addEdge(int u, int v) {
	}

	bool hasEdge(int u, int v) const {
		return 0;
	}

	int degree(int u) const {
		return 0;
	}

	int countEdges() const {
		return 0;
	}

	int* bfsOrder(int start, int& resultSize) const {
		return 0;
	}

	int* dfsOrder(int start, int& resultSize) const {
		return 0;
	}

	int countComponents() const {
		return 0;
	}

	bool isTree() const {
		return 0;
	}

	bool pathExists(int src, int dest) const {
		return 0;
	}

	int shortestDistance(int src, int dest) const {
		return 0;
	}

	int* friendsAtDistance(int start, int k, int& resultSize) const {
		return 0;
	}
};


// ===========================================================================
// 3. GRIDS AS GRAPHS
// ===========================================================================

/*
 * Requirement: GridGraph<T> (Template class)
 * A rows x cols grid of T values where every cell is a vertex joined to its
 * up / down / left / right neighbours (never leave the grid).
 * - Constructor(const T* cells, int r, int c): `cells` is the grid in ROW-MAJOR
 *   order (cells[i * c + j] is row i, column j). Copy it into dynamic memory
 *   owned by the object. The destructor frees it.
 * - get(i, j): returns the value stored at row i, column j.
 *
 * Q4 floodFill(sr, sc, newColor) (Flood Fill)
 *   Change cell (sr, sc) and every 4-directionally connected cell that has the
 *   SAME original value to newColor. The grid stored inside the object is
 *   modified (read it back with get). If newColor equals the original colour
 *   nothing changes (and the algorithm must not loop forever). Invalid start
 *   cells are ignored.
 *
 * Q6 countIslands(land) (Number of Islands)
 *   Count groups of 4-directionally adjacent cells equal to `land`. The grid
 *   itself must NOT be modified (use a separate visited array).
 *
 * Q7 minutesToRot() (Rotting Oranges, T = int)
 *   0 = empty, 1 = fresh orange, 2 = rotten orange. Every minute each rotten
 *   orange rots its 4-directional fresh neighbours. Return the minimum number
 *   of minutes until no fresh orange remains (multi-source BFS: all rotten
 *   oranges start in the queue, one BFS level = one minute). Return 0 if there
 *   is no fresh orange at the start and -1 if some fresh orange can never rot.
 *   The grid stored in the object does not have to be preserved.
 *
 * Q8 shortestClearPath() (Shortest Path in Binary Matrix, T = int, rows == cols)
 *   0 = open cell, 1 = blocked. Move in ALL EIGHT directions (diagonals count).
 *   Return the number of CELLS on the shortest path from the top-left to the
 *   bottom-right cell (both included), or -1 if the start or end is blocked or
 *   no path exists. A 1x1 grid with 0 returns 1.
 *
 * Q12 shortestPathWithRemovals(k) (Shortest Path in a Grid with Obstacles
 *   Elimination, T = int)
 *   0 = empty, 1 = obstacle. Moves: up, down, left, right (1 step each). You
 *   may walk through at most k obstacles (each obstacle entered costs one of
 *   your k removals). Return the minimum number of STEPS from the top-left to
 *   the bottom-right cell, or -1 if impossible. A 1x1 grid returns 0.
 *   Hint: BFS over states (row, col, removals left) with a visited array per
 *   state; a plain visited[row][col] is not enough because reaching a cell with
 *   more removals left is better than reaching it with fewer.
 */
template <typename T>
class GridGraph {
private:
	T* grid;
	int rows;
	int cols;

public:
	GridGraph(const T* cells, int r, int c) {
	}

	~GridGraph() {
	}

	T get(int i, int j) const {
		return T();
	}

	void floodFill(int sr, int sc, T newColor) {
	}

	int countIslands(T land) const {
		return 0;
	}

	int minutesToRot() {
		return 0;
	}

	int shortestClearPath() const {
		return 0;
	}

	int shortestPathWithRemovals(int k) const {
		return 0;
	}
};


// ===========================================================================
// 4. CLONE GRAPH
// ===========================================================================

/*
 * Requirement: GraphNode<T> (Template struct) - PROVIDED, do not change
 * A node of a connected undirected graph: a value, and a dynamic array of
 * pointers to its neighbours.
 */
template <typename T>
struct GraphNode {
	T val;
	GraphNode<T>** neighbors;
	int neighborCount;

	GraphNode(T v) : val(v), neighbors(0), neighborCount(0) {
	}

	// appends n to the neighbours array (grows the array by one)
	void addNeighbor(GraphNode<T>* n) {
		GraphNode<T>** bigger = new GraphNode<T>*[neighborCount + 1];
		for (int i = 0; i < neighborCount; ++i) bigger[i] = neighbors[i];
		bigger[neighborCount] = n;
		delete[] neighbors;
		neighbors = bigger;
		++neighborCount;
	}
};

/*
 * Requirement: GraphCloner<T> (Template class with static functions)
 * Q9 cloneGraph (Clone Graph)
 * - cloneGraph(start): `start` is a node of a connected undirected graph. Return
 *   a deep copy: a pointer to the NEW node that corresponds to `start`. Every
 *   original node must be copied EXACTLY once (new object, same val, neighbours
 *   in the same order, pointing to the new nodes), so cycles and repeated
 *   neighbours are handled. Use BFS (or DFS) with a table that maps original ->
 *   copy. Return nullptr if start is nullptr. The original graph must not be
 *   modified. You may assume the graph has at most 100 nodes and that the
 *   values (T = int) are unique and in the range 1..100.
 * - destroyGraph(start): deletes every node reachable from `start` (and every
 *   node's neighbors array) exactly once. Used to free a graph (original or
 *   clone). nullptr is allowed. Afterwards nothing may be used.
 */
template <typename T>
class GraphCloner {
public:
	static GraphNode<T>* cloneGraph(GraphNode<T>* start) {
		return 0;
	}

	static void destroyGraph(GraphNode<T>* start) {
	}
};


// ===========================================================================
// 5. WORD LADDER (BFS ON AN IMPLICIT GRAPH)
// ===========================================================================

/*
 * Requirement: WordLadder<S> (Template class with a static function)
 * Q11 ladderLength (Word Ladder). S is a string type (std::string): it
 * supports size(), operator[] and operator==.
 * - ladderLength(begin, end, dict, dictSize): every word is a vertex and two
 *   words are connected when they differ in exactly ONE position (all words
 *   have the same length). Return the number of words in the shortest
 *   transformation sequence begin -> ... -> end (begin and end counted), where
 *   every word after `begin` must exist in dict[0..dictSize-1]. `begin` need
 *   not be in the dictionary. Return 0 if `end` is not in the dictionary or no
 *   sequence exists. Use BFS and never process the same word twice.
 */
template <typename S>
class WordLadder {
public:
	static int ladderLength(const S& begin, const S& end, const S dict[], int dictSize) {
		return 0;
	}
};

} // namespace Lab15
