#include "../include/LFUCache.h"

// задаём максимальное число записей в кэше
LFUCache::LFUCache(unsigned long long max_entries): capacity(max_entries) {}

std::optional<long long> LFUCache::get(int key) {
    auto found = lookup.find(key);

    // если ключа нет в кэше, возвращаем nullopt
    if (found == lookup.end()) {
        return std::nullopt;
    }

    // нашли ключ, поэтому увеличиваем счётчик обращений и возвращаем значение
    found->second.frequency++;
    return found->second.value;
}

void LFUCache::put(int key, long long value) {
    auto found = lookup.find(key);

    // если ключ уже есть, обновляем значение и увеличиваем счётчик обращений
    if (found != lookup.end()) {
        found->second.value = value;
        found->second.frequency++;
        return;
    }

    // при нулевой вместимости сразу выходим
    if (capacity == 0) {
        return;
    }

    // если кэш заполнен, ищем запись с наименьшим счётчиком
    if (lookup.size() == capacity) {
        // сначала берём первую запись как кандидата на удаление
        auto candidate = lookup.begin();
        for (auto it = lookup.begin(); it != lookup.end(); ++it) {
            // если нашли меньший счётчик, запоминаем эту запись
            if (it->second.frequency < candidate->second.frequency) {
                candidate = it;
            }
        }

        // освобождаем место для нового ключа
        lookup.erase(candidate);
    }

    // добавляем запись со счётчиком 1, так как это первое обращение
    lookup[key] = Entry(value, 1);
}