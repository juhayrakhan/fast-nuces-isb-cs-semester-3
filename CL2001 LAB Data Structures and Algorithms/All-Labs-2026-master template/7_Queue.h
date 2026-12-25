#pragma once
#include <string>

namespace Lab7 {

// ===========================================================================
// 1. GENERIC QUEUE (LINKED LIST BASED)
// ===========================================================================

/*
 * Requirement: Node<T> (Template class)
 * A single node of a linked queue.
 * - data: the stored value of type T.
 * - next: pointer to the next node (nullptr for the last node).
 * - Constructor Node(T d): stores `d` in data and sets next to nullptr.
 */
template <typename T>
class Node {
public:
	T data;
	Node<T>* next;

	Node(T d) {
	}
};

/*
 * Requirement: Queue<T> (Template class)
 * Linked-list based FIFO queue. Keeps a `front` pointer (oldest element) and a
 * `rear` pointer (newest element), plus any other members you need.
 * - Constructor: creates an empty queue.
 * - Destructor: frees every remaining node.
 * - enqueue(T item): adds `item` at the back of the queue.
 * - dequeue(): removes and returns the item at the front.
 *   If the queue is empty, return T() and leave the queue unchanged.
 * - peek(): returns the front item WITHOUT removing it.
 *   If the queue is empty, return T().
 * - is_empty(): true if the queue holds no elements, false otherwise.
 * - size(): number of elements currently in the queue.
 * - clear(): removes (and frees) all elements; the queue becomes empty and
 *   must still be usable afterwards.
 * - isPalindrome(std::string str): static member, must be implemented using
 *   RECURSION. Returns true if `str` reads the same forwards and backwards
 *   (case-sensitive, every character counts). Empty and 1-char strings are
 *   palindromes.
 *   e.g. Queue<int>::isPalindrome("madam") -> true, ("queue") -> false.
 */
template <typename T>
class Queue {
private:
	Node<T>* front;
	Node<T>* rear;
	int count;

public:
	Queue() {
	}

	~Queue() {
	}

	void enqueue(T item) {
	}

	T dequeue() {
		return T();
	}

	T peek() const {
		return T();
	}

	bool is_empty() const {
		return 0;
	}

	int size() const {
		return 0;
	}

	void clear() {
	}

	static bool isPalindrome(std::string str) {
		return 0;
	}
};


// ===========================================================================
// 2. CIRCULAR QUEUE (FIXED-SIZE ARRAY)
// ===========================================================================

/*
 * Requirement: CircularQueue<T> (Template class)
 * Fixed-capacity queue backed by a plain dynamically allocated array of size
 * `capacity` (no container classes). `front` and `rear` are array indices that
 * advance with (index + 1) % capacity, so freed slots are reused. A running
 * element count tells "full" from "empty".
 * - Constructor(int capacity): allocates the array, queue starts empty.
 * - Destructor: frees the array.
 * - insert(T value): if the queue is not full, adds `value` at the rear and
 *   returns true. If full, changes nothing and returns false.
 * - remove(): removes and returns the front element. If empty, returns T()
 *   and changes nothing.
 * - peek(): returns the front element without removing it (T() if empty).
 * - isEmpty() / isFull(): state checks.
 * - size(): number of stored elements.
 * - getCapacity(): the fixed capacity.
 * - at(int i): the i-th element counted from the front (0 = front). Returns
 *   T() if i is outside [0, size()).
 */
template <typename T>
class CircularQueue {
private:
	T* arr;
	int capacity;
	int front;
	int rear;
	int count;

public:
	CircularQueue(int cap) {
	}

	~CircularQueue() {
	}

	bool insert(T value) {
		return 0;
	}

	T remove() {
		return T();
	}

	T peek() const {
		return T();
	}

	bool isEmpty() const {
		return 0;
	}

	bool isFull() const {
		return 0;
	}

	int size() const {
		return 0;
	}

	int getCapacity() const {
		return 0;
	}

