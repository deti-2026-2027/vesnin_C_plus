#ifndef LAB1_LRUCACHE_H
#define LAB1_LRUCACHE_H
#include <list>
#include <unordered_map>
#include <utility>
#include "ICache.h"

class LRUCache: public ICache {
private:
    // максимальное кол-во записей в кэше
    unsigned long long capacity;

    // храним пары {ключ, значение} в двусвязном списке
    // в начале последняя использованная запись, в конце та, к которой дольше всего не обращались
    std::list<std::pair<int,long long>> entries;

    // по ключу находим итератор на запись в entries, чтобы не перебирать весь список
    std::unordered_map<int, std::list<std::pair<int, long long>>::iterator> lookup;

public:
    // задаём вместимость кэша
    LRUCache(unsigned long long max_entries);

    // если ключ найден, переносим запись в начало и возвращаем значение
    // если ключа нет, возвращаем std::nullopt
    std::optional<long long> get(int key) override;

    // добавляем или обновляем пару {ключ, значение} и ставим её в начало
    // если превысили вместимость, удаляем последнюю запись
    void put(int key, long long value) override;
};

#endif //LAB1_LRUCACHE_H