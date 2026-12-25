#pragma once
#include "mytest.h"
#include "../7_Queue.h"

namespace Lab7 {

// ---------------------------------------------------------------------------
// Q1. Generic Queue
// ---------------------------------------------------------------------------
void test_QueueBasics() {
	Queue<int> q;
	EXPECT_TRUE(q.is_empty());
	EXPECT_EQ(q.size(), 0);
	q.enqueue(10);
	q.enqueue(20);
	q.enqueue(30);
	EXPECT_FALSE(q.is_empty());
	EXPECT_EQ(q.size(), 3);
	EXPECT_EQ(q.peek(), 10);
	EXPECT_EQ(q.dequeue(), 10);
	EXPECT_EQ(q.size(), 2);
	EXPECT_EQ(q.peek(), 20);
	EXPECT_EQ(q.dequeue(), 20);
	EXPECT_EQ(q.dequeue(), 30);
	EXPECT_TRUE(q.is_empty());
	EXPECT_EQ(q.size(), 0);
}

void test_QueueEmptyAndReuse() {
	Queue<int> q;
	EXPECT_EQ(q.dequeue(), 0);
	EXPECT_EQ(q.peek(), 0);
	EXPECT_EQ(q.size(), 0);
	q.enqueue(1);
	EXPECT_EQ(q.dequeue(), 1);
	EXPECT_TRUE(q.is_empty());
	// rear must be reset correctly after emptying
	q.enqueue(2);
	q.enqueue(3);
	EXPECT_EQ(q.size(), 2);
	EXPECT_EQ(q.dequeue(), 2);
	EXPECT_EQ(q.dequeue(), 3);
}

void test_QueueClear() {
	Queue<int> q;
	q.enqueue(10);
	q.enqueue(20);
	q.enqueue(30);
	q.clear();
	EXPECT_TRUE(q.is_empty());
	EXPECT_EQ(q.size(), 0);
	q.clear();
	EXPECT_EQ(q.size(), 0);
	q.enqueue(7);
	EXPECT_EQ(q.size(), 1);
	EXPECT_EQ(q.peek(), 7);
}

void test_QueueStrings() {
	Queue<string> q;
	q.enqueue("alpha");
	q.enqueue("beta");
	EXPECT_TRUE(q.peek() == string("alpha"));
	EXPECT_TRUE(q.dequeue() == string("alpha"));
	EXPECT_TRUE(q.dequeue() == string("beta"));
	EXPECT_TRUE(q.is_empty());
}

void test_QueueIsPalindrome() {
	EXPECT_TRUE(Queue<int>::isPalindrome("madam"));
	EXPECT_FALSE(Queue<int>::isPalindrome("queue"));
	EXPECT_TRUE(Queue<int>::isPalindrome(""));
	EXPECT_TRUE(Queue<int>::isPalindrome("a"));
	EXPECT_TRUE(Queue<int>::isPalindrome("abba"));
	EXPECT_FALSE(Queue<int>::isPalindrome("abca"));
	EXPECT_FALSE(Queue<int>::isPalindrome("Madam"));
}

// ---------------------------------------------------------------------------
// Q2. Circular Queue
// ---------------------------------------------------------------------------
void test_CircularQueueLabExample() {
	CircularQueue<int> cq(4);
	EXPECT_TRUE(cq.isEmpty());
	EXPECT_FALSE(cq.isFull());
	EXPECT_EQ(cq.getCapacity(), 4);
	EXPECT_TRUE(cq.insert(10));
	EXPECT_TRUE(cq.insert(20));
	EXPECT_TRUE(cq.insert(30));
	EXPECT_TRUE(cq.insert(40));
	EXPECT_TRUE(cq.isFull());
	EXPECT_EQ(cq.size(), 4);
	EXPECT_EQ(cq.remove(), 10);
	EXPECT_EQ(cq.remove(), 20);
	EXPECT_FALSE(cq.isFull());
	EXPECT_TRUE(cq.insert(50));
	EXPECT_TRUE(cq.insert(60));
	EXPECT_TRUE(cq.isFull());
	int expected[4] = { 30, 40, 50, 60 };
	for (int i = 0; i < 4; ++i) EXPECT_EQ(cq.at(i), expected[i]);
	EXPECT_EQ(cq.peek(), 30);
}

void test_CircularQueueFullAndEmpty() {
	CircularQueue<int> cq(2);
	EXPECT_EQ(cq.remove(), 0);
	EXPECT_TRUE(cq.insert(1));
	EXPECT_TRUE(cq.insert(2));
	EXPECT_FALSE(cq.insert(3));
	EXPECT_EQ(cq.size(), 2);
	EXPECT_EQ(cq.remove(), 1);
	EXPECT_EQ(cq.remove(), 2);
	EXPECT_TRUE(cq.isEmpty());
	EXPECT_EQ(cq.remove(), 0);
	EXPECT_EQ(cq.size(), 0);
	EXPECT_EQ(cq.at(0), 0);
}

void test_CircularQueueWrapManyTimes() {
	CircularQueue<int> cq(3);
	int next = 1;
	int expectedOut = 1;
	for (int i = 0; i < 3; ++i) EXPECT_TRUE(cq.insert(next++));
	for (int round = 0; round < 10; ++round) {
		EXPECT_EQ(cq.remove(), expectedOut++);
		EXPECT_TRUE(cq.insert(next++));
		EXPECT_TRUE(cq.isFull());
	}
	EXPECT_EQ(cq.at(0), 11);
	EXPECT_EQ(cq.at(1), 12);
	EXPECT_EQ(cq.at(2), 13);
	EXPECT_EQ(cq.at(3), 0);
	EXPECT_EQ(cq.at(-1), 0);
}

void test_CircularQueueChar() {
	CircularQueue<char> cq(3);
	cq.insert('a');
	cq.insert('b');
	EXPECT_EQ(cq.remove(), 'a');
	cq.insert('c');
	cq.insert('d');
	EXPECT_EQ(cq.at(0), 'b');
	EXPECT_EQ(cq.at(1), 'c');
	EXPECT_EQ(cq.at(2), 'd');
}

// ---------------------------------------------------------------------------
// Q3. Round Robin
// ---------------------------------------------------------------------------
void test_RoundRobinLabExample() {
	RoundRobinScheduler<int> rr;
	int tasks[4] = { 50, 30, 80, 100 };
	int n = -1;
	ScheduleEvent<int>* ev = rr.run(tasks, 4, 30, n);
	ASSERT_EQ(n, 10);
	int id[10]  = { 1, 2, 3, 4, 1, 3, 4, 3, 4, 4 };
	int ran[10] = { 30, 30, 30, 30, 20, 30, 30, 20, 30, 10 };
	int rem[10] = { 20, 0, 50, 70, -10, 20, 40, -10, 10, -20 };
	bool done[10] = { false, true, false, false, true, false, false, true, false, true };
	for (int i = 0; i < 10; ++i) {
		EXPECT_EQ(ev[i].taskId, id[i]);
		EXPECT_EQ(ev[i].ran, ran[i]);
		EXPECT_EQ(ev[i].remaining, rem[i]);
		EXPECT_EQ(ev[i].completed, done[i]);
	}
	delete[] ev;
}

void test_RoundRobinSingleAndShort() {
	RoundRobinScheduler<int> rr;
	int one[1] = { 10 };
	int n = -1;
	ScheduleEvent<int>* ev = rr.run(one, 1, 30, n);
	ASSERT_EQ(n, 1);
	EXPECT_EQ(ev[0].taskId, 1);
	EXPECT_EQ(ev[0].ran, 10);
	EXPECT_EQ(ev[0].remaining, -20);
	EXPECT_TRUE(ev[0].completed);
	delete[] ev;

	int none[1] = { 0 };
	n = -1;
	ev = rr.run(none, 0, 30, n);
	EXPECT_EQ(n, 0);
	delete[] ev;
}

void test_RoundRobinDouble() {
	RoundRobinScheduler<double> rr;
	double tasks[2] = { 5.0, 2.5 };
	int n = -1;
	ScheduleEvent<double>* ev = rr.run(tasks, 2, 2.5, n);
	ASSERT_EQ(n, 3);
	EXPECT_EQ(ev[0].taskId, 1);
	EXPECT_DOUBLE_EQ(ev[0].remaining, 2.5);
	EXPECT_FALSE(ev[0].completed);
	EXPECT_EQ(ev[1].taskId, 2);
	EXPECT_DOUBLE_EQ(ev[1].remaining, 0.0);
	EXPECT_TRUE(ev[1].completed);
	EXPECT_EQ(ev[2].taskId, 1);
	EXPECT_DOUBLE_EQ(ev[2].remaining, 0.0);
	EXPECT_TRUE(ev[2].completed);
	delete[] ev;
}

// ---------------------------------------------------------------------------
// Q4. Ticket Counter
// ---------------------------------------------------------------------------
void test_TicketCounterLabExample() {
	TicketCounter<int> tc;
	int arrival[3] = { 0, 2, 4 };
	int service[3] = { 5, 3, 2 };
	CustomerResult<int>* r = tc.simulate(arrival, service, 3);
	int wait[3] = { 0, 3, 4 };
	int done[3] = { 5, 8, 10 };
	for (int i = 0; i < 3; ++i) {
		EXPECT_EQ(r[i].customer, i + 1);
		EXPECT_EQ(r[i].waiting, wait[i]);
		EXPECT_EQ(r[i].completion, done[i]);
	}
	delete[] r;
}

void test_TicketCounterIdleGap() {
	TicketCounter<int> tc;
	int arrival[3] = { 0, 10, 11 };
	int service[3] = { 2, 3, 4 };
	CustomerResult<int>* r = tc.simulate(arrival, service, 3);
	EXPECT_EQ(r[0].waiting, 0);
	EXPECT_EQ(r[0].completion, 2);
	EXPECT_EQ(r[1].waiting, 0);
	EXPECT_EQ(r[1].completion, 13);
	EXPECT_EQ(r[2].waiting, 2);
	EXPECT_EQ(r[2].completion, 17);
	delete[] r;
}

void test_TicketCounterSingleAndDouble() {
	TicketCounter<int> tc;
	int a[1] = { 7 };
	int s[1] = { 3 };
	CustomerResult<int>* r = tc.simulate(a, s, 1);
	EXPECT_EQ(r[0].customer, 1);
	EXPECT_EQ(r[0].waiting, 0);
	EXPECT_EQ(r[0].completion, 10);
	delete[] r;

	TicketCounter<double> td;
	double ad[2] = { 0.0, 1.5 };
	double sd[2] = { 2.0, 1.0 };
	CustomerResult<double>* rd = td.simulate(ad, sd, 2);
	EXPECT_DOUBLE_EQ(rd[1].waiting, 0.5);
	EXPECT_DOUBLE_EQ(rd[1].completion, 3.0);
	delete[] rd;
}

// ---------------------------------------------------------------------------
// Q5. Multi-Level Priority Scheduler
// ---------------------------------------------------------------------------
void test_PrioritySchedulerLabExample() {
	PriorityScheduler<int> ps(10);
	ps.addProcess(1, 0, 25);
	ps.addProcess(2, 1, 15);
	ps.addProcess(3, 2, 35);
	int n = -1;
	PriorityEvent<int>* ev = ps.run(n);
	ASSERT_EQ(n, 9);
	int id[9]   = { 1, 1, 1, 2, 2, 3, 3, 3, 3 };
	int prio[9] = { 0, 0, 0, 1, 1, 2, 2, 2, 1 };
	int rem[9]  = { 15, 5, -5, 5, -5, 25, 15, 5, -5 };
	bool done[9] = { false, false, true, false, true, false, false, false, true };
	bool prom[9] = { false, false, false, false, false, false, false, true, false };
	for (int i = 0; i < 9; ++i) {
		EXPECT_EQ(ev[i].id, id[i]);
		EXPECT_EQ(ev[i].priority, prio[i]);
		EXPECT_EQ(ev[i].remaining, rem[i]);
		EXPECT_EQ(ev[i].completed, done[i]);
		EXPECT_EQ(ev[i].promoted, prom[i]);
	}
	delete[] ev;
}

void test_PrioritySchedulerSameQueueRoundRobin() {
	PriorityScheduler<int> ps(10);
	ps.addProcess(1, 0, 15);
	ps.addProcess(2, 0, 5);
	int n = -1;
	PriorityEvent<int>* ev = ps.run(n);
	ASSERT_EQ(n, 3);
	EXPECT_EQ(ev[0].id, 1);
	EXPECT_EQ(ev[0].remaining, 5);
	EXPECT_EQ(ev[1].id, 2);
	EXPECT_EQ(ev[1].remaining, -5);
	EXPECT_TRUE(ev[1].completed);
	EXPECT_EQ(ev[2].id, 1);
	EXPECT_TRUE(ev[2].completed);
	delete[] ev;
}

void test_PrioritySchedulerRepeatedPromotion() {
	PriorityScheduler<int> ps(10);
	ps.addProcess(1, 2, 100);
	ps.addProcess(2, 1, 10);
	int n = -1;
	PriorityEvent<int>* ev = ps.run(n);
	ASSERT_EQ(n, 11);
	// process 2 (queue 1) must run first and finish with remaining exactly 0
	EXPECT_EQ(ev[0].id, 2);
	EXPECT_EQ(ev[0].remaining, 0);
	EXPECT_TRUE(ev[0].completed);
	// process 1: 3 slices in queue 2, then 3 in queue 1, then 4 in queue 0
	for (int i = 1; i <= 3; ++i) EXPECT_EQ(ev[i].priority, 2);
	for (int i = 4; i <= 6; ++i) EXPECT_EQ(ev[i].priority, 1);
	for (int i = 7; i <= 10; ++i) EXPECT_EQ(ev[i].priority, 0);
	EXPECT_TRUE(ev[3].promoted);
	EXPECT_TRUE(ev[6].promoted);
	EXPECT_FALSE(ev[2].promoted);
	EXPECT_FALSE(ev[10].promoted);
	EXPECT_EQ(ev[3].remaining, 70);
	EXPECT_EQ(ev[6].remaining, 40);
	EXPECT_EQ(ev[10].remaining, 0);
	EXPECT_TRUE(ev[10].completed);
	delete[] ev;
}

void test_PrioritySchedulerEmpty() {
	PriorityScheduler<int> ps(10);
	int n = -1;
	PriorityEvent<int>* ev = ps.run(n);
	EXPECT_EQ(n, 0);
	delete[] ev;
}

// ---------------------------------------------------------------------------
// Q6. Validate Circular Queue Operations
// ---------------------------------------------------------------------------
void test_ValidatorFullOnEnqueue() {
	CircularQueueValidator<int> v(3);
	char ops[7] = { 'E', 'E', 'D', 'E', 'E', 'E', 'E' };
	int vals[7] = { 5, 8, 0, 1, 9, 2, 4 };
	EXPECT_EQ(v.validate(ops, vals, 7), 6);
	EXPECT_FALSE(v.isValid());
	EXPECT_TRUE(v.failedOnEnqueue());
	ASSERT_EQ(v.getContentsSize(), 3);
	EXPECT_EQ(v.getContentAt(0), 8);
	EXPECT_EQ(v.getContentAt(1), 1);
	EXPECT_EQ(v.getContentAt(2), 9);
	EXPECT_EQ(v.getContentAt(3), 0);
}

void test_ValidatorEmptyOnDequeue() {
	CircularQueueValidator<int> v(2);
	char ops[3] = { 'D', 'E', 'D' };
	int vals[3] = { 0, 4, 0 };
	EXPECT_EQ(v.validate(ops, vals, 3), 1);
	EXPECT_FALSE(v.isValid());
	EXPECT_FALSE(v.failedOnEnqueue());
	EXPECT_EQ(v.getContentsSize(), 0);

	char ops2[4] = { 'E', 'D', 'D', 'E' };
	int vals2[4] = { 3, 0, 0, 9 };
	EXPECT_EQ(v.validate(ops2, vals2, 4), 3);
	EXPECT_FALSE(v.failedOnEnqueue());
	EXPECT_EQ(v.getContentsSize(), 0);
}

void test_ValidatorAllValid() {
	CircularQueueValidator<int> v(2);
	char ops[6] = { 'E', 'E', 'D', 'E', 'D', 'D' };
	int vals[6] = { 1, 2, 0, 3, 0, 0 };
	EXPECT_EQ(v.validate(ops, vals, 6), 0);
	EXPECT_TRUE(v.isValid());
	EXPECT_FALSE(v.failedOnEnqueue());
	EXPECT_EQ(v.getContentsSize(), 0);

	char ops2[3] = { 'E', 'E', 'D' };
	int vals2[3] = { 4, 5, 0 };
	EXPECT_EQ(v.validate(ops2, vals2, 3), 0);
	ASSERT_EQ(v.getContentsSize(), 1);
	EXPECT_EQ(v.getContentAt(0), 5);
}

// ---------------------------------------------------------------------------
// Q7. FIFO Page Replacement
// ---------------------------------------------------------------------------
void test_FIFOPageCacheLabExample() {
	FIFOPageCache<int> c(3);
	int req[7] = { 1, 2, 3, 2, 4, 1, 5 };
	bool hit[7] = { false, false, false, true, false, false, false };
	bool ev[7] = { false, false, false, false, true, true, true };
	int evicted[7] = { 0, 0, 0, 0, 1, 2, 3 };
	for (int i = 0; i < 7; ++i) {
		EXPECT_EQ(c.request(req[i]), hit[i]);
		EXPECT_EQ(c.lastEvicted(), ev[i]);
		EXPECT_EQ(c.getEvictedPage(), evicted[i]);
	}
	EXPECT_EQ(c.getHits(), 1);
	EXPECT_EQ(c.getFaults(), 6);
	ASSERT_EQ(c.cacheSize(), 3);
	EXPECT_EQ(c.cacheAt(0), 4);
	EXPECT_EQ(c.cacheAt(1), 1);
	EXPECT_EQ(c.cacheAt(2), 5);
	EXPECT_EQ(c.cacheAt(3), 0);
}

void test_FIFOPageCacheHitsDoNotReorder() {
	FIFOPageCache<int> c(2);
	EXPECT_FALSE(c.request(1));
	EXPECT_FALSE(c.request(2));
	EXPECT_TRUE(c.request(1));
	EXPECT_TRUE(c.request(1));
	// 1 is still the oldest, so it is the one evicted
	EXPECT_FALSE(c.request(3));
	EXPECT_TRUE(c.lastEvicted());
	EXPECT_EQ(c.getEvictedPage(), 1);
	EXPECT_EQ(c.cacheAt(0), 2);
	EXPECT_EQ(c.cacheAt(1), 3);
	EXPECT_EQ(c.getHits(), 2);
	EXPECT_EQ(c.getFaults(), 3);
}

void test_FIFOPageCacheAllSameAndCapacityOne() {
	FIFOPageCache<int> c(1);
	EXPECT_FALSE(c.request(5));
	EXPECT_TRUE(c.request(5));
	EXPECT_TRUE(c.request(5));
	EXPECT_FALSE(c.request(6));
	EXPECT_EQ(c.getEvictedPage(), 5);
	EXPECT_EQ(c.cacheSize(), 1);
	EXPECT_EQ(c.cacheAt(0), 6);
	EXPECT_EQ(c.getHits(), 2);
	EXPECT_EQ(c.getFaults(), 2);
}

// ---------------------------------------------------------------------------
// Q8. Reverse a Queue Using Recursion
// ---------------------------------------------------------------------------
void test_ReverseQueue() {
	Queue<int> q;
	int vals[4] = { 10, 20, 30, 40 };
	for (int i = 0; i < 4; ++i) q.enqueue(vals[i]);
	QueueUtils<int>::reverse(q);
	ASSERT_EQ(q.size(), 4);
	for (int i = 3; i >= 0; --i) EXPECT_EQ(q.dequeue(), vals[i]);
	EXPECT_TRUE(q.is_empty());
}

void test_ReverseQueueEdgeCases() {
	Queue<int> empty;
	QueueUtils<int>::reverse(empty);
	EXPECT_TRUE(empty.is_empty());

	Queue<int> one;
	one.enqueue(9);
	QueueUtils<int>::reverse(one);
	EXPECT_EQ(one.size(), 1);
	EXPECT_EQ(one.dequeue(), 9);

	Queue<string> s;
	s.enqueue("a");
	s.enqueue("b");
	s.enqueue("c");
	QueueUtils<string>::reverse(s);
	EXPECT_TRUE(s.dequeue() == string("c"));
	EXPECT_TRUE(s.dequeue() == string("b"));
	EXPECT_TRUE(s.dequeue() == string("a"));

	// queue must still work normally after a reverse
	Queue<int> q;
	q.enqueue(1);
	q.enqueue(2);
	QueueUtils<int>::reverse(q);
	q.enqueue(3);
	EXPECT_EQ(q.dequeue(), 2);
	EXPECT_EQ(q.dequeue(), 1);
	EXPECT_EQ(q.dequeue(), 3);
}

inline int RunTests() {
	mini_gtest::TestEntry tests[] = {
		{ "Q1.QueueBasics", test_QueueBasics },
		{ "Q1.QueueEmptyAndReuse", test_QueueEmptyAndReuse },
		{ "Q1.QueueClear", test_QueueClear },
		{ "Q1.QueueStrings", test_QueueStrings },
		{ "Q1.IsPalindrome", test_QueueIsPalindrome },
		{ "Q2.CircularQueueLabExample", test_CircularQueueLabExample },
		{ "Q2.CircularQueueFullAndEmpty", test_CircularQueueFullAndEmpty },
		{ "Q2.CircularQueueWrapManyTimes", test_CircularQueueWrapManyTimes },
		{ "Q2.CircularQueueChar", test_CircularQueueChar },
		{ "Q3.RoundRobinLabExample", test_RoundRobinLabExample },
		{ "Q3.RoundRobinSingleAndShort", test_RoundRobinSingleAndShort },
		{ "Q3.RoundRobinDouble", test_RoundRobinDouble },
		{ "Q4.TicketCounterLabExample", test_TicketCounterLabExample },
		{ "Q4.TicketCounterIdleGap", test_TicketCounterIdleGap },
		{ "Q4.TicketCounterSingleAndDouble", test_TicketCounterSingleAndDouble },
		{ "Q5.PrioritySchedulerLabExample", test_PrioritySchedulerLabExample },
		{ "Q5.PrioritySchedulerSameQueue", test_PrioritySchedulerSameQueueRoundRobin },
		{ "Q5.PrioritySchedulerRepeatedPromotion", test_PrioritySchedulerRepeatedPromotion },
		{ "Q5.PrioritySchedulerEmpty", test_PrioritySchedulerEmpty },
		{ "Q6.ValidatorFullOnEnqueue", test_ValidatorFullOnEnqueue },
		{ "Q6.ValidatorEmptyOnDequeue", test_ValidatorEmptyOnDequeue },
		{ "Q6.ValidatorAllValid", test_ValidatorAllValid },
		{ "Q7.FIFOPageCacheLabExample", test_FIFOPageCacheLabExample },
		{ "Q7.FIFOHitsDoNotReorder", test_FIFOPageCacheHitsDoNotReorder },
		{ "Q7.FIFOCapacityOne", test_FIFOPageCacheAllSameAndCapacityOne },
		{ "Q8.ReverseQueue", test_ReverseQueue },
		{ "Q8.ReverseQueueEdgeCases", test_ReverseQueueEdgeCases }
	};

	return mini_gtest::runTests(tests, sizeof(tests) / sizeof(tests[0]));
}

} // namespace Lab7

inline int Test7_Queue() {
	return Lab7::RunTests();
}
