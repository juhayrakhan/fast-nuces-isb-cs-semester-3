#pragma once
#include <iostream>
using namespace std;

// ===========================================================================
// Mini GTest Harness (ANSI 256-color output, no external gtest dependency)
// ===========================================================================

namespace mini_gtest {
	constexpr const char* RESET = "\033[0m";
	constexpr const char* BOLD = "\033[1m";
	constexpr const char* RUN_TAG = "\033[1;38;5;68m";
	constexpr const char* RUN_COLOR = "\033[1;38;5;153m";
	constexpr const char* OK_COLOR = "\033[1;38;5;158m";
	constexpr const char* OK_TAG = "\033[1;38;5;85m";
	constexpr const char* FAIL_COLOR = "\033[38;5;218m";
	constexpr const char* FAIL_COLOR2 = "\033[38;5;225m";
	constexpr const char* FAIL_TAG = "\033[1;38;5;204m";

	struct TestEntry {
		const char* name;
		void (*fn)();
	};

	inline int& failureCount() {
		static int count = 0;
		return count;
	}

	inline int& assertionCount() {
		static int count = 0;
		return count;
	}

	inline void fail(const char* expr, const char* file, int line, double got = 0.0, double expected = 0.0, bool showDouble = false) {
		++failureCount();
		cout << "\t" << FAIL_TAG << "[  FAILED  ]" << RESET << FAIL_COLOR << "\n\t" << file << ":" << line << "\n\t -> " << FAIL_COLOR2 << expr << "\n";
		if (showDouble) {
			cout << " (got " << got << ", expected " << expected << ")";
		}
		cout << RESET << "\n";
	}

	inline double absVal(double v) {
		return v < 0.0 ? -v : v;
	}

	inline int runTests(const TestEntry* tests, int numTests) {
		int passed = 0;
		int failed = 0;

		for (int i = 0; i < numTests; ++i) {
			int before = failureCount();
			cout << RUN_TAG << "\n[ RUN ] " << RUN_COLOR << tests[i].name << "\n\n";
			tests[i].fn();
			if (failureCount() == before) {
				++passed;
				cout << OK_TAG << "\t[ OK ]" << RESET << OK_COLOR << " " << tests[i].name << RESET << "\n";
			}
			else {
				++failed;
				cout << FAIL_TAG << "[  FAILED  ]" << RESET << FAIL_COLOR << " " << tests[i].name << RESET << "\n\n";
			}
		}

		const bool allPassed = (failed == 0 && failureCount() == 0);
		const char* summaryColor = allPassed ? OK_COLOR : FAIL_COLOR;
		const char* summaryTag = allPassed ? OK_TAG : FAIL_TAG;
		cout << "\n" << summaryTag << (allPassed ? "[  SUCCESS ] " : "[  FAILED  ] ")
			<< RESET << summaryColor << BOLD << "Summary: " << passed << "/" << numTests
			<< " tests passed, " << failureCount() << " failure(s), "
			<< assertionCount() << " assertion(s)." << RESET << "\n";

		return allPassed ? 0 : 1;
	}
} // namespace mini_gtest

#define EXPECT_TRUE(cond) do { \
	++mini_gtest::assertionCount(); \
	if (!(cond)) mini_gtest::fail("EXPECT_TRUE(" #cond ")", __FILE__, __LINE__); \
} while (0)

#define EXPECT_FALSE(cond) do { \
	++mini_gtest::assertionCount(); \
	if ((cond)) mini_gtest::fail("EXPECT_FALSE(" #cond ")", __FILE__, __LINE__); \
} while (0)

#define EXPECT_EQ(a, b) do { \
	++mini_gtest::assertionCount(); \
	if (!((a) == (b))) mini_gtest::fail("EXPECT_EQ(" #a ", " #b ")", __FILE__, __LINE__); \
} while (0)

#define ASSERT_EQ(a, b) EXPECT_EQ(a, b)

#define EXPECT_DOUBLE_EQ(a, b) do { \
	++mini_gtest::assertionCount(); \
	double _lhs = static_cast<double>(a); \
	double _rhs = static_cast<double>(b); \
	if (mini_gtest::absVal(_lhs - _rhs) > 1e-6) { \
		mini_gtest::fail("EXPECT_DOUBLE_EQ(" #a ", " #b ")", __FILE__, __LINE__, _lhs, _rhs, true); \
	} \
} while (0)