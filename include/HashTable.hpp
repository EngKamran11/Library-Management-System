#pragma once

#include <cstddef>
#include <functional>
#include <list>
#include <optional>
#include <utility>
#include <vector>

// Separate-chaining hash table. Average insert/search/remove: O(1).
template <typename Key, typename Value>
class HashTable {
    using Entry = std::pair<Key, Value>;
    std::vector<std::list<Entry>> buckets_;
    std::size_t size_{0};

    std::size_t index(const Key& key) const {
        return std::hash<Key>{}(key) % buckets_.size();
    }

public:
    explicit HashTable(std::size_t capacity = 101) : buckets_(capacity) {}

    void insert(const Key& key, const Value& value) {
        auto& bucket = buckets_[index(key)];
        for (auto& [existingKey, existingValue] : bucket) {
            if (existingKey == key) {
                existingValue = value;
                return;
            }
        }
        bucket.emplace_back(key, value);
        ++size_;
    }

    Value* find(const Key& key) {
        auto& bucket = buckets_[index(key)];
        for (auto& [existingKey, value] : bucket)
            if (existingKey == key) return &value;
        return nullptr;
    }

    const Value* find(const Key& key) const {
        const auto& bucket = buckets_[index(key)];
        for (const auto& [existingKey, value] : bucket)
            if (existingKey == key) return &value;
        return nullptr;
    }

    bool remove(const Key& key) {
        auto& bucket = buckets_[index(key)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                --size_;
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] std::size_t size() const { return size_; }
};
