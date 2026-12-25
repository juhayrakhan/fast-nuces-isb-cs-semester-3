#pragma once

// NOTE: no includes are allowed here, so there is no <cmath> / <cstddef>.
// Use `int` for all dimensions and write helpers (abs, sqrt) yourself.

namespace Lab3 {

// ===========================================================================
// 1. 2D ARRAY FUNCTION TEMPLATES
// ===========================================================================

/*
 * Requirement: matchTables
 * Compare two tables of identical size `rows` x `cols` (5 x 5 in the game
 * "MATCH THE TABLES"; the sizes are deduced from the arrays).
 * Count the positions (i, j) where table1[i][j] == table2[i][j].
 * Return true if the number of matching positions is >= minMatches, else false.
 * minMatches defaults to 20 (out of 25 for the MATCH THE TABLES game).
 * The same function is used for the "MATCH THE BINGO CARD" game with
 * minMatches = 15. The tables are not modified.
 */
template <typename T, int rows = 5, int cols = 5>
bool matchTables(const T (&table1)[rows][cols], const T (&table2)[rows][cols], int minMatches = 20) {
	return 0;
}

/*
 * Requirement: calculateDeterminant
 * Return the determinant of the 3x3 matrix `matrix`.
 * det = a(ei - fh) - b(di - fg) + c(dh - eg) for [[a,b,c],[d,e,f],[g,h,i]].
 * Must work for int and double. The matrix is not modified.
 */
template <typename T>
T calculateDeterminant(T matrix[3][3]) {
	return T();
}

/*
 * Requirement: calculateEuclideanNorm
 * Return the Euclidean (L2) norm of the 2D array: the square root of the sum of
 * the squares of ALL elements. Example: [[3,4],[2,1]] -> sqrt(30) = 5.4772...
 * <cmath> is NOT available: implement your own square root (e.g. Newton's
 * method) accurate to at least 1e-6.
 */
template <typename T, int rows, int cols>
double calculateEuclideanNorm(const T (&array)[rows][cols]) {
	return 0;
}

/*
 * Requirement: calculateManhattanNorm
 * Return the Manhattan (L1) norm: the sum of the ABSOLUTE values of all
 * elements. Example: [[-3,4],[2,-1]] -> 10. Must work for int and double.
 */
template <typename T, int rows, int cols>
T calculateManhattanNorm(const T (&array)[rows][cols]) {
	return T();
}

/*
 * Requirement: spiralOrder
 * Traverse the matrix in spiral order (start at [0][0], go right along the top
 * row, down the last column, left along the bottom row, up the first column,
 * then continue inwards). Dynamically allocate and return a 1D array with
 * rows*cols elements and store that count in `size`.
 * Example: [[1,4,7,10],[2,5,8,11],[3,6,9,12]] -> {1,4,7,10,11,12,9,6,3,2,5,8}
 * Must work for single row, single column and non-square matrices; every
 * element appears exactly once.
 * (Caller frees the returned array with delete[].)
 */
template <typename T, int rows, int cols>
T* spiralOrder(const T (&matrix)[rows][cols], int& size) {
	return 0;
}

/*
 * Requirement: boundaryOrder
 * Traverse ONLY the outer boundary elements of the matrix in clockwise order
 * (top row left->right, right column top->bottom, bottom row right->left, left
 * column bottom->top) and return them in a new dynamically allocated 1D array.
 * Store the count in `size`. Every boundary element appears exactly once.
 * Example (3x4): [[1,2,3,4],[5,6,7,8],[9,10,11,12]]
 *           -> {1,2,3,4,8,12,11,10,9,5}   (size 10)
 * Single row: left->right. Single column: top->bottom.
 * (Caller frees the returned array with delete[].)
 */
template <typename T, int rows, int cols>
T* boundaryOrder(const T (&matrix)[rows][cols], int& size) {
	return 0;
}

/*
 * Requirement: rotateMatrix90DegreesClockwise
 * Rotate the square matrix 90 degrees clockwise IN PLACE (no second matrix).
 * [[3,4,2],[5,6,1],[7,8,9]] -> [[7,5,3],[8,6,4],[9,1,2]]
 */
template <typename T, int SIZE>
void rotateMatrix90DegreesClockwise(T (&matrix)[SIZE][SIZE]) {
}

/*
 * Requirement: flipMatrixHorizontally
 * Mirror the matrix left-to-right IN PLACE (reverse every row) without
 * allocating another array.
 * [[1,2,3],[4,5,6],[7,8,9]] -> [[3,2,1],[6,5,4],[9,8,7]]
 * Must work for non-square matrices.
 */
template <typename T, int rows, int cols>
void flipMatrixHorizontally(T (&matrix)[rows][cols]) {
}

/*
 * Requirement: calculateTrace
 * Return the trace of a 3x3 matrix: the sum of the main diagonal (a + e + i).
 */
template <typename T>
T calculateTrace(const T matrix[3][3]) {
	return T();
}

/*
 * Requirement: calculateAntiDiagonalProduct
 * Return the product of the anti-diagonal elements of a 3x3 matrix (c * e * g
 * for [[a,b,c],[d,e,f],[g,h,i]]).
 */
template <typename T>
T calculateAntiDiagonalProduct(const T matrix[3][3]) {
	return T();
}

/*
 * Requirement: computeCGPAsAndFindLowest
 * gpaArray holds the semester GPAs of `numStudents` students (one row per
 * student, numSemesters columns). The CGPA of a student is the average of that
 * student's semester GPAs. Return the LOWEST CGPA among all students.
 */
template <typename T, int numSemesters>
T computeCGPAsAndFindLowest(const T gpaArray[][numSemesters], int numStudents) {
	return T();
}

/*
 * Requirement: computePercentagesAndFindHighest
 * marksArray holds the marks (each subject is out of 100) of `numStudents`
 * students, numSubjects columns each. The percentage of a student is
 * (sum of marks) / (numSubjects * 100) * 100.
 * - Store every student's percentage in percentages[0 .. numStudents-1].
 * - Set topStudent to the index of the student with the highest percentage
 *   (the lowest index wins a tie).
 * - Return that highest percentage.
 */
template <typename T, int numSubjects>
double computePercentagesAndFindHighest(const T marksArray[][numSubjects], int numStudents,
										double percentages[], int& topStudent) {
	return 0;
}

/*
 * Requirement: computeStatistics (players x matches table, e.g. cricket runs or
 * football goals: 12 players x 10 matches)
 * For each player p in [0, numPlayers): totalRuns[p] = sum of that row and
 * avgRuns[p] = totalRuns[p] / numMatches (as double).
 */
template <typename T, int numMatches>
void computeStatistics(const T runs[][numMatches], int numPlayers, T totalRuns[], double avgRuns[]) {
}

/*
 * Requirement: sortPlayersByTotalRuns
 * Fill playerIndices[0 .. numPlayers-1] with the player indices (0-based) sorted
 * by totalRuns in DESCENDING order. Players with equal totals keep ascending
 * index order. totalRuns itself must NOT be modified.
 * Example: totals {10, 30, 20, 30} -> indices {1, 3, 2, 0}
 */
template <typename T>
void sortPlayersByTotalRuns(const T totalRuns[], int playerIndices[], int numPlayers) {
}

/*
 * Requirement: selectTopPlayers
 * Given playerIndices already sorted best-first, copy the first
 * min(topN, numPlayers) indices into topIndices[] and return how many were
 * copied. (Used to pick the top 10 players / strikers.)
 */
template <typename T>
int selectTopPlayers(const T totalRuns[], const int playerIndices[], int numPlayers,
					 int topN, int topIndices[]) {
	return 0;
}


// ===========================================================================
// 2. CLASS TEMPLATES
// ===========================================================================

/*
 * Requirement: ClassRecords<T, QUIZZES, MAXSTUDENTS> (Template class)
 * Keeps scores of up to MAXSTUDENTS students (default 10) in QUIZZES quizzes
 * (default 3) and computes statistics. Quiz numbers are 1-based, students are
 * addressed by their insertion index (0-based). On ties the FIRST student /
 * FIRST quiz wins. Also usable for the salesperson/quarter variant
 * (employee id = roll number, quarter = quiz).
 * - addStudent(int rollNo, const T scores[QUIZZES]): stores the record, returns
 *   true. Returns false (and stores nothing) if the class is full.
 * - getCount(): number of students stored.
 * - getRollNo(s): roll number of student s.
 * - quizHigh(q) / quizHighRoll(q): highest score in quiz q and roll no. owning it.
 * - quizLow(q) / quizLowRoll(q): lowest score in quiz q and its roll no.
 * - quizAverage(q): average (double) of quiz q over all students.
 * - overallAverage(): average (double) of ALL scores of all quizzes.
 * - highestQuizAverage() / highestQuizAverageNo(): highest quiz average and
 *   its quiz number. lowestQuizAverage() / lowestQuizAverageNo(): same for lowest.
 * - studentHigh(s) / studentHighQuiz(s): highest score of student s and quiz no.
 * - studentLow(s) / studentLowQuiz(s): lowest score of student s and quiz no.
 */
template <typename T = int, int QUIZZES = 3, int MAXSTUDENTS = 10>
class ClassRecords {
private:
	int rollNos[MAXSTUDENTS];
	T scores[MAXSTUDENTS][QUIZZES];
	int count;

public:
	ClassRecords() {}

	bool addStudent(int rollNo, const T s[QUIZZES]) {
		return 0;
	}

	int getCount() const {
		return 0;
	}

	int getRollNo(int s) const {
		return 0;
	}

	T quizHigh(int q) const {
		return T();
	}

	int quizHighRoll(int q) const {
		return 0;
	}

	T quizLow(int q) const {
		return T();
	}

	int quizLowRoll(int q) const {
		return 0;
	}

	double quizAverage(int q) const {
		return 0;
	}

	double overallAverage() const {
		return 0;
	}

	double highestQuizAverage() const {
		return 0;
	}

	int highestQuizAverageNo() const {
		return 0;
	}

	double lowestQuizAverage() const {
		return 0;
	}

	int lowestQuizAverageNo() const {
		return 0;
	}

	T studentHigh(int s) const {
		return T();
	}

	int studentHighQuiz(int s) const {
		return 0;
	}

	T studentLow(int s) const {
		return T();
	}

	int studentLowQuiz(int s) const {
		return 0;
	}
};

} // namespace Lab3
