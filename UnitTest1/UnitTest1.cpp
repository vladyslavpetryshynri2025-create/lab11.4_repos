#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../pr11.4/pr11.4.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestBraces_Correct)
		{
			const char* tempFile = "test_correct.txt";
			ofstream fout(tempFile);
			fout << "int main() { return 0; }";
			fout.close();

			CheckResult res = CheckBraces(tempFile);

			Assert::IsTrue(res.isValid);
			Assert::AreEqual(0, res.finalBalance);

			remove(tempFile);
		}

		TEST_METHOD(TestBraces_MissingClosing)
		{
			const char* tempFile = "test_missing.txt";
			ofstream fout(tempFile);
			fout << "void func() { int a = 1;";
			fout.close();

			CheckResult res = CheckBraces(tempFile);

			Assert::IsFalse(res.isValid);

			remove(tempFile);
		}

		TEST_METHOD(TestBraces_ExtraClosing)
		{
			const char* tempFile = "test_extra.txt";
			ofstream fout(tempFile);
			fout << "}";
			fout.close();

			CheckResult res = CheckBraces(tempFile);

			Assert::IsFalse(res.isValid);

			remove(tempFile);
		}
	};
}