	T at(int i) const {
		return T();
	}
};


// ===========================================================================
// 3. ROUND ROBIN CPU SCHEDULER (SIMPLE QUEUE)
// ===========================================================================

/*
 * Requirement: ScheduleEvent<T> (plain data struct, already complete)
 * One line of the schedule trace:
 *   "Task <taskId> -> ran for <ran> -> remaining <remaining> -> re-queued/completed"
 * - taskId: 1-based index of the task in the input array.
 * - ran: time actually used in this slice = min(quantum, remaining time BEFORE the slice).
 * - remaining: remaining time AFTER the slice = (remaining BEFORE) - quantum.
 *   NOTE: this may be negative (e.g. -10) exactly as in the lab example.
 * - completed: true if remaining <= 0 (task is NOT re-queued), false if re-queued.
 */
template <typename T>
struct ScheduleEvent {
	int taskId;
	T ran;
	T remaining;
	bool completed;
};

/*
 * Requirement: RoundRobinScheduler<T>::run
 * Simulate round robin with a simple queue. All tasks (ids 1..n, execution
 * times tasks[0..n-1]) start in the queue in order. Repeat: dequeue the front
 * task, run it for one quantum, record a ScheduleEvent; if remaining > 0
 * enqueue it again at the rear, otherwise it is finished. Stop when the queue
 * is empty.
 * Return a dynamically allocated array of ALL events in the order they
 * happened and set `eventCount` to its length. If n == 0 set eventCount to 0
 * (the returned pointer may be nullptr).
 * Example: tasks = {50, 30, 80, 100}, quantum = 30 produces 10 events, the
 * first five being (1,30,20,false) (2,30,0,true) (3,30,50,false)
 * (4,30,70,false) (1,20,-10,true).
 * (Caller frees the returned array with delete[].)
 */
template <typename T>
class RoundRobinScheduler {
public:
	ScheduleEvent<T>* run(const T tasks[], int n, T quantum, int& eventCount) {
		return 0;
	}
};


// ===========================================================================
// 4. TICKET COUNTER SIMULATION (SIMPLE QUEUE, FIRST-COME FIRST-SERVED)
// ===========================================================================

/*
 * Requirement: CustomerResult<T> (plain data struct, already complete)
 * - customer: 1-based customer number (input order).
 * - waiting: (time service started) - (arrival time).
 * - completion: time at which the customer's service finished.
 */
template <typename T>
struct CustomerResult {
	int customer;
	T waiting;
	T completion;
};

/*
 * Requirement: TicketCounter<T>::simulate
 * A single counter serves customers strictly in arrival order (input is
 * already sorted by arrival time). Customer i arrives at arrival[i] and needs
 * service[i] time units. Use a simple queue. The counter starts serving a
 * customer at max(counterFreeTime, arrivalTime): if the counter is idle when
 * the customer arrives, service starts at the arrival time (waiting = 0).
 * Return a new array of n results (index i = customer i+1) and (caller frees
 * with delete[]). n == 0 may return nullptr.
 * Example: arrival {0,2,4}, service {5,3,2} ->
 *   (1, wait 0, done 5) (2, wait 3, done 8) (3, wait 4, done 10).
 */
template <typename T>
class TicketCounter {
public:
	CustomerResult<T>* simulate(const T arrival[], const T service[], int n) {
		return 0;
	}
};


// ===========================================================================
// 5. MULTI-LEVEL PRIORITY SCHEDULER (THREE SIMPLE QUEUES)
// ===========================================================================

/*
 * Requirement: PriorityEvent<T> (plain data struct, already complete)
 * One "slice" of the schedule:
 * - id: process id given to addProcess.
 * - priority: the queue level (0, 1 or 2) the process was served FROM.
 * - remaining: remaining burst AFTER this slice = (before) - quantum (may be negative).
 * - completed: true if remaining <= 0 after this slice.
 * - promoted: true if, after this slice, the process was not finished and was
 *   moved to the next higher-priority queue (priority - 1).
 */
template <typename T>
struct PriorityEvent {
	int id;
	int priority;
	T remaining;
	bool completed;
	bool promoted;
};

/*
 * Requirement: PriorityScheduler<T>
 * Keeps three simple queues, level 0 (high), 1 (medium), 2 (low).
 * - Constructor(T quantum): every slice runs for `quantum` units (the lab uses 10).
 * - addProcess(int id, int priority, T burst): appends the process to the
 *   rear of queue `priority` (0..2) with an execution count of 0.
 * - run(int& eventCount): runs ALL added processes to completion and returns a
 *   dynamically allocated array of every PriorityEvent in order, setting
 *   `eventCount` to its length (0 / nullptr if nothing was added).
 *   (Caller frees the array with delete[].)
 * Rules:
 *   - Before every slice pick the front process of the highest-priority
 *     non-empty queue (0 first, then 1, then 2).
 *   - Serving = dequeue it, remaining -= quantum, executionCount++.
 *   - remaining <= 0  -> completed.
 *   - else if executionCount == 3 and priority > 0 -> promoted: enqueue at the
 *     rear of queue (priority - 1) with executionCount reset to 0.
 *   - else -> enqueue at the rear of its CURRENT queue (a process in queue 0
 *     simply keeps going round; no promotion exists above level 0).
 * Example (quantum 10): P1(id1,prio0,25) P2(id2,prio1,15) P3(id3,prio2,35)
 * gives 9 events: P1 15, P1 5, P1 -5 done, P2 5, P2 -5 done, P3(prio2) 25,
 * P3 15, P3 5 promoted, P3(prio1) -5 done.
 */
template <typename T>
class PriorityScheduler {
public:
	PriorityScheduler(T quantum) {
	}

