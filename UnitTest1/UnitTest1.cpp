#include "pch.h"
#include "CppUnitTest.h"
#include "../lab2.4.2/Hex.h"
#include "../lab2.4.2/Hex.cpp"
#include "../lab2.4.2/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestHex
{
    TEST_CLASS(UnitTestHex)
    {
    public:

        TEST_METHOD(TestConstructors)
        {
            Hex h1;
            Assert::AreEqual(100, h1.size());
            Assert::AreEqual(1, h1.getCount());

            Hex h2("FF"); // 255
            Assert::AreEqual(2, h2.getCount());

            string str = h2;
            Assert::AreEqual(string("FF").c_str(), str.c_str());
        }

        TEST_METHOD(TestAddition)
        {
            Hex a("9");
            Hex b("2");
            Hex c = a + b; // 9 + 2 = B
            Assert::AreEqual(string("B").c_str(), string(c).c_str());

            Hex a2("FF");
            Hex b2("1");
            Hex c2 = a2 + b2; // FF + 1 = 100
            Assert::AreEqual(string("100").c_str(), string(c2).c_str());
        }

        TEST_METHOD(TestSubtraction)
        {
            Hex a("10");
            Hex b("1");
            Hex c = a - b; // 10 (16) - 1 = F (15)
            Assert::AreEqual(string("F").c_str(), string(c).c_str());

            auto func = [] { Hex x("5"); Hex y("A"); Hex z = x - y; };
            Assert::ExpectException<std::invalid_argument>(func); // Не можна віднімати більше від меншого
        }

        TEST_METHOD(TestComparison)
        {
            Hex a("100");
            Hex b("FF");
            Assert::IsTrue(a > b);
            Assert::IsFalse(a < b);
            Assert::IsTrue(a != b);

            Hex c("FF");
            Assert::IsTrue(b == c);
            Assert::IsTrue(b <= c);
        }

        TEST_METHOD(TestIndexing)
        {
            Hex a("A1B2");
            // Молодша цифра має індекс 0, тому:
            // a[0] = 2, a[1] = B (11), a[2] = 1, a[3] = A (10)
            Assert::AreEqual(2, (int)a[0]);
            Assert::AreEqual(11, (int)a[1]);
        }
    };
}