#ifndef LAB1_LFUCACHE_H
#define LAB1_LFUCACHE_H
#include "ICache.h"
#include <unordered_map>

class LFUCache: public ICache {
private:
    struct Entry {
        // значение, которое сохранили по ключу
        long long value;
        // сколько раз использовали эту запись
        unsigned long long frequency;
    };

    // по ключу находим запись с её значением и счётчиком обращений
    std::unordered_map<int, Entry> lookup;

    // максимальное число записей в кэше
    unsigned long long capacity;

public:
    // задаём вместимость кэша
    LFUCache(unsigned long long max_entries);

    // если ключ найден, увеличиваем счётчик и возвращаем значение
    // если ключа нет, возвращаем std::nullopt
    std::optional<long long> get(int key) override;

    // если ключ уже есть, обновляем значение и увеличиваем счётчик
    // если для нового ключа не хватает места, удаляем запись с наименьшим счётчиком
    void put(int key, long long value) override;
};

#endif //LAB1_LFUCACHE_H