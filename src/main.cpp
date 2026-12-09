#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "lru_cache.hpp"

int main() {
    LRUCache<int, std::string> cache(2);
    cache.put(1, "one");
    cache.put(2, "two");
    cache.get(1);          // 1 is now most recently used
    cache.put(3, "three"); // evicts 2

    std::cout << "key 1: " << cache.get(1).value_or("miss") << "\n";
    std::cout << "key 2: " << cache.get(2).value_or("miss") << "\n";
    std::cout << "key 3: " << cache.get(3).value_or("miss") << "\n";

    // Simple multithreaded use to show the cache is thread-safe.
    LRUCache<int, int> shared(100);
    std::vector<std::thread> workers;
    for (int t = 0; t < 4; ++t) {
        workers.emplace_back([&shared, t] {
            for (int i = 0; i < 10000; ++i) {
                shared.put(i % 150, i + t);
                shared.get(i % 150);
            }
        });
    }
    for (auto& w : workers) w.join();
    std::cout << "size after 4 threads: " << shared.size() << "\n";
    return 0;
}
