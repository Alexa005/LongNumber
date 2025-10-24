#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\PC\OneDrive - vyatsu\УЧЕБА\3 курс 5 семестр\Компьютерная алгебра\Лабораторная 4\Lab4\Lab4\LongNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// Вспомогательная функция: преобразует LongNumber в строку для проверки знака
std::string toString(const LongNumber& num) {
    std::ostringstream oss;
    oss << num;
    return oss.str();
}

namespace UnitTest
{
    TEST_CLASS(LongNumberTests)
    {
    public:

        TEST_METHOD(ConstructorFromInt) {
            Assert::IsTrue(LongNumber(0) == LongNumber("0"));
            Assert::IsTrue(LongNumber(42) == LongNumber("42"));
            Assert::IsTrue(LongNumber(-123) == LongNumber("-123"));
            Assert::IsTrue(LongNumber(1000000000LL) == LongNumber("1000000000"));
        }

        TEST_METHOD(ConstructorFromString) {
            Assert::IsTrue(LongNumber("0") == LongNumber(0));
            Assert::IsTrue(LongNumber("-0") == LongNumber(0)); // -0 → 0
            Assert::IsTrue(LongNumber("123") == LongNumber(123));
            Assert::IsTrue(LongNumber("-456") == LongNumber(-456));
            Assert::IsTrue(LongNumber("000000789") == LongNumber("789"));
            Assert::IsTrue(LongNumber("+123") == LongNumber("123"));
        }

        TEST_METHOD(ZeroNormalization) {
            // Проверяем, что -0 выводится как "0"
            Assert::AreEqual(std::string("0"), toString(LongNumber("-0")));
            Assert::AreEqual(std::string("0"), toString(LongNumber("0000")));
            Assert::AreEqual(std::string("0"), toString(LongNumber(0)));
        }

        TEST_METHOD(AdditionPositive) {
            Assert::IsTrue(LongNumber("1") + LongNumber("2") == LongNumber("3"));
            Assert::IsTrue(LongNumber("999999999") + LongNumber("1") == LongNumber("1000000000"));
        }

        TEST_METHOD(AdditionWithNegative) {
            Assert::IsTrue(LongNumber("-5") + LongNumber("3") == LongNumber("-2"));
            Assert::IsTrue(LongNumber("5") + LongNumber("-3") == LongNumber("2"));
            Assert::IsTrue(LongNumber("-10") + LongNumber("10") == LongNumber("0"));
        }

        TEST_METHOD(Subtraction) {
            Assert::IsTrue(LongNumber("5") - LongNumber("3") == LongNumber("2"));
            Assert::IsTrue(LongNumber("3") - LongNumber("5") == LongNumber("-2"));
            Assert::IsTrue(LongNumber("-5") - LongNumber("3") == LongNumber("-8"));
        }

        TEST_METHOD(Multiplication) {
            Assert::IsTrue(LongNumber("123") * LongNumber("456") == LongNumber("56088"));
            Assert::IsTrue(LongNumber("-3") * LongNumber("-7") == LongNumber("21"));
            Assert::IsTrue(LongNumber("0") * LongNumber("123") == LongNumber("0"));
        }

        TEST_METHOD(Division) {
            Assert::IsTrue(LongNumber("10") / LongNumber("3") == LongNumber("3"));
            Assert::IsTrue(LongNumber("-12") / LongNumber("-4") == LongNumber("3"));
        }

        TEST_METHOD(DivisionByZero) {
            auto divideByZero = []() { LongNumber("10") / LongNumber("0"); };
            Assert::ExpectException<std::invalid_argument>(divideByZero);
        }

        TEST_METHOD(Modulo) {
            Assert::IsTrue(LongNumber("10") % LongNumber("3") == LongNumber("1"));
            Assert::IsTrue(LongNumber("0") % LongNumber("123") == LongNumber("0"));
        }

        TEST_METHOD(ModuloByZero) {
            auto moduloByZero = []() { LongNumber("10") % LongNumber("0"); };
            Assert::ExpectException<std::invalid_argument>(moduloByZero);
        }

        TEST_METHOD(Comparison) {
            Assert::IsTrue(LongNumber("5") < LongNumber("10"));
            Assert::IsTrue(LongNumber("-5") < LongNumber("0"));
            Assert::IsTrue(LongNumber("-10") < LongNumber("-5"));
            Assert::IsTrue(LongNumber("5") == LongNumber("5"));
            Assert::IsTrue(LongNumber("5") != LongNumber("6"));
        }

        TEST_METHOD(Factorial) {
            Assert::IsTrue(factorial(0) == LongNumber("1"));
            Assert::IsTrue(factorial(5) == LongNumber("120"));
            Assert::IsTrue(factorial(10) == LongNumber("3628800"));
            Assert::IsTrue(factorial(100) == LongNumber("93326215443944152681699238856266700490715968264381621468592963895217599993229915608941463976156518286253697920827223758251185210916864000000000000000000000000"));
        }


        TEST_METHOD(LargeNumbers) {
            LongNumber a("12345678901234567890");
            LongNumber b("98765432109876543210");
            LongNumber sum = a + b;
            Assert::IsTrue(sum == LongNumber("111111111011111111100"));
        }

        TEST_METHOD(Power) {
            // Простые случаи
            Assert::IsTrue(power(LongNumber("2"), 0) == LongNumber("1"));
            Assert::IsTrue(power(LongNumber("5"), 1) == LongNumber("5"));
            Assert::IsTrue(power(LongNumber("2"), 10) == LongNumber("1024"));

            // Отрицательное основание
            Assert::IsTrue(power(LongNumber("-2"), 3) == LongNumber("-8"));
            Assert::IsTrue(power(LongNumber("-2"), 4) == LongNumber("16"));

            // Большое основание
            LongNumber big("12345");
            LongNumber result = power(big, 3);
            Assert::IsTrue(result == LongNumber("1881365963625")); // 12345^3

            // Степень 1
            Assert::IsTrue(power(LongNumber("999999999999"), 1) == LongNumber("999999999999"));

            // Ноль в положительной степени
            Assert::IsTrue(power(LongNumber("0"), 5) == LongNumber("0"));

            // Единица в любой степени
            Assert::IsTrue(power(LongNumber("1"), 100) == LongNumber("1"));
        }
    };
}