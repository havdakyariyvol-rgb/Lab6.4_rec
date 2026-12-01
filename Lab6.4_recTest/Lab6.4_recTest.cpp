#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab6.4_rec/Lab6.4_rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab64recTest
{
	TEST_CLASS(Lab64recTest)
	{
	public:

		TEST_METHOD(TestProdEvenIndex)
		{
			const int n = 5;
			double a[n] = { 2.0, 10.0, -3.5, 7.0, 4.0 };
			Assert::AreEqual(-28.0, ProdEvenIndex(a, n, 0), 1e-6);
		}

		TEST_METHOD(TestSumBetweenZeros)
		{
			const int n = 7;
			double a[n] = { 5.0, 0.0, 2.5, -1.0, 0.0, 4.5, 0.0 };
			bool found = false;
			Assert::AreEqual(6.0, SumBetweenZeros(a, n, found), 1e-6);
			Assert::IsTrue(found);
		}

		TEST_METHOD(TestTransformArray)
		{
			const int n = 6;
			double a[n] = { -2.0, 3.5, 0.0, 1.5, -4.0, 5.0 };
			double expected[n] = { 3.5, 1.5, 5.0, -2.0, 0.0, -4.0 };
			TransformArray(a, n);
			for (int i = 0; i < n; i++)
				Assert::AreEqual(expected[i], a[i], 1e-6);
		}
	};
}