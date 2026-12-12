#include "CachedFibonacci.h"
#include "LFUCache.h"
#include "LRUCache.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

constexpr int capacity = 8;
constexpr int requestCount = 500000;
constexpr int runs = 5;

// тот же способ вычисления, что и в CachedFibonacci
long long fibonacciWithoutCache(int n) {
    if (n < 2) {
        return n;
    }
    long long previous = 0;
    long long current = 1;
    for (int i = 2; i <= n; ++i) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

// готовим запросы до запуска таймера
std::vector<int> repeatPattern(const std::vector<int>& pattern) {
    std::vector<int> requests;
    requests.reserve(requestCount);
    for (int i = 0; i < requestCount; ++i) {
        requests.push_back(pattern[i % pattern.size()]);
    }
    return requests;
}

struct Measurement {
    double nsPerRequest;
    std::uint64_t checksum;
};

// calculate задаёт, как вычислить ответ для одного запроса
template<class Calculate>
Measurement measure(const std::vector<int>& requests, Calculate calculate) {
    std::uint64_t sum = 0;
    auto start = std::chrono::steady_clock::now();
    for (int n : requests) {
        sum += static_cast<std::uint64_t>(calculate(n));
    }
    auto finish = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::nano> elapsed = finish - start;
    return {elapsed.count() / requests.size(), sum};
}

template<class Cache>
Measurement measureCache(const std::vector<int>& requests) {
    Cache cache(capacity);
    CachedFibonacci fibonacci(cache);
    return measure(requests, [&](int n) { return fibonacci.CalculateFibonacci(n); });
}

// повторяем те же get и put отдельно, чтобы подсчёт попаданий не влиял на время
double hitPercent(ICache& cache, const std::vector<int>& requests) {
    int hits = 0;
    for (int n : requests) {
        if (cache.get(n).has_value()) {
            ++hits;
        } else {
            cache.put(n, fibonacciWithoutCache(n));
        }
    }
    return 100.0 * hits / requests.size();
}

double median(std::array<double, runs> times) {
    std::sort(times.begin(), times.end());
    return times[runs / 2];
}

void benchmark(const char* name, const std::vector<int>& pattern) {
    auto requests = repeatPattern(pattern);
    std::array<double, runs> plainTimes, lruTimes, lfuTimes;
    for (int i = 0; i < runs; ++i) {
        auto plain = measure(requests, fibonacciWithoutCache);
        auto lru = measureCache<LRUCache>(requests);
        auto lfu = measureCache<LFUCache>(requests);
        if (plain.checksum != lru.checksum || plain.checksum != lfu.checksum) {
            throw std::runtime_error("Different Fibonacci checksums");
        }
        plainTimes[i] = plain.nsPerRequest;
        lruTimes[i] = lru.nsPerRequest;
        lfuTimes[i] = lfu.nsPerRequest;
    }

    LRUCache lru(capacity);
    LFUCache lfu(capacity);
    std::cout << name << '\n'
              << "  No cache: " << median(plainTimes) << " ns/request\n"
              << "  LRU:      " << median(lruTimes) << " ns/request, "
              << hitPercent(lru, requests) << "% hits\n"
              << "  LFU:      " << median(lfuTimes) << " ns/request, "
              << hitPercent(lfu, requests) << "% hits\n";
}

int main() {
    std::cout << std::fixed << std::setprecision(3)
              << "Capacity: " << capacity << ", requests: " << requestCount
              << ", runs: " << runs << "\n\n";

    benchmark("Four repeating keys", {70, 71, 72, 73});

    std::vector<int> scan;
    for (int n = 60; n <= 91; ++n) {
        scan.push_back(n);
    }
    benchmark("Scan of 32 keys", scan);

    // после повторов ключа 92 идёт серия из 32 других ключей
    std::vector<int> mixed(16, 92);
    mixed.insert(mixed.end(), scan.begin(), scan.end());
    benchmark("Hot key followed by a scan", mixed);
}
