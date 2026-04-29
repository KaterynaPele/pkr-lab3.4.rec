// UnitTest1.cpp
#include "pch.h"
#include "CppUnitTest.h"
#include "../CircularSinglyListRecursive.h"
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    private:
        static void AssertVectorEqual(const std::vector<int>& expected, const std::vector<int>& actual)
        {
            Assert::AreEqual((int)expected.size(), (int)actual.size(), L"Different vector size");
            for (int i = 0; i < (int)expected.size(); ++i)
            {
                Assert::AreEqual(expected[i], actual[i], L"Different element");
            }
        }

    public:

        TEST_METHOD(TestMethod1)
        {
            CircularSinglyListRecursive source;
            source.append(10);
            source.append(20);
            source.append(30);
            source.append(40);
            source.append(50);

            CircularSinglyListRecursive oddList;
            CircularSinglyListRecursive evenList;
            source.splitByPosition(oddList, evenList);

            AssertVectorEqual({ 10, 30, 50 }, oddList.toVector());
            AssertVectorEqual({ 20, 40 }, evenList.toVector());
            AssertVectorEqual({ 10, 20, 30, 40, 50 }, source.toVector());
        }

        TEST_METHOD(TestEmptyList)
        {
            CircularSinglyListRecursive source;
            CircularSinglyListRecursive oddList;
            CircularSinglyListRecursive evenList;

            source.splitByPosition(oddList, evenList);

            AssertVectorEqual({}, oddList.toVector());
            AssertVectorEqual({}, evenList.toVector());
        }

        TEST_METHOD(TestOneElement)
        {
            CircularSinglyListRecursive source;
            source.append(7);

            CircularSinglyListRecursive oddList;
            CircularSinglyListRecursive evenList;
            source.splitByPosition(oddList, evenList);

            AssertVectorEqual({ 7 }, oddList.toVector());
            AssertVectorEqual({}, evenList.toVector());
        }
    };
}