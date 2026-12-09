#pragma once
#include <cstddef>
#include <list>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <utility>

// Thread-safe LRU (least recently used) cache.
// get/put are O(1): a hash map points into a doubly linked list
// that keeps entries ordered from most to least recently used.
template <typename K, typename V>
class LRUCache {
public:
    explicit LRUCache(std::size_t capacity) : capacity_(capacity) {
        if (capacity == 0) throw std::invalid_argument("capacity must be > 0");
    }

    std::optional<V> get(const K& key) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = index_.find(key);
        if (it == index_.end()){
            ++misses_;
         return std::nullopt;
        }
        ++hits_;
        items_.splice(items_.begin(), items_, it->second);  // move to front
        return it->second->second;
    }

    void put(const K& key, V value) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = index_.find(key);
        if (it != index_.end()) {
            it->second->second = std::move(value);
            items_.splice(items_.begin(), items_, it->second);
            return;
        }
        if (items_.size() == capacity_) {  // evict least recently used
            index_.erase(items_.back().first);
            items_.pop_back();
        }
        items_.emplace_front(key, std::move(value));
        index_[key] = items_.begin();
    }
    std::size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return items_.size();
    }

    std::size_t hits() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return hits_;
}
std::size_t misses() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return misses_;
}
double hit_rate() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::size_t total = hits_ + misses_;
    return total ? static_cast<double>(hits_) / total : 0.0;
}

private:
    using Item = std::pair<K, V>;
    std::size_t capacity_;
    std::list<Item> items_;
    std::unordered_map<K, typename std::list<Item>::iterator> index_;
    std::size_t hits_ =0;
    std::size_t misses_ =0;
    mutable std::mutex mutex_;
};
