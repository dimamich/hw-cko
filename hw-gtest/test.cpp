#include <gtest/gtest.h>
#include "functions.hpp"

// ============================================================
// ТЕСТЫ ДЛЯ factorial (правильная функция)
// ============================================================
TEST(FactorialTest, Zero) {
    EXPECT_EQ(factorial(0), 1);
}

TEST(FactorialTest, Positive) {
    EXPECT_EQ(factorial(1), 1);
    EXPECT_EQ(factorial(3), 6);
    EXPECT_EQ(factorial(5), 120);
}

TEST(FactorialTest, Negative) {
    EXPECT_EQ(factorial(-1), -1);
}

// ============================================================
// ТЕСТЫ ДЛЯ isPrime (функция С БАГОМ)
// ============================================================
TEST(IsPrimeTest, SmallPrimes) {
    EXPECT_TRUE(isPrime(2));
    EXPECT_TRUE(isPrime(3));
    EXPECT_TRUE(isPrime(5));
    EXPECT_TRUE(isPrime(7));
}

TEST(IsPrimeTest, Composites) {
    EXPECT_FALSE(isPrime(4));
    EXPECT_FALSE(isPrime(6));
    EXPECT_FALSE(isPrime(8));
    EXPECT_FALSE(isPrime(9));
}

// TODO: напиши тест для 1 (единица — не простое число).
// Этот тест должен УПАСТЬ, потому что в функции баг.
TEST(IsPrimeTest, One) {
    // EXPECT_FALSE(isPrime(1));
}

// TODO: напиши тест для 0 и отрицательных чисел.
// Они тоже не простые. Эти тесты тоже должны УПАСТЬ.
TEST(IsPrimeTest, ZeroAndNegative) {
    // ...
}

// ============================================================
// ТЕСТЫ ДЛЯ gcd (правильная функция)
// ============================================================
TEST(GcdTest, Positive) {
    EXPECT_EQ(gcd(12, 8), 4);
    EXPECT_EQ(gcd(100, 75), 25);
}

TEST(GcdTest, Coprime) {
    EXPECT_EQ(gcd(7, 13), 1);
}

// ============================================================
// ТЕСТЫ ДЛЯ sum (правильная функция)
// ============================================================
TEST(SumTest, Empty) {
    EXPECT_EQ(sum({}), 0);
}

TEST(SumTest, Positive) {
    EXPECT_EQ(sum({1, 2, 3}), 6);
}

TEST(SumTest, Negative) {
    EXPECT_EQ(sum({-1, -2, 3}), 0);
}

// ============================================================
// ТЕСТЫ ДЛЯ average (функция С БАГОМ)
// ============================================================
TEST(AverageTest, Empty) {
    EXPECT_DOUBLE_EQ(average({}), 0.0);
}

TEST(AverageTest, Exact) {
    EXPECT_DOUBLE_EQ(average({1, 2, 3}), 2.0);
}

// TODO: напиши тест для случая, когда среднее не целое.
// Например, average({1, 2}) должен быть 1.5.
// Этот тест должен УПАСТЬ (сейчас функция вернёт 1.0).
TEST(AverageTest, Fractional) {
    // EXPECT_DOUBLE_EQ(average({1, 2}), 1.5);
}

// TODO (бонус): напиши тест для отрицательных чисел.
// average({-1, -2}) должен быть -1.5.
// Сейчас функция вернёт огромное число из-за приведения к unsigned.
TEST(AverageTest, Negative) {
    // ...
}