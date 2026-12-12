#ifndef LAB1_ICACHE_H
#define LAB1_ICACHE_H
#include <optional>

// общий интерфейс для LRU и LFU
class ICache {
public:
    // ищем значение по ключу, если ключа нет — возвращаем std::nullopt
    virtual std::optional<long long> get(int key) = 0;

    // добавляем пару в кэш или обновляем значение по существующему ключу
    virtual void put(int key, long long value) = 0;

    // перегрузка [], при обращении cache[key] вызываем get(key)
    std::optional<long long> operator[](int key) {
        return this->get(key);
    }

    // деструктор
    virtual ~ICache() = default;
};

#endif //LAB1_ICACHE_H