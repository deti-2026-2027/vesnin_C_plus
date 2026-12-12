#include <iostream>
#include "LRUCache.h"
#include "../include/LFUCache.h"
#include "../include/CachedFibonacci.h"

void runFibonacci(ICache& cache) {
    // используем один и тот же кэш для всех введённых чисел
    CachedFibonacci fibonacci(cache);

    std::cout << "Enter a Fibonacci index from 0 to 92 (-1 to exit):\n" << std::endl;

    int n;
    while (std::cin >> n) {
        // если ввели -1, выходим из цикла
        if (n == -1) {break;}

        // 92 последнее число Фибоначчи, которое помещается в 64-битный long long
        if (n < 0 || n > 92) {
            std::cout << "Wrong range\n 0 <= n <= 92\n";
            continue;
        }

        // выводим число фибоначчи с номером n
        std::cout << fibonacci.CalculateFibonacci(n) << std::endl;
    }
}

int main() {
    int choice;
    std::cout << "1 — LRU, 2 — LFU" << std::endl;

    // проверяем, что ввели 1 или 2
    if (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cout << "Wrong input. Choose 1 or 2" << std::endl;
        return 1;
    }

    // максимальное число записей в кэше
    long long capacity;

    std::cout << "Input cache capacity: " << std::endl;

    // проверяем, что вместимость целое число от 0 и выше
    if (!(std::cin >> capacity) || capacity < 0) {
        std::cout << "Wrong format of capacity\n 0 <= capacity" << std::endl;
        return 1;
    }

    // создаём выбранный кэш и передаём его в runFibonacci по ссылке
    if (choice == 1) {
        LRUCache lru(capacity);
        runFibonacci(lru);
    }
    else {
        LFUCache lfu(capacity);
        runFibonacci(lfu);
    }

    return 0;
}