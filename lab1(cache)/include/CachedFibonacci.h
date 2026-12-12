#ifndef LAB1_CACHEDFIBONACCI_H
#define LAB1_CACHEDFIBONACCI_H
#include "ICache.h"

class CachedFibonacci {
private:
    // ссылка на выбранный кэш (LRU или LFU)
    ICache& cache;

public:
    // передаём кэш, в котором будем хранить результаты
    CachedFibonacci(ICache& selected_cache);

    // ищем число фибоначчи в кэше, если его там нет, то вычисляем и сохраняем
    long long CalculateFibonacci(int n);
};

#endif //LAB1_CACHEDFIBONACCI_H