#include "../include/CachedFibonacci.h"

// сохраняем ссылку на выбранный кэш
CachedFibonacci::CachedFibonacci(ICache& selected_cache) : cache(selected_cache) {}

long long CachedFibonacci::CalculateFibonacci(int n) {
    // через оператор [] ищем в кэше значение по ключу n
    auto result = cache[n];

    // если число уже сохранено в кэше, просто его возвращаем
    if (result.has_value()) {
        return result.value();
    }

    // начальные случаи
    if (n == 0 || n == 1) {
        cache.put(n, n);
        return n;
    }

    long long previous = 0;
    long long current = 1;

    // складываем два предыдущих числа, чтобы получить следующее
    for (int i = 2; i <= n; i++) {
        long long next = previous + current;
        previous = current;
        current = next;
    }

    // сохраняем число фибоначчи в кэше для повторного запроса
    cache.put(n, current);
    return current;
}