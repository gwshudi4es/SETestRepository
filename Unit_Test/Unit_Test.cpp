#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab2Melnyk/copy1.cpp" // the source code of the program

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// Names of the tests: testedFunction_functionArguments_expectedResult
namespace Lab2MelnykTests
{
	// ------------------------------------------------------------
	// Function parseDouble
	// ------------------------------------------------------------
	TEST_CLASS(ParseDoubleTests)
	{
	public:
		TEST_METHOD(parseDouble_minus5_returnsMinus5)
		{
			Assert::AreEqual(-5.0, parseDouble("-5", "error"), 1e-12);
		}
		TEST_METHOD(parseDouble_2point5_returns2point5)
		{
			Assert::AreEqual(2.5, parseDouble("2.5", "error"), 1e-12);
		}
		TEST_METHOD(parseDouble_numberWithSpaces_returnsNumber)
		{
			Assert::AreEqual(3.0, parseDouble("  3  ", "error"), 1e-12);
		}
		TEST_METHOD(parseDouble_letters_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { parseDouble("abc", "error"); });
		}
		TEST_METHOD(parseDouble_numberWithLetter_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { parseDouble("2w", "error"); });
		}
		TEST_METHOD(parseDouble_twoNumbers_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { parseDouble("3 4", "error"); });
		}
		TEST_METHOD(parseDouble_emptyLine_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { parseDouble("", "error"); });
		}
		TEST_METHOD(parseDouble_letters_exceptionHasGivenMessage)
		{
			try
			{
				parseDouble("abc", "Value of 'a' must be a valid number.");
				Assert::Fail(L"The exception was not thrown");
			}
			catch (const std::invalid_argument& error)
			{
				Assert::AreEqual("Value of 'a' must be a valid number.", error.what());
			}
		}
	};

	// ------------------------------------------------------------
	// Function parseInt
	// ------------------------------------------------------------
	TEST_CLASS(ParseIntTests)
	{
	public:
		TEST_METHOD(parseInt_5_returns5)
		{
			Assert::AreEqual(5, parseInt("5", "error"));
		}
		TEST_METHOD(parseInt_negative_returnsNegative)
		{
			Assert::AreEqual(-3, parseInt("-3", "error"));
		}
		TEST_METHOD(parseInt_decimalNumber_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { parseInt("5.5", "error"); });
		}
		TEST_METHOD(parseInt_letters_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { parseInt("abc", "error"); });
		}
		TEST_METHOD(parseInt_emptyLine_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { parseInt("", "error"); });
		}
	};

	// ------------------------------------------------------------
	// Functions checkRange, checkStep, checkN, checkValidParams
	// ------------------------------------------------------------
	TEST_CLASS(CheckParamsTests)
	{
	public:
		TEST_METHOD(checkRange_bGreaterThanA_doesNotThrow)
		{
			checkRange(-5.0, -3.0);
		}
		TEST_METHOD(checkRange_bEqualsA_doesNotThrow)
		{
			checkRange(2.0, 2.0);
		}
		TEST_METHOD(checkRange_bLessThanA_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { checkRange(-5.0, -6.0); });
		}
		TEST_METHOD(checkRange_bLessThanA_exceptionHasMessage)
		{
			try
			{
				checkRange(-5.0, -6.0);
				Assert::Fail(L"The exception was not thrown");
			}
			catch (const std::invalid_argument& error)
			{
				Assert::AreEqual("'b' must be greater than or equal to 'a' (-5).", error.what());
			}
		}
		TEST_METHOD(checkStep_0point1_doesNotThrow)
		{
			checkStep(0.1);
		}
		TEST_METHOD(checkStep_zero_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { checkStep(0.0); });
		}
		TEST_METHOD(checkStep_negative_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { checkStep(-1.0); });
		}
		TEST_METHOD(checkN_5_doesNotThrow)
		{
			checkN(5);
		}
		TEST_METHOD(checkN_4_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { checkN(4); });
		}
		TEST_METHOD(checkN_negative_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { checkN(-3); });
		}
		TEST_METHOD(checkN_4_exceptionHasMessage)
		{
			try
			{
				checkN(4);
				Assert::Fail(L"The exception was not thrown");
			}
			catch (const std::invalid_argument& error)
			{
				Assert::AreEqual("'n' must be an integer >= 5.", error.what());
			}
		}
		TEST_METHOD(checkValidParams_correctValues_doesNotThrow)
		{
			checkValidParams(-5.0, -3.0, 1.0, 5);
		}
		TEST_METHOD(checkValidParams_wrongStep_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { checkValidParams(-5.0, -3.0, 0.0, 5); });
		}
	};

	// ------------------------------------------------------------
	// Function isFirstBranch (border x = -4)
	// ------------------------------------------------------------
	TEST_CLASS(IsFirstBranchTests)
	{
	public:
		TEST_METHOD(isFirstBranch_minus5_returnsTrue)
		{
			Assert::IsTrue(isFirstBranch(-5.0));
		}
		TEST_METHOD(isFirstBranch_minus4point1_returnsTrue)
		{
			Assert::IsTrue(isFirstBranch(-4.1));
		}
		TEST_METHOD(isFirstBranch_minus4_returnsFalse)
		{
			Assert::IsFalse(isFirstBranch(-4.0));
		}
		TEST_METHOD(isFirstBranch_minus3_returnsFalse)
		{
			Assert::IsFalse(isFirstBranch(-3.0));
		}
		// The value from the bug K-1: x is -4 with a rounding error
		TEST_METHOD(isFirstBranch_minus4WithRoundingError_returnsFalse)
		{
			Assert::IsFalse(isFirstBranch(-4.0000000000000036));
		}
	};

	// ------------------------------------------------------------
	// Function calculateY
	// ------------------------------------------------------------
	TEST_CLASS(CalculateYTests)
	{
	public:
		TEST_METHOD(calculateY_xMinus5_n5_returnsFirstBranchValue)
		{
			Assert::AreEqual(-374569.8, calculateY(-5.0, 5), 1e-6);
		}
		TEST_METHOD(calculateY_xMinus6_n5_returnsFirstBranchValue)
		{
			Assert::AreEqual(-932689.5, calculateY(-6.0, 5), 1e-6);
		}
		TEST_METHOD(calculateY_xMinus5_n6_returnsFirstBranchValue)
		{
			Assert::AreEqual(-374354.4, calculateY(-5.0, 6), 1e-6);
		}
		TEST_METHOD(calculateY_xMinus4_n5_usesSecondBranch)
		{
			Assert::AreEqual(39362.75, calculateY(-4.0, 5), 1e-6);
		}
		TEST_METHOD(calculateY_xMinus3_n5_returnsSecondBranchValue)
		{
			Assert::AreEqual(39362.75, calculateY(-3.0, 5), 1e-6);
		}
		TEST_METHOD(calculateY_x0_n5_returnsSecondBranchValue)
		{
			Assert::AreEqual(39362.75, calculateY(0.0, 5), 1e-6);
		}
		TEST_METHOD(calculateY_xMinus3_n6_returnsSecondBranchValue)
		{
			Assert::AreEqual(9326039.888888888, calculateY(-3.0, 6), 1e-3);
		}
		// In the second branch the result does not depend on x
		TEST_METHOD(calculateY_secondBranchDifferentX_resultIsTheSame)
		{
			double expected = calculateY(-4.0, 5);
			Assert::AreEqual(expected, calculateY(-1.0, 5), 1e-9);
			Assert::AreEqual(expected, calculateY(2.0, 5), 1e-9);
			Assert::AreEqual(expected, calculateY(100.0, 5), 1e-9);
		}
		// Bug K-1: x = -4 with a rounding error must use the second branch
		TEST_METHOD(calculateY_minus4WithRoundingError_n5_usesSecondBranch)
		{
			Assert::AreEqual(39362.75, calculateY(-4.0000000000000036, 5), 1e-6);
		}
	};

	// ------------------------------------------------------------
	// Function calculateRange (table of results)
	// ------------------------------------------------------------
	TEST_CLASS(CalculateRangeTests)
	{
	public:
		TEST_METHOD(calculateRange_minus5ToMinus3_step1_n5_returnsThreeRows)
		{
			std::vector<ResultRow> rows = calculateRange(-5.0, -3.0, 1.0, 5);
			Assert::AreEqual(static_cast<size_t>(3), rows.size());
			Assert::AreEqual(-5.0, rows[0].x, 1e-9);
			Assert::AreEqual(-4.0, rows[1].x, 1e-9);
			Assert::AreEqual(-3.0, rows[2].x, 1e-9);
			Assert::AreEqual(-374569.8, rows[0].y, 1e-6);
			Assert::AreEqual(39362.75, rows[1].y, 1e-6);
			Assert::AreEqual(39362.75, rows[2].y, 1e-6);
		}
		TEST_METHOD(calculateRange_minus5ToMinus3_step1_n5_branchesAreCorrect)
		{
			std::vector<ResultRow> rows = calculateRange(-5.0, -3.0, 1.0, 5);
			Assert::IsTrue(rows[0].firstBranch);
			Assert::IsFalse(rows[1].firstBranch);
			Assert::IsFalse(rows[2].firstBranch);
		}
		TEST_METHOD(calculateRange_anyRange_rowsAreNumberedFrom1)
		{
			std::vector<ResultRow> rows = calculateRange(-5.0, -3.0, 1.0, 5);
			Assert::AreEqual(1, rows[0].number);
			Assert::AreEqual(2, rows[1].number);
			Assert::AreEqual(3, rows[2].number);
		}
		TEST_METHOD(calculateRange_0To1_step0point5_n5_returnsThreeRows)
		{
			std::vector<ResultRow> rows = calculateRange(0.0, 1.0, 0.5, 5);
			Assert::AreEqual(static_cast<size_t>(3), rows.size());
			Assert::AreEqual(0.5, rows[1].x, 1e-9);
		}
		TEST_METHOD(calculateRange_aEqualsB_returnsOneRow)
		{
			std::vector<ResultRow> rows = calculateRange(2.0, 2.0, 1.0, 5);
			Assert::AreEqual(static_cast<size_t>(1), rows.size());
			Assert::AreEqual(2.0, rows[0].x, 1e-9);
		}
		TEST_METHOD(calculateRange_stepBiggerThanRange_returnsOneRow)
		{
			std::vector<ResultRow> rows = calculateRange(0.0, 1.0, 5.0, 5);
			Assert::AreEqual(static_cast<size_t>(1), rows.size());
		}
		TEST_METHOD(calculateRange_0To1_step0point1_n5_returnsElevenRows)
		{
			std::vector<ResultRow> rows = calculateRange(0.0, 1.0, 0.1, 5);
			Assert::AreEqual(static_cast<size_t>(11), rows.size());
			Assert::AreEqual(1.0, rows[10].x, 1e-9);
		}
		// Bug K-1: with step 0.1 the row with x = -4 must use the second branch
		TEST_METHOD(calculateRange_minus5ToMinus3point8_step0point1_n5_rowMinus4usesSecondBranch)
		{
			std::vector<ResultRow> rows = calculateRange(-5.0, -3.8, 0.1, 5);
			Assert::AreEqual(static_cast<size_t>(13), rows.size());
			Assert::AreEqual(-4.0, rows[10].x, 1e-9);
			Assert::IsFalse(rows[10].firstBranch);
			Assert::AreEqual(39362.75, rows[10].y, 1e-6);
		}
		TEST_METHOD(calculateRange_bLessThanA_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { calculateRange(-5.0, -6.0, 1.0, 5); });
		}
		TEST_METHOD(calculateRange_stepZero_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { calculateRange(-5.0, -3.0, 0.0, 5); });
		}
		TEST_METHOD(calculateRange_n4_throwsInvalidArgument)
		{
			Assert::ExpectException<std::invalid_argument>([] { calculateRange(-5.0, -3.0, 1.0, 4); });
		}
	};
}