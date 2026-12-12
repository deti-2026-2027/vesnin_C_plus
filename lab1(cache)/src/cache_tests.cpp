#include <gtest/gtest.h>
#include "LRUCache.h"
#include "../include/LFUCache.h"
#include "../include/CachedFibonacci.h"

// ----- ГРУППА LRUCacheTest

// если ключа нет в кэше, get возвращает std::nullopt
TEST(LRUCacheTest, EmptyCacheHasNoKey) {
    LRUCache cache(2);
    EXPECT_FALSE(cache.get(7).has_value());
}

// LRU удаляет ключ, к которому дольше всего не обращались.
TEST(LRUCacheTest, RemovesLeastRecentlyUsedKey) {
    LRUCache cache(2);
    CachedFibonacci fibonacci(cache);

    fibonacci.CalculateFibonacci(6);
    fibonacci.CalculateFibonacci(7);
    fibonacci.CalculateFibonacci(6);  // снова обратились к 6
    fibonacci.CalculateFibonacci(8);  // кэш заполнен, должен уйти 7

    EXPECT_FALSE(cache.get(7).has_value());
    EXPECT_TRUE(cache.get(6).has_value());
    EXPECT_TRUE(cache.get(8).has_value());
}

// ----- ГРУППА CachedFibonacciTest

// проверка ожидаемого числа фибоначчи
TEST(CachedFibonacciTest, ReturnsEightForSix) {
    LRUCache cache(2);
    CachedFibonacci fibonacci(cache);

    long long answer = fibonacci.CalculateFibonacci(6);
    EXPECT_EQ(answer, 8);
}

// после вычисления F(6) в кэше должно лежать значение 8 по ключу 6.
TEST(CachedFibonacciTest, StoresResultInCache) {
    LRUCache cache(2);
    CachedFibonacci fibonacci(cache);

    fibonacci.CalculateFibonacci(6);
    auto result = cache.get(6);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 8);
}

// при вместимости 0 число вычисляется, а кэш остаётся пустым.
TEST(CachedFibonacciTest, WorksWithZeroCapacity) {
    LRUCache cache(0);
    CachedFibonacci fibonacci(cache);

    EXPECT_EQ(fibonacci.CalculateFibonacci(6), 8);
    EXPECT_FALSE(cache.get(6).has_value());
}

// ----- ГРУППА LFUCacheTest

// если ключа нет в кэше, get возвращает std::nullopt
TEST(LFUCacheTest, EmptyCacheHasNoKey) {
    LFUCache cache(2);
    EXPECT_FALSE(cache.get(7).has_value());
}

// LFU удаляет ключ с наименьшим числом обращений.
TEST(LFUCacheTest, RemovesLeastFrequentlyUsedKey) {
    LFUCache cache(2);
    CachedFibonacci fibonacci(cache);

    fibonacci.CalculateFibonacci(6);
    fibonacci.CalculateFibonacci(6);  // частота ключа 6 стала равна 2
    fibonacci.CalculateFibonacci(7);  // частота ключа 7 равна 1
    fibonacci.CalculateFibonacci(8);  // должен уйти 7

    EXPECT_FALSE(cache.get(7).has_value());
    EXPECT_TRUE(cache.get(6).has_value());
    EXPECT_TRUE(cache.get(8).has_value());
}