	void addProcess(int id, int priority, T burst) {
	}

	PriorityEvent<T>* run(int& eventCount) {
		return 0;
	}
};


// ===========================================================================
// 6. VALIDATE A SEQUENCE OF CIRCULAR QUEUE OPERATIONS
// ===========================================================================

/*
 * Requirement: CircularQueueValidator<T>
 * Simulate a sequence of operations on an initially empty circular queue of
 * the given capacity (use your CircularQueue<T> from section 2).
 * Operation i is described by opType[i] ('E' = enqueue values[i], 'D' =
 * dequeue; values[i] is ignored for 'D').
 * - Constructor(int capacity).
 * - validate(const char opType[], const T values[], int n): simulate the
 *   operations in order and STOP at the first invalid one (enqueue while
 *   full, or dequeue while empty). Returns the 1-based step number of the
 *   first invalid operation, or 0 if every operation succeeded.
 *   (Each call starts from a fresh, empty queue.)
 * - isValid(): true if the last validate() call returned 0.
 * - failedOnEnqueue(): true if the invalid op was an enqueue on a full queue,
 *   false if it was a dequeue on an empty queue (false when valid).
 * - getContentsSize() / getContentAt(i): the queue contents (front first)
 *   immediately BEFORE the invalid operation (for a valid sequence: the final
 *   contents). getContentAt returns T() for an out-of-range i.
 * Example: capacity 3, {E5, E8, D, E1, E9, E2, E4} -> returns 6,
 * failedOnEnqueue() == true, contents = 8 1 9.
 */
template <typename T>
class CircularQueueValidator {
public:
	CircularQueueValidator(int capacity) {
	}

	int validate(const char opType[], const T values[], int n) {
		return 0;
	}

	bool isValid() const {
		return 0;
	}

	bool failedOnEnqueue() const {
		return 0;
	}

	int getContentsSize() const {
		return 0;
	}

	T getContentAt(int i) const {
		return T();
	}
};


// ===========================================================================
// 7. FIFO PAGE REPLACEMENT SIMULATOR (CIRCULAR QUEUE)
// ===========================================================================

/*
 * Requirement: FIFOPageCache<T>
 * FIFO page replacement using your CircularQueue<T>: the queue holds the
 * pages currently cached, oldest first, so the front is the next one evicted.
 * - Constructor(int capacity): empty cache, 0 hits, 0 faults.
 * - request(T page): process one page request.
 *     * page already cached -> HIT: hits++, cache unchanged, return true.
 *     * not cached, cache has room -> FAULT: faults++, insert at rear.
 *     * not cached, cache full -> FAULT: faults++, evict the front page,
 *       insert the new page at the rear.
 *   Returns true for a hit, false for a fault.
 * - lastEvicted(): true if the most recent request evicted a page.
 * - getEvictedPage(): the page evicted by the most recent request (T() if
 *   that request did not evict anything).
 * - getHits() / getFaults(): totals so far.
 * - cacheSize() / cacheAt(i): current cache contents, oldest first.
 *   cacheAt returns T() for an out-of-range i.
 * Example: capacity 3, requests 1 2 3 2 4 1 5 -> faults on all but the 4th
 * request (hit); evictions 1, 2, 3; final cache 4 1 5; 1 hit, 6 faults.
 */
template <typename T>
class FIFOPageCache {
public:
	FIFOPageCache(int capacity) {
	}

	bool request(T page) {
		return 0;
	}

	bool lastEvicted() const {
		return 0;
	}

	T getEvictedPage() const {
		return T();
	}

	int getHits() const {
		return 0;
	}

	int getFaults() const {
		return 0;
	}

	int cacheSize() const {
		return 0;
	}

	T cacheAt(int i) const {
		return T();
	}
};


// ===========================================================================
// 8. REVERSE A QUEUE USING RECURSION
// ===========================================================================

/*
 * Requirement: QueueUtils<T>::reverse
 * Reverse the Queue<T> (section 1) `q` in place using RECURSION ONLY: no
 * stack, array or second queue. Only q.dequeue(), q.enqueue(), q.is_empty()
 * etc. may be used; the call stack is the only extra memory.
 *   - Base case: empty queue -> return.
 *   - Recursive case: dequeue the front, reverse the rest, enqueue the
 *     removed element at the rear.
 * Example: 10 20 30 40 (front to rear) becomes 40 30 20 10.
 */
template <typename T>
class QueueUtils {
public:
	static void reverse(Queue<T>& q) {
	}
};

} // namespace Lab7
