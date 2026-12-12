#include "../include/LRUCache.h"

// задаём максимальное число записей в кэше
LRUCache::LRUCache(unsigned long long max_entries) : capacity(max_entries) {}

std::optional<long long> LRUCache::get(int key) {
    auto found = lookup.find(key);

    // если ключа нет в кэше, возвращаем nullopt
    if (found == lookup.end()) {
        return std::nullopt;
    }

    // берём из lookup итератор на пару {ключ, значение} в списке entries
    auto entry = found->second;

    // переносим запись в начало списка, так как к ней только что обратились
    entries.splice(entries.begin(), entries, entry);

    // возвращаем значение из пары
    return entry->second;
}

void LRUCache::put(int key, long long value) {
    auto found = lookup.find(key);

    // если ключ уже есть, обновляем значение и переносим запись в начало
    if (found != lookup.end()) {
        auto entry = found->second;
        entry->second = value;
        entries.splice(entries.begin(), entries, entry);
        return;
    }

    // добавляем новую пару в начало списка
    entries.push_front({key, value});

    // сохраняем итератор на новую запись, чтобы потом найти её по ключу
    lookup[key] = entries.begin();

    // если превысили вместимость, удаляем запись, к которой дольше всего не обращались
    if (capacity < entries.size()) {
        // берём ключ из последней пары и удаляем его из lookup
        int old_key = entries.back().first;
        lookup.erase(old_key);

        // удаляем саму пару из списка
        entries.pop_back();
    }
}