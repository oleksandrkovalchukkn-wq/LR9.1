#include "pch.h"
#include "CppUnitTest.h"
#include "../LR9.1/LR9.1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            Student students[2];

            students[0].lastName = "Petrenko";
            students[0].year = 1;
            students[0].major = COMPUTER_SCIENCE;
            students[0].physicsGrade = 5;
            students[0].mathGrade = 5;
            students[0].thirdGrade.programming = 5;

            // Студент 2 (3)
            students[1].lastName = "Ivanenko";
            students[1].year = 1;
            students[1].major = COMPUTER_SCIENCE;
            students[1].physicsGrade = 3;
            students[1].mathGrade = 3;
            students[1].thirdGrade.programming = 3;

            double result = calculateLowestAverageScore(students, 2);

            Assert::AreEqual(3.0, result, 0.01);
		}
	};
}